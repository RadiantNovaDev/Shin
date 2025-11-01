#ifndef RESULTSCENE_H
#define RESULTSCENE_H

#include "BaseScene.h"
#include "Player.h"
#include "Enemy.h"
#include "Ball.h"
#include "EnemyBall.h"

class ResultScene : public BaseScene
{
private:
	Font font;
	Font buttonFont;
	const Player& player;
	const Enemy& enemy;
	const Array<Ball>& balls;
	const Array<EnemyBall>& enemyBalls;
	GameState currentResult; // Win or Lose
	GameState nextState;
	bool stateChanged;
	bool shouldResetGame;

public:
	ResultScene(const Player& p, const Enemy& e, const Array<Ball>& b, const Array<EnemyBall>& eb, GameState result);
	void update() override;
	void draw() const override;
	GameState getNextState() const override;
	bool isStateChanged() const override;
	void setResult(GameState result); // 結果を設定
	bool shouldReset() const; // ゲームリセットが必要かチェック
};

#endif // RESULTSCENE_H
