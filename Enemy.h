#include <Siv3D.hpp>
#include "EnemyBall.h"

class Enemy
{
private:
	RectF rect;
	Vec2 velocity;
	bool isBroken;
	Texture enemyTexture;
	Texture enemyDamaged1Texture;
	Texture enemyDamaged2Texture;
	Texture enemyCoreTexture;
	Array<Texture> explosionTextures;
	int hitCount;
	bool isExploding;
	double explosionTimer;
	static constexpr double EXPLOSION_FRAME_DURATION = 0.1; // 各フレームの表示時間（秒）
	Audio hitSound; // 被弾時の効果音
	Audio explosionSound; // 爆発時の効果音
	double shootCooldown; // 射撃のクールダウン時間
	static constexpr double SHOOT_COOLDOWN_TIME = 0.3; // クールダウン時間（秒）

public:
	Enemy(double x, double y, double w, double h, Vec2 initialVelocity, bool isBroken);
	void update();
	void setBroken(bool newStatus);
	bool getBroken();
	void incrementHit();
	int getHitCount() const;
	void shoot(Array<EnemyBall>& enemyBalls);
	void draw() const;
	const RectF& getRect() const;
	bool isShinMode() const;
	bool isExplosionFinished() const;
};
