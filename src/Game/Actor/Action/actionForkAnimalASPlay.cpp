#include "Game/Actor/Action/actionForkAnimalASPlay.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ForkAnimalASPlay::ForkAnimalASPlay(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkAnimalASPlay::~ForkAnimalASPlay() = default;

bool ForkAnimalASPlay::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkAnimalASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* as_list = mActor->getASList();
    auto* controller = mActor->getCharacterController();
    auto* rideable = mActor->getRideableUnchecked();
    if (!as_list || !controller || !rideable) {
        setFailed();
        return;
    }

    const s32 frame = *mAllowChangeableFrame_s;
    if (frame >= 0) {
        mTimer.reset(frame + 0.5f);
        if (mTimer.value < 1.0f)
            mFlags.set(Flag::Changeable);
    } else {
        mTimer.reset(frame, 0.0f);
    }

    if (mASKeyName_s.isEmpty()) {
        setFailed();
        return;
    }

    if (*mIsIgnoreSameAS_s && as_list->getCurrentASName(0, 0) == mASKeyName_s)
        return;

    act::playASByName(&rideable->getASController(), mASKeyName_s);
}

void ForkAnimalASPlay::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkAnimalASPlay::updateChangeableTimer() {
    mTimer.update();
    if (mTimer.hasEnded(0.0f))
        mFlags.set(Flag::Changeable);
}

void ForkAnimalASPlay::updateAnimalGear() {
    auto* as_list = mActor->getASList();
    if (!as_list)
        return;

    const s32 gear = *mSelectNextGear_s;
    if (gear < 0)
        return;

    auto* rideable = mActor->getRideableUnchecked();
    if (!rideable)
        return;

    act::setAnimalGear(rideable, act::GearType(*mSelectNextGearType_s), act::Gear(gear));
    as_list->x_6(0.0f, 1, 0);
    as_list->x_6(0.0f, 2, 0);
}

void ForkAnimalASPlay::loadParams_() {
    getStaticParam(&mAllowChangeableFrame_s, "AllowChangeableFrame");
    getStaticParam(&mSelectNextGearType_s, "SelectNextGearType");
    getStaticParam(&mSelectNextGear_s, "SelectNextGear");
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mASKeyName_s, "ASKeyName");
}

void ForkAnimalASPlay::calc_() {
    auto* as_list = mActor->getASList();
    if (!as_list) {
        setFailed();
        return;
    }

    updateChangeableTimer();

    if (mASKeyName_s != as_list->getCurrentASName(0, 0) || !isFinishedAS(0, 0))
        return;

    updateAnimalGear();
    setFinished();
}

}  // namespace uking::action
