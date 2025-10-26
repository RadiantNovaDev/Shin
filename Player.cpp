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
	playerTexture.resized(rect.size * 3.0).draw(rect.pos);
}

void Player::shoot(Array<Ball>& balls)
{
	if (KeyEnter.down())
	{
		// 描画画像の中央から発射
		// Playerの描画サイズは rect.size * 3.0
		// Ballの描画サイズは circle.r * 2.0 (1倍)
		double playerImageWidth = rect.w * 3.0;
		double playerImageHeight = rect.h * 3.0;
		
		double shootX = rect.x + playerImageWidth / 2.0;
		double shootY = rect.y + playerImageHeight / 2.0;
		
		balls << Ball{ shootX, shootY, 20.0, {0,-100}, true };
	}
	// Add new ball to balls array when EnterKey pressed.
	// the ball will be deleted when it hits block or wall
}
