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

	// フォントの設定（メッセージ表示用）
	const Font titleFont{ FontMethod::MSDF, 80, Typeface::Heavy };
	const Font font{ FontMethod::MSDF, 60, Typeface::Heavy };
	const Font restartFont{ FontMethod::MSDF, 30, Typeface::Medium };
	const Font difficultyFont{ FontMethod::MSDF, 40, Typeface::Medium };

	// ゲーム状態の管理
	enum class GameState
	{
		Title,
		HowToPlay,
		Settings,
		Playing,
		Paused,
		Win,
		Lose
	};

	GameState gameState = GameState::Title;
	
	// 難易度設定（0: Easy, 1: Normal, 2: Hard）
	size_t difficulty = 1; // デフォルトはNormal
	
	// 遊び方画面の画像インデックス
	int howToPlayImageIndex = 0;
	
	// 遊び方画像を読み込み
	Array<Texture> howToPlayTextures;
	howToPlayTextures << Texture(U"assets/HowToPlay1.png");
	howToPlayTextures << Texture(U"assets/HowToPlay2.png");
	howToPlayTextures << Texture(U"assets/HowToPlay3.png");

	Player player{ Scene::CenterF().x - 25.0, Scene::Height()*0.9, 50.0, 50.0, {300.0,0} };
	Array<Ball> balls;
	Array<EnemyBall> enemyBalls;
	Enemy enemy{ Scene::CenterF().x - 25.0, 0, 50.0, 50.0, {300.0,0}, false };

	// Main loop
	while (System::Update())
	{
		// タイトル画面の処理
		if (gameState == GameState::Title)
		{
			titleFont(U"芯シューティング").drawAt(Scene::Center(), ColorF{ 1.0, 1.0, 1.0 });
			
			// スタートボタン
			if (SimpleGUI::Button(U"スタート", Vec2{ Scene::Center().x - 75, Scene::Center().y + 100 }, 150))
			{
				gameState = GameState::Playing;
				// 難易度を設定
				enemy.setDifficulty(static_cast<int>(difficulty));
			}

			// 遊び方ボタン
			if (SimpleGUI::Button(U"遊び方", Vec2{ Scene::Center().x - 60, Scene::Center().y + 150 }, 120))
			{
				gameState = GameState::HowToPlay;
			}

			// 設定ボタン
			if (SimpleGUI::Button(U"設定", Vec2{ Scene::Center().x - 60, Scene::Center().y + 200 }, 120))
			{
				gameState = GameState::Settings;
			}

			// ライセンスボタンの表示
			if (SimpleGUI::Button(U"Licenses", Vec2{ 20, 20 }))
			{
				// ライセンス情報を追加
				LicenseManager::AddLicense
				({
					.title = U"Pixel Adventure 1",
					.copyright = U"Copyright/Attribution Notice: Pixel Frog",
					.text = U"https://opengameart.org/content/pixel-adventure-1\n"
							U"Author: Pixel Frog\n"
							U"License: CC4.0 (Creative Commons Four)"
				});
				// ライセンス情報を表示
				LicenseManager::ShowInBrowser();
			}
			
			// Enterキーでもゲームスタート
			if (KeyEnter.down())
			{
				gameState = GameState::Playing;
				// 難易度を設定
				enemy.setDifficulty(static_cast<int>(difficulty));
			}
		}
		// 遊び方画面の処理
		else if (gameState == GameState::HowToPlay)
		{
			titleFont(U"遊び方").drawAt(Scene::Center().movedBy(0, -200), ColorF{ 1.0, 1.0, 1.0 });
			
			// 戻るボタン
			if (SimpleGUI::Button(U"← 戻る", Vec2{ 20, 20 }, 120))
			{
				gameState = GameState::Title;
				howToPlayImageIndex = 0; // 画像インデックスをリセット
			}
			
			// 画像を表示
			Vec2 displayPos;
			Vec2 displaySize;
			if (howToPlayImageIndex < howToPlayTextures.size())
			{
				const Texture& currentTexture = howToPlayTextures[howToPlayImageIndex];
				
				// 画像を画面中央に配置（適切なサイズにリサイズ）
				const double maxWidth = Scene::Width() * 0.8;
				const double maxHeight = Scene::Height() * 0.6;
				const Vec2 textureSize = currentTexture.size();
				
				// アスペクト比を保持してリサイズ
				double scale = Min(maxWidth / textureSize.x, maxHeight / textureSize.y);
				displaySize = textureSize * scale;
				displayPos = Scene::Center().movedBy(-displaySize.x / 2, -displaySize.y / 2 + 50);
				
				currentTexture.resized(displaySize).draw(displayPos);
				
				// 画像番号を表示
				restartFont(Format(howToPlayImageIndex + 1, U" / ", howToPlayTextures.size()))
					.drawAt(Scene::Center().movedBy(0, Scene::Height() * 0.42), ColorF{ 1.0, 1.0, 1.0 });
			}
			
			// 画像のクリック判定
			if (MouseL.down() && howToPlayImageIndex < howToPlayTextures.size())
			{
				// 画像の領域を定義
				RectF imageRect(displayPos, displaySize);
				
				// マウスカーソルが画像の上にあるかチェック
				if (imageRect.contains(Cursor::Pos()))
				{
					// 画像の中央X座標
					double centerX = displayPos.x + displaySize.x / 2;
					
					// カーソルが画像の左半分にある場合
					if (Cursor::Pos().x < centerX)
					{
						// 前の画像へ
						howToPlayImageIndex--;
						if (howToPlayImageIndex < 0)
						{
							howToPlayImageIndex = 0; // 最初の画像で止まる
						}
					}
					// カーソルが画像の右半分にある場合
					else
					{
						// 次の画像へ
						howToPlayImageIndex++;
						if (howToPlayImageIndex >= howToPlayTextures.size())
						{
							howToPlayImageIndex = howToPlayTextures.size() - 1; // 最後の画像で止まる
						}
					}
				}
			}
			
			// 右キーで次の画像へ
			if (KeyRight.down())
			{
				howToPlayImageIndex++;
				if (howToPlayImageIndex >= howToPlayTextures.size())
				{
					howToPlayImageIndex = howToPlayTextures.size() - 1; // 最後の画像で止まる
				}
			}
			
			// 左キーで前の画像へ
			if (KeyLeft.down())
			{
				howToPlayImageIndex--;
				if (howToPlayImageIndex < 0)
				{
					howToPlayImageIndex = 0; // 最初の画像で止まる
				}
			}
		}
		// 設定画面の処理
		else if (gameState == GameState::Settings)
		{
			titleFont(U"設定").drawAt(Scene::Center().movedBy(0, -150), ColorF{ 1.0, 1.0, 1.0 });
			
			// 戻るボタン
			if (SimpleGUI::Button(U"← 戻る", Vec2{ 20, 20 }, 120))
			{
				gameState = GameState::Title;
			}
			
			// 難易度設定
			difficultyFont(U"難易度").drawAt(Scene::Center().movedBy(0, -50), ColorF{ 0.2, 0.2, 0.2 });
			
			// 難易度ラジオボタン
			const Vec2 radioPos = Scene::Center().movedBy(-50, 20);
			const Array<String> difficultyOptions = { U"Easy", U"Normal", U"Hard" };
			
			SimpleGUI::RadioButtons(difficulty, difficultyOptions, radioPos, 150);
		}
		// ゲームプレイ中の処理
		else if (gameState == GameState::Playing)
		{
			// Pキーでポーズ画面へ
			if (KeyP.down())
			{
				gameState = GameState::Paused;
			}
			
			// Update and draw player
			player.update();
			player.draw();
			if (!player.getDestroyed())
			{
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
			enemy.update();
			enemy.draw();
			if (!enemy.getBroken())
			{
				enemy.shoot(enemyBalls);
			}

			// Collision detection for player's balls hitting enemy
			balls.remove_if([&enemy](const Ball& ball) {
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
					return true;  // このBallを削除
				}
				return false;
			});

			// Collision detection for enemy's balls hitting player
			enemyBalls.remove_if([&player](const EnemyBall& enemyBall) {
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
					return true;  // このEnemyBallを削除
				}
				return false;
			});

			// Remove dead balls
			balls.remove_if([](const Ball& ball) { return !ball.isAlive(); });
			enemyBalls.remove_if([](const EnemyBall& enemyBall) { return !enemyBall.isAlive(); });

			// ゲーム状態の更新
			if (enemy.getBroken())
			{
				gameState = GameState::Win;
			}

			if (player.getDestroyed())
			{
				gameState = GameState::Lose;
			}
		}
		// ポーズ画面の処理
		else if (gameState == GameState::Paused)
		{
			// ゲーム画面を背景として表示（静止画）
			player.draw();
			
			for (const auto& ball : balls)
			{
				ball.draw();
			}

			for (const auto& enemyBall : enemyBalls)
			{
				enemyBall.draw();
			}

			if (!enemy.getBroken())
			{
				enemy.draw();
			}
			
			// 半透明の黒いオーバーレイ
			Scene::Rect().draw(ColorF{ 0.0, 0.0, 0.0, 0.5 });
			
			// ポーズ画面のUI
			font(U"PAUSE").drawAt(Scene::Center(), ColorF{ 1.0, 1.0, 1.0 });
			
			// ボタンの配置
			const Vec2 buttonY = Scene::Center().movedBy(0, 100);
			const double buttonWidth = 200;
			const double buttonSpacing = 220;
			
			// 再開ボタン
			if (SimpleGUI::Button(U"再開", Vec2{ buttonY.x - buttonSpacing, buttonY.y - 20 }, buttonWidth))
			{
				gameState = GameState::Playing;
			}
			
			// タイトル画面へ戻るボタン
			if (SimpleGUI::Button(U"タイトル画面へ戻る", Vec2{ buttonY.x + buttonSpacing - buttonWidth, buttonY.y - 20 }, buttonWidth))
			{
				// ゲーム状態をリセット
				player = Player{ Scene::CenterF().x - 25.0, Scene::Height()*0.9, 50.0, 50.0, {300.0,0} };
				balls.clear();
				enemyBalls.clear();
				enemy = Enemy{ Scene::CenterF().x - 25.0, 0, 50.0, 50.0, {300.0,0}, false };
				
				gameState = GameState::Title;
			}
		}
		else
		{
			// Result画面では静止画のみ表示
			player.draw();
			
			for (const auto& ball : balls)
			{
				ball.draw();
			}

			for (const auto& enemyBall : enemyBalls)
			{
				enemyBall.draw();
			}

			if (!enemy.getBroken())
			{
				enemy.draw();
			}
		}

		// ゲーム結果のメッセージ表示
		if (gameState == GameState::Win)
		{
			font(U"YOU WIN!!").drawAt(Scene::Center(), ColorF{ 1.0, 1.0, 0.0 });
			
			// ボタンの配置
			const Vec2 buttonY = Scene::Center().movedBy(0, 80);
			const double buttonWidth = 200;
			const double buttonSpacing = 220;
			
			// タイトル画面に戻るボタン
			if (SimpleGUI::Button(U"タイトル画面に戻る", Vec2{ buttonY.x - buttonSpacing, buttonY.y - 20 }, buttonWidth))
			{
				// ゲーム状態をリセット
				player = Player{ Scene::CenterF().x - 25.0, Scene::Height()*0.9, 50.0, 50.0, {300.0,0} };
				balls.clear();
				enemyBalls.clear();
				enemy = Enemy{ Scene::CenterF().x - 25.0, 0, 50.0, 50.0, {300.0,0}, false };
				
				gameState = GameState::Title;
			}
			
			// もう一度プレイするボタン
			if (SimpleGUI::Button(U"もう一度プレイする", Vec2{ buttonY.x + buttonSpacing - buttonWidth, buttonY.y - 20 }, buttonWidth))
			{
				// ゲーム状態をリセット
				gameState = GameState::Playing;

				// オブジェクトを再初期化
				player = Player{ Scene::CenterF().x - 25.0, Scene::Height()*0.9, 50.0, 50.0, {300.0,0} };
				balls.clear();
				enemyBalls.clear();
				enemy = Enemy{ Scene::CenterF().x - 25.0, 0, 50.0, 50.0, {300.0,0}, false };
				
				// 難易度を再設定
				enemy.setDifficulty(static_cast<int>(difficulty));
			}
		}

		if (gameState == GameState::Lose)
		{
			font(U"YOU LOSE...").drawAt(Scene::Center(), ColorF{ 1.0, 0.0, 0.0 });
			
			// ボタンの配置
			const Vec2 buttonY = Scene::Center().movedBy(0, 80);
			const double buttonWidth = 200;
			const double buttonSpacing = 220;
			
			// タイトル画面に戻るボタン
			if (SimpleGUI::Button(U"タイトル画面に戻る", Vec2{ buttonY.x - buttonSpacing, buttonY.y - 20 }, buttonWidth))
			{
				// ゲーム状態をリセット
				player = Player{ Scene::CenterF().x - 25.0, Scene::Height()*0.9, 50.0, 50.0, {300.0,0} };
				balls.clear();
				enemyBalls.clear();
				enemy = Enemy{ Scene::CenterF().x - 25.0, 0, 50.0, 50.0, {300.0,0}, false };
				
				gameState = GameState::Title;
			}
			
			// もう一度プレイするボタン
			if (SimpleGUI::Button(U"もう一度プレイする", Vec2{ buttonY.x + buttonSpacing - buttonWidth, buttonY.y - 20 }, buttonWidth))
			{
				// ゲーム状態をリセット
				gameState = GameState::Playing;

				// オブジェクトを再初期化
				player = Player{ Scene::CenterF().x - 25.0, Scene::Height()*0.9, 50.0, 50.0, {300.0,0} };
				balls.clear();
				enemyBalls.clear();
				enemy = Enemy{ Scene::CenterF().x - 25.0, 0, 50.0, 50.0, {300.0,0}, false };
				
				// 難易度を再設定
				enemy.setDifficulty(static_cast<int>(difficulty));
			}
		}
	}
}
