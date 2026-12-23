#pragma once

#include "Game/Actor/Action/actionEquipedAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class EquipedRod : public EquipedAction {
    SEAD_RTTI_OVERRIDE(EquipedRod, EquipedAction)
public:
    explicit EquipedRod(const InitArg& arg);
    ~EquipedRod() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x40
    const float* mMagicCreateYOffset_s{};
    // static_param at offset 0x48
    const bool* mIsAxisYTop_s{};
    // static_param at offset 0x50
    const sead::Vector3f* mMagicShootVelOffset_s{};
    // static_param at offset 0x58
    const bool* mIsCreateWeaponPosOffset_s{};
    // static_param at offset 0x60
    const sead::Vector3f* mCreatePosOffset_s{};
    // static_param at offset 0x68
    const float* mAxisYAngle_s{};
    // aitree_variable at offset 0x70
    void* mMagicCreateUnit_a{};
    f32 _78{};
    ksys::Timer _7c{0, 0};
    ksys::Timer _88{0, 0};
    s32 _94{};
    bool _98{};
    bool _99{};
    f32 _9c{};
    s32 _a0{};
    s32 _a4 = 1;
};

}  // namespace uking::action
