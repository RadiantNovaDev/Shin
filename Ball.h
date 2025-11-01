#ifndef BALL_H
#define BALL_H

#include <Siv3D.hpp>

class Ball
{
private:
	Circle circle;
	Vec2 velocity;
	bool alive;
	Texture ballTexture;
	String texturePath;

public:
	Ball(double x, double y, double r, Vec2 initialVelocity, bool isAlive);
	Ball(double x, double y, double r, Vec2 initialVelocity, bool isAlive, const String& texturePath);

	void setVelocity(Vec2 newVelocity);
	Vec2 getVelocity();

	void update();
	void vanish();
	bool isBallintersectsWall();
	bool isAlive() const;
	void draw() const;
	bool isShinModeBall() const;
	
	const Circle& getCircle() const;
};

#endif // BALL_H
