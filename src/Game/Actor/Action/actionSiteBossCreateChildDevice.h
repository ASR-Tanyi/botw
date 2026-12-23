#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class SiteBossCreateChildDevice : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(SiteBossCreateChildDevice, ksys::act::ai::Action)
public:
    explicit SiteBossCreateChildDevice(const InitArg& arg);
    ~SiteBossCreateChildDevice() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual u8 getCreateChildMask() const;

    // dynamic_param at offset 0x20
    bool* mIsCreateA_d{};
    // dynamic_param at offset 0x28
    bool* mIsCreateB_d{};
    // dynamic_param at offset 0x30
    bool* mIsCreateC_d{};
    // dynamic_param at offset 0x38
    bool* mIsCreateD_d{};
    bool _40 = false;
    bool _41 = false;
    bool _42 = false;
    f32 _44 = 0;
    ksys::Timer mTimer;
};

}  // namespace uking::action
