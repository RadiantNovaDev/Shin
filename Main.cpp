#include <Siv3D.hpp>
#include "Ball.h"
#include "EnemyBall.h"
#include "Player.h"
#include "Enemy.h"

bool isBallHitEnemy(Ball& ball, Enemy& enemy)
{
	if (ball.getCircle().intersects(enemy.getRect()))
	{
		return true;
	}
	return false;
}

void Main()
{
	// Initial setting
	Scene::SetBackground(ColorF{ 0.6, 0.8, 0.7 });

	Player player{ Scene::CenterF().x - 25.0, Scene::Height()*0.9, 50.0, 50.0, {300.0,0} };
	Array<Ball> balls;
	Array<EnemyBall> enemyBalls;
	Enemy enemy{ Scene::CenterF().x - 25.0, 0, 50.0, 50.0, false };

	// Main loop
	while (System::Update())
	{
		// Update and draw player
		if (!player.getDestroyed())
		{
			player.update();
			player.draw();
			player.shoot(balls);
		}

		// Update and draw player's balls
		for (auto& ball : balls)
		{
			ball.update();
			ball.draw();
			ball.vanish();
		}

		// Update and draw enemy balls
		for (auto& enemyBall : enemyBalls)
		{
			enemyBall.update();
			enemyBall.draw();
			enemyBall.vanish();
		}

		// Update and draw enemy
		enemy.shoot(enemyBalls);
		if (!enemy.getBroken())
		{
			enemy.draw();
		}

		// Collision detection for player's balls hitting enemy
		balls.remove_if([&enemy](const Ball& ball) {
			if (ball.getCircle().intersects(enemy.getRect()) && !enemy.getBroken())
			{
				enemy.incrementHit();
				return true;  // このBallを削除
			}
			return false;
		});

		// Collision detection for enemy's balls hitting player
		enemyBalls.remove_if([&player](const EnemyBall& enemyBall) {
			if (enemyBall.getCircle().intersects(player.getRect()) && !player.getDestroyed())
			{
				player.incrementHit();
				return true;  // このEnemyBallを削除
			}
			return false;
		});

		// Remove dead balls
		balls.remove_if([](const Ball& ball) { return !ball.isAlive(); });
		enemyBalls.remove_if([](const EnemyBall& enemyBall) { return !enemyBall.isAlive(); });

		if (enemy.getBroken())
		{
			Print << U"Success!!";
		}

		if (player.getDestroyed())
		{
			Print << U"Game Over!!";
		}
	}
}
