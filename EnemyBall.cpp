#include <Siv3D.hpp>
#include "EnemyBall.h"

EnemyBall::EnemyBall(double x, double y, double r, Vec2 initialVelocity, bool initialAlive)
	: circle(x, y, r), velocity(initialVelocity), alive(initialAlive)
{

}

void EnemyBall::update()
{
	circle.x += (velocity.x * Scene::DeltaTime());
	circle.y += (velocity.y * Scene::DeltaTime());
}

bool EnemyBall::isAlive() const
{
	if (alive) return true;
	return false;
}

void EnemyBall::vanish()
{
	// Check if the ball is out of screen bounds
	if (circle.x <= 0 || (Scene::Width() <= circle.x))
	{
		alive = false;
	}
	if (circle.y <= 0 || Scene::Height() <= circle.y)
	{
		alive = false;
	}
}

const Circle& EnemyBall::getCircle() const
{
	return circle;
}

Circle& EnemyBall::getCircle()
{
	return circle;
}
