#include "KingSystem/ActorSystem/Attention/actAttClient.h"
#include <cmath>
#include <gfx/seadCamera.h>
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorTemplate.h"
#include "KingSystem/Camera/CameraMgr.h"
#include "KingSystem/Quest/qstManager.h"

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

// NON_MATCHING: block order
void AttClient::initPriority() {
    if (!mClient || !mClient->client)
        return;

    const sead::SafeString& priority_str = mClient->client->getPriorityTypeParam();
    if (priority_str == AttPriorityType::text(AttPriorityType::Default)) {
        const char* default_priority = nullptr;
        if (ActorTemplate::instance()->getAttDefPriority(&default_priority,
                                                         mActor->getProfile().cstr())) {
            for (s32 i = AttPriorityType::Enemy; i < AttPriorityType::size(); ++i) {
                if (sead::SafeString(AttPriorityType::text(i)) == default_priority) {
                    mPriority = i;
                    return;
                }
            }
        }
        mPriority = AttPriorityType::Obj;
        return;
    }

    for (s32 i = AttPriorityType::Enemy; i < AttPriorityType::size(); ++i) {
        if (sead::SafeString(AttPriorityType::text(i)) == priority_str) {
            mPriority = i;
            return;
        }
    }
    mPriority = AttPriorityType::Obj;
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

sead::SizedEnum<AttActionCode, u32> AttClient::getActionCode() const {
    return mClient->client->getActionCode();
}

bool AttClient::check(Actor* player, const res::AttPlayerParam* player_param, bool x) const {
    if (getAttType() == AttType::NameBalloon)
        return false;

    if (getAttType() == AttType::Appeal)
        return isNearCamera();

    const ActorLinkConstDataAccess accessor{player};
    return mClient->client->check(mActor, accessor, mCheckMtx, mActorScale, player_param, x,
                                  false) == res::AttClient::CheckSuccess;
}

f32 AttClient::calcMaxRange() const {
    if (getAttType() == AttType::Appeal)
        return 40.0f;

    if (!mClient || !mClient->client || !mActor)
        return -1.0f;

    ActorLinkConstDataAccess player;
    return mClient->client->calcMaxRange(player, mActor->getScale());
}

bool AttClient::check(const CheckArg* arg) const {
    if (arg) {
        const ActorLinkConstDataAccess player{arg->actor};
        return mClient->client->check(mActor, player, mCheckMtx, mActorScale, arg->player_param,
                                      arg->_10, arg->_11) == res::AttClient::CheckSuccess;
    }

    if (!mClient || !mClient->client)
        return false;

    auto* attention = Attention::instance();
    if (!attention)
        return false;

    ActorLinkConstDataAccess player;
    attention->acquirePlayer(&player);
    if (!player.hasProc())
        return false;

    if (mClient->client->check(mActor, player, mCheckMtx, mActorScale, nullptr,
                               attention->isActive(this),
                               attention->isLockOnTarget(this)) != res::AttClient::CheckSuccess) {
        return false;
    }

    auto* quest_mgr = qst::Manager::instance();
    if (!quest_mgr)
        return false;
    if (quest_mgr->sub_7100FD76B0() && _62 && !quest_mgr->isQuestActor(mActor))
        return false;
    return true;
}

f32 AttClient::calcScore(ActorLinkConstDataAccess& player) const {
    if (!mClient || !mClient->client || !mActor)
        return -1.0f;

    const auto diff = mActor->getPreviousPos() - player.getPreviousPos();
    const f32 distance_score = std::exp2(-diff.length());

    sead::Vector3f front;
    player.getActorMtx().getBase(front, 2);
    if (front.x == 0.0f && front.z == 0.0f) {
        const f32 y = front.y;
        player.getActorMtx().getBase(front, 1);
        if (y > 0.0f)
            front.negate();
    }
    front.y = 0.0f;

    const sead::Vector3f dir{diff.x, 0.0f, diff.z};
    const f32 dot = dir.dot(front);
    sead::Vector3f cross;
    cross.setCross(front, dir);
    const f32 angle = std::atan2(cross.length(), dot);
    const f32 angle_score = (std::cos(angle) + 1.0f) * 0.5f;
    const f32 score = distance_score * (angle_score * 0.9f + 0.1f);
    return mScoreMin + (mScoreMax - mScoreMin) * score;
}

void AttClient::setAppealCallback(sead::IDelegate1<Actor*>* callback) {
    mAppealCallback = callback;
}

}  // namespace ksys::act
