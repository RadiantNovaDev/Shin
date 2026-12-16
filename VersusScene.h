#ifndef VERSUSSCENE_H
#define VERSUSSCENE_H

#include "BaseScene.h"
#include "FixedStepInput.h"
#include "VersusMatch.h"
#include "VersusView.h"

// PC1台での2人対戦の画面
class VersusScene : public BaseScene
{
private:
	VersusMatch match;
	std::array<VersusApple, 2> previousApples; // 1刻み前の状態（描画の補間用）
	FixedStepInput fixedStepInput;
	const VersusView& view;
	Font guideFont;
	GameState nextState;
	bool stateChanged;

public:
	explicit VersusScene(const VersusView& versusView);
	void update() override;
	void draw() const override;
	GameState getNextState() const override;
	bool isStateChanged() const override;
	void initialize(); // 対戦の初期化
};

#endif // VERSUSSCENE_H
