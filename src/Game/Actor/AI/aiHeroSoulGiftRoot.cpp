#include "Game/Actor/AI/aiHeroSoulGiftRoot.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

HeroSoulGiftRoot::HeroSoulGiftRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

HeroSoulGiftRoot::~HeroSoulGiftRoot() = default;

bool HeroSoulGiftRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void HeroSoulGiftRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    mIsExitRequested = false;
    mInitMtx = actor->getMtx();
    if (auto* x = actor->get598())
        x->_26.set(1);

    sead::Matrix34f mtx;
    if (calcMtx(&mtx))
        mActor->setMtx(mtx, false, true);

    if (canActivate())
        changeChild("発動");
    else
        changeChild("待機");
}

void HeroSoulGiftRoot::calc_() {
    {
        sead::Matrix34f mtx;
        if (calcMtx(&mtx))
            mActor->setMtx(mtx, false, true);
    }

    if (mIsExitRequested) {
        changeToExit();
        return;
    }

    auto* child = getCurrentChild();
    if (isCurrentChild("待機") && canActivate()) {
        changeChild("発動");
        return;
    }

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("発動"))
            sleepOrChangeToExit();
        else if (isCurrentChild("退場"))
            setFinished();
    }
}

void HeroSoulGiftRoot::sleepOrChangeToExit() {
    if (!mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::_20)) {
        changeChild("退場");
    } else {
        mActor->sleep(ksys::act::BaseProc::SleepWakeReason(0));
    }
}

void HeroSoulGiftRoot::leave_() {
    if (auto* x = mActor->get598())
        x->_26.reset(1);
}

void HeroSoulGiftRoot::loadParams_() {
    getStaticParam(&mUseInitMtxForBasePos_s, "UseInitMtxForBasePos");
    getStaticParam(&mUseInitMtxForBaseRot_s, "UseInitMtxForBaseRot");
    getStaticParam(&mPosOffset_s, "PosOffset");
    getStaticParam(&mRotOffset_s, "RotOffset");
}

void HeroSoulGiftRoot::storePlayerMtx() {
    ksys::act::ActorLinkConstDataAccess player;
    act::PlayerInfo::acquirePlayer(&player);
    if (player.hasProc())
        mInitMtx = player.getActorMtx();
}

bool HeroSoulGiftRoot::calcBaseMtx(sead::Matrix34f* mtx) const {
    if (*mUseInitMtxForBasePos_s && *mUseInitMtxForBaseRot_s) {
        *mtx = mInitMtx;
        return true;
    }

    if (mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::_200)) {
        *mtx = sead::Matrix34f::ident;
        return true;
    }

    ksys::act::ActorLinkConstDataAccess player;
    act::PlayerInfo::acquirePlayer(&player);
    if (!player.hasProc())
        return false;

    if (*mUseInitMtxForBasePos_s) {
        const sead::Vector3f pos = mInitMtx.getTranslation();
        *mtx = player.getActorMtx();
        mtx->setTranslation(pos);
    } else if (*mUseInitMtxForBaseRot_s) {
        const sead::Vector3f pos = player.getActorMtx().getTranslation();
        *mtx = mInitMtx;
        mtx->setTranslation(pos);
    } else {
        *mtx = player.getActorMtx();
    }
    return true;
}

// NON_MATCHING: the rotation is combined with the base matrix in a different way
bool HeroSoulGiftRoot::calcMtx(sead::Matrix34f* mtx) const {
    sead::Matrix34f base_mtx;
    if (!calcBaseMtx(&base_mtx))
        return false;

    sead::Vector3f pos;
    pos.setMul(base_mtx, *mPosOffset_s);
    sead::Matrix34f rot;
    rot.makeR(*mRotOffset_s);
    base_mtx.setMul(base_mtx, rot);
    base_mtx.setTranslation(pos);
    *mtx = base_mtx;
    return true;
}

void HeroSoulGiftRoot::changeToExit() {
    mIsExitRequested = false;
    if (!isCurrentChild("退場"))
        sleepOrChangeToExit();
}

bool HeroSoulGiftRoot::handleMessage_(const ksys::Message* message) {
    if (message->getType() == ksys::MessageType(0x8000036)) {
        mIsExitRequested = true;
        return true;
    }
    return false;
}

}  // namespace uking::ai
