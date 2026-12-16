#include "GamePlayScene.h"

namespace
{
	// 1人用の操作。A/Dまたは左右キーで移動、SpaceまたはEnterで射撃
	PlayerInput ReadInput()
	{
		return PlayerInput{
			.left = (KeyA.pressed() || KeyLeft.pressed()),
			.right = (KeyD.pressed() || KeyRight.pressed()),
			.shoot = (KeySpace.down() || KeyEnter.down())
		};
	}
}

GamePlayScene::GamePlayScene(Player& p, Enemy& e, Array<Ball>& b, Array<EnemyBall>& eb, size_t& diff)
	: player(p)
	, enemy(e)
	, balls(b)
	, enemyBalls(eb)
	, nextState(GameState::Playing)
	, stateChanged(false)
	, difficulty(diff)
{
}

void GamePlayScene::update()
{
	stateChanged = false;
	
	// Pキーでポーズ画面へ
	if (KeyP.down())
	{
		nextState = GameState::Paused;
		stateChanged = true;
		return;
	}
	
	// プレイヤーの更新と描画
	const PlayerInput input = ReadInput();
	player.update(input);
	if (!player.getDestroyed())
	{
		player.shoot(balls, input);
	}

	// プレイヤーの弾の更新
	for (auto& ball : balls)
	{
		ball.update();
		ball.vanish();
	}

	// 敵の弾の更新
	for (auto& enemyBall : enemyBalls)
	{
		enemyBall.update();
		enemyBall.vanish();
	}

	// 敵の更新
	enemy.update();
	if (!enemy.getBroken())
	{
		enemy.shoot(enemyBalls);
	}

	// プレイヤーの弾が敵に当たった時の衝突判定
	balls.remove_if([&](const Ball& ball) {
		if (ball.getCircle().intersects(enemy.getRect()) && !enemy.getBroken())
		{
			// ShinMode弾の場合はhitCountを2増加、通常弾は1増加
			if (ball.isShinModeBall())
			{
				enemy.incrementHit();
				enemy.incrementHit();
			}
			else
			{
				enemy.incrementHit();
			}
			return true;  // この弾を削除
		}
		return false;
	});

	// 敵の弾がプレイヤーに当たった時の衝突判定
	enemyBalls.remove_if([&](const EnemyBall& enemyBall) {
		if (enemyBall.getCircle().intersects(player.getRect()) && !player.getDestroyed())
		{
			// ShinMode弾の場合はhitCountを2増加、通常弾は1増加
			if (enemyBall.isShinModeBall())
			{
				player.incrementHit();
				player.incrementHit();
			}
			else
			{
				player.incrementHit();
			}
			return true;  // この弾を削除
		}
		return false;
	});

	// 消滅した弾を削除
	balls.remove_if([](const Ball& ball) { return !ball.isAlive(); });
	enemyBalls.remove_if([](const EnemyBall& enemyBall) { return !enemyBall.isAlive(); });

	// ゲーム状態の更新
	if (enemy.getBroken())
	{
		nextState = GameState::Win;
		stateChanged = true;
	}

	if (player.getDestroyed())
	{
		nextState = GameState::Lose;
		stateChanged = true;
	}
}

void GamePlayScene::draw() const
{
	player.draw();
	
	for (const auto& ball : balls)
	{
		ball.draw();
	}

	for (const auto& enemyBall : enemyBalls)
	{
		enemyBall.draw();
	}

	enemy.draw();
}

GameState GamePlayScene::getNextState() const
{
	return nextState;
}

bool GamePlayScene::isStateChanged() const
{
	return stateChanged;
}

void GamePlayScene::initialize()
{
	// ゲーム開始時の初期化
	// 現在の難易度を取得して設定
	enemy.setDifficulty(static_cast<int>(difficulty));
	enemy.resetShootTimer(); // 射撃タイマーをリセット
	nextState = GameState::Playing;
	stateChanged = false;
}
