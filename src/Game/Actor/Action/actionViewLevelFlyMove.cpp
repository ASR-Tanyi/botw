#include "Game/Actor/Action/actionViewLevelFlyMove.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ViewLevelFlyMove::ViewLevelFlyMove(const InitArg& arg) : WizzrobeVisibleWalk(arg) {}

ViewLevelFlyMove::~ViewLevelFlyMove() = default;

bool ViewLevelFlyMove::init_(sead::Heap* heap) {
    return WizzrobeVisibleWalk::init_(heap);
}

void ViewLevelFlyMove::enter_(ksys::act::ai::InlineParamPack* params) {
    WizzrobeVisibleWalk::enter_(params);
}

void ViewLevelFlyMove::leave_() {
    WizzrobeVisibleWalk::leave_();
}

void ViewLevelFlyMove::loadParams_() {
    WizzrobeVisibleWalk::loadParams_();
    getDynamicParam(&mAttPos_d, "AttPos");
}

void ViewLevelFlyMove::calc_() {
    WizzrobeVisibleWalk::calc_();
}

void ViewLevelFlyMove::getLookDir(sead::Vector3f* dir) const {
    const sead::Vector3f& target_pos = *mAttPos_d;
    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    dir->set(target_pos.x - pos.x, 0, target_pos.z - pos.z);
}

}  // namespace uking::action
