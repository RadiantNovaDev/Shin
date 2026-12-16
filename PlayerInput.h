#ifndef PLAYERINPUT_H
#define PLAYERINPUT_H

// 1人分の操作。キーの読み取りとゲームの計算を分けるため、計算側はこの値だけを受け取る
struct PlayerInput
{
	bool left = false;  // 左へ動かすキーを押している
	bool right = false; // 右へ動かすキーを押している
	bool shoot = false; // 発射キーを押した瞬間

	bool operator==(const PlayerInput&) const = default;
};

#endif // PLAYERINPUT_H
