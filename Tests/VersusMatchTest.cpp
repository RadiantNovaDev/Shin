// 対戦の計算の確認。Siv3Dを使わず、単体のコンソールプログラムとしてビルドする。
// 「x64 Native Tools Command Prompt for VS 2022」で、リポジトリの直下から次を実行する
//   cl /std:c++20 /EHsc /utf-8 /W4 /I. Tests\VersusMatchTest.cpp VersusMatch.cpp LockstepSession.cpp /Fo:%TEMP%\ /Fe:%TEMP%\VersusMatchTest.exe
//   %TEMP%\VersusMatchTest.exe
// すべて通れば0、失敗があれば1で終わる

#include <cstdint>
#include <cstdio>
#include <deque>
#include <random>
#include <vector>
#include "FixedStepInput.h"
#include "LockstepSession.h"
#include "VersusMatch.h"

namespace
{
	int failureCount = 0;

	void Check(bool condition, const char* name)
	{
		std::printf("%s %s\n", condition ? "OK  " : "FAIL", name);
		failureCount += condition ? 0 : 1;
	}

	std::vector<VersusInputs> MakeRandomInputs(std::uint32_t seed, int tickCount)
	{
		std::mt19937 engine{ seed };
		std::vector<VersusInputs> result(tickCount);
		VersusInputs current{};
		for (auto& inputs : result)
		{
			for (auto& input : current)
			{
				if (engine() % 20 == 0) { input.left = !input.left; }
				if (engine() % 20 == 0) { input.right = !input.right; }
				input.shoot = (engine() % 12 == 0);
			}
			inputs = current;
		}
		return result;
	}

	// 同じ入力の列を2回流し、毎刻みの状態が一致するか。ハッシュは別のビルドとの比較に使う
	void TestReproducible()
	{
		bool same = true;
		std::uint32_t hash = 0;
		int counts[4]{};

		for (std::uint32_t seed = 0; seed < 2000; ++seed)
		{
			const auto inputs = MakeRandomInputs(seed, 60 * 60);
			VersusMatch first;
			VersusMatch second;
			std::vector<VersusMatch> history;
			for (const auto& input : inputs)
			{
				first.step(input);
				history.push_back(first);
				hash = (hash ^ first.getHash()) * 16777619u;
			}
			for (std::size_t i = 0; i < inputs.size(); ++i)
			{
				second.step(inputs[i]);
				same = same && (second == history[i]);
			}
			++counts[static_cast<int>(first.getResult())];
		}

		Check(same, "same inputs give the same state on every tick");
		std::printf("     hash %08x / none %d, 1P %d, 2P %d, draw %d\n",
			hash, counts[0], counts[1], counts[2], counts[3]);
	}

	// 1Pと2Pの入力を入れ替えると、勝敗も入れ替わるか（条件が両者でそろっているか）
	void TestFair()
	{
		bool fair = true;
		for (std::uint32_t seed = 0; seed < 2000; ++seed)
		{
			VersusMatch normal;
			VersusMatch swapped;
			for (const auto& input : MakeRandomInputs(seed, 60 * 60))
			{
				normal.step(input);
				swapped.step({ input[1], input[0] });
				for (std::size_t i = 0; i < 2; ++i)
				{
					const VersusApple& a = normal.getApples()[i];
					const VersusApple& b = swapped.getApples()[1 - i];
					fair = fair && (a.x == b.x) && (a.hitCount == b.hitCount) && (a.shootCooldown == b.shootCooldown);
				}
			}
			const VersusResult result = normal.getResult();
			const VersusResult expected =
				(result == VersusResult::Player1Win) ? VersusResult::Player2Win :
				(result == VersusResult::Player2Win) ? VersusResult::Player1Win : result;
			fair = fair && (swapped.getResult() == expected);
		}
		Check(fair, "swapping the players swaps the result");
	}

	// 両者とも動かず、指定した刻みに撃った時の結果
	VersusResult Play(const std::vector<int>& shots1, const std::vector<int>& shots2)
	{
		VersusMatch match;
		for (int tick = 0; tick < 1000; ++tick)
		{
			VersusInputs inputs{};
			for (int shot : shots1) { inputs[0].shoot |= (shot == tick); }
			for (int shot : shots2) { inputs[1].shoot |= (shot == tick); }
			match.step(inputs);
		}
		return match.getResult();
	}

	void TestResult()
	{
		Check(Play({ 0, 30, 60, 90 }, {}) == VersusResult::Player1Win, "1P wins");
		Check(Play({}, { 0, 30, 60, 90 }) == VersusResult::Player2Win, "2P wins");
		Check(Play({ 0, 30, 60, 90 }, { 0, 30, 60, 90 }) == VersusResult::Draw, "draw on the same tick");
		Check(Play({ 0, 30, 60, 90 }, { 0, 30, 60, 90 + VersusMatch::ExplosionTicks }) == VersusResult::Draw
			, "draw when the last hit lands by the end of the explosion");
		Check(Play({ 0, 30, 60, 90 }, { 0, 30, 60, 90 + VersusMatch::ExplosionTicks + 1 }) == VersusResult::Player1Win
			, "no draw when the last hit would land after the explosion");
		Check(Play({ 0, 30, 60 }, { 0, 30, 60 }) == VersusResult::None, "three hits do not finish the match");
	}

	void TestCooldown()
	{
		VersusMatch match;
		bool same = true;
		std::vector<int> shotTicks;
		std::size_t previous = 0;
		for (int tick = 0; tick < 70; ++tick)
		{
			VersusInputs inputs{};
			inputs[0].shoot = inputs[1].shoot = true;
			match.step(inputs);
			same = same && (match.getApples()[0].shootCooldown == match.getApples()[1].shootCooldown);
			if (match.getBalls().size() > previous) { shotTicks.push_back(tick); }
			previous = match.getBalls().size();
		}
		Check(same && (shotTicks == std::vector<int>{ 0, 30, 60 }), "both players can shoot every 30 ticks");
	}

	// 描画の速さが違っても、押した回数と発射の入力の回数が一致するか
	void TestFixedStep(double fps)
	{
		std::mt19937 engine{ 1 };
		FixedStepInput fixedStep;
		int pressed = 0;
		int delivered = 0;
		int tickCount = 0;
		int moveTicks = 0;
		double time = 0.0;
		double nextPress = 0.1;

		while (time < 60.0)
		{
			const double deltaTime = (0.8 + 0.4 * (engine() % 1000) / 1000.0) / fps;
			time += deltaTime;

			VersusInputs inputs{};
			inputs[0].left = (time < 30.0); // 前半だけ押し続ける
			if (time >= nextPress)
			{
				inputs[0].shoot = true;
				++pressed;
				nextPress += 0.1;
			}

			fixedStep.addFrame(deltaTime, inputs);
			while (fixedStep.nextTick(inputs))
			{
				++tickCount;
				delivered += inputs[0].shoot;
				moveTicks += inputs[0].left;
			}
		}

		std::printf("     %.0f fps: pressed %d, delivered %d, ticks %d, move ticks %d\n", fps, pressed, delivered, tickCount, moveTicks);
		Check((pressed - delivered <= 1) && (delivered <= pressed) // 最後の1回は次の刻みを待っていることがある
			&& (std::abs(tickCount - 3600) <= 6) && (std::abs(moveTicks - 1800) <= 6)
			, "every press becomes exactly one shot input");
	}

	// 届くまでに時間のかかる回線。順番どおりに必ず届く（Photonの信頼性のある送信と同じ）が、
	// パケットが失われた時は再送の分だけ遅れ、後に続くデータも待たされる
	class SimulatedLine
	{
	public:
		SimulatedLine(std::uint32_t seed, double delay, double jitter, double lossRate)
			: engine(seed), delay(delay), jitter(jitter), lossRate(lossRate) {}

		void send(double now, std::vector<std::uint8_t> data)
		{
			double arrival = now + delay + jitter * random();
			while (random() < lossRate)
			{
				arrival += 0.2; // 再送までの時間
			}
			lastArrival = std::max(lastArrival, arrival);
			queue.push_back({ lastArrival, std::move(data) });
		}

		std::vector<std::vector<std::uint8_t>> receive(double now)
		{
			std::vector<std::vector<std::uint8_t>> result;
			while (!queue.empty() && (queue.front().first <= now))
			{
				result.push_back(std::move(queue.front().second));
				queue.pop_front();
			}
			return result;
		}

	private:
		double random() { return (engine() % 10000) / 10000.0; }

		std::mt19937 engine;
		double delay;
		double jitter;
		double lossRate;
		double lastArrival = 0.0;
		std::deque<std::pair<double, std::vector<std::uint8_t>>> queue;
	};

	// 描画の速さも開始時刻も違う2台で対戦し、同じ結果になるか
	void TestLockstep(const char* name, double delay, double jitter, double lossRate)
	{
		constexpr double Fps[2] = { 60.0, 144.0 };
		constexpr int MatchCount = 100;

		bool same = true;
		bool finished = true;
		int totalTicks = 0;
		int stalledFrames = 0;
		int frames = 0;
		int messages = 0;
		double totalTime = 0.0;

		for (std::uint32_t seed = 0; seed < MatchCount; ++seed)
		{
			LockstepSession sessions[2]{ LockstepSession{ 0 }, LockstepSession{ 1 } };
			FixedStepInput steps[2];
			SimulatedLine lines[2]{ { seed * 2, delay, jitter, lossRate }, { seed * 2 + 1, delay, jitter, lossRate } };
			const auto inputs = MakeRandomInputs(seed, 100000);
			std::size_t inputIndex[2]{};
			std::vector<VersusInputs> used;
			double nextFrame[2]{ 0.0, 0.05 };
			double now = 0.0;

			const auto isFinished = [&](std::size_t i) { return sessions[i].getMatch().getResult() != VersusResult::None; };

			while ((!isFinished(0) || !isFinished(1)) && (now < 600.0))
			{
				const std::size_t i = (nextFrame[0] <= nextFrame[1]) ? 0 : 1;
				now = nextFrame[i];
				nextFrame[i] += 1.0 / Fps[i];

				for (const auto& data : lines[1 - i].receive(now))
				{
					same = sessions[i].receive(data) && same;
				}

				steps[i].addFrame(1.0 / Fps[i], { inputs[inputIndex[i]++ % inputs.size()][i], PlayerInput{} });
				bool stalled = false;
				VersusInputs frameInputs;
				while (!isFinished(i) && steps[i].hasTick())
				{
					if (!sessions[i].canAdvance())
					{
						steps[i].stall();
						stalled = true;
						break;
					}
					steps[i].nextTick(frameInputs);
					sessions[i].advance(frameInputs[0]);
				}
				if (const auto data = sessions[i].takeOutgoing(stalled || isFinished(i)))
				{
					lines[i].send(now, *data);
					++messages;
				}
				stalledFrames += stalled;
				++frames;
			}

			finished = finished && isFinished(0) && isFinished(1);
			same = same && (sessions[0].getMatch() == sessions[1].getMatch()) && !sessions[0].isDesynced() && !sessions[1].isDesynced();
			totalTicks += sessions[0].getMatch().getTick();
			totalTime += now;
		}

		std::printf("     %s: speed %.1f%%, stalled frames %.1f%%, %.0f messages/s\n", name,
			100.0 * totalTicks / VersusMatch::TicksPerSecond / totalTime, 100.0 * stalledFrames / frames, messages / totalTime);
		Check(finished && same, "both sides finish with the same state");
	}

	void TestLockstepDetectsErrors()
	{
		LockstepSession a{ 0 };
		LockstepSession b{ 1 };
		for (int i = 0; i < 4; ++i)
		{
			a.advance(PlayerInput{ .left = true });
			b.advance(PlayerInput{});
		}
		auto data = *a.takeOutgoing(true);
		Check(!b.receive({}) && !b.receive(std::vector<std::uint8_t>(12)) && !b.receive(std::vector<std::uint8_t>(20, 0xFF)), "broken data is rejected");
		data[8] ^= 1; // 計算結果のハッシュを壊す
		Check(b.receive(data) && b.isDesynced(), "different states are detected");
	}
}

int main()
{
	TestReproducible();
	TestFair();
	TestResult();
	TestCooldown();
	for (double fps : { 20.0, 30.0, 60.0, 75.0, 144.0, 240.0 })
	{
		TestFixedStep(fps);
	}
	TestLockstep("local     (  1ms)           ", 0.001, 0.0, 0.0);
	TestLockstep("japan     ( 30ms +- 10ms)  ", 0.020, 0.020, 0.0);
	TestLockstep("japan, 2% loss              ", 0.020, 0.020, 0.02);
	TestLockstep("overseas  (150ms +- 25ms)  ", 0.125, 0.050, 0.0);
	TestLockstep("bad line  (100-300ms, 10% loss)", 0.100, 0.200, 0.10);
	TestLockstepDetectsErrors();
	std::printf("%s\n", (failureCount == 0) ? "all passed" : "failed");
	return (failureCount == 0) ? 0 : 1;
}
