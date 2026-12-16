// 対戦の計算の確認。Siv3Dを使わず、単体のコンソールプログラムとしてビルドする。
// 「x64 Native Tools Command Prompt for VS 2022」で、リポジトリの直下から次を実行する
//   cl /std:c++20 /EHsc /utf-8 /W4 /I. Tests\VersusMatchTest.cpp VersusMatch.cpp /Fo:%TEMP%\ /Fe:%TEMP%\VersusMatchTest.exe
//   %TEMP%\VersusMatchTest.exe
// すべて通れば0、失敗があれば1で終わる

#include <cstdint>
#include <cstdio>
#include <random>
#include <vector>
#include "FixedStepInput.h"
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

	void AddToHash(std::uint64_t& hash, int value)
	{
		hash = (hash ^ static_cast<std::uint32_t>(value)) * 1099511628211ull;
	}

	void AddToHash(std::uint64_t& hash, const VersusMatch& match)
	{
		AddToHash(hash, match.getTick());
		AddToHash(hash, static_cast<int>(match.getResult()));
		for (const auto& apple : match.getApples())
		{
			for (int value : { apple.x, apple.y, apple.hitCount, apple.shootCooldown, apple.explosionTicks })
			{
				AddToHash(hash, value);
			}
		}
		for (const auto& ball : match.getBalls())
		{
			for (int value : { ball.x, ball.y, static_cast<int>(ball.owner), static_cast<int>(ball.isCore) })
			{
				AddToHash(hash, value);
			}
		}
	}

	// 同じ入力の列を2回流し、毎刻みの状態が一致するか。ハッシュは別のビルドとの比較に使う
	void TestReproducible()
	{
		bool same = true;
		std::uint64_t hash = 14695981039346656037ull;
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
				AddToHash(hash, first);
			}
			for (std::size_t i = 0; i < inputs.size(); ++i)
			{
				second.step(inputs[i]);
				same = same && (second == history[i]);
			}
			++counts[static_cast<int>(first.getResult())];
		}

		Check(same, "same inputs give the same state on every tick");
		std::printf("     hash %016llx / none %d, 1P %d, 2P %d, draw %d\n",
			static_cast<unsigned long long>(hash), counts[0], counts[1], counts[2], counts[3]);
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
	std::printf("%s\n", (failureCount == 0) ? "all passed" : "failed");
	return (failureCount == 0) ? 0 : 1;
}
