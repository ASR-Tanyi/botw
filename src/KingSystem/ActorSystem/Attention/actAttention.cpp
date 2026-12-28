#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/ActorSystem/Attention/actAttClient.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcAccessor.h"
#include "KingSystem/ActorSystem/actPlayerLink.h"

namespace ksys::act {

SEAD_SINGLETON_DISPOSER_IMPL(Attention)

Attention::~Attention() = default;

bool Attention::hasLockOnTarget() const {
    return getLockOnClient() != nullptr;
}

bool Attention::getLockOnTarget(BaseProcLink* link) const {
    auto* client = getLockOnClient();
    if (!client)
        return false;

    auto* actor = client->getActor();
    if (!actor)
        return false;

    link->acquire(actor, false);
    return true;
}

bool Attention::getLockOnTarget(BaseProcAccessor* accessor) const {
    if (!accessor)
        return false;

    auto* client = getLockOnClient();
    if (!client)
        return false;

    auto* actor = client->getActor();
    if (!actor)
        return false;

    accessor->acquire(actor);
    return true;
}

bool Attention::getLockOnTargetFlags(u32* flags) const {
    if (!flags)
        return false;

    auto* client = getLockOnClient();
    if (!client)
        return false;

    *flags = client->getPrevFlags();
    return true;
}

inline s32 Attention::getClientIdx(const AttClient* client) const {
    if (!client)
        return -1;
    return mClients[int(client->getAttType())].indexOf(client);
}

bool Attention::isActive(const AttClient* client) const {
    return getClientIdx(client) != -1;
}

bool Attention::hasNoClients(AttType type) const {
    return mClients[int(type)].isEmpty();
}

bool Attention::getTarget(AttType type, s32 idx, BaseProcLink* link) const {
    if (idx < 0)
        return false;

    auto& clients = mClients[int(type)];
    if (idx >= clients.size())
        return false;

    auto* client = clients[idx];
    if (!client)
        return false;

    auto* actor = client->getActor();
    if (!actor)
        return false;

    link->acquire(actor, false);
    return true;
}

bool Attention::getTarget(AttType type, s32 idx, BaseProcAccessor* accessor) const {
    if (idx < 0 || !accessor)
        return false;

    auto& clients = mClients[int(type)];
    if (idx >= clients.size())
        return false;

    auto* client = clients[idx];
    if (!client)
        return false;

    auto* actor = client->getActor();
    if (!actor)
        return false;

    accessor->acquire(actor);
    return true;
}

sead::SizedEnum<AttActionCode, u32> Attention::getTargetActionCode(AttType type, s32 idx) const {
    return mClients[int(type)][idx]->getActionCode();
}

s32 Attention::getNumClients(AttType type) const {
    return mClients[int(type)].size();
}

void Attention::setPlayerLink(PlayerLink* link) {
    mPlayerLink = link;
}

void Attention::acquirePlayer(BaseProcAccessor* accessor) const {
    if (mPlayerLink)
        mPlayerLink->acquireAccessor(accessor);
    else
        accessor->acquire(nullptr);
}

void Attention::setFlags1_1() {
    mFlags1.set(1);
}

// NON_MATCHING: the original does a tail call to BaseProcLink::operator=
void Attention::set_d98(const BaseProcLink& link) {
    if (link.hasProc()) {
        mFlags1.set(4);
        _d98[0] = link;
    }
}

void Attention::set_c4c(s32 value) {
    if (u32(value) > 1)
        return;
    _c4c = value;
}

sead::SizedEnum<AttActionCode, u32> Attention::getActionCode() const {
    auto* client = findActionClient(false, AttActionCode::None);
    if (!client)
        return AttActionCode::Dummy;
    return client->getActionCode();
}

void Attention::requestAction(void* user_data) {
    mFlags2.reset(0xc);
    mFlags2.set(4);
    mRequestUserData = user_data;
}

void Attention::requestAction(AttActionCode code, void* user_data) {
    mFlags2.reset(0xc);
    mFlags2.set(8);
    mRequestedActionCode = code;
    mRequestUserData = user_data;
}

bool Attention::hasActionTarget() const {
    auto* client = findActionClient(false, AttActionCode::None);
    return client && client->getActor();
}

bool Attention::getActionTarget(BaseProcLink* link) const {
    auto* client = findActionClient(false, AttActionCode::None);
    if (!client)
        return false;

    auto* actor = client->getActor();
    if (!actor)
        return false;

    link->acquire(actor, false);
    return true;
}

bool Attention::getActionTarget(BaseProcAccessor* accessor) const {
    if (!accessor)
        return false;

    auto* client = findActionClient(false, AttActionCode::None);
    if (!client)
        return false;

    auto* actor = client->getActor();
    if (!actor)
        return false;

    accessor->acquire(actor);
    return true;
}

void Attention::removeClient(AttClient* client) {
    if (!client)
        return;

    removeFromPendingClients(client);
    sub_7100D74FEC(client);
    sub_7100D750E0(client);
    sub_7100D751D4(client);
}

void Attention::removeFromPendingClients(AttClient* client) {
    const auto type = client->getAttType();
    u32 removed_cores = 0;
    for (s32 core = 0; core < NumCores; ++core) {
        auto& clients = mPendingClients[core][int(type)];
        s32 idx;
        while ((idx = clients.indexOf(client)) != -1) {
            const u32 core_mask = 1 << core;
            if (removed_cores != 0) {
                sead::FormatFixedSafeString<128> message("今のコア  [%08X]\n削除済コア[%08X]\n",
                                                         core_mask, removed_cores);
            }
            clients.erase(idx);
            removed_cores |= core_mask;
        }
    }
}

void Attention::sub_7100D74FEC(AttClient* client) {
    for (auto& clients : _a28) {
        const s32 idx = clients.indexOf(client);
        if (idx != -1)
            clients.erase(idx);
    }
}

void Attention::sub_7100D750E0(AttClient* client) {
    for (auto& clients : _b18) {
        const s32 idx = clients.indexOf(client);
        if (idx != -1)
            clients.erase(idx);
    }
}

bool Attention::sub_7100D753B0() const {
    if (!mFlags2.isOn(2) && !mFlags1.isOn(8))
        return false;
    return mLockOnState == 0;
}

bool Attention::isLockOnTarget(const AttClient* client) const {
    return client && getLockOnClient() == client;
}

f32 Attention::get_c30() const {
    return _c30;
}

f32 Attention::get_c34() const {
    return _c34;
}

f32 Attention::get_c38() const {
    return _c38;
}

f32 Attention::get_c3c() const {
    return _c3c;
}

bool Attention::checkFlags1_2() const {
    return mFlags1.isOn(2);
}

void Attention::getScoreRange(f32* min, f32* max) {
    if (min)
        *min = 0.0f;
    if (max)
        *max = 0.65f;
}

void Attention::init() {
    for (auto& core_clients : mPendingClients) {
        for (auto& clients : core_clients)
            clients.clear();
    }
    for (auto& clients : mClients)
        clients.clear();
    for (auto& clients : _a28)
        clients.clear();
    for (auto& clients : _b18)
        clients.clear();

    _c08 = nullptr;
    _c40 = 0;
    _c44 = 0;
    mLockOnState = 0;
    mFlags1.makeAllZero();
}

void Attention::setSomeFn(void* fn) {
    mSomeFn = fn;
}

void Attention::setPauseState(bool paused) {
    mFlags2.change(1, paused);
}

void Attention::setController(sead::Controller* controller) {
    mController = controller;
}

}  // namespace ksys::act
