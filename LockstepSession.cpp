#include "LockstepSession.h"

namespace
{
	// 1通の中身（数値はリトルエンディアン）
	//   先頭の刻みの番号 4バイト / ハッシュを計算した刻みの番号 4バイト / ハッシュ 4バイト / 入力 1刻み1バイト
	constexpr std::size_t HeaderSize = 12;
	constexpr std::uint32_t MaxAheadTicks = 10 * VersusMatch::TicksPerSecond; // これより先の刻みは壊れたデータとみなす

	enum InputBits : std::uint8_t
	{
		LeftBit = 1,
		RightBit = 2,
		ShootBit = 4
	};

	void WriteUint32(std::vector<std::uint8_t>& data, std::uint32_t value)
	{
		for (int i = 0; i < 4; ++i)
		{
			data.push_back(static_cast<std::uint8_t>(value >> (8 * i)));
		}
	}

	std::uint32_t ReadUint32(const std::vector<std::uint8_t>& data, std::size_t offset)
	{
		std::uint32_t value = 0;
		for (int i = 0; i < 4; ++i)
		{
			value |= static_cast<std::uint32_t>(data[offset + i]) << (8 * i);
		}
		return value;
	}

	std::uint8_t ToByte(const PlayerInput& input)
	{
		return static_cast<std::uint8_t>((input.left ? LeftBit : 0) | (input.right ? RightBit : 0) | (input.shoot ? ShootBit : 0));
	}

	PlayerInput ToInput(std::uint8_t byte)
	{
		return PlayerInput{ .left = ((byte & LeftBit) != 0), .right = ((byte & RightBit) != 0), .shoot = ((byte & ShootBit) != 0) };
	}
}

LockstepSession::LockstepSession(std::size_t localPlayer)
	: localPlayer(localPlayer)
	, localInputs(InputDelayTicks) // 最初の数刻みは両者とも入力なしで進める
	, sentCount(InputDelayTicks)
	, hashes{ match.getHash() }
{
	for (std::uint32_t i = 0; i < InputDelayTicks; ++i)
	{
		remoteInputs.emplace(i, PlayerInput{});
	}
}

bool LockstepSession::canAdvance() const
{
	return remoteInputs.contains(static_cast<std::uint32_t>(match.getTick()));
}

VersusEvents LockstepSession::advance(const PlayerInput& localInput)
{
	const std::uint32_t tick = static_cast<std::uint32_t>(match.getTick());
	localInputs.push_back(localInput);

	const auto remote = remoteInputs.find(tick);
	VersusInputs inputs;
	inputs[localPlayer] = localInputs[tick];
	inputs[1 - localPlayer] = remote->second;
	remoteInputs.erase(remote);

	const VersusEvents events = match.step(inputs);
	hashes.push_back(match.getHash());
	verifyHashes();
	return events;
}

std::optional<std::vector<std::uint8_t>> LockstepSession::takeOutgoing(bool flush)
{
	const std::size_t count = localInputs.size() - sentCount;
	if ((count == 0) || (!flush && (count < SendIntervalTicks)))
	{
		return std::nullopt;
	}

	std::vector<std::uint8_t> data;
	data.reserve(HeaderSize + count);
	WriteUint32(data, static_cast<std::uint32_t>(sentCount));
	WriteUint32(data, static_cast<std::uint32_t>(match.getTick()));
	WriteUint32(data, hashes.back());
	for (; sentCount < localInputs.size(); ++sentCount)
	{
		data.push_back(ToByte(localInputs[sentCount]));
	}
	return data;
}

bool LockstepSession::receive(const std::vector<std::uint8_t>& data)
{
	if (data.size() <= HeaderSize)
	{
		return false;
	}

	const std::uint32_t currentTick = static_cast<std::uint32_t>(match.getTick());
	const std::uint32_t firstTick = ReadUint32(data, 0);
	const std::uint32_t hashTick = ReadUint32(data, 4);
	const std::uint32_t count = static_cast<std::uint32_t>(data.size() - HeaderSize);
	const std::uint32_t limit = currentTick + MaxAheadTicks;
	if ((firstTick > limit) || (count > MaxAheadTicks) || (hashTick > limit))
	{
		return false;
	}

	for (std::uint32_t i = 0; i < count; ++i)
	{
		// 使い終えた刻みや、すでに届いている刻みの分は無視する
		if (firstTick + i >= currentTick)
		{
			remoteInputs.emplace(firstTick + i, ToInput(data[HeaderSize + i]));
		}
	}

	remoteHashes.emplace(hashTick, ReadUint32(data, 8));
	verifyHashes();
	return true;
}

void LockstepSession::verifyHashes()
{
	while (!remoteHashes.empty() && (remoteHashes.begin()->first < hashes.size()))
	{
		const auto [tick, hash] = *remoteHashes.begin();
		desynced = desynced || (hashes[tick] != hash);
		remoteHashes.erase(remoteHashes.begin());
	}
}
