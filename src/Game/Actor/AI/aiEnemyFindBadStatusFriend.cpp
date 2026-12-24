#include "Game/Actor/AI/aiEnemyFindBadStatusFriend.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::ai {

EnemyFindBadStatusFriend::EnemyFindBadStatusFriend(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyFindBadStatusFriend::~EnemyFindBadStatusFriend() = default;

bool EnemyFindBadStatusFriend::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EnemyFindBadStatusFriend::enter_(ksys::act::ai::InlineParamPack* params) {
    changeToStasisChild();
}

void EnemyFindBadStatusFriend::calc_() {
    auto* child = getCurrentChild();
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);
    if (child->isChangeable() && !accessor.sub_7100D10FB8())
        setFailed();
    const auto& actor_mtx = accessor.getActorMtx();
    sead::Vector3f pos;
    actor_mtx.getTranslation(pos);
    child->setDynamicParam(pos, "TargetPos");
}

void EnemyFindBadStatusFriend::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyFindBadStatusFriend::loadParams_() {
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

}  // namespace uking::ai
