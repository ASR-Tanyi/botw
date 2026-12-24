#pragma once

#include "Game/Actor/Action/actionSmallDamageDirectPreTargetBone.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::act {
class DamageManagerBase;
}

namespace uking::action {

class SmallDamageDirectPreTargetBack : public SmallDamageDirectPreTargetBone {
    SEAD_RTTI_OVERRIDE(SmallDamageDirectPreTargetBack, SmallDamageDirectPreTargetBone)
public:
    explicit SmallDamageDirectPreTargetBack(const InitArg& arg);
    ~SmallDamageDirectPreTargetBack() override;

protected:
protected:
    void calcImpactDir(sead::Vector3f* dir, ksys::act::Actor* actor,
                       act::DamageManagerBase* damage_mgr) override;
    bool updateImpactDirOnHitMaybe(sead::Vector3f* dir,
                                   act::DamageManagerBase* damage_mgr) override;
};

}  // namespace uking::action
