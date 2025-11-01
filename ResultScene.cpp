#include "ResultScene.h"

ResultScene::ResultScene(const Player& p, const Enemy& e, const Array<Ball>& b, const Array<EnemyBall>& eb, GameState result)
	: font(FontMethod::MSDF, 60, Typeface::Heavy)
	, buttonFont(FontMethod::MSDF, 30, Typeface::Medium)
	, player(p)
	, enemy(e)
	, balls(b)
	, enemyBalls(eb)
	, currentResult(result)
	, nextState(result)
	, stateChanged(false)
	, shouldResetGame(false)
{
}

void ResultScene::update()
{
	stateChanged = false;
	shouldResetGame = false;
	
	// ボタンの配置
	const Vec2 buttonY = Scene::Center().movedBy(0, 80);
	const double buttonWidth = 200;
	const double buttonSpacing = 220;
	
	// タイトル画面に戻るボタン
	if (SimpleGUI::Button(U"タイトル画面に戻る", Vec2{ buttonY.x - buttonSpacing, buttonY.y - 20 }, buttonWidth))
	{
		nextState = GameState::Title;
		stateChanged = true;
		shouldResetGame = true;
	}
	
	// もう一度プレイするボタン
	if (SimpleGUI::Button(U"もう一度プレイする", Vec2{ buttonY.x + buttonSpacing - buttonWidth, buttonY.y - 20 }, buttonWidth))
	{
		nextState = GameState::Playing;
		stateChanged = true;
		shouldResetGame = true;
	}
}

void ResultScene::draw() const
{
	// 結果画面では静止画のみ表示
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
	
	// 結果メッセージ表示
	if (currentResult == GameState::Win)
	{
		font(U"YOU WIN!!").drawAt(Scene::Center(), ColorF{ 1.0, 1.0, 0.0 });
	}
	else if (currentResult == GameState::Lose)
	{
		font(U"YOU LOSE...").drawAt(Scene::Center(), ColorF{ 1.0, 0.0, 0.0 });
	}

	// ボタンを描画
	const Vec2 buttonY = Scene::Center().movedBy(0, 80);
	const double buttonWidth = 200;
	const double buttonSpacing = 220;
	
	SimpleGUI::Button(U"タイトル画面に戻る", Vec2{ buttonY.x - buttonSpacing, buttonY.y - 20 }, buttonWidth);
	SimpleGUI::Button(U"もう一度プレイする", Vec2{ buttonY.x + buttonSpacing - buttonWidth, buttonY.y - 20 }, buttonWidth);
}

GameState ResultScene::getNextState() const
{
	return nextState;
}

bool ResultScene::isStateChanged() const
{
	return stateChanged;
}

void ResultScene::setResult(GameState result)
{
	currentResult = result;
	nextState = result;
	stateChanged = false;
	shouldResetGame = false;
}

bool ResultScene::shouldReset() const
{
	return shouldResetGame;
}
