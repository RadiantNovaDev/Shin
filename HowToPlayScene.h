#ifndef HOWTOPLAYSCENE_H
#define HOWTOPLAYSCENE_H

#include "BaseScene.h"

class HowToPlayScene : public BaseScene
{
private:
	Font titleFont;
	Font pageFont;
	Array<Texture> howToPlayTextures;
	int imageIndex;
	GameState nextState;
	bool stateChanged;

public:
	HowToPlayScene();
	void update() override;
	void draw() const override;
	GameState getNextState() const override;
	bool isStateChanged() const override;
	void reset(); // 画像インデックスをリセット
};

#endif // HOWTOPLAYSCENE_H
