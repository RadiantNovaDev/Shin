#include "OnlineScene.h"
#include "KeyInput.h"

namespace
{
	constexpr int GuideTicks = VersusMatch::TicksPerSecond * 4; // 操作説明を出しておく時間
	constexpr double StallNoticeTime = 0.5; // 相手を待っていることを知らせるまでの時間（秒）
	constexpr double StallLimitTime = 15.0; // 相手との通信が切れたとみなすまでの時間（秒）

	// 1通の先頭の1バイト
	enum MessageType : uint8
	{
		ReadyMessage = 1, // 次の試合を始める準備ができた
		InputMessage = 2  // 続きはLockstepSessionのデータ
	};
}

OnlineScene::OnlineScene(const VersusView& versusView)
	: view(versusView)
	, connection(CreateOnlineConnection())
	, localReady(false)
	, remoteReady(false)
	, menuOpened(false)
	, stalledTime(0.0)
	, titleFont(FontMethod::MSDF, 60, Typeface::Heavy)
	, textFont(FontMethod::MSDF, 24, Typeface::Medium)
	, smallFont(FontMethod::MSDF, 14, Typeface::Medium)
	, stateChanged(false)
{
}

void OnlineScene::initialize()
{
	session.reset();
	localReady = false;
	remoteReady = false;
	menuOpened = false;
	stalledTime = 0.0;
	errorMessage.clear();
	stateChanged = false;
	connection->open();
}

void OnlineScene::update()
{
	stateChanged = false;
	connection->update();

	if (connection->getState() == OnlineConnectionState::Matched)
	{
		// つながったら、最初の試合は自動で始める
		if (!session && !localReady)
		{
			setReady();
		}
		receiveMessages();
	}

	if (isPlaying() && !isClosed())
	{
		updateMatch();
	}

	updateButtons();
}

bool OnlineScene::isPlaying() const
{
	return session && (session->getMatch().getResult() == VersusResult::None);
}

bool OnlineScene::isClosed() const
{
	return (connection->getState() == OnlineConnectionState::Closed);
}

void OnlineScene::setReady()
{
	localReady = true;
	connection->send({ ReadyMessage });
	startMatchIfReady();
}

void OnlineScene::startMatchIfReady()
{
	if (localReady && remoteReady)
	{
		localReady = false;
		remoteReady = false;
		session.emplace(connection->getLocalPlayer());
		previousApples = session->getMatch().getApples();
		fixedStepInput = {};
		menuOpened = false;
		stalledTime = 0.0;
	}
}

void OnlineScene::receiveMessages()
{
	for (const auto& message : connection->receive())
	{
		if ((message.size() == 1) && (message[0] == ReadyMessage))
		{
			remoteReady = true;
			startMatchIfReady();
		}
		else if ((message.size() > 1) && (message[0] == InputMessage) && session)
		{
			if (!session->receive({ (message.begin() + 1), message.end() }))
			{
				closeWithError(U"相手から正しくないデータが届きました");
				return;
			}
		}
		else
		{
			closeWithError(U"相手から正しくないデータが届きました");
			return;
		}
	}

	if (session && session->isDesynced())
	{
		closeWithError(U"2台の計算結果が食い違ったため、中断しました");
	}
}

void OnlineScene::updateMatch()
{
	fixedStepInput.addFrame(Scene::DeltaTime(), { ReadSoloInput(), PlayerInput{} });

	bool stalled = false;
	VersusInputs inputs;
	while (isPlaying() && fixedStepInput.hasTick())
	{
		if (!session->canAdvance())
		{
			fixedStepInput.stall();
			stalled = true;
			break;
		}
		fixedStepInput.nextTick(inputs);
		previousApples = session->getMatch().getApples();
		view.playSounds(session->advance(inputs[0]));
	}

	// 待っている時と試合が終わった時は、相手を待たせないように残りをすぐ送る
	if (const auto data = session->takeOutgoing(stalled || !isPlaying()))
	{
		std::vector<uint8> message{ InputMessage };
		message.insert(message.end(), data->begin(), data->end());
		connection->send(message);
	}

	stalledTime = stalled ? (stalledTime + Scene::DeltaTime()) : 0.0;
	if (stalledTime > StallLimitTime)
	{
		closeWithError(U"相手との通信が切れました");
	}
}

void OnlineScene::updateButtons()
{
	const Vec2 center = Scene::Center();
	bool leave = false;

	if (isClosed() || !session)
	{
		leave = SimpleGUI::Button(U"タイトル画面に戻る", center.movedBy(-100, 60), 200);
	}
	else if (isPlaying())
	{
		// 試合は止めずに、やめるかどうかだけを選べるようにする
		if (KeyP.down())
		{
			menuOpened = !menuOpened;
		}
		if (menuOpened)
		{
			if (SimpleGUI::Button(U"続ける", center.movedBy(-220, 60), 200))
			{
				menuOpened = false;
			}
			leave = SimpleGUI::Button(U"対戦をやめる", center.movedBy(20, 60), 200);
		}
	}
	else
	{
		leave = SimpleGUI::Button(U"タイトル画面に戻る", center.movedBy(-220, 60), 200);
		if (SimpleGUI::Button(U"もう一度対戦する", center.movedBy(20, 60), 200, !localReady))
		{
			setReady();
		}
	}

	if (leave)
	{
		connection->close();
		stateChanged = true;
	}
}

void OnlineScene::closeWithError(const String& message)
{
	errorMessage = message;
	connection->close();
}

void OnlineScene::draw() const
{
	const ColorF white{ 1.0, 1.0, 1.0 };
	const Vec2 center = Scene::Center();

	if (session)
	{
		view.draw(session->getMatch(), previousApples, fixedStepInput.progress(), (session->getLocalPlayer() == 1));
	}

	if (isClosed())
	{
		titleFont(U"対戦を終了しました").drawAt(40, center.movedBy(0, -40), white);
		textFont(errorMessage ? errorMessage : connection->getCloseReason()).drawAt(center.movedBy(0, 20), white);
		return;
	}

	if (!session)
	{
		const OnlineConnectionState state = connection->getState();
		textFont((state == OnlineConnectionState::Connecting) ? U"接続しています…"
			: (state == OnlineConnectionState::Waiting) ? U"対戦相手を待っています…"
			: U"対戦相手が見つかりました").drawAt(center.movedBy(0, -20), white);
		return;
	}

	smallFont(U"ping {} ms"_fmt(connection->getPing())).draw(Arg::bottomRight = Scene::Rect().br().movedBy(-8, -4), white);

	if (isPlaying())
	{
		const int tick = session->getMatch().getTick();
		if (tick < GuideTicks)
		{
			const ColorF color{ 1.0, 1.0, 1.0, Min((GuideTicks - tick) / 60.0, 1.0) };
			textFont((session->getLocalPlayer() == 0) ? U"あなたは 1P（赤リンゴ）です" : U"あなたは 2P（青リンゴ）です").drawAt(center.movedBy(0, 110), color);
			textFont(U"A/D か ←/→ で移動　Space か Enter で発射").drawAt(center.movedBy(0, 150), color);
		}
		if (stalledTime > StallNoticeTime)
		{
			textFont(U"相手の通信を待っています…").drawAt(center, white);
		}
		return;
	}

	const VersusResult result = session->getMatch().getResult();
	if (result == VersusResult::Draw)
	{
		titleFont(U"DRAW").drawAt(center.movedBy(0, -20), white);
	}
	else if ((result == VersusResult::Player1Win) == (session->getLocalPlayer() == 0))
	{
		titleFont(U"YOU WIN!!").drawAt(center.movedBy(0, -20), ColorF{ 1.0, 1.0, 0.0 });
	}
	else
	{
		titleFont(U"YOU LOSE...").drawAt(center.movedBy(0, -20), ColorF{ 1.0, 0.0, 0.0 });
	}

	if (localReady)
	{
		textFont(U"相手の返事を待っています…").drawAt(center.movedBy(0, 130), white);
	}
	else if (remoteReady)
	{
		textFont(U"相手が再戦を希望しています").drawAt(center.movedBy(0, 130), white);
	}
}

GameState OnlineScene::getNextState() const
{
	return GameState::Title;
}

bool OnlineScene::isStateChanged() const
{
	return stateChanged;
}
