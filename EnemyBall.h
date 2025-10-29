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
	String texturePath;

public:
	EnemyBall(double x, double y, double r, Vec2 initialVelocity, bool isAlive);
	EnemyBall(double x, double y, double r, Vec2 initialVelocity, bool isAlive, const String& texturePath);

	void update();
	void vanish();
	bool isAlive() const;
	void draw() const;
	bool isShinModeBall() const;
	
	const Circle& getCircle() const;
	Circle& getCircle();
};

#endif // ENEMYBALL_H
