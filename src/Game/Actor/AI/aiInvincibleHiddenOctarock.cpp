#include "Game/Actor/AI/aiInvincibleHiddenOctarock.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

InvincibleHiddenOctarock::InvincibleHiddenOctarock(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

InvincibleHiddenOctarock::~InvincibleHiddenOctarock() = default;

bool InvincibleHiddenOctarock::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void InvincibleHiddenOctarock::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* damage_mgr = mActor->getDamageMgr();
    if (damage_mgr)
        damage_mgr->addDamageCallback(4, &_38);
    changeChild("待機", params);
}

void InvincibleHiddenOctarock::leave_() {
    auto* damage_mgr = mActor->getDamageMgr();
    if (damage_mgr)
        damage_mgr->removeDamageCallback(&_38);
}

void InvincibleHiddenOctarock::loadParams_() {}

}  // namespace uking::ai
