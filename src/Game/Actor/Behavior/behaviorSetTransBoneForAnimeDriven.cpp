#include "Game/Actor/Behavior/behaviorSetTransBoneForAnimeDriven.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

SetTransBoneForAnimeDriven::SetTransBoneForAnimeDriven(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

SetTransBoneForAnimeDriven::~SetTransBoneForAnimeDriven() = default;

bool SetTransBoneForAnimeDriven::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SetTransBoneForAnimeDriven::enter() {
    auto* actor = mActor;
    if (!actor->getModel())
        return;
    if (auto* as_list = actor->getASList())
        as_list->setTransBone(mTransBoneName_s);
}

void SetTransBoneForAnimeDriven::calc() {}

// FIXME: implement
void SetTransBoneForAnimeDriven::leave() {
    if (auto* as_list = mActor->getASList())
        as_list->resetTransBone();
}

void SetTransBoneForAnimeDriven::loadParams() {
    getStaticParam(&mTransBoneName_s, "TransBoneName");
}

}  // namespace uking::behavior
