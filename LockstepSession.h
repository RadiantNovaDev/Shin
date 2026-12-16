#ifndef LOCKSTEPSESSION_H
#define LOCKSTEPSESSION_H

#include <cstdint>
#include <map>
#include <optional>
#include <vector>
#include "VersusMatch.h"

// 2台のPCで同じ対戦を進めるための同期。通信の手段には依存しない。
// 互いの入力だけを送り合い、両者の入力がそろった刻みだけ計算を進める（ロックステップ方式）。
// 自分の入力は InputDelayTicks だけ後の刻みに使い、その間に相手へ届ける
class LockstepSession
{
public:
	static constexpr int InputDelayTicks = 6; // 0.1秒
	static constexpr int SendIntervalTicks = 2; // 何刻み分の入力をまとめて送るか

	explicit LockstepSession(std::size_t localPlayer);

	// 次の刻みの両者の入力がそろっているか
	bool canAdvance() const;

	// 1刻み進める。canAdvance() がtrueの時だけ呼ぶ
	VersusEvents advance(const PlayerInput& localInput);

	// 相手へ送るデータがあれば返す。flush がtrueなら、まとめる数に満たなくても返す
	std::optional<std::vector<std::uint8_t>> takeOutgoing(bool flush);

	// 相手から届いたデータを渡す。形式が正しくなければfalseを返す
	bool receive(const std::vector<std::uint8_t>& data);

	// 2台の計算結果が食い違ったか
	bool isDesynced() const { return desynced; }

	const VersusMatch& getMatch() const { return match; }
	std::size_t getLocalPlayer() const { return localPlayer; }

private:
	void verifyHashes();

	VersusMatch match;
	std::size_t localPlayer;
	std::vector<PlayerInput> localInputs; // 添字が刻みの番号
	std::map<std::uint32_t, PlayerInput> remoteInputs; // まだ使っていない相手の入力
	std::size_t sentCount = 0; // localInputs のうち送り終えた数
	std::vector<std::uint32_t> hashes; // 刻みごとの自分の計算結果
	std::map<std::uint32_t, std::uint32_t> remoteHashes; // まだ比べていない相手の計算結果
	bool desynced = false;
};

#endif // LOCKSTEPSESSION_H
