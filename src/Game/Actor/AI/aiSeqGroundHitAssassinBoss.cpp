#include "Game/Actor/AI/aiSeqGroundHitAssassinBoss.h"

namespace uking::ai {

SeqGroundHitAssassinBoss::SeqGroundHitAssassinBoss(const InitArg& arg) : SeqGroundHit(arg) {}

SeqGroundHitAssassinBoss::~SeqGroundHitAssassinBoss() = default;

bool SeqGroundHitAssassinBoss::init_(sead::Heap* heap) {
    return SeqGroundHit::init_(heap);
}

void SeqGroundHitAssassinBoss::enter_(ksys::act::ai::InlineParamPack* params) {
    SeqGroundHit::enter_(params);
    mCount = 0;
}

void SeqGroundHitAssassinBoss::leave_() {
    SeqGroundHit::leave_();
}

void SeqGroundHitAssassinBoss::calc_() {
    if (mCount >= 3)
        SeqGroundHit::calc_();
    else
        ++mCount;
}

void SeqGroundHitAssassinBoss::loadParams_() {
    SeqGroundHit::loadParams_();
}

}  // namespace uking::ai
