#pragma once

#include <prim/seadSafeString.h>
#include "Game/Actor/Action/actionActionWithAS.h"
#include "Game/Actor/Damage/actDamageCallbacks.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class GolemThrowPartsBase : public ActionWithAS {
    SEAD_RTTI_OVERRIDE(GolemThrowPartsBase, ActionWithAS)
public:
    explicit GolemThrowPartsBase(const InitArg& arg);
    ~GolemThrowPartsBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x30
    sead::SafeString mASName_s{};
    // static_param at offset 0x40
    sead::SafeString mTgtBodyName_s{};
    // static_param at offset 0x50
    sead::SafeString mChmObjectName_s{};
    sead::SafeString _60{};
    sead::SafeString _70{};
    sead::SafeString _80{};
    sead::SafeString _90{};
    sead::SafeString _a0{};
    sead::SafeString _b0{};
    sead::SafeString _c0{};
    sead::SafeString _d0{};
    bool _e0;
    bool _e1;
    // aitree_variable at offset 0xe8
    void* mGolemChemicalController_a{};
    act::IgnoreSmallHitDamageCallback _f0;
};

}  // namespace uking::action
