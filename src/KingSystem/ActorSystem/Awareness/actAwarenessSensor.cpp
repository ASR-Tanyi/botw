#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"

namespace ksys::act {

DetectedAwarenessSource* DetectedAwarenessSources::get(s32 index) const {
    return at(index);
}

}  // namespace ksys::act
