#include "VersusScene.h"

namespace
{
	constexpr int GuideTicks = VersusMatch::TicksPerSecond * 4; // 操作説明を出しておく時間

	// 1P（下側）はA/DとSpace、2P（上側）は左右キーとEnter
	VersusInputs ReadInputs()
	{
		return {
			PlayerInput{ .left = KeyA.pressed(), .right = KeyD.pressed(), .shoot = KeySpace.down() },
			PlayerInput{ .left = KeyLeft.pressed(), .right = KeyRight.pressed(), .shoot = KeyEnter.down() }
		};
	}

	GameState ToGameState(VersusResult result)
	{
		switch (result)
		{
		case VersusResult::Player1Win:
			return GameState::VersusPlayer1Win;
		case VersusResult::Player2Win:
			return GameState::VersusPlayer2Win;
		case VersusResult::Draw:
			return GameState::VersusDraw;
		default:
			return GameState::VersusPlaying;
		}
	}
}

VersusScene::VersusScene()
	: previousApples(match.getApples())
	, appleTextures{ Texture(U"assets/player.png"), Texture(U"assets/player_hp_2.png"), Texture(U"assets/player_hp_1.png"), Texture(U"assets/player_core.png") }
	, seedTexture(U"assets/seed.png")
	, coreTexture(U"assets/player_core.png")
	, hitSound(U"assets/apple-bite-316785.mp3")
	, explosionSound(U"assets/explosion-307469.mp3")
	, labelFont(FontMethod::MSDF, 20, Typeface::Bold)
	, guideFont(FontMethod::MSDF, 24, Typeface::Medium)
	, nextState(GameState::VersusPlaying)
	, stateChanged(false)
{
	// 爆発アニメーション用のテクスチャを読み込み
	for (int i = 1; i <= VersusMatch::ExplosionFrameCount; ++i)
	{
		explosionTextures << Texture(Format(U"assets/explosion", i, U".png"));
	}
}

void VersusScene::update()
{
	stateChanged = false;

	// Pキーでポーズ画面へ
	if (KeyP.down())
	{
		fixedStepInput.clearInputs();
		nextState = GameState::Paused;
		stateChanged = true;
		return;
	}

	fixedStepInput.addFrame(Scene::DeltaTime(), ReadInputs());

	VersusInputs inputs;
	while ((match.getResult() == VersusResult::None) && fixedStepInput.nextTick(inputs))
	{
		previousApples = match.getApples();
		playSounds(match.step(inputs));
	}

	if (match.getResult() != VersusResult::None)
	{
		nextState = ToGameState(match.getResult());
		stateChanged = true;
	}
}

void VersusScene::draw() const
{
	for (size_t i = 0; i < match.getApples().size(); ++i)
	{
		drawApple(i);
	}

	// 弾は等速で直進するので、刻みの途中の位置は速度から求める
	const double rewind = 1.0 - Min(fixedStepInput.progress(), 1.0);
	for (const auto& ball : match.getBalls())
	{
		const Vec2 center{ ball.x, (ball.y - ball.velocityY() * rewind) };
		if (ball.isCore)
		{
			coreTexture.resized(ball.radius() * 2.0).drawAt(center);
		}
		else
		{
			seedTexture.resized(ball.radius()).drawAt(center); // 1人用と同じく、見た目は当たり判定の半分
		}
	}

	// 始まってから数秒だけ操作を表示
	if (match.getTick() < GuideTicks)
	{
		const double alpha = Min((GuideTicks - match.getTick()) / 60.0, 1.0);
		const ColorF color{ 1.0, 1.0, 1.0, alpha };
		guideFont(U"2P　←/→ で移動　Enter で発射").drawAt(Scene::Center().movedBy(0, -150), color);
		guideFont(U"1P　A/D で移動　Space で発射").drawAt(Scene::Center().movedBy(0, 150), color);
	}
}

GameState VersusScene::getNextState() const
{
	return nextState;
}

bool VersusScene::isStateChanged() const
{
	return stateChanged;
}

void VersusScene::initialize()
{
	match = VersusMatch{};
	previousApples = match.getApples();
	fixedStepInput = {};
	nextState = GameState::VersusPlaying;
	stateChanged = false;
}

void VersusScene::playSounds(const VersusEvents& events) const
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

void VersusScene::drawApple(size_t index) const
{
	const VersusApple& apple = match.getApples()[index];
	const double x = Math::Lerp(previousApples[index].x, apple.x, Min(fixedStepInput.progress(), 1.0));
	const RectF rect{ x, apple.y, VersusMatch::AppleSize };

	if (apple.isDestroyed())
	{
		return;
	}
	if (apple.isExploding())
	{
		explosionTextures[apple.explosionTicks / VersusMatch::ExplosionFrameTicks].resized(rect.size).draw(rect.pos);
		return;
	}
	appleTextures[apple.hitCount].resized(rect.size).draw(rect.pos);

	// 同じ見た目のリンゴを見分けるための表示。画面の内側に添える
	const double labelY = (index == 0) ? (rect.y - 14) : (rect.y + rect.h + 14);
	labelFont((index == 0) ? U"1P" : U"2P").drawAt(Vec2{ rect.center().x, labelY }, ColorF{ 1.0, 1.0, 1.0 });
}
