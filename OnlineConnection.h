#ifndef ONLINECONNECTION_H
#define ONLINECONNECTION_H

#include <Siv3D.hpp>

enum class OnlineConnectionState
{
	Closed,     // つないでいない、または切れた
	Connecting, // サーバーに接続中
	Waiting,    // 対戦相手を待っている
	Matched     // 相手とつながった
};

// オンライン対戦の通信。送ったデータは、順番どおりに欠けずに届くものとして扱う
class OnlineConnection
{
public:
	virtual ~OnlineConnection() = default;

	// 接続して相手を探し始める
	virtual void open() = 0;
	virtual void close() = 0;

	// 毎フレーム呼ぶ
	virtual void update() = 0;

	virtual OnlineConnectionState getState() const = 0;

	// 切れた理由。画面に表示する
	virtual String getCloseReason() const = 0;

	// 自分が1Pなら0、2Pなら1。Matchedの時だけ有効
	virtual size_t getLocalPlayer() const = 0;

	// サーバーとの往復時間（ミリ秒）
	virtual int32 getPing() const = 0;

	virtual void send(const std::vector<uint8>& data) = 0;

	// 届いたデータを古い順に取り出す
	virtual Array<std::vector<uint8>> receive() = 0;
};

// 通信のSDKとApp IDがそろったビルドでなければnullptrを返す
std::unique_ptr<OnlineConnection> CreateOnlineConnection();

#endif // ONLINECONNECTION_H
