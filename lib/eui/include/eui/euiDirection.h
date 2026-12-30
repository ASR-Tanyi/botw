#pragma once

#include <prim/seadEnum.h>

namespace eui {

SEAD_ENUM(Direction, Up, Down, Left, Right)

/// @return the angle between the X axis and a direction.
f32 GetRadAngleOfDirection(Direction direction);

}  // namespace eui
