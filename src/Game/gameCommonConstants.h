#pragma once

#include <gfx/seadColor.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>

namespace uking {

// These constants are part of many translation units (see the static initializer of
// actPlayerBase.cpp for example) even if they are not used there. That matters because they are
// merged with the other static variables of the file.
// FIXME: figure out the actual names and which header they come from.

const sead::Vector3f cInvalidPosMaybe{sead::Mathf::maxNumber(), sead::Mathf::maxNumber(),
                                      sead::Mathf::maxNumber()};

const sead::Color4f cBlack{0, 0, 0, 1};
const sead::Color4f cBlackTranslucent{0, 0, 0, 0.5};
const sead::Color4f cGray{0.5, 0.5, 0.5, 1};
const sead::Color4f cGrayTranslucent{0.5, 0.5, 0.5, 0.5};
const sead::Color4f cWhite{1, 1, 1, 1};
const sead::Color4f cWhiteTranslucent{1, 1, 1, 0.5};
const sead::Color4f cRed{1, 0, 0, 1};
const sead::Color4f cRedTranslucent{1, 0, 0, 0.5};
const sead::Color4f cGreen{0, 1, 0, 1};
const sead::Color4f cGreenTranslucent{0, 1, 0, 0.5};
const sead::Color4f cBlue{0, 0, 1, 1};
const sead::Color4f cBlueTranslucent{0, 0, 1, 0.5};
const sead::Color4f cYellow{1, 1, 0, 1};
const sead::Color4f cYellowTranslucent{1, 1, 0, 0.5};
const sead::Color4f cMagenta{1, 0, 1, 1};
const sead::Color4f cMagentaTranslucent{1, 0, 1, 0.5};
const sead::Color4f cCyan{0, 1, 1, 1};
const sead::Color4f cCyanTranslucent{0, 1, 1, 0.5};
const sead::Color4f cTransparent{0, 0, 0, 0};

}  // namespace uking
