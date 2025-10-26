#include <Siv3D.hpp>
#include "Enemy.h"
#include "EnemyBall.h"

Enemy::Enemy(double x, double y, double w, double h, bool isBroken)
	:rect(x, y, w, h), isBroken(isBroken), enemyTexture(U"assets/player.png")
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

void Enemy::draw() const
{
	// 画像で描画（Playerと同じ3倍のサイズ）
	enemyTexture.resized(Vec2(rect.w, rect.h) * 3.0).draw(Vec2(rect.x, rect.y));
}

const RectF& Enemy::getRect() const
{
	return rect;
}

void Enemy::shoot(Array<EnemyBall>& enemyBalls)
{
	if (KeySpace.down())
	{
		enemyBalls << EnemyBall{ rect.x, rect.y + rect.h, 20.0, {0, 100}, true };
	}
	// Add new enemy ball to enemyBalls array when SpaceKey pressed.
	// the ball will be shot downward (opposite direction from Player)
	// the ball will be deleted when it goes out of screen
}
