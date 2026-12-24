#include "Game/Actor/Action/actionSmallDamageDirectPreTargetBack.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::action {

SmallDamageDirectPreTargetBack::SmallDamageDirectPreTargetBack(const InitArg& arg)
    : SmallDamageDirectPreTargetBone(arg) {}

SmallDamageDirectPreTargetBack::~SmallDamageDirectPreTargetBack() = default;

void SmallDamageDirectPreTargetBack::calcImpactDir(sead::Vector3f* dir, ksys::act::Actor* actor,
                                                   act::DamageManagerBase* damage_mgr) {
    ai::getDamageImpactDirOrBackwardMaybe(dir, actor, damage_mgr);
}

bool SmallDamageDirectPreTargetBack::updateImpactDirOnHitMaybe(sead::Vector3f* dir,
                                                               act::DamageManagerBase* damage_mgr) {
    ai::getDamageImpactDirOrBackwardMaybe(dir, mActor, damage_mgr);
    return true;
}

}  // namespace uking::action
