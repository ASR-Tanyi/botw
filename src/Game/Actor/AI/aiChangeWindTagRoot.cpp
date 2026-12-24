#include "Game/Actor/AI/aiChangeWindTagRoot.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

ChangeWindTagRoot::ChangeWindTagRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ChangeWindTagRoot::~ChangeWindTagRoot() = default;

bool ChangeWindTagRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ChangeWindTagRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->m107();
}

void ChangeWindTagRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ChangeWindTagRoot::loadParams_() {
    getMapUnitParam(&mDirection_m, "Direction");
    getMapUnitParam(&mWindSpeed_m, "WindSpeed");
}

}  // namespace uking::ai
