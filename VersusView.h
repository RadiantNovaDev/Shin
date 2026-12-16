#ifndef VERSUSVIEW_H
#define VERSUSVIEW_H

#include <Siv3D.hpp>
#include "VersusMatch.h"

// 対戦の描画と効果音。PC1台の対戦とオンライン対戦で共有する
class VersusView
{
private:
	// 0: 1P（赤リンゴ）, 1: 2P（青リンゴ）
	std::array<Array<Texture>, 2> appleTextures; // 被弾数の順
	Texture seedTexture;
	Array<Texture> explosionTextures;
	Audio hitSound;
	Audio explosionSound;
	Font labelFont;

public:
	VersusView();

	// previousApples: 1刻み前のリンゴ, progress: 次の刻みまでの進み具合（0.0〜1.0）
	// flipped: 上下を入れ替えて描く（オンラインの2Pが自分を下側に見るため）
	void draw(const VersusMatch& match, const std::array<VersusApple, 2>& previousApples, double progress, bool flipped) const;
	void playSounds(const VersusEvents& events) const;
};

#endif // VERSUSVIEW_H
