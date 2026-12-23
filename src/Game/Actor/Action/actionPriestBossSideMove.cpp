#include "Game/Actor/Action/actionPriestBossSideMove.h"
#include <random/seadGlobalRandom.h>
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

PriestBossSideMove::PriestBossSideMove(const InitArg& arg) : MoveBase(arg) {}

PriestBossSideMove::~PriestBossSideMove() = default;

bool PriestBossSideMove::init_(sead::Heap* heap) {
    return MoveBase::init_(heap);
}

// NON_MATCHING: _100 is reloaded after the ASName check in the original
void PriestBossSideMove::enter_(ksys::act::ai::InlineParamPack* params) {
    MoveBase::enter_(params);
    if (*mRotDir_s == 1)
        _100 = sead::GlobalRandom::instance()->getBool() ? 0 : 2;
    else
        _100 = *mRotDir_s;

    if (mASName_s.isEmpty())
        return;

    mActor->getASList()->x_6((_100 - 1) * 90.0f, 9, 0);
    playAS(mASName_s.cstr(), *mIsIgnoreSame_s, 0, 0, -1.0f);
}

void PriestBossSideMove::leave_() {
    MoveBase::leave_();
}

void PriestBossSideMove::loadParams_() {
    MoveBase::loadParams_();
    getStaticParam(&mRotDir_s, "RotDir");
    getStaticParam(&mIsIgnoreSame_s, "IsIgnoreSame");
    getStaticParam(&mASName_s, "ASName");
}

void PriestBossSideMove::calc_() {
    MoveBase::calc_();
}

void PriestBossSideMove::getMoveDir(sead::Vector3f* dir) {
    if (!dir)
        return;

    mActor->getMtx().getBase(*dir, 0);
    dir->y = 0;
    dir->normalize();
    if (_100 == 0)
        dir->negate();
}

}  // namespace uking::action
