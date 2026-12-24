#include "Game/Actor/Action/actionDemoApplyDamageBase.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

DemoApplyDamageBase::DemoApplyDamageBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DemoApplyDamageBase::~DemoApplyDamageBase() = default;

bool DemoApplyDamageBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool DemoApplyDamageBase::oneShot_() {
    const s32* current_life = mActor->getLife();
    s32 life = current_life ? *current_life : 1;
    life = life > *mValue_d ? life - *mValue_d : 0;
    *mActor->getLife() = life;
    return true;
}

void DemoApplyDamageBase::loadParams_() {
    getDynamicParam(&mValue_d, "Value");
}

}  // namespace uking::action
