#include <Siv3D.hpp>
#include "Enemy.h"
#include "EnemyBall.h"

Enemy::Enemy(double x, double y, double w, double h, Vec2 initialVelocity, bool isBroken)
	:rect(x, y, w, h), velocity(initialVelocity), isBroken(isBroken), 
	enemyTexture(U"assets/player.png"),
	enemyDamaged1Texture(U"assets/player_hp_2.png"),
	enemyDamaged2Texture(U"assets/player_hp_1.png"),
	enemyCoreTexture(U"assets/player_core.png"), 
	hitCount(0)
{

}

void Enemy::setBroken(bool newStatus)
{
	isBroken = newStatus;
}

bool Enemy::getBroken()
{
	return isBroken;
}

void Enemy::incrementHit()
{
	hitCount++;
	if (hitCount >= 4)
	{
		isBroken = true;
	}
}

int Enemy::getHitCount() const
{
	return hitCount;
}

void Enemy::draw() const
{
	if (hitCount == 0)
	{
		enemyTexture.resized(Vec2(rect.w, rect.h)).draw(Vec2(rect.x, rect.y));
	}
	else if (hitCount == 1)
	{
		enemyDamaged1Texture.resized(Vec2(rect.w, rect.h)).draw(Vec2(rect.x, rect.y));
	}
	else if (hitCount == 2)
	{
		enemyDamaged2Texture.resized(Vec2(rect.w, rect.h)).draw(Vec2(rect.x, rect.y));
	}
	else if (isShinMode())
	{
		enemyCoreTexture.resized(Vec2(rect.w, rect.h)).draw(Vec2(rect.x, rect.y));
	}
}

const RectF& Enemy::getRect() const
{
	return rect;
}

bool Enemy::isShinMode() const
{
	return hitCount == 3;
}

void Enemy::shoot(Array<EnemyBall>& enemyBalls)
{
	if (KeySpace.down())
	{
		double shootX = rect.x + rect.w / 2.0;
		double shootY = rect.y + rect.h / 2.0;
		
		// ShinMode の場合は player_core.png を使用（サイズは 50.0）
		if (isShinMode())
		{
			enemyBalls << EnemyBall{ shootX, shootY, 50.0, {0, 300}, true, U"assets/player_core.png" };
		}
		else
		{
			enemyBalls << EnemyBall{ shootX, shootY, 20.0, {0, 300}, true };
		}
	}
}

void Enemy::update()
{
	// ShinModeの時は移動速度が2倍
	double speedMultiplier = isShinMode() ? 2.0 : 1.0;
	
	if (KeyA.pressed())
	{
		rect.x = Max((rect.x - velocity.x * speedMultiplier * Scene::DeltaTime()), 0.0);
	}
	if (KeyD.pressed())
	{
		rect.x = Min((rect.x + velocity.x * speedMultiplier * Scene::DeltaTime()), Scene::Width() * 1.0 - rect.w);
	}
}
