#include "PauseScene.h"

PauseScene::PauseScene(const Player& p, const Enemy& e, const Array<Ball>& b, const Array<EnemyBall>& eb)
	: font(FontMethod::MSDF, 60, Typeface::Heavy)
	, player(p)
	, enemy(e)
	, balls(b)
	, enemyBalls(eb)
	, nextState(GameState::Paused)
	, stateChanged(false)
	, shouldResetGame(false)
{
}

void PauseScene::update()
{
	stateChanged = false;
	shouldResetGame = false;
	
	// ボタンの配置
	const Vec2 buttonY = Scene::Center().movedBy(0, 100);
	const double buttonWidth = 200;
	const double buttonSpacing = 220;
	
	// 再開ボタン
	if (SimpleGUI::Button(U"再開", Vec2{ buttonY.x - buttonSpacing, buttonY.y - 20 }, buttonWidth))
	{
		nextState = GameState::Playing;
		stateChanged = true;
	}
	
	// タイトル画面へ戻るボタン
	if (SimpleGUI::Button(U"タイトル画面へ戻る", Vec2{ buttonY.x + buttonSpacing - buttonWidth, buttonY.y - 20 }, buttonWidth))
	{
		nextState = GameState::Title;
		stateChanged = true;
		shouldResetGame = true;
	}
}

void PauseScene::draw() const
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
	
	// ボタンの再描画
	const Vec2 buttonY = Scene::Center().movedBy(0, 100);
	const double buttonWidth = 200;
	const double buttonSpacing = 220;

	SimpleGUI::Button(U"再開", Vec2{ buttonY.x - buttonSpacing, buttonY.y - 20 }, buttonWidth);
	SimpleGUI::Button(U"タイトル画面へ戻る", Vec2{ buttonY.x + buttonSpacing - buttonWidth, buttonY.y - 20 }, buttonWidth);
}

GameState PauseScene::getNextState() const
{
	return nextState;
}

bool PauseScene::isStateChanged() const
{
	return stateChanged;
}

bool PauseScene::shouldReset() const
{
	return shouldResetGame;
}
