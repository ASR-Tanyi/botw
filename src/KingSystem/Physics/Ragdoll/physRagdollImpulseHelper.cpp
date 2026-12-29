#include "KingSystem/Physics/Ragdoll/physRagdollImpulseHelper.h"
#include <math/seadQuat.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Physics/Ragdoll/physRagdollInstance.h"
#include "KingSystem/Physics/Ragdoll/physRagdollRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/Resource/Actor/resResourceRagdollConfig.h"
#include "KingSystem/Resource/Actor/resResourceRagdollConfigList.h"

namespace ksys::phys {

static bool hasContactPoint(ContactPointInfo* info) {
    return info->getNumContactPoints() != 0 && info->begin().isValid();
}

RagdollImpulseHelper::RagdollImpulseHelper() = default;

// NON_MATCHING: the original compares the number of configs with 1 and 0
bool RagdollImpulseHelper::init(act::Actor* actor, RagdollInstance* ragdoll, sead::Heap* heap) {
    if (!actor || !ragdoll)
        return false;

    if (!actor->getParam())
        return false;

    const auto* list = actor->getParam()->getRes().mRagdollConfigList;
    if (list) {
        const auto& params = list->getImpulseParams();
        const s32 num = params.size();
        mConfigs.allocBuffer(num, heap);
        if (!mConfigs.isBufferReady()) {
            finalize();
            return false;
        }

        for (s32 i = 0; i < num; ++i) {
            if (!params[i].config)
                continue;

            const bool is_first = mConfigs.isEmpty();
            mConfigs.insert(res::RagdollConfig::cImpulseParamNames[i].data(),
                            &params[i].config->getConfig());
            if (is_first)
                mConfig = static_cast<ConfigMap::Node*>(mConfigs.startIterating())->value();
        }

        if (!mConfigs.isEmpty()) {
            mUpperLimitHeight = list->getUpperLimitHeight();
            mLowerLimitHeight = list->getLowerLimitHeight();
        } else {
            mConfig = nullptr;
            mUpperLimitHeight = 0.25f;
            mLowerLimitHeight = -0.25f;
        }
    }

    mRagdoll = ragdoll;
    return true;
}

// NON_MATCHING: the map is cleared again when its buffer is freed
void RagdollImpulseHelper::finalize() {
    if (!mConfigs.isBufferReady())
        return;

    for (auto* node = mConfigs.startIterating(); node; node = mConfigs.nextNode(node))
        static_cast<ConfigMap::Node*>(node)->value() = nullptr;
    mConfigs.clear();
    mConfigs.freeBuffer();
}

void RagdollImpulseHelper::setContactPointInfo(ContactPointInfo* info) {
    mContactPointInfo = info;
}

// NON_MATCHING: the rotation matrices are copied in a different way
void RagdollImpulseHelper::start(const Arg* arg) {
    mTotalImpulse = sead::Vector3f::zero;

    Context context;
    if (!mContactPointInfo || !arg || !mRagdoll)
        return;

    context.ragdoll = mRagdoll;
    context.contact_point_info = mContactPointInfo;

    auto* node = mConfigs.find(arg->name);
    mConfig = node ? node->value() : nullptr;

    context.rotate_fixed_impulses = arg->name != "SilentKill";
    context.arg = *arg;
    if (!mConfig)
        return;

    context.impact_idx = arg->is_blow;
    context.impulse_power = mConfig->getImpulsePower(arg->level, context.arg.is_blow);
    context.impulse_use_rate = mConfig->getImpulseUseRate();

    if (context.arg.use_impulse) {
        sead::Vector3f dir = context.arg.impulse;
        dir.normalize();
        sead::Quatf rotation;
        rotation.makeVectorRotation({0, 0, 1}, dir);
        context.arg.source_mtx.makeQT(rotation, context.arg.pos);
        context.rotation = calcAttackRotation(context.arg.source_mtx, context.arg.actor_mtx);
    } else {
        const sead::Vector3f source_pos = context.arg.source_mtx.getTranslation();
        sead::Vector3f dir = context.arg.actor_mtx.getTranslation() - source_pos;
        dir.y = 0;
        dir.normalize();
        sead::Quatf rotation;
        rotation.makeVectorRotation({0, 0, 1}, dir);
        context.arg.source_mtx.makeQT(rotation, context.arg.pos);
        context.rotation = calcAttackRotation(context.arg.source_mtx, context.arg.actor_mtx);
    }

    for (s32 i = 0; i < context.ragdoll->getRigidBodies_().size(); ++i)
        context.ragdoll->getRigidBodies_()[i]->setLinearVelocity(sead::Vector3f::zero);

    if (context.arg.part_idx == -1) {
        if (context.arg.use_impulse)
            context.arg.part_idx = 0;
        else if (context.arg.name == res::RagdollConfig::cImpulseParamNames[7].data())  // ShockWave
            context.arg.part_idx = 2;
        else
            context.arg.part_idx = getHitPartIdx(context.contact_point_info, context.ragdoll);
    }

    context.impulse_info = &mConfig->getImpulseInfo(context.impact_idx, context.arg.part_idx);
    applyReceivedImpulse(&context);
    applyFixedImpulses(&context);

    f32 mass = 0.01f;
    for (s32 i = 0; i < context.ragdoll->getRigidBodies_().size(); ++i)
        mass += context.ragdoll->getRigidBodies_()[i]->getMass();

    mImpulseDir = mTotalImpulse;
    mImpulseDir.normalize();
    mImpulseMagnitude = mTotalImpulse.length();
    mSpeed = mImpulseMagnitude / mass;
    mIsStarted = true;
}

// NON_MATCHING: swapped operands of an addition
sead::Matrix33f RagdollImpulseHelper::calcAttackRotation(const sead::Matrix33f& source_mtx,
                                                         const sead::Matrix33f& actor_mtx) const {
    sead::Vector3f source_dir = source_mtx * sead::Vector3f(0, 0, 1);
    sead::Vector3f actor_dir = actor_mtx * sead::Vector3f(0, 0, 1);
    source_dir.y = 0;
    source_dir.normalize();
    actor_dir.y = 0;
    actor_dir = -actor_dir;
    actor_dir.normalize();

    sead::Quatf quat;
    quat.makeVectorRotation(actor_dir, source_dir);
    sead::Matrix33f mtx;
    mtx.fromQuat(quat);
    return mtx;
}

s32 RagdollImpulseHelper::getHitPartIdx(ContactPointInfo* info, RagdollInstance* ragdoll) const {
    if (!hasContactPoint(info))
        return 0;

    const f32 height = info->begin().getPointPosition(ContactPointInfo::Iterator::Point::BodyA).y;
    sead::Vector3f center;
    ragdoll->getRigidBodies_()(0)->getCenterOfMassInWorld(&center);
    if (height > center.y + mUpperLimitHeight)
        return 0;
    if (height < center.y + mLowerLimitHeight)
        return 2;
    return 1;
}

/// Returns the factor for impulses that are applied while the physics are slowed down.
static f32 getImpulseTimeFactor() {
    const f32 x = 1.0f - 1.0f / System::instance()->get6c();
    return 1.0f - x * x;
}

// NON_MATCHING: instruction order
void RagdollImpulseHelper::applyReceivedImpulse(Context* context) {
    mImpulseHeight = 0;

    if (!context->arg.use_impulse && !hasContactPoint(context->contact_point_info))
        return;
    if (!context->impulse_info || !context->impulse_info->isUseReceiveImpulse())
        return;

    sead::Vector3f point;
    sead::Vector3f dir;
    {
        sead::Vector3f hit_pos;
        sead::Vector3f body_pos;
        if (context->arg.use_impulse) {
            point = context->arg.pos;
            hit_pos = point;
            body_pos = point;
            dir = context->arg.impulse;
        } else {
            const bool x = context->arg._dc;
            point = context->contact_point_info->begin().getPointPosition(
                ContactPointInfo::Iterator::Point::BodyA);
            const auto& body =
                context->contact_point_info->begin().getPoint()->body_b->getRigidBodyAccessor();
            if (x) {
                sead::Matrix34f mtx;
                body.getTransform(&mtx);
                body.getPosition(&body_pos);
                sead::Vector3f offset{0, 0, 2.5f};
                offset.rotate(mtx);
                hit_pos = offset + body_pos;
                point = offset * 0.25f + body_pos;
            } else {
                sead::Vector3f velocity;
                body.getLinearVelocity(&velocity);
                body.getPosition(&body_pos);
                body_pos -= System::instance()->get68() * body.getTimeFactor() * (velocity * 0.5f);
                sead::Vector3f offset = point - body_pos;
                const f32 length = offset.length();
                if (length > 0)
                    offset *= 2.5f / length;
                hit_pos = offset + body_pos;
            }
            body.getPointVelocity(&dir, hit_pos);
            point = body_pos;
        }
    }

    dir.normalize();
    if (dir == sead::Vector3f(0, 0, 0)) {
        dir = context->arg.actor_mtx.getTranslation() - context->arg.source_mtx.getTranslation();
        dir.normalize();
        if (dir == sead::Vector3f(0, 0, 0))
            dir.set(0, 1, 0);
    }

    f32 total_rate = 0;
    for (s32 i = 0; i < res::RagdollConfig::cNumReceiveObjs; ++i) {
        const auto& obj = context->impulse_info->getReceiveObjs().getBufferPtr()[i];
        auto* body = mRagdoll->getBoneRigidBodyByName(obj.getTypeName());
        if (!body)
            continue;

        sead::Vector3f pos;
        body->getPosition(&pos);
        mImpulseHeight += pos.y * obj.getImpulseRate();

        const f32 rate = obj.getImpulseRate();
        sead::Vector3f impulse = dir * context->impulse_power * context->impulse_use_rate * rate;
        impulse *= getImpulseTimeFactor();
        if (context->arg.is_blow && context->arg.blow_scale != 1.0f)
            impulse *= context->arg.blow_scale;
        mTotalImpulse += impulse;

        if (obj.getDivideFlag())
            applyDividedImpulse(context->ragdoll, body, impulse, point, obj.getDivideRate(),
                                obj.is100());
        else if (obj.is100())
            body->applyLinearImpulse(impulse);
        else
            body->applyPointImpulse(impulse, point);

        total_rate += rate;
    }

    if (total_rate != 0)
        mImpulseHeight /= total_rate;
    else
        mImpulseHeight = point.y;
}

// NON_MATCHING: different addressing mode for the members of the impulse objects
void RagdollImpulseHelper::applyFixedImpulses(Context* context) {
    if (!context->impulse_info || !context->impulse_info->isUseFixedImpulse())
        return;

    for (s32 i = 0; i < res::RagdollConfig::cNumImpulseObjs; ++i) {
        const auto& obj = context->impulse_info->getImpulseObjs().getBufferPtr()[i];
        auto* body = mRagdoll->getBoneRigidBodyByName(obj.getTypeName());
        if (!body || !obj.getUseFlag())
            continue;

        const auto& attack_vector = obj.getAttackVector();
        sead::Vector3f dir{attack_vector.x, attack_vector.y, attack_vector.z};
        if (context->rotate_fixed_impulses)
            dir.setMul(context->rotation, dir);
        dir.setMul(sead::Matrix33f(context->arg.actor_mtx), dir);
        dir.normalize();
        sead::Vector3f impulse = dir * obj.getImpulsePower() * (1.0f - context->impulse_use_rate);
        impulse *= getImpulseTimeFactor();
        if (context->arg.is_blow && context->arg.blow_scale != 1.0f)
            impulse *= context->arg.blow_scale;
        mTotalImpulse += impulse;

        sead::Vector3f point;
        if (obj.is130())
            context->ragdoll->getRigidBodies_()(0)->getCenterOfMassInWorld(&point);
        else
            body->getCenterOfMassInWorld(&point);

        const sead::Vector3f offset = context->rotation * obj.getAttackPoint();
        point += sead::Matrix33f(context->arg.actor_mtx) * offset;
        body->applyPointImpulse(impulse, point);
    }
}

inline void RagdollImpulseHelper::applyLinearImpulseWithRate(RigidBody* body,
                                                             const sead::Vector3f& impulse,
                                                             f32 rate) {
    const sead::Vector3f value = rate * impulse;
    if (body)
        body->applyLinearImpulse(value);
}

inline void RagdollImpulseHelper::applyPointImpulseWithRate(RigidBody* body,
                                                            const sead::Vector3f& impulse,
                                                            const sead::Vector3f& point, f32 rate) {
    const sead::Vector3f value = rate * impulse;
    if (body)
        body->applyPointImpulse(value, point);
}

// NON_MATCHING: regalloc
void RagdollImpulseHelper::applyDividedImpulse(RagdollInstance* ragdoll, RigidBody* body,
                                               const sead::Vector3f& impulse,
                                               const sead::Vector3f& point, f32 rate, bool linear) {
    if (!ragdoll || !body)
        return;

    const s32 num_children = ragdoll->getNumChildBones(body);
    const s32 num = ragdoll->getParentBoneRigidBody(body) ? num_children + 1 : num_children;
    if (num > 0) {
        rate = sead::Mathf::clamp(rate, 0.0f, 1.0f);
        const f32 other_rate = (1.0f - rate) / num;
        if (linear) {
            body->applyLinearImpulse(rate * impulse);
            applyLinearImpulseWithRate(ragdoll->getParentBoneRigidBody(body), impulse, other_rate);
            for (s32 i = 0; i < num_children; ++i) {
                applyLinearImpulseWithRate(ragdoll->getChildBoneRigidBody(body, i), impulse,
                                           other_rate);
            }
        } else {
            body->applyPointImpulse(rate * impulse, point);
            applyPointImpulseWithRate(ragdoll->getParentBoneRigidBody(body), impulse, point,
                                      other_rate);
            for (s32 i = 0; i < num_children; ++i) {
                applyPointImpulseWithRate(ragdoll->getChildBoneRigidBody(body, i), impulse, point,
                                          other_rate);
            }
        }
    } else if (linear) {
        body->applyLinearImpulse(impulse);
    } else {
        body->applyPointImpulse(impulse, point);
    }
}

}  // namespace ksys::phys
