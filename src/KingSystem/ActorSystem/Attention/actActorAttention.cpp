#include "KingSystem/ActorSystem/Attention/actActorAttention.h"
#include <gsys/gsysModel.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Resource/Actor/resResourceAttClient.h"

namespace ksys::act {

ActorAttention::~ActorAttention() {
    mClients.freeBuffer();
}

s32 ActorAttention::getNumClients() const {
    return mClients.size();
}

template <typename T>
static s32 findClientIdx(const T& clients, const sead::SafeString& name) {
    for (auto it = clients.begin(), end = clients.end(); it != end; ++it) {
        if (name == it->getName())
            return it.getIndex();
    }
    return -1;
}

const AttClient* ActorAttention::getClientByName(const sead::SafeString& name) const {
    const s32 idx = findClientIdx(mClients, name);
    return idx == -1 ? nullptr : mClients.get(idx);
}

AttClient* ActorAttention::getClientByName(const sead::SafeString& name) {
    const s32 idx = findClientIdx(mClients, name);
    return idx == -1 ? nullptr : mClients.get(idx);
}

const AttClient* ActorAttention::getClient(s32 idx) const {
    return mClients.get(idx);
}

AttClient* ActorAttention::getClient(s32 idx) {
    return mClients.get(idx);
}

void ActorAttention::calcAttPos(sead::Vector3f* pos) const {
    if (mRes)
        mRes->calcAttPos(pos, mActor, mBoneAccessKey.getKey());
}

bool ActorAttention::isClientEnabled(const sead::SafeString& name) const {
    auto* client = getClientByName(name);
    return client && client->isEnabled();
}

bool ActorAttention::enableClient(const sead::SafeString& name) {
    auto* client = getClientByName(name);
    if (!client)
        return false;
    client->enable();
    return true;
}

bool ActorAttention::disableClient(const sead::SafeString& name) {
    auto* client = getClientByName(name);
    if (!client)
        return false;
    client->disable();
    return true;
}

void ActorAttention::enableAllClients() {
    for (auto& client : mClients)
        client.enable();
}

void ActorAttention::disableAllClients() {
    for (auto& client : mClients)
        client.disable();
}

void ActorAttention::updateCheckMtx() {
    for (auto& client : mClients)
        client.updateCheckMtx();
}

void ActorAttention::calc() {
    for (auto& client : mClients)
        client.calc();
}

void ActorAttention::removeAllClients() {
    for (auto& client : mClients)
        client.remove();
}

void ActorAttention::resetAllClients() {
    for (auto& client : mClients)
        client.resetEnabled();
}

void ActorAttention::nullsub_3794() {}

}  // namespace ksys::act
