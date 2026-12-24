#pragma once

#include "Game/Actor/Action/actionForkAttackWithWeaponOrWithout.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::as {
struct ASEventInfo;
}

namespace uking::action {

class ForkWeaponAttackBase : public ForkAttackWithWeaponOrWithout {
    SEAD_RTTI_OVERRIDE(ForkWeaponAttackBase, ForkAttackWithWeaponOrWithout)
public:
    explicit ForkWeaponAttackBase(const InitArg& arg);
    ~ForkWeaponAttackBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual bool checkAttackEventStart(ksys::as::ASEventInfo* info);
    virtual bool checkAttackEventEnd();
    virtual s32 getWeaponIdx() const { return 0; }

    // static_param at offset 0x50
    const int* mSeqBank_s{};
    // static_param at offset 0x58
    const int* mTargetBone_s{};
    // static_param at offset 0x60
    const bool* mIsNoRod_s{};
    bool _68{};
};

}  // namespace uking::action
