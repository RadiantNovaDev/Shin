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
		// 描画画像の中央から発射
		// Enemyの描画サイズは rect.size * 3.0
		// EnemyBallの描画サイズは circle.r * 2.0 (1倍)
		double enemyImageWidth = rect.w * 3.0;
		double enemyImageHeight = rect.h * 3.0;
		
		double shootX = rect.x + enemyImageWidth / 2.0;
		double shootY = rect.y + enemyImageHeight / 2.0;
		
		enemyBalls << EnemyBall{ shootX, shootY, 20.0, {0, 100}, true };
	}
	// Add new enemy ball to enemyBalls array when SpaceKey pressed.
	// the ball will be shot downward (opposite direction from Player)
	// the ball will be deleted when it goes out of screen
}
