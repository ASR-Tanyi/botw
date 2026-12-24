#include "Game/Actor/AI/aiInDemoSelect.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Event/evtUtil.h"
#include "KingSystem/Map/mapObject.h"

namespace uking::ai {

InDemoSelect::InDemoSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

InDemoSelect::~InDemoSelect() = default;

bool InDemoSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void InDemoSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (isDemoActive()) {
        mDemoRetDelayTimer.setRange(0, *mDemoRetDelayMax_s);
        mDemoRetDelayTimer.reset();
        if (isParticipatingInDemo()) {
            changeChild("デモ中", params);
            return;
        }
        if (*mOtherDemoNoRun_s) {
            changeChild("非参加デモ", params);
            return;
        }
    }
    changeChild("デモ終了", params);
}

void InDemoSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

inline bool InDemoSelect::isDemoActive() const {
    return ksys::evt::isActiveEvent(mDemoFile_s, mDemoEntryPoint_s);
}

inline bool InDemoSelect::isParticipatingInDemo() const {
    if (mActor->get1a0())
        return true;
    auto* object = mActor->getMapObject();
    return object && object->getFlags0().isOn(ksys::map::Object::Flag0::_20000);
}

void InDemoSelect::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (child->isFinished())
            setFinished();
        else
            setFailed();
        return;
    }

    if (!*mForceChangeDemo_s && !child->isChangeable())
        return;

    if (isCurrentChild("デモ中")) {
        if (isDemoActive()) {
            mDemoRetDelayTimer.reset();
            if (!isParticipatingInDemo() && *mOtherDemoNoRun_s)
                changeChild("非参加デモ");
            return;
        }
    } else if (isCurrentChild("非参加デモ")) {
        if (isDemoActive()) {
            mDemoRetDelayTimer.reset();
            if (isParticipatingInDemo())
                changeChild("デモ中");
            return;
        }
    } else {
        if (isDemoActive()) {
            mDemoRetDelayTimer.reset();
            if (isParticipatingInDemo() || !*mOtherDemoNoRun_s)
                changeChild("デモ中");
            else
                changeChild("非参加デモ");
        }
        return;
    }

    mDemoRetDelayTimer.update();
    if (mDemoRetDelayTimer.value < 0)
        changeChild("デモ終了");
}

void InDemoSelect::loadParams_() {
    getStaticParam(&mDemoRetDelayMax_s, "DemoRetDelayMax");
    getStaticParam(&mOtherDemoNoRun_s, "OtherDemoNoRun");
    getStaticParam(&mForceChangeDemo_s, "ForceChangeDemo");
    getStaticParam(&mDemoFile_s, "DemoFile");
    getStaticParam(&mDemoEntryPoint_s, "DemoEntryPoint");
}

}  // namespace uking::ai
