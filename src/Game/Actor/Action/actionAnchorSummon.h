#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Action/actionStopBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class AnchorSummon : public StopBase {
    SEAD_RTTI_OVERRIDE(AnchorSummon, StopBase)
public:
    explicit AnchorSummon(const InitArg& arg);
    ~AnchorSummon() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x30
    sead::SafeString mASName_s{};
    // dynamic_param at offset 0x40
    sead::SafeString mSummonActor_d{};
    // dynamic_param at offset 0x50
    sead::SafeString mSummonActorEquip1_d{};
    // dynamic_param at offset 0x60
    sead::SafeString mSummonActorEquip2_d{};
    s32 _70{};
    sead::Vector3f _78{0, 0, 0};
    void* _88{};
    bool _90{};
};

}  // namespace uking::action
