#include "TitleScene.h"

TitleScene::TitleScene(size_t& diff, bool onlineEnabled)
	: titleFont(FontMethod::MSDF, 80, Typeface::Heavy)
	, buttonFont(FontMethod::MSDF, 30, Typeface::Medium)
	, nextState(GameState::Title)
	, stateChanged(false)
	, difficulty(diff)
	, onlineAvailable(onlineEnabled)
{
}

void TitleScene::update()
{
	stateChanged = false;
	
	// スタートボタン
	if (SimpleGUI::Button(U"スタート", Vec2{ Scene::Center().x - 75, Scene::Center().y + 80 }, 150))
	{
		nextState = GameState::Playing;
		stateChanged = true;
	}

	// 2人対戦ボタン
	if (SimpleGUI::Button(U"2人で対戦", Vec2{ Scene::Center().x - 75, Scene::Center().y + 124 }, 150))
	{
		nextState = GameState::VersusPlaying;
		stateChanged = true;
	}

	// オンライン対戦ボタン
	if (SimpleGUI::Button(U"オンライン対戦", Vec2{ Scene::Center().x - 95, Scene::Center().y + 168 }, 190, onlineAvailable))
	{
		nextState = GameState::Online;
		stateChanged = true;
	}

	// 遊び方ボタン
	if (SimpleGUI::Button(U"遊び方", Vec2{ Scene::Center().x - 60, Scene::Center().y + 212 }, 120))
	{
		nextState = GameState::HowToPlay;
		stateChanged = true;
	}

	// 設定ボタン
	if (SimpleGUI::Button(U"設定", Vec2{ Scene::Center().x - 60, Scene::Center().y + 256 }, 120))
	{
		nextState = GameState::Settings;
		stateChanged = true;
	}

	// ライセンスボタンの表示
	if (SimpleGUI::Button(U"Licenses", Vec2{ 20, 20 }))
	{
		// ライセンス情報を追加
// 画像アセット
		LicenseManager::AddLicense
		({
			.title = U"Pixel Adventure 1",
			.copyright = U"Copyright/Attribution Notice: Pixel Frog",
			.text = U"https://opengameart.org/content/pixel-adventure-1\n"
					U"Author: Pixel Frog\n"
					U"License: CC-BY 4.0 (Creative Commons Attribution 4.0 International)\n"
					U"Used files: player.png\n"
					U"Modified: Yes"
		});

		LicenseManager::AddLicense
		({
			.title = U"Explosion 3",
			.copyright = U"Copyright/Attribution Notice: Sogomn",
			.text = U"https://opengameart.org/content/explosion-3\n"
					U"Author: Sogomn\n"
					U"License: CC0 (Public Domain)\n"
					U"Used files: explosion.png"
		});

		LicenseManager::AddLicense
		({
			.title = U"Farming Crops 16x16",
			.copyright = U"Copyright/Attribution Notice: josehzz",
			.text = U"https://opengameart.org/content/farming-crops-16x16\n"
					U"Author: josehzz\n"
					U"License: CC0 (Public Domain)\n"
					U"Used files: seed.png"
		});

		// 音声アセット
		LicenseManager::AddLicense
		({
			.title = U"Apple Bite Sound Effect",
			.copyright = U"Copyright/Attribution Notice: Pixabay",
			.text = U"https://pixabay.com/sound-effects/apple-bite-316785/\n"
					U"Source: Pixabay\n"
					U"License: Pixabay Content License (Free to use)"
		});

		LicenseManager::AddLicense
		({
			.title = U"Explosion Sound Effect",
			.copyright = U"Copyright/Attribution Notice: Pixabay",
			.text = U"https://pixabay.com/sound-effects/explosion-307469/\n"
					U"Source: Pixabay\n"
					U"License: Pixabay Content License (Free to use)"
		});
		// ライセンス情報を表示
		LicenseManager::ShowInBrowser();
	}
	
	// Enterキーでもゲームスタート
	if (KeyEnter.down())
	{
		nextState = GameState::Playing;
		stateChanged = true;
	}
}

void TitleScene::draw() const
{
	titleFont(U"芯シューティング").drawAt(Scene::Center(), ColorF{ 1.0, 1.0, 1.0 });
}

GameState TitleScene::getNextState() const
{
	return nextState;
}

bool TitleScene::isStateChanged() const
{
	return stateChanged;
}
