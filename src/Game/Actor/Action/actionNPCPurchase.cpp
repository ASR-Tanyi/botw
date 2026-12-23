#include "Game/Actor/Action/actionNPCPurchase.h"
#include "Game/Actor/actActorUtil.h"

namespace uking::action {

NPCPurchase::NPCPurchase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCPurchase::~NPCPurchase() = default;

bool NPCPurchase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void NPCPurchase::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void NPCPurchase::leave_() {
    ksys::act::ai::Action::leave_();
}

void NPCPurchase::calc_() {
    act::dampHorizontalLinearVelocity(mActor, -sead::Vector3f::ey, 0);
    act::reduceAngularVelocityByRatio(mActor, 0);
    setFailed();
}

}  // namespace uking::action
