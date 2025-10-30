#include <Siv3D.hpp>
#include "EnemyBall.h"

class Enemy
{
private:
	RectF rect;
	Vec2 velocity;
	bool isBroken;
	Texture enemyTexture;
	Texture enemyDamaged1Texture;
	Texture enemyDamaged2Texture;
	Texture enemyCoreTexture;
	Array<Texture> explosionTextures;
	int hitCount;
	bool isExploding;
	double explosionTimer;
	static constexpr double EXPLOSION_FRAME_DURATION = 0.1; // 各フレームの表示時間（秒）
	Audio hitSound; // 被弾時の効果音
	Audio explosionSound; // 爆発時の効果音
	double shootCooldown; // 射撃のクールダウン時間
	static constexpr double SHOOT_COOLDOWN_TIME = 0.3; // クールダウン時間（秒）
	bool isDebugMode; // デバッグモード（手動操作）かどうか
	double autoShootTimer; // 自動射撃用のタイマー
	double autoShootInterval; // 自動射撃の間隔（秒）- 難易度によって変更
	int moveDirection; // 自動移動の方向（-1: 左, 1: 右）
	double targetX; // 目標X座標
	double moveChangeTimer; // 移動パターン変更用のタイマー
	static constexpr double MOVE_CHANGE_INTERVAL_MIN = 1.0; // 移動パターン変更の最小間隔（秒）
	static constexpr double MOVE_CHANGE_INTERVAL_MAX = 3.0; // 移動パターン変更の最大間隔（秒）
	double nextMoveChangeTime; // 次の移動パターン変更までの時間

public:
	Enemy(double x, double y, double w, double h, Vec2 initialVelocity, bool isBroken);
	void update();
	void setBroken(bool newStatus);
	bool getBroken();
	void incrementHit();
	int getHitCount() const;
	void shoot(Array<EnemyBall>& enemyBalls);
	void draw() const;
	const RectF& getRect() const;
	bool isShinMode() const;
	bool isExplosionFinished() const;
	void toggleDebugMode(); // デバッグモードの切り替え
	bool getDebugMode() const; // デバッグモードの取得
	void setDifficulty(int difficulty); // 難易度設定（0: Easy, 1: Normal, 2: Hard）
private:
	void setRandomTarget(); // ランダムな目標位置を設定
};
