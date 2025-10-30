#include <Siv3D.hpp>
#include "Ball.h"

class Player
{
private:
	RectF rect;
	Vec2 velocity;
	Texture playerTexture;
	Texture playerDamaged1Texture;
	Texture playerDamaged2Texture;
	Texture playerCoreTexture;
	Array<Texture> explosionTextures;
	int hitCount;
	bool isDestroyed;
	bool isExploding;
	double explosionTimer;
	static constexpr double EXPLOSION_FRAME_DURATION = 0.1; // 各フレームの表示時間（秒）
	Audio hitSound; // 被弾時の効果音
	Audio explosionSound; // 爆発時の効果音
public:
	Player(double x, double y, double w, double h, Vec2 initialVelocity);
	void update();
	void shoot(Array<Ball>& balls);
	void draw() const;
	const RectF& getRect() const { return rect; }
	void incrementHit();
	int getHitCount() const;
	bool getDestroyed() const;
	bool isShinMode() const;
	bool isExplosionFinished() const;
};
