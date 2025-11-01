#ifndef PAUSESCENE_H
#define PAUSESCENE_H

#include "BaseScene.h"
#include "Player.h"
#include "Enemy.h"
#include "Ball.h"
#include "EnemyBall.h"

class PauseScene : public BaseScene
{
private:
	Font font;
	const Player& player;
	const Enemy& enemy;
	const Array<Ball>& balls;
	const Array<EnemyBall>& enemyBalls;
	GameState nextState;
	bool stateChanged;
	bool shouldResetGame; // ゲームをリセットするかどうか

public:
	PauseScene(const Player& p, const Enemy& e, const Array<Ball>& b, const Array<EnemyBall>& eb);
	void update() override;
	void draw() const override;
	GameState getNextState() const override;
	bool isStateChanged() const override;
	bool shouldReset() const; // ゲームリセットが必要かチェック
};

#endif // PAUSESCENE_H
