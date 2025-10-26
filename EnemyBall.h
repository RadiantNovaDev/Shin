#ifndef ENEMYBALL_H
#define ENEMYBALL_H

#include <Siv3D.hpp>

class EnemyBall
{
private:
	Circle circle;
	Vec2 velocity;
	bool alive;
	Texture ballTexture;

public:
	EnemyBall(double x, double y, double r, Vec2 initialVelocity, bool isAlive);

	void update();
	void vanish();
	bool isAlive() const;
	void draw() const;
	
	// Provide access to the circle for drawing
	const Circle& getCircle() const;
	Circle& getCircle();
};

#endif // ENEMYBALL_H
