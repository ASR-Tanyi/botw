#include "KingSystem/ActorSystem/actActorBind.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace ksys::act {

ActorBind::ActorBind() = default;

gsys::Model* ActorBind::getModel(BaseProc* other_proc) {
    auto* actor = getActor(other_proc);
    if (!actor)
        return nullptr;
    return actor->getModel();
}

}  // namespace ksys::act
