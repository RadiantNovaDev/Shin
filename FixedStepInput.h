#ifndef FIXEDSTEPINPUT_H
#define FIXEDSTEPINPUT_H

#include <algorithm>
#include "VersusMatch.h"

// 描画フレームごとの入力を、固定刻みごとの入力に直す。
// 刻みのないフレームで押されたキーは次の刻みまで覚えておき、
// 1フレームに刻みが2回以上ある時は、発射を最初の刻みだけに渡す
class FixedStepInput
{
private:
	static constexpr double TickDuration = 1.0 / VersusMatch::TicksPerSecond;

	double accumulated = 0.0; // まだ刻みに使っていない時間（秒）
	VersusInputs pending{};   // 次の刻みに渡す入力
	bool delivered = false;   // pendingを刻みに渡し終えたか

public:
	// フレームの先頭で1回呼ぶ
	void addFrame(double deltaTime, const VersusInputs& inputs)
	{
		if (delivered)
		{
			pending = {};
			delivered = false;
		}

		for (std::size_t i = 0; i < inputs.size(); ++i)
		{
			pending[i].left |= inputs[i].left;
			pending[i].right |= inputs[i].right;
			pending[i].shoot |= inputs[i].shoot;
		}
		accumulated += deltaTime;
	}

	// 進めるべき刻みが残っているか
	bool hasTick() const
	{
		return (accumulated >= TickDuration);
	}

	// 進められない間（通信相手の入力待ち）に時間が溜まり、後で早回しになるのを防ぐ。
	// 入力は捨てずに次の刻みまで残す
	void stall()
	{
		accumulated = std::min(accumulated, TickDuration);
	}

	// 進めるべき刻みが残っていれば入力を渡してtrueを返す
	bool nextTick(VersusInputs& inputs)
	{
		if (!hasTick())
		{
			return false;
		}
		accumulated -= TickDuration;

		inputs = pending;
		delivered = true;
		for (auto& input : pending)
		{
			input.shoot = false;
		}
		return true;
	}

	// まだ渡していない入力を捨てる。ポーズの前の入力を再開後に残さないために使う
	void clearInputs()
	{
		pending = {};
		delivered = false;
	}

	// 次の刻みまでの進み具合（0.0〜1.0）。描画の補間に使う
	double progress() const
	{
		return accumulated / TickDuration;
	}
};

#endif // FIXEDSTEPINPUT_H
