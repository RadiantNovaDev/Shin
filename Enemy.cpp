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
	shootCooldown(0.0),
	isDebugMode(false), // デフォルトは自動モード
	autoShootTimer(0.0),
	autoShootInterval(1.5), // デフォルトはNormal（1.5秒）
	moveDirection(1), // 最初は右方向
	targetX(x),
	moveChangeTimer(0.0),
	nextMoveChangeTime(Random(MOVE_CHANGE_INTERVAL_MIN, MOVE_CHANGE_INTERVAL_MAX))
{
	// 爆発アニメーション用のテクスチャを読み込み
	for (int i = 1; i <= 6; ++i)
	{
		explosionTextures << Texture(Format(U"assets/explosion", i, U".png"));
	}
	
	// 初期目標位置を設定
	setRandomTarget();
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

void Enemy::toggleDebugMode()
{
	isDebugMode = !isDebugMode;
}

bool Enemy::getDebugMode() const
{
	return isDebugMode;
}

void Enemy::setRandomTarget()
{
	// 画面の幅の10%から90%の範囲でランダムな目標位置を設定
	double minX = Scene::Width() * 0.1;
	double maxX = Scene::Width() * 0.9 - rect.w;
	targetX = Random(minX, maxX);
}

void Enemy::setDifficulty(int difficulty)
{
	// 難易度に応じて射撃間隔を設定
	// 0: Easy (2.5秒), 1: Normal (1.5秒), 2: Hard (0.8秒)
	switch (difficulty)
	{
	case 0: // Easy
		autoShootInterval = 2.5;
		break;
	case 1: // Normal
		autoShootInterval = 1.5;
		break;
	case 2: // Hard
		autoShootInterval = 0.8;
		break;
	default:
		autoShootInterval = 1.5; // デフォルトはNormal
		break;
	}
}

void Enemy::shoot(Array<EnemyBall>& enemyBalls)
{
	// クールダウン中は撃てない
	if (shootCooldown > 0.0)
	{
		return;
	}
	
	bool shouldShoot = false;
	
	// デバッグモードの場合は手動操作
	if (isDebugMode)
	{
		shouldShoot = KeySpace.down();
	}
	// 自動モードの場合は一定間隔で自動射撃
	else
	{
		shouldShoot = (autoShootTimer >= autoShootInterval);
		if (shouldShoot)
		{
			autoShootTimer = 0.0; // タイマーをリセット
		}
	}
	
	if (shouldShoot)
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
	
	// 自動射撃タイマーを更新（自動モードの場合）
	if (!isDebugMode)
	{
		autoShootTimer += Scene::DeltaTime();
	}
	
	// ShinModeの時は移動速度が2倍
	double speedMultiplier = isShinMode() ? 2.0 : 1.0;
	
	// デバッグモードの場合は手動操作
	if (isDebugMode)
	{
		if (KeyA.pressed())
		{
			rect.x = Max((rect.x - velocity.x * speedMultiplier * Scene::DeltaTime()), 0.0);
		}
		if (KeyD.pressed())
		{
			rect.x = Min((rect.x + velocity.x * speedMultiplier * Scene::DeltaTime()), Scene::Width() * 1.0 - rect.w);
		}
	}
	// 自動モードの場合はランダムな動き
	else
	{
		// 移動パターン変更タイマーを更新
		moveChangeTimer += Scene::DeltaTime();
		
		// 一定時間経過したら新しい目標位置を設定
		if (moveChangeTimer >= nextMoveChangeTime)
		{
			setRandomTarget();
			moveChangeTimer = 0.0;
			nextMoveChangeTime = Random(MOVE_CHANGE_INTERVAL_MIN, MOVE_CHANGE_INTERVAL_MAX);
		}
		
		// 目標位置に向かって移動
		double deltaX = targetX - rect.x;
		double threshold = 5.0; // 目標に近いと判定する閾値
		
		if (Abs(deltaX) > threshold)
		{
			// 目標位置に向かって移動
			int direction = (deltaX > 0) ? 1 : -1;
			rect.x += direction * velocity.x * speedMultiplier * Scene::DeltaTime();
			
			// 画面端の制限
			rect.x = Clamp(rect.x, 0.0, Scene::Width() - rect.w);
		}
		else
		{
			// 目標位置に到達したら、その場で少し待つか新しい目標を設定
			if (moveChangeTimer > 0.5) // 少なくとも0.5秒はその場に留まる
			{
				setRandomTarget();
				moveChangeTimer = 0.0;
				nextMoveChangeTime = Random(MOVE_CHANGE_INTERVAL_MIN, MOVE_CHANGE_INTERVAL_MAX);
			}
		}
	}
}
