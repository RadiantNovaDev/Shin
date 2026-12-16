#include "VersusMatch.h"
#include <algorithm>

namespace
{
	// 弾（円）とリンゴ（正方形）が重なっているか
	bool Intersects(const VersusBall& ball, const VersusApple& apple)
	{
		const int dx = ball.x - std::clamp(ball.x, apple.x, apple.x + VersusMatch::AppleSize);
		const int dy = ball.y - std::clamp(ball.y, apple.y, apple.y + VersusMatch::AppleSize);
		return (dx * dx + dy * dy) <= (ball.radius() * ball.radius());
	}

	bool IsOutOfField(const VersusBall& ball)
	{
		return (ball.y <= 0) || (VersusMatch::FieldHeight <= ball.y);
	}
}

bool VersusApple::isShinMode() const
{
	return hitCount == VersusMatch::MaxHitCount - 1;
}

bool VersusApple::isExploding() const
{
	return (hitCount >= VersusMatch::MaxHitCount) && !isDestroyed();
}

bool VersusApple::isDestroyed() const
{
	return explosionTicks >= VersusMatch::ExplosionTicks;
}

int VersusBall::radius() const
{
	return isCore ? 50 : 20;
}

int VersusBall::velocityY() const
{
	return (owner == 0) ? -VersusMatch::BallSpeed : VersusMatch::BallSpeed;
}

VersusMatch::VersusMatch()
{
	// 1人用の敵は上端（y = 0）にいるが、対戦では弾の当たる範囲が両者で同じになるよう上下対称に置く
	constexpr int margin = 10;

	for (auto& apple : apples)
	{
		apple.x = (FieldWidth - AppleSize) / 2;
	}
	apples[0].y = FieldHeight - AppleSize - margin;
	apples[1].y = margin;
}

VersusEvents VersusMatch::step(const VersusInputs& inputs)
{
	VersusEvents events;

	if (getResult() != VersusResult::None)
	{
		return events;
	}

	++tick;

	// 移動と発射
	for (std::size_t i = 0; i < apples.size(); ++i)
	{
		VersusApple& apple = apples[i];
		const PlayerInput& input = inputs[i];

		if (apple.hitCount >= MaxHitCount)
		{
			++apple.explosionTicks;
			continue; // 爆発中は動けず、撃てない
		}

		if (apple.shootCooldown > 0)
		{
			--apple.shootCooldown;
		}

		const int speed = apple.isShinMode() ? (MoveSpeed * 2) : MoveSpeed;
		const int direction = static_cast<int>(input.right) - static_cast<int>(input.left);
		apple.x = std::clamp(apple.x + direction * speed, 0, FieldWidth - AppleSize);

		if (input.shoot && (apple.shootCooldown == 0))
		{
			balls.push_back(VersusBall{ apple.x + AppleSize / 2, apple.y + AppleSize / 2, i, apple.isShinMode() });
			apple.shootCooldown = ShootCooldownTicks;
		}
	}

	// 弾の移動
	for (auto& ball : balls)
	{
		ball.y += ball.velocityY();
	}

	// 当たり判定。爆発中のリンゴには当たらない
	std::erase_if(balls, [&](const VersusBall& ball)
	{
		const std::size_t target = 1 - ball.owner;
		VersusApple& apple = apples[target];

		if ((apple.hitCount < MaxHitCount) && Intersects(ball, apple))
		{
			// 芯の弾は2回分のダメージ
			apple.hitCount = std::min(apple.hitCount + (ball.isCore ? 2 : 1), MaxHitCount);
			((apple.hitCount == MaxHitCount) ? events.exploded : events.hit)[target] = true;
			return true;
		}
		return IsOutOfField(ball);
	});

	return events;
}

std::uint32_t VersusMatch::getHash() const
{
	std::uint32_t hash = 2166136261u;
	const auto add = [&hash](int value)
	{
		hash = (hash ^ static_cast<std::uint32_t>(value)) * 16777619u;
	};

	add(tick);
	for (const auto& apple : apples)
	{
		add(apple.x);
		add(apple.y);
		add(apple.hitCount);
		add(apple.shootCooldown);
		add(apple.explosionTicks);
	}
	for (const auto& ball : balls)
	{
		add(ball.x);
		add(ball.y);
		add(static_cast<int>(ball.owner));
		add(static_cast<int>(ball.isCore));
	}
	return hash;
}

VersusResult VersusMatch::getResult() const
{
	// 片方の爆発が終わっても、もう片方が爆発中なら終わるのを待つ
	if (apples[0].isExploding() || apples[1].isExploding())
	{
		return VersusResult::None;
	}

	if (apples[0].isDestroyed() && apples[1].isDestroyed())
	{
		return VersusResult::Draw;
	}
	if (apples[1].isDestroyed())
	{
		return VersusResult::Player1Win;
	}
	if (apples[0].isDestroyed())
	{
		return VersusResult::Player2Win;
	}
	return VersusResult::None;
}
