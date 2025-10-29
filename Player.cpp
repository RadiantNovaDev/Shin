#include <Siv3D.hpp>
#include "Player.h"
#include "Ball.h"

Player::Player(double x, double y, double w, double h, Vec2 initialVelocity)
	:rect(x, y, w, h), velocity(initialVelocity), 
	playerTexture(U"assets/player.png"), 
	playerDamaged1Texture(U"assets/player_hp_2.png"),
	playerDamaged2Texture(U"assets/player_hp_1.png"),
	playerCoreTexture(U"assets/player_core.png"), 
	hitCount(0), isDestroyed(false)
{

}

void Player::update()
{
	// ShinModeの時は移動速度が2倍
	double speedMultiplier = isShinMode() ? 2.0 : 1.0;
	
	if (KeyLeft.pressed())
	{
		rect.x = Max((rect.x - velocity.x * speedMultiplier * Scene::DeltaTime()), 0.0);
	}
	if (KeyRight.pressed())
	{
		rect.x = Min((rect.x + velocity.x * speedMultiplier * Scene::DeltaTime()), Scene::Width() * 1.0 - rect.w);
	}
}

void Player::draw() const
{
	if (isDestroyed)
	{
		// 破壊されたら何も描画しない
		return;
	}

	if (hitCount == 0)
	{
		playerTexture.resized(rect.size).draw(rect.pos);
	}
	else if (hitCount == 1)
	{
		playerDamaged1Texture.resized(rect.size).draw(rect.pos);
	}
	else if (hitCount == 2)
	{
		playerDamaged2Texture.resized(rect.size).draw(rect.pos);
	}
	else if (isShinMode())
	{
		playerCoreTexture.resized(rect.size).draw(rect.pos);
	}
}

void Player::shoot(Array<Ball>& balls)
{
	if (KeyEnter.down())
	{
		double shootX = rect.x + rect.w / 2.0;
		double shootY = rect.y + rect.h / 2.0;
		
		// ShinMode の場合は player_core.png を使用（サイズは 50.0）
		if (isShinMode())
		{
			balls << Ball{ shootX, shootY, 50.0, {0,-300}, true, U"assets/player_core.png" };
		}
		else
		{
			balls << Ball{ shootX, shootY, 20.0, {0,-300}, true };
		}
	}
}

void Player::incrementHit()
{
	hitCount++;
	if (hitCount >= 4)
	{
		isDestroyed = true;
	}
}

int Player::getHitCount() const
{
	return hitCount;
}

bool Player::getDestroyed() const
{
	return isDestroyed;
}

bool Player::isShinMode() const
{
	return hitCount == 3;
}
