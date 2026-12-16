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

VersusScene::VersusScene(const VersusView& versusView)
	: previousApples(match.getApples())
	, view(versusView)
	, guideFont(FontMethod::MSDF, 24, Typeface::Medium)
	, nextState(GameState::VersusPlaying)
	, stateChanged(false)
{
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
		view.playSounds(match.step(inputs));
	}

	if (match.getResult() != VersusResult::None)
	{
		nextState = ToGameState(match.getResult());
		stateChanged = true;
	}
}

void VersusScene::draw() const
{
	view.draw(match, previousApples, fixedStepInput.progress(), false);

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
