#include "KingSystem/ActorSystem/actModelBindInfo.h"

namespace ksys::act {

ModelBindInfo::ModelBindInfo() = default;

bool ModelBindInfo::updateAfterWorldMatrix(Actor* actor) {
    return false;
}

}  // namespace ksys::act
