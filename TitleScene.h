#ifndef TITLESCENE_H
#define TITLESCENE_H

#include "BaseScene.h"

class TitleScene : public BaseScene
{
private:
	Font titleFont;
	Font buttonFont;
	GameState nextState;
	bool stateChanged;
	size_t& difficulty; // 難易度への参照
	bool onlineAvailable; // オンライン対戦に対応したビルドか

public:
	TitleScene(size_t& diff, bool onlineEnabled);
	void update() override;
	void draw() const override;
	GameState getNextState() const override;
	bool isStateChanged() const override;
};

#endif // TITLESCENE_H
