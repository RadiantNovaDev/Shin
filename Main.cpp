#include <Siv3D.hpp>
#include "Ball.h"
#include "EnemyBall.h"
#include "Player.h"
#include "Enemy.h"

bool isBallHitEnemy(Ball& ball, Enemy& enemy)
{
	if (ball.getCircle().intersects(enemy))
	{
		return true;
	}
	return false;
}

void Main()
{
	// Initial setting
	Scene::SetBackground(ColorF{ 0.6, 0.8, 0.7 });

	Player player{ Scene::CenterF().x, Scene::Height() * 0.8, 50.0, 50.0, {300.0,0} };
	Array<Ball> balls;  // Player's balls
	Array<EnemyBall> enemyBalls;  // Enemy's balls
	
	// Single enemy at the center
	Enemy enemy{ Scene::CenterF().x, 0, 50.0, 50.0, false };

	// Main loop
	while (System::Update())
	{
		player.update();
		player.draw();
		player.shoot(balls);

		// Update and draw player's balls
		for (auto& ball : balls)
		{
			ball.update();
			ball.getCircle().draw();
			ball.vanish();
		}

		// Update and draw enemy balls
		for (auto& enemyBall : enemyBalls)
		{
			enemyBall.update();
			enemyBall.getCircle().draw();
			enemyBall.vanish();
		}

		// Update and draw enemy
		enemy.shoot(enemyBalls);
		if (!enemy.getBroken())
		{
			enemy.draw();
		}

		// Collision detection for player's balls
		for (auto& ball : balls)
		{
			if (isBallHitEnemy(ball, enemy))
			{
				ball.vanish();
				enemy.setBroken(true);
			}
		}

		// Remove dead balls
		balls.remove_if([](const Ball& ball) { return !ball.isAlive(); });
		enemyBalls.remove_if([](const EnemyBall& enemyBall) { return !enemyBall.isAlive(); });

		if (enemy.getBroken())
		{
			Print << U"Success!!";
		}
	}
}
