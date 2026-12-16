#include "PauseScene.h"

PauseScene::PauseScene(const BaseScene& scene)
	: font(FontMethod::MSDF, 60, Typeface::Heavy)
	, playScene(&scene)
	, resumeState(GameState::Playing)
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
		nextState = resumeState;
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
	playScene->draw();
	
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

void PauseScene::open(const BaseScene& scene, GameState resume)
{
	playScene = &scene;
	resumeState = resume;
}

bool PauseScene::shouldReset() const
{
	return shouldResetGame;
}
