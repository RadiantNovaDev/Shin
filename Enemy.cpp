#include <Siv3D.hpp>
#include "Enemy.h"
#include "EnemyBall.h"

Enemy::Enemy(double x, double y, double w, double h, Vec2 initialVelocity, bool isBroken)
	:rect(x, y, w, h), velocity(initialVelocity), isBroken(isBroken), 
	enemyTexture(U"assets/player.png"),
	enemyDamaged1Texture(U"assets/player_hp_2.png"),
	enemyDamaged2Texture(U"assets/player_hp_1.png"),
	enemyCoreTexture(U"assets/player_core.png"), 
	hitCount(0), isExploding(false), explosionTimer(0.0),
	hitSound(U"assets/apple-bite-316785.mp3"),
	explosionSound(U"assets/explosion-307469.mp3"),
	shootCooldown(0.0)
{
	// 爆発アニメーション用のテクスチャを読み込み
	for (int i = 1; i <= 6; ++i)
	{
		explosionTextures << Texture(Format(U"assets/explosion", i, U".png"));
	}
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
		explosionSound.play(); // 爆発音を再生
		isExploding = true; // 爆発開始
		explosionTimer = 0.0;
	}
	else
	{
		hitSound.play(); // 被弾音を再生
	}
}

int Enemy::getHitCount() const
{
	return hitCount;
}

void Enemy::draw() const
{
	// 爆発中の場合、爆発アニメーションを描画
	if (isExploding)
	{
		int frameIndex = static_cast<int>(explosionTimer / EXPLOSION_FRAME_DURATION);
		if (frameIndex < explosionTextures.size())
		{
			explosionTextures[frameIndex].resized(Vec2(rect.w, rect.h)).draw(Vec2(rect.x, rect.y));
		}
		return;
	}
	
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

bool Enemy::isExplosionFinished() const
{
	return explosionTimer >= EXPLOSION_FRAME_DURATION * explosionTextures.size();
}

void Enemy::shoot(Array<EnemyBall>& enemyBalls)
{
	// クールダウン中は撃てない
	if (shootCooldown > 0.0)
	{
		return;
	}
	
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
		
		// クールダウンを設定
		shootCooldown = SHOOT_COOLDOWN_TIME;
	}
}

void Enemy::update()
{
	// 爆発中の場合、タイマーを更新
	if (isExploding)
	{
		explosionTimer += Scene::DeltaTime();
		
		// 爆発アニメーション終了後に破壊フラグを立てる
		if (isExplosionFinished())
		{
			isBroken = true;
		}
		return; // 爆発中は移動しない
	}
	
	// クールダウンタイマーを更新
	if (shootCooldown > 0.0)
	{
		shootCooldown -= Scene::DeltaTime();
	}
	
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
