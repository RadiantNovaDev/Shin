#ifndef BALL_H
#define BALL_H

#include <Siv3D.hpp>

class Ball
{
private:
	Circle circle;
	Vec2 velocity;
	bool isCollided;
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
	
	// Provide access to the circle for drawing and collision detection
	const Circle& getCircle() const;
	Circle& getCircle();
};

#endif // BALL_H
