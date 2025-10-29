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
	int hitCount;
	bool isDestroyed;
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
};
