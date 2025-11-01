#ifndef GAMEPLAYSCENE_H
#define GAMEPLAYSCENE_H

#include "BaseScene.h"
#include "Player.h"
#include "Enemy.h"
#include "Ball.h"
#include "EnemyBall.h"

class GamePlayScene : public BaseScene
{
private:
	Player& player;
	Enemy& enemy;
	Array<Ball>& balls;
	Array<EnemyBall>& enemyBalls;
	GameState nextState;
	bool stateChanged;
	size_t& difficulty; // 難易度への参照に変更

public:
	GamePlayScene(Player& p, Enemy& e, Array<Ball>& b, Array<EnemyBall>& eb, size_t& diff);
	void update() override;
	void draw() const override;
	GameState getNextState() const override;
	bool isStateChanged() const override;
	void initialize(); // ゲームの初期化
};

#endif // GAMEPLAYSCENE_H
