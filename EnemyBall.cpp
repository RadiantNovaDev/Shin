#include <Siv3D.hpp>
#include "EnemyBall.h"

EnemyBall::EnemyBall(double x, double y, double r, Vec2 initialVelocity, bool initialAlive)
	: circle(x, y, r), velocity(initialVelocity), alive(initialAlive), 
	ballTexture(U"assets/seed.png"), texturePath(U"assets/seed.png")
{

}

EnemyBall::EnemyBall(double x, double y, double r, Vec2 initialVelocity, bool initialAlive, const String& path)
	: circle(x, y, r), velocity(initialVelocity), alive(initialAlive), 
	ballTexture(path), texturePath(path)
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

void EnemyBall::draw() const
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

const Circle& EnemyBall::getCircle() const
{
	return circle;
}

Circle& EnemyBall::getCircle()
{
	return circle;
}

bool EnemyBall::isShinModeBall() const
{
	return texturePath == U"assets/player_core.png";
}
