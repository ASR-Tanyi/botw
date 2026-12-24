#include "Game/Actor/actCameraUtil.h"
#include <cmath>

namespace uking::act {

f32 calcFovxFromFovy(f32 fovy, f32 aspect) {
    return std::atan2(std::tan(fovy * 0.5f) * aspect, 1.0f) * 2.0f;
}

}  // namespace uking::act
