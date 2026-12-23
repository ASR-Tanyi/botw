#include "Game/Actor/Action/actionSetGetFlag.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::action {

SetGetFlag::SetGetFlag(const InitArg& arg) : SetFlag(arg) {}

SetGetFlag::~SetGetFlag() = default;

bool SetGetFlag::oneShot_() {
    return ksys::act::hasOneTagAtLeast(mActor, act::getCanGetItemTags()) && SetFlag::oneShot_();
}

bool SetGetFlag::init_(sead::Heap* heap) {
    return SetFlag::init_(heap);
}

void SetGetFlag::loadParams_() {
    SetFlag::loadParams_();
}

void SetGetFlag::makeFlagName() {
    sead::FixedSafeString<64> name;
    if (!ksys::act::getSameGroupActorName(&name, mActor->getName()))
        name = mActor->getName();
    mFlagName.format("IsGet_%s", name.cstr());
}

}  // namespace uking::action
