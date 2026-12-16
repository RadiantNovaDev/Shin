#ifndef VERSUSSCENE_H
#define VERSUSSCENE_H

#include "BaseScene.h"
#include "FixedStepInput.h"
#include "VersusMatch.h"

// 2人対戦の画面。キーの読み取り、描画、効果音を受け持ち、計算はVersusMatchに任せる
class VersusScene : public BaseScene
{
private:
	VersusMatch match;
	std::array<VersusApple, 2> previousApples; // 1刻み前の状態（描画の補間用）
	FixedStepInput fixedStepInput;
	Array<Texture> appleTextures; // 被弾数の順
	Texture seedTexture;
	Texture coreTexture;
	Array<Texture> explosionTextures;
	Audio hitSound;
	Audio explosionSound;
	Font labelFont;
	Font guideFont;
	GameState nextState;
	bool stateChanged;

public:
	VersusScene();
	void update() override;
	void draw() const override;
	GameState getNextState() const override;
	bool isStateChanged() const override;
	void initialize(); // 対戦の初期化

private:
	void playSounds(const VersusEvents& events) const;
	void drawApple(size_t index) const;
};

#endif // VERSUSSCENE_H
