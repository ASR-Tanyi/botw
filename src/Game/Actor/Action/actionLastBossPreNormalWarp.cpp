#include "Game/Actor/Action/actionLastBossPreNormalWarp.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Attention/actActorAttention.h"
#include "KingSystem/ActorSystem/Attention/actAttClient.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

LastBossPreNormalWarp::LastBossPreNormalWarp(const InitArg& arg) : ksys::act::ai::Action(arg) {}

LastBossPreNormalWarp::~LastBossPreNormalWarp() = default;

bool LastBossPreNormalWarp::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void LastBossPreNormalWarp::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void LastBossPreNormalWarp::leave_() {
    ksys::act::ai::Action::leave_();
}

void LastBossPreNormalWarp::loadParams_() {
    getStaticParam(&mPreWarpWaitTime_s, "PreWarpWaitTime");
    getStaticParam(&mPosReduce_s, "PosReduce");
    getStaticParam(&mIsDeleteEffect_s, "IsDeleteEffect");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mIsPartsWarpEffectSync_d, "IsPartsWarpEffectSync");
}

void LastBossPreNormalWarp::calc_() {
    ksys::act::ai::Action::calc_();
}

void LastBossPreNormalWarp::disableAttentionClients() {
    if (auto* client = mActor->getAttention()->getClientByName("LockOn"))
        client->disable();
    if (auto* client = mActor->getAttention()->getClientByName("AutoAim"))
        client->disable();
}

void LastBossPreNormalWarp::setWarpEffectValue(ksys::act::Actor* actor, f32 value, bool x) {
    act::setWarpEffectValueWithLinkedEnemies(actor, value, x);
}

}  // namespace uking::action
