#include <Siv3D.hpp>
#include "Player.h"
#include "Ball.h"

Player::Player(double x, double y, double w, double h, Vec2 initialVelocity)
	:rect(x, y, w, h), velocity(initialVelocity), 
	playerTexture(U"assets/player.png"), 
	playerDamaged1Texture(U"assets/player_hp_2.png"),
	playerDamaged2Texture(U"assets/player_hp_1.png"),
	playerCoreTexture(U"assets/player_core.png"), 
	hitCount(0), isDestroyed(false), isExploding(false), explosionTimer(0.0),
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

void Player::update()
{
	// 爆発中の場合、タイマーを更新
	if (isExploding)
	{
		explosionTimer += Scene::DeltaTime();
		
		// 爆発アニメーション終了後に破壊フラグを立てる
		if (isExplosionFinished())
		{
			isDestroyed = true;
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
	
	// AキーまたはLeftキーで左移動
	if (KeyA.pressed() || KeyLeft.pressed())
	{
		rect.x = Max((rect.x - velocity.x * speedMultiplier * Scene::DeltaTime()), 0.0);
	}
	// DキーまたはRightキーで右移動
	if (KeyD.pressed() || KeyRight.pressed())
	{
		rect.x = Min((rect.x + velocity.x * speedMultiplier * Scene::DeltaTime()), Scene::Width() * 1.0 - rect.w);
	}
}

void Player::draw() const
{
	// 爆発中の場合、爆発アニメーションを描画
	if (isExploding)
	{
		int frameIndex = static_cast<int>(explosionTimer / EXPLOSION_FRAME_DURATION);
		if (frameIndex < explosionTextures.size())
		{
			explosionTextures[frameIndex].resized(rect.size).draw(rect.pos);
		}
		return;
	}
	
	// 破壊された場合は何も描画しない
	if (isDestroyed)
	{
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
	// クールダウン中は撃てない
	if (shootCooldown > 0.0)
	{
		return;
	}
	
	// SpaceキーまたはEnterキーで射撃
	if (KeySpace.down() || KeyEnter.down())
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
		
		// クールダウンを設定
		shootCooldown = SHOOT_COOLDOWN_TIME;
	}
}

void Player::incrementHit()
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

bool Player::isExplosionFinished() const
{
	return explosionTimer >= EXPLOSION_FRAME_DURATION * explosionTextures.size();
}
