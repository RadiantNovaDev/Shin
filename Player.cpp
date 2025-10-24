#include <Siv3D.hpp>
#include "Player.h"
#include "Ball.h"

Player::Player(double x, double y, double w, double h, Vec2 initialVelocity)
	:rect(x, y, w, h), velocity(initialVelocity), playerTexture(U"assets/player.png")
{

}

void Player::update()
{
	if (KeyLeft.pressed())
	{
		rect.x = Max((rect.x - velocity.x * Scene::DeltaTime()), 0.0);
	}
	if (KeyRight.pressed())
	{
		rect.x = Min((rect.x + velocity.x * Scene::DeltaTime()), Scene::Width() * 1.0 - 50.0);
	}
}

void Player::draw() const
{
	// 画像で描画
	playerTexture.resized(rect.size).draw(rect.pos);
	
	// 四角形で描画する場合
	// rect.draw();
}

void Player::shoot(Array<Ball>& balls)
{
	if (KeyEnter.down())
	{
		balls << Ball{ rect.x, rect.y, 20.0,  {0,-100} , true};
	}
	// Add new ball to balls array when EnterKey pressed.
	// the ball will be deleted when it hits block or wall
}
