#ifndef VERSUSMATCH_H
#define VERSUSMATCH_H

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>
#include "PlayerInput.h"

// 対戦の計算。
// 2台のPCで同じ入力から同じ結果を得るため、次の2つを守る。
// - 入力は引数だけから受け取り、キー、時刻、乱数、Siv3Dの機能を使わない
// - 位置も時間も整数（ピクセルと刻みの数）で持つ

// 両者の1刻み分の入力（0: 1P・下側、1: 2P・上側）
using VersusInputs = std::array<PlayerInput, 2>;

enum class VersusResult
{
	None, // 対戦中
	Player1Win,
	Player2Win,
	Draw
};

struct VersusApple
{
	int x = 0; // 左端
	int y = 0; // 上端
	int hitCount = 0;
	int shootCooldown = 0;  // 次に撃てるまでの刻み数
	int explosionTicks = 0; // 爆発が始まってからの刻み数

	bool isShinMode() const;
	bool isExploding() const;
	bool isDestroyed() const; // 爆発が終わった

	bool operator==(const VersusApple&) const = default;
};

struct VersusBall
{
	int x = 0; // 中心
	int y = 0; // 中心
	std::size_t owner = 0;
	bool isCore = false; // 芯の弾

	int radius() const;
	int velocityY() const; // 1刻みに動く量

	bool operator==(const VersusBall&) const = default;
};

// 1刻みの間に起きたこと（効果音を鳴らすために使う）
struct VersusEvents
{
	std::array<bool, 2> hit{};
	std::array<bool, 2> exploded{};
};

class VersusMatch
{
public:
	static constexpr int TicksPerSecond = 60;

	static constexpr int FieldWidth = 800;
	static constexpr int FieldHeight = 600;
	static constexpr int AppleSize = 50;

	static constexpr int MoveSpeed = 300 / TicksPerSecond; // 秒速300ピクセル。芯の時は2倍
	static constexpr int BallSpeed = 300 / TicksPerSecond;
	static constexpr int ShootCooldownTicks = TicksPerSecond / 2; // 0.5秒（両者共通）
	static constexpr int MaxHitCount = 4;
	static constexpr int ExplosionFrameCount = 6;
	static constexpr int ExplosionFrameTicks = TicksPerSecond / 10; // 0.1秒
	static constexpr int ExplosionTicks = ExplosionFrameCount * ExplosionFrameTicks;

	VersusMatch();

	// 1刻み（1/60秒）進める
	VersusEvents step(const VersusInputs& inputs);

	// 先に爆発した側の爆発が終わるまでに、もう一方も爆発したら引き分け
	VersusResult getResult() const;

	// 状態のハッシュ。2台の計算結果が一致しているかの確認に使う
	std::uint32_t getHash() const;

	int getTick() const { return tick; }
	const std::array<VersusApple, 2>& getApples() const { return apples; }
	const std::vector<VersusBall>& getBalls() const { return balls; }

	bool operator==(const VersusMatch&) const = default;

private:
	int tick = 0;
	std::array<VersusApple, 2> apples;
	std::vector<VersusBall> balls;
};

#endif // VERSUSMATCH_H
