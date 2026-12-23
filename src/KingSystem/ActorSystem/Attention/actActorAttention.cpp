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

KSYS_ALWAYS_INLINE inline bool ActorAttention::init(const res::AttClientList* res,
                                                    const CreateArg& arg) {
    mRes = res;
    mActor = arg.actor;

    const s32 num_clients = res->getClients().size();
    if (num_clients > 0) {
        mClients.tryAllocBuffer(num_clients, arg.heap);
        if (!mClients.isBufferReady())
            return false;

        for (auto it = mClients.begin(), end = mClients.end(); it != end; ++it) {
            if (!it->init(arg.actor, &res->getClients()[it.getIndex()], arg.heap))
                return false;
        }
    }

    if (mRes && mActor && mRes->isForceEdit()) {
        const sead::SafeString& node = mRes->getAttPos().node.ref();
        if (!node.isEmpty() && mActor->getModel())
            mBoneAccessKey.search(mActor->getModel(), node);
    }
    return true;
}

// NON_MATCHING: order of two additions, and one extra null check when the allocation fails
ActorAttention* ActorAttention::make(const CreateArg& arg) {
    if (!arg.actor || !arg.param || !arg.heap)
        return nullptr;

    auto* res = arg.param->getRes().mAttClientList;
    if (!res)
        return nullptr;

    auto* attention = new (arg.heap) ActorAttention;
    if (!attention)
        return nullptr;

    if (!attention->init(res, arg)) {
        delete attention;
        return nullptr;
    }

    attention->updateMaxRange();
    return attention;
}

void ActorAttention::updateMaxRange() {
    f32 max_range = -1.0f;
    for (auto& client : mClients)
        max_range = sead::Mathf::max(max_range, client.calcMaxRange());

    f32 body_radius = 0.0f;
    if (mActor) {
        if (auto* body = mActor->getPhysicsMainBody()) {
            sead::BoundBox3f aabb{sead::Vector3f::zero, sead::Vector3f::ones};
            body->getAabbInLocal(&aabb);
            const sead::Vector3f min{sead::Mathf::abs(aabb.getMin().x),
                                     sead::Mathf::abs(aabb.getMin().y),
                                     sead::Mathf::abs(aabb.getMin().z)};
            const sead::Vector3f max{sead::Mathf::abs(aabb.getMax().x),
                                     sead::Mathf::abs(aabb.getMax().y),
                                     sead::Mathf::abs(aabb.getMax().z)};
            const sead::Vector3f extents{sead::Mathf::max(min.x, max.x),
                                         sead::Mathf::max(min.y, max.y),
                                         sead::Mathf::max(min.z, max.z)};
            body_radius = extents.length();
        }
    }

    if (mClients.size() == 0)
        mMaxRange = 0.0f;
    else if (max_range < 0.0f)
        mMaxRange = 1000.0f;
    else
        mMaxRange = max_range + body_radius + 10.0f;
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
