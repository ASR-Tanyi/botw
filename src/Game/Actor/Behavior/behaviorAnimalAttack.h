#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace ksys::phys {
class RigidBody;
}  // namespace ksys::phys

namespace uking::behavior {

class AnimalAttack : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(AnimalAttack, ksys::act::ai::Behavior)
public:
    explicit AnimalAttack(const InitArg& arg);
    ~AnimalAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void updateAttackBodyByASEvent();
    void leave() override;
    void loadParams() override;

protected:
    const bool* mIsUseASEventAtCollision_s{};
    sead::SafeString mAtkRigidName_s{};
    bool mIsAttacking = false;
    ksys::phys::RigidBody* mBody = nullptr;
};
KSYS_CHECK_SIZE_NX150(AnimalAttack, 0x50);

}  // namespace uking::behavior
