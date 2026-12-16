#ifndef PAUSESCENE_H
#define PAUSESCENE_H

#include "BaseScene.h"

class PauseScene : public BaseScene
{
private:
	Font font;
	const BaseScene* playScene; // 背景に表示するプレイ画面
	GameState resumeState; // 再開した時に戻る状態
	GameState nextState;
	bool stateChanged;
	bool shouldResetGame; // ゲームをリセットするかどうか

public:
	PauseScene(const BaseScene& scene);
	void update() override;
	void draw() const override;
	GameState getNextState() const override;
	bool isStateChanged() const override;
	void open(const BaseScene& scene, GameState resume); // どのプレイ画面から開いたかを設定
	bool shouldReset() const; // ゲームリセットが必要かチェック
};

#endif // PAUSESCENE_H
