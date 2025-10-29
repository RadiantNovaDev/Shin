#include <Siv3D.hpp>
#include "Ball.h"

Ball::Ball(double x, double y, double r, Vec2 initialVelocity, bool initialAlive)
	: circle(x, y, r), velocity(initialVelocity), alive(initialAlive), 
	ballTexture(U"assets/seed.png"), texturePath(U"assets/seed.png")
{

}

Ball::Ball(double x, double y, double r, Vec2 initialVelocity, bool initialAlive, const String& path)
	: circle(x, y, r), velocity(initialVelocity), alive(initialAlive), 
	ballTexture(path), texturePath(path)
{

}

void Ball::setVelocity(Vec2 newVelocity)
{
	velocity = newVelocity;
}

Vec2 Ball::getVelocity()
{
	return velocity;
}

void Ball::update()
{
	circle.x += (velocity.x * Scene::DeltaTime());
	circle.y += (velocity.y * Scene::DeltaTime());
}

bool Ball::isBallintersectsWall()
{
	// Collision detection of balls
	if (circle.x <= 0 || (Scene::Width() <= circle.x))
	{
		return true;
	}
	if (circle.y <= 0 || Scene::Height() <= circle.y)
	{
		return true;
	}
	return false;
}

bool Ball::isAlive() const
{
	if (alive) return true;
	return false;
}

void Ball::vanish()
{
	if (isBallintersectsWall())
	{
		alive = false;
	}
}

void Ball::draw() const
{
	// player_core.png の場合はフルサイズ、それ以外は縮小
	if (texturePath == U"assets/player_core.png")
	{
		ballTexture.resized(circle.r * 2.0).drawAt(circle.center);
	}
	else
	{
		ballTexture.resized(circle.r * 2.0 * 0.5).drawAt(circle.center);
	}
}

const Circle& Ball::getCircle() const
{
	return circle;
}

Circle& Ball::getCircle()
{
	return circle;
}

bool Ball::isShinModeBall() const
{
	return texturePath == U"assets/player_core.png";
}
