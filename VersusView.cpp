#include "VersusView.h"

namespace
{
	constexpr int CoreIndex = VersusMatch::MaxHitCount - 1;

	// 赤リンゴの画像の赤い部分だけを黄緑に置き換えて、青リンゴの画像を作る
	Image MakeGreenApple(const FilePathView path)
	{
		constexpr std::array<std::pair<Color, Color>, 3> Palette{ {
			{ Color{ 228, 74, 74 }, Color{ 154, 205, 72 } },   // 果皮
			{ Color{ 204, 48, 72 }, Color{ 112, 168, 52 } },   // 果皮の影
			{ Color{ 241, 139, 114 }, Color{ 214, 238, 146 } } // 果皮のつや
		} };

		Image image{ path };
		for (auto& pixel : image)
		{
			for (const auto& [from, to] : Palette)
			{
				if (pixel == from)
				{
					pixel = to;
					break;
				}
			}
		}
		return image;
	}
}

VersusView::VersusView()
	: seedTexture(U"assets/seed.png")
	, hitSound(U"assets/apple-bite-316785.mp3")
	, explosionSound(U"assets/explosion-307469.mp3")
	, labelFont(FontMethod::MSDF, 20, Typeface::Bold)
{
	for (const auto& path : { U"assets/player.png", U"assets/player_hp_2.png", U"assets/player_hp_1.png", U"assets/player_core.png" })
	{
		appleTextures[0] << Texture{ path };
		appleTextures[1] << Texture{ MakeGreenApple(path) };
	}

	// 爆発アニメーション用のテクスチャを読み込み
	for (int i = 1; i <= VersusMatch::ExplosionFrameCount; ++i)
	{
		explosionTextures << Texture(Format(U"assets/explosion", i, U".png"));
	}
}

void VersusView::draw(const VersusMatch& match, const std::array<VersusApple, 2>& previousApples, double progress, bool flipped) const
{
	progress = Clamp(progress, 0.0, 1.0);
	const auto toScreen = [flipped](double x, double y)
	{
		return Vec2{ x, (flipped ? (VersusMatch::FieldHeight - y) : y) };
	};

	for (size_t i = 0; i < match.getApples().size(); ++i)
	{
		const VersusApple& apple = match.getApples()[i];
		if (apple.isDestroyed())
		{
			continue;
		}

		constexpr double Size = VersusMatch::AppleSize;
		const double x = Math::Lerp(previousApples[i].x, apple.x, progress);
		const Vec2 center = toScreen(x + Size / 2, apple.y + Size / 2);

		if (apple.isExploding())
		{
			explosionTextures[apple.explosionTicks / VersusMatch::ExplosionFrameTicks].resized(Size).drawAt(center);
			continue;
		}
		appleTextures[i][apple.hitCount].resized(Size).drawAt(center);

		// どちらのプレイヤーかを、画面の内側に添える
		const double labelOffset = (center.y < VersusMatch::FieldHeight / 2) ? 39 : -39;
		labelFont((i == 0) ? U"1P" : U"2P").drawAt(center.movedBy(0, labelOffset), ColorF{ 1.0, 1.0, 1.0 });
	}

	// 弾は等速で直進するので、刻みの途中の位置は速度から求める
	for (const auto& ball : match.getBalls())
	{
		const Vec2 center = toScreen(ball.x, (ball.y - ball.velocityY() * (1.0 - progress)));
		if (ball.isCore)
		{
			appleTextures[ball.owner][CoreIndex].resized(ball.radius() * 2.0).drawAt(center);
		}
		else
		{
			seedTexture.resized(ball.radius()).drawAt(center); // 1人用と同じく、見た目は当たり判定の半分
		}
	}
}

void VersusView::playSounds(const VersusEvents& events) const
{
	if (events.hit[0] || events.hit[1])
	{
		hitSound.play();
	}
	if (events.exploded[0] || events.exploded[1])
	{
		explosionSound.play();
	}
}
