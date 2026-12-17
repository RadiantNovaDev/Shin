#include "OnlineConnection.h"

// Photon SDKと PHOTON_APP_ID.SECRET の両方がある環境でだけ、オンライン対戦を有効にする。
// SHIN_OFFLINE を定義すると、両方あっても無効にする（App IDを含まない実行ファイルを作るため）
#if __has_include(<LoadBalancing-cpp/inc/Client.h>) && __has_include("PHOTON_APP_ID.SECRET") && !defined(SHIN_OFFLINE)

#include "Multiplayer_Photon.hpp"
#include "PHOTON_APP_ID.SECRET"

namespace
{
	// 入力の形式や対戦の計算を変えたら番号を上げる。違う番号どうしは出会わない
	constexpr StringView ProtocolVersion = U"versus-1";

	// 自動で選ぶと2人が別々の地域に分かれて出会えないことがあるため、固定する。
	// 使える地域は、Photonのダッシュボードにあるアプリの「Regions Filter」で決まる（無料プランは3つまで）
	const String Region = U"jp";

	constexpr int32 PlayerCount = 2;
	constexpr uint8 DataEventCode = 1;

	class PhotonConnection : public OnlineConnection, private Multiplayer_Photon
	{
	private:
		OnlineConnectionState state = OnlineConnectionState::Closed;
		String closeReason;
		size_t localPlayer = 0;
		Array<std::vector<uint8>> received;

	public:
		PhotonConnection()
			: Multiplayer_Photon(std::string{ SIV3D_OBFUSCATE(PHOTON_APP_ID) }, ProtocolVersion, Verbose::No)
		{
		}

		void open() override
		{
			closeReason.clear();
			received.clear();
			state = OnlineConnectionState::Connecting;
			connect(U"Player", Region);
			if (!isActive())
			{
				fail(U"サーバーに接続できませんでした");
			}
		}

		void close() override
		{
			state = OnlineConnectionState::Closed;
			if (isActive())
			{
				disconnect();
			}
		}

		void update() override
		{
			Multiplayer_Photon::update();
		}

		OnlineConnectionState getState() const override { return state; }
		String getCloseReason() const override { return closeReason; }
		size_t getLocalPlayer() const override { return localPlayer; }
		int32 getPing() const override { return getPingMillisec(); }

		void send(const std::vector<uint8>& data) override
		{
			sendEvent(DataEventCode, Array<uint8>(data.begin(), data.end()));
		}

		Array<std::vector<uint8>> receive() override
		{
			return std::exchange(received, {});
		}

	private:
		void fail(const String& reason)
		{
			if (state != OnlineConnectionState::Closed)
			{
				state = OnlineConnectionState::Closed;
				closeReason = reason;
			}
		}

		void connectionErrorReturn(const int32 errorCode) override
		{
			fail(U"通信が切れました（{}）"_fmt(errorCode));
		}

		void connectReturn(const int32 errorCode, const String&, const String& region, const String&) override
		{
			if (errorCode)
			{
				fail(U"サーバーに接続できませんでした（{}）"_fmt(errorCode));
				return;
			}
			if (region != Region)
			{
				// 指定した地域が使えないと、アドオンは一覧の先頭（ヨーロッパなど）につなぐ。遅すぎて遊べないため、つながずに知らせる
				fail(U"日本のサーバーを使えませんでした（{}）"_fmt(region));
				disconnect();
				return;
			}
			joinRandomRoom(PlayerCount);
		}

		void disconnectReturn() override
		{
			fail(U"通信が切れました");
		}

		void joinRandomRoomReturn(const LocalPlayerID, const int32 errorCode, const String&) override
		{
			if (errorCode == NoRandomMatchFound)
			{
				// 待っている人がいなければ、自分の部屋を作って待つ
				createRoom(UUIDValue::Generate().str(), PlayerCount);
			}
			else if (errorCode)
			{
				fail(U"対戦相手を探せませんでした（{}）"_fmt(errorCode));
			}
		}

		void createRoomReturn(const LocalPlayerID, const int32 errorCode, const String&) override
		{
			if (errorCode)
			{
				fail(U"対戦相手を探せませんでした（{}）"_fmt(errorCode));
			}
		}

		void joinRoomEventAction(const LocalPlayer&, const Array<LocalPlayerID>& playerIDs, const bool) override
		{
			if (playerIDs.size() < PlayerCount)
			{
				state = OnlineConnectionState::Waiting;
				return;
			}
			// 先に部屋にいた方が1P
			localPlayer = (getLocalPlayerID() == *std::min_element(playerIDs.begin(), playerIDs.end())) ? 0 : 1;
			state = OnlineConnectionState::Matched;
		}

		void leaveRoomEventAction(const LocalPlayerID, const bool) override
		{
			fail(U"相手との通信が切れました");
		}

		using Multiplayer_Photon::customEventAction;
		void customEventAction(const LocalPlayerID, const uint8 eventCode, const Array<uint8>& data) override
		{
			if (eventCode == DataEventCode)
			{
				received.emplace_back(data.begin(), data.end());
			}
		}
	};
}

std::unique_ptr<OnlineConnection> CreateOnlineConnection()
{
	// 配布時のひな形のまま（0が並んだ値）なら、発行前とみなす
	if (std::string_view{ PHOTON_APP_ID }.starts_with("00000000"))
	{
		return nullptr;
	}
	return std::make_unique<PhotonConnection>();
}

#else

std::unique_ptr<OnlineConnection> CreateOnlineConnection()
{
	return nullptr;
}

#endif
