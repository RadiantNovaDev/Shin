#include "SettingsScene.h"

SettingsScene::SettingsScene(size_t& diff)
	: titleFont(FontMethod::MSDF, 80, Typeface::Heavy)
	, difficultyFont(FontMethod::MSDF, 40, Typeface::Medium)
	, nextState(GameState::Settings)
	, stateChanged(false)
	, difficulty(diff)
{
}

void SettingsScene::update()
{
	stateChanged = false;
	
	// 戻るボタン
	if (SimpleGUI::Button(U"← 戻る", Vec2{ 20, 20 }, 120))
	{
		nextState = GameState::Title;
		stateChanged = true;
	}
	
	// 難易度ラジオボタン
	const Vec2 radioPos = Scene::Center().movedBy(-50, 20);
	const Array<String> difficultyOptions = { U"Easy", U"Normal", U"Hard" };
	
	SimpleGUI::RadioButtons(difficulty, difficultyOptions, radioPos, 150);
}

void SettingsScene::draw() const
{
	titleFont(U"設定").drawAt(Scene::Center().movedBy(0, -150), ColorF{ 1.0, 1.0, 1.0 });
	
	// 難易度設定
	difficultyFont(U"難易度").drawAt(Scene::Center().movedBy(0, -50), ColorF{ 0.2, 0.2, 0.2 });
}

GameState SettingsScene::getNextState() const
{
	return nextState;
}

bool SettingsScene::isStateChanged() const
{
	return stateChanged;
}
