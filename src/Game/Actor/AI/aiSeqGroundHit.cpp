#include "Game/Actor/AI/aiSeqGroundHit.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actSensorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

SeqGroundHit::SeqGroundHit(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SeqGroundHit::~SeqGroundHit() = default;

bool SeqGroundHit::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SeqGroundHit::enter_(ksys::act::ai::InlineParamPack* params) {
    changeChild("空中", params);
}

void SeqGroundHit::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SeqGroundHit::calc_() {
    if (!isCurrentChild("空中"))
        return;

    auto* child = getCurrentChild();
    if (*mIsCheckChangeable_s && !child->isChangeable())
        return;

    if (isGroundHit() || child->isFinished() || child->isFailed())
        changeChild("地上");
}

// NON_MATCHING: the original does not merge the return values
bool SeqGroundHit::isGroundHit() {
    auto* actor = mActor;
    switch (*mCheckType_s) {
    case 0:
        return act::isBgGroundHit(actor, false);
    case 1:
        if (act::hasBodyHitsForActor(actor, true) || act::isBgGroundHit(actor, true) ||
            act::hasSteepContact(actor, true) || actor->get68f()) {
            return true;
        }
        break;
    case 2:
        return actor->get68f();
    case 3:
        if (act::isBgGroundHit(actor, true) || act::hasSteepContact(actor, true) ||
            actor->get68f()) {
            return true;
        }
        break;
    case 4:
        if (act::isBgGroundHit(actor, true) || act::hasSteepContact(actor, true))
            return true;
        break;
    }
    return false;
}

void SeqGroundHit::loadParams_() {
    getStaticParam(&mCheckType_s, "CheckType");
    getStaticParam(&mIsCheckChangeable_s, "IsCheckChangeable");
    getStaticParam(&mIsNoHitEnd_s, "IsNoHitEnd");
}

}  // namespace uking::ai
