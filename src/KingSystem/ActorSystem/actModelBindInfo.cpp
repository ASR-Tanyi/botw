#include "KingSystem/ActorSystem/actModelBindInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace ksys::act {

ModelBindInfo::ModelBindInfo() = default;

bool ModelBindInfo::m5() {
    return false;
}

void ModelBindInfo::m9(Actor* actor) {
    auto* bound_actor = getActor(actor);
    if (!bound_actor)
        return;

    if (bound_actor->getPhysics() && actor->getPhysics())
        actor->getPhysics()->sub_7100FB9BAC(bound_actor->getPhysics());
}

}  // namespace ksys::act
