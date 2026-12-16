#ifndef BASESCENE_H
#define BASESCENE_H

#include <Siv3D.hpp>

// ゲーム状態の列挙型
enum class GameState
{
	Title,
	HowToPlay,
	Settings,
	Playing,
	Paused,
	Win,
	Lose,
	VersusPlaying,
	VersusPlayer1Win,
	VersusPlayer2Win,
	VersusDraw,
	Online,
	Exit
};

// シーンの基底インターフェース
class BaseScene
{
public:
	virtual ~BaseScene() = default;
	
	// 更新処理
	virtual void update() = 0;
	
	// 描画処理
	virtual void draw() const = 0;
	
	// 次の状態を取得
	virtual GameState getNextState() const = 0;
	
	// 状態が変更されたかチェック
	virtual bool isStateChanged() const = 0;
};

#endif // BASESCENE_H
