#ifndef SETTINGSSCENE_H
#define SETTINGSSCENE_H

#include "BaseScene.h"

class SettingsScene : public BaseScene
{
private:
	Font titleFont;
	Font difficultyFont;
	GameState nextState;
	bool stateChanged;
	size_t& difficulty; // 難易度への参照

public:
	SettingsScene(size_t& diff);
	void update() override;
	void draw() const override;
	GameState getNextState() const override;
	bool isStateChanged() const override;
};

#endif // SETTINGSSCENE_H
