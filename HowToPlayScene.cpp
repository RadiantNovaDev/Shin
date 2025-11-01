#include "HowToPlayScene.h"

HowToPlayScene::HowToPlayScene()
	: titleFont(FontMethod::MSDF, 80, Typeface::Heavy)
	, pageFont(FontMethod::MSDF, 30, Typeface::Medium)
	, imageIndex(0)
	, nextState(GameState::HowToPlay)
	, stateChanged(false)
{
	// 遊び方画像を読み込み
	howToPlayTextures << Texture(U"assets/HowToPlay1.png");
	howToPlayTextures << Texture(U"assets/HowToPlay2.png");
	howToPlayTextures << Texture(U"assets/HowToPlay3.png");
}

void HowToPlayScene::update()
{
	stateChanged = false;
	
	// 戻るボタン
	if (SimpleGUI::Button(U"← 戻る", Vec2{ 20, 20 }, 120))
	{
		nextState = GameState::Title;
		stateChanged = true;
		reset();
		return;
	}
	
	// 画像のクリック判定用の変数を初期化
	Vec2 displayPos = Vec2::Zero();
	Vec2 displaySize = Vec2::Zero();
	
	if (imageIndex < howToPlayTextures.size())
	{
		const Texture& currentTexture = howToPlayTextures[imageIndex];
		const double maxWidth = Scene::Width() * 0.8;
		const double maxHeight = Scene::Height() * 0.6;
		const Vec2 textureSize = currentTexture.size();
		
		double scale = Min(maxWidth / textureSize.x, maxHeight / textureSize.y);
		displaySize = textureSize * scale;
		displayPos = Scene::Center().movedBy(-displaySize.x / 2, -displaySize.y / 2 + 50);
	}
	
	// 画像のクリック判定
	if (MouseL.down() && imageIndex < howToPlayTextures.size())
	{
		RectF imageRect(displayPos, displaySize);
		
		if (imageRect.contains(Cursor::Pos()))
		{
			double centerX = displayPos.x + displaySize.x / 2;
			
			if (Cursor::Pos().x < centerX)
			{
				// 前の画像へ
				imageIndex--;
				if (imageIndex < 0)
				{
					imageIndex = 0;
				}
			}
			else
			{
				// 次の画像へ
				imageIndex++;
				if (imageIndex >= static_cast<int>(howToPlayTextures.size()))
				{
					imageIndex = static_cast<int>(howToPlayTextures.size()) - 1;
				}
			}
		}
	}
	
	// 右キーで次の画像へ
	if (KeyRight.down())
	{
		imageIndex++;
		if (imageIndex >= static_cast<int>(howToPlayTextures.size()))
		{
			imageIndex = static_cast<int>(howToPlayTextures.size()) - 1;
		}
	}
	
	// 左キーで前の画像へ
	if (KeyLeft.down())
	{
		imageIndex--;
		if (imageIndex < 0)
		{
			imageIndex = 0;
		}
	}
}

void HowToPlayScene::draw() const
{
	titleFont(U"遊び方").drawAt(Scene::Center().movedBy(0, -200), ColorF{ 1.0, 1.0, 1.0 });
	
	// 画像を表示
	if (imageIndex < howToPlayTextures.size())
	{
		const Texture& currentTexture = howToPlayTextures[imageIndex];
		
		const double maxWidth = Scene::Width() * 0.8;
		const double maxHeight = Scene::Height() * 0.6;
		const Vec2 textureSize = currentTexture.size();
		
		double scale = Min(maxWidth / textureSize.x, maxHeight / textureSize.y);
		Vec2 displaySize = textureSize * scale;
		Vec2 displayPos = Scene::Center().movedBy(-displaySize.x / 2, -displaySize.y / 2 + 50);
		
		currentTexture.resized(displaySize).draw(displayPos);
		
		// 画像番号を表示
		pageFont(Format(imageIndex + 1, U" / ", howToPlayTextures.size()))
			.drawAt(Scene::Center().movedBy(0, Scene::Height() * 0.42), ColorF{ 1.0, 1.0, 1.0 });
	}
}

GameState HowToPlayScene::getNextState() const
{
	return nextState;
}

bool HowToPlayScene::isStateChanged() const
{
	return stateChanged;
}

void HowToPlayScene::reset()
{
	imageIndex = 0;
}
