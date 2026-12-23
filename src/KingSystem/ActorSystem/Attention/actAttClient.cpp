#include "KingSystem/ActorSystem/Attention/actAttClient.h"
#include <gfx/seadCamera.h>
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Camera/CameraMgr.h"

namespace ksys::act {

static f32 getAppealInterval() {
    auto* attention = Attention::instance();
    return attention ? attention->getRandomAppealInterval() : 30.0f;
}

// NON_MATCHING: order of the member initialization stores
AttClient::AttClient() {
    mAppealTimer = getAppealInterval();
}

AttClient::~AttClient() {
    mCheckMtx.freeBuffer();
}

const sead::SafeString& AttClient::getName() const {
    return mClient->name.ref();
}

bool AttClient::isSystemClient() const {
    return mClient && mClient->name.ref().startsWith("SystemOn");
}

bool AttClient::isInitialized() const {
    return mActor && mClient;
}

void AttClient::resetEnabled() {
    if (mClient)
        mEnabled = mClient->is_valid.ref();
}

void AttClient::updateCheckMtx() {
    if (!Attention::instance() || !mActor)
        return;

    mActorScale = mActor->getScale();
    mClient->client->calcCheckMtx(mActor, &mCheckMtx);
}

inline bool AttClient::isNearCamera() const {
    auto* camera_mgr = CameraMgr::instance();
    if (!camera_mgr)
        return false;

    auto* camera = camera_mgr->getLookAtCamera();
    if (!camera || !mActor)
        return false;

    const auto diff = camera->getPos() - mActor->getMtx().getTranslation();
    return diff.squaredLength() < sead::Mathf::square(30.0f);
}

void AttClient::calc() {
    mPrevFlags = mFlags;

    bool active;
    if (!isEnabled() || getAttType() == AttType::NameBalloon)
        active = false;
    else if (getAttType() == AttType::Appeal)
        active = isNearCamera();
    else
        active = check(nullptr);

    if (getAttType() == AttType::NameBalloon)
        return;

    if (getAttType() == AttType::Appeal) {
        updateAppeal(active);
        return;
    }

    if (!active)
        return;

    if (auto* attention = Attention::instance()) {
        ActorLinkConstDataAccess player;
        attention->acquirePlayer(&player);
        mScore = calcScore(player);
        attention->addClient(this);
    }
}

void AttClient::remove() {
    if (auto* attention = Attention::instance()) {
        attention->removeClient(this);
        mRemoved = true;
    }
}

void AttClient::setActionCallback(sead::IDelegate* callback) {
    mActionCallback = callback;
}

bool AttClient::hasActionCallback() const {
    return mActionCallback != nullptr;
}

void AttClient::invokeActionCallback() {
    if (mActionCallback)
        mActionCallback->invoke();
}

void AttClient::enable() {
    mEnabled = true;
}

void AttClient::disable() {
    mEnabled = false;
}

void AttClient::setEnabled(bool enabled) {
    mEnabled = enabled;
}

bool AttClient::isEnabled() const {
    switch (mForceState) {
    case ForceState::None:
        return mEnabled;
    case ForceState::Enabled:
        return true;
    default:
        return false;
    }
}

void AttClient::setForceState(ForceState state) {
    if (state > ForceState::Disabled)
        return;
    mForceState = state;
}

bool AttClient::isSystemClientFor(const sead::SafeString& name) const {
    if (!mClient)
        return false;
    return sead::FormatFixedSafeString<64>("%s%s", "SystemOn", name.cstr()) == mClient->name.ref();
}

u32 AttClient::getPrevFlags() const {
    return mPrevFlags.getDirect();
}

void AttClient::setFlags(u32 flags) {
    mFlags.set(flags);
}

void AttClient::resetFlags(u32 flags) {
    mFlags.reset(flags);
}

bool AttClient::checkPrevFlags(u32 flags) const {
    return mPrevFlags.isOn(flags);
}

Actor* AttClient::getActor() const {
    return mActor;
}

AttType AttClient::getAttType() const {
    return mClient->client->getAttType();
}

AttActionCode AttClient::getActionCode() const {
    return mClient->client->getActionCode();
}

bool AttClient::check(Actor* player, const res::AttPlayerParam* player_param, bool x) const {
    if (getAttType() == AttType::NameBalloon)
        return false;

    if (getAttType() == AttType::Appeal)
        return isNearCamera();

    const ActorLinkConstDataAccess accessor{player};
    return mClient->client->check(mActor, accessor, mCheckMtx, mActorScale, player_param, x,
                                  false) == -1;
}

f32 AttClient::calcMaxRange() const {
    if (getAttType() == AttType::Appeal)
        return 40.0f;

    if (!mClient || !mClient->client || !mActor)
        return -1.0f;

    ActorLinkConstDataAccess player;
    return mClient->client->calcMaxRange(player, mActor->getScale());
}

void AttClient::setAppealCallback(sead::IDelegate* callback) {
    mAppealCallback = callback;
}

}  // namespace ksys::act
