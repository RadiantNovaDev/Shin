#ifndef KEYINPUT_H
#define KEYINPUT_H

#include <Siv3D.hpp>
#include "PlayerInput.h"

// 1台を1人で使う時の操作。A/Dまたは左右キーで移動、SpaceまたはEnterで射撃
inline PlayerInput ReadSoloInput()
{
	return PlayerInput{
		.left = (KeyA.pressed() || KeyLeft.pressed()),
		.right = (KeyD.pressed() || KeyRight.pressed()),
		.shoot = (KeySpace.down() || KeyEnter.down())
	};
}

#endif // KEYINPUT_H
