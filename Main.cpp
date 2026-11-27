#include <Siv3D.hpp>
#include "Ball.h"
#include "EnemyBall.h"
#include "Player.h"
#include "Enemy.h"
#include "BaseScene.h"
#include "TitleScene.h"
#include "HowToPlayScene.h"
#include "SettingsScene.h"
#include "GamePlayScene.h"
#include "PauseScene.h"
#include "ResultScene.h"

namespace
{
	// 難易度ごとの背景色（0: Easy, 1: Normal, 2: Hard）
	constexpr ColorF EasyBackgroundColor{ 0.70, 0.85, 0.95 };   // 明るい空色
	constexpr ColorF NormalBackgroundColor{ 0.60, 0.80, 0.70 }; // 従来の薄緑
	constexpr ColorF HardBackgroundColor{ 0.55, 0.45, 0.65 };   // 夕暮れの紫

	ColorF GetBackgroundColor(size_t difficulty)
	{
		switch (difficulty)
		{
		case 0:
			return EasyBackgroundColor;
		case 2:
			return HardBackgroundColor;
		default:
			return NormalBackgroundColor;
		}
	}
}

void Main()
{
	GameState gameState = GameState::Title;
	
	// 難易度設定（0: Easy, 1: Normal, 2: Hard）
	size_t difficulty = 1; // デフォルトはNormal

	Player player{ Scene::CenterF().x - 25.0, Scene::Height()*0.9, 50.0, 50.0, {300.0,0} };
	Array<Ball> balls;
	Array<EnemyBall> enemyBalls;
	Enemy enemy{ Scene::CenterF().x - 25.0, 0, 50.0, 50.0, {300.0,0}, false };

	// 各シーンの作成
	TitleScene titleScene(difficulty);
	HowToPlayScene howToPlayScene;
	SettingsScene settingsScene(difficulty);
	GamePlayScene gamePlayScene(player, enemy, balls, enemyBalls, difficulty);
	PauseScene pauseScene(player, enemy, balls, enemyBalls);
	ResultScene resultScene(player, enemy, balls, enemyBalls, GameState::Win);

	// メインループ
	while (System::Update())
	{
		// 背景色を現在の難易度に合わせる（設定画面で切り替えるとその場で反映される）
		Scene::SetBackground(GetBackgroundColor(difficulty));

		// 現在のシーンに応じて処理を実行
		switch (gameState)
		{
		case GameState::Title:
			titleScene.update();
			titleScene.draw();
			if (titleScene.isStateChanged())
			{
				gameState = titleScene.getNextState();
				if (gameState == GameState::Playing)
				{
					gamePlayScene.initialize();
				}
			}
			break;

		case GameState::HowToPlay:
			howToPlayScene.update();
			howToPlayScene.draw();
			if (howToPlayScene.isStateChanged())
			{
				gameState = howToPlayScene.getNextState();
			}
			break;

		case GameState::Settings:
			settingsScene.update();
			settingsScene.draw();
			if (settingsScene.isStateChanged())
			{
				gameState = settingsScene.getNextState();
			}
			break;

		case GameState::Playing:
			gamePlayScene.update();
			gamePlayScene.draw();
			if (gamePlayScene.isStateChanged())
			{
				gameState = gamePlayScene.getNextState();
				if (gameState == GameState::Win || gameState == GameState::Lose)
				{
					resultScene.setResult(gameState);
				}
			}
			break;

		case GameState::Paused:
			pauseScene.draw();
			pauseScene.update();
			if (pauseScene.isStateChanged())
			{
				gameState = pauseScene.getNextState();
				if (pauseScene.shouldReset())
				{
					// ゲーム状態をリセット
					player = Player{ Scene::CenterF().x - 25.0, Scene::Height()*0.9, 50.0, 50.0, {300.0,0} };
					balls.clear();
					enemyBalls.clear();
					enemy = Enemy{ Scene::CenterF().x - 25.0, 0, 50.0, 50.0, {300.0,0}, false };
				}
			}
			break;

		case GameState::Win:
		case GameState::Lose:
			resultScene.draw();
			resultScene.update();
			if (resultScene.isStateChanged())
			{
				gameState = resultScene.getNextState();
				if (resultScene.shouldReset())
				{
					// ゲーム状態をリセット
					player = Player{ Scene::CenterF().x - 25.0, Scene::Height()*0.9, 50.0, 50.0, {300.0,0} };
					balls.clear();
					enemyBalls.clear();
					enemy = Enemy{ Scene::CenterF().x - 25.0, 0, 50.0, 50.0, {300.0,0}, false };
					
					if (gameState == GameState::Playing)
					{
						gamePlayScene.initialize();
					}
				}
			}
			break;

		default:
			break;
		}
	}
}
