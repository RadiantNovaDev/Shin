#ifndef ONLINESCENE_H
#define ONLINESCENE_H

#include "BaseScene.h"
#include "FixedStepInput.h"
#include "LockstepSession.h"
#include "OnlineConnection.h"
#include "VersusView.h"

// オンライン対戦の画面。相手を待つところから、対戦、結果、再戦までを受け持つ
class OnlineScene : public BaseScene
{
private:
	const VersusView& view;
	std::unique_ptr<OnlineConnection> connection; // オンライン対戦に対応していないビルドではnullptr
	Optional<LockstepSession> session; // 1試合分。最初の試合が始まるまでは空
	std::array<VersusApple, 2> previousApples; // 1刻み前の状態（描画の補間用）
	FixedStepInput fixedStepInput;
	bool localReady;  // 自分が次の試合を始める準備ができた
	bool remoteReady; // 相手が次の試合を始める準備ができた
	bool menuOpened;
	double stalledTime; // 相手の入力を待ち続けている時間（秒）
	String errorMessage;
	Font titleFont;
	Font textFont;
	Font smallFont;
	bool stateChanged;

public:
	explicit OnlineScene(const VersusView& versusView);
	bool isAvailable() const { return (connection != nullptr); }
	void update() override;
	void draw() const override;
	GameState getNextState() const override;
	bool isStateChanged() const override;
	void initialize(); // 接続を始める

private:
	bool isPlaying() const;
	bool isClosed() const;
	void setReady();
	void startMatchIfReady();
	void receiveMessages();
	void updateMatch();
	void updateButtons();
	void closeWithError(const String& message);
};

#endif // ONLINESCENE_H
