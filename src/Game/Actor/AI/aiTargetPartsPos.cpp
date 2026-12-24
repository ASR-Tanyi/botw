#include "Game/Actor/AI/aiTargetPartsPos.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::ai {

TargetPartsPos::TargetPartsPos(const InitArg& arg) : TargetActorPos(arg) {}

TargetPartsPos::~TargetPartsPos() = default;

bool TargetPartsPos::init_(sead::Heap* heap) {
    return TargetActorPos::init_(heap);
}

void TargetPartsPos::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetActorPos::enter_(params);
}

void TargetPartsPos::calc_() {
    TargetActorPos::calc_();
}

void TargetPartsPos::leave_() {
    TargetActorPos::leave_();
}

void TargetPartsPos::getTargetPos(sead::Vector3f* pos) {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy)
        return;

    auto& link = enemy->getPartLink(mPartsName_s);
    if (link.hasProcInCalcState()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&link, &accessor);
        accessor.getActorMtx().getTranslation(*pos);
    }
}

void TargetPartsPos::loadParams_() {
    TargetActorPos::loadParams_();
    getStaticParam(&mPartsName_s, "PartsName");
}

}  // namespace uking::ai
