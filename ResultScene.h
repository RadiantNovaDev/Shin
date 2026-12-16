#ifndef RESULTSCENE_H
#define RESULTSCENE_H

#include "BaseScene.h"

class ResultScene : public BaseScene
{
private:
	Font font;
	Font buttonFont;
	const BaseScene* playScene; // 背景に表示するプレイ画面
	GameState currentResult; // Win, Lose または対戦の結果
	GameState retryState; // もう一度プレイする時の状態
	GameState nextState;
	bool stateChanged;
	bool shouldResetGame;

public:
	ResultScene(const BaseScene& scene, GameState result);
	void update() override;
	void draw() const override;
	GameState getNextState() const override;
	bool isStateChanged() const override;
	void setResult(const BaseScene& scene, GameState result, GameState retry); // 結果を設定
	bool shouldReset() const; // ゲームリセットが必要かチェック
};

#endif // RESULTSCENE_H
