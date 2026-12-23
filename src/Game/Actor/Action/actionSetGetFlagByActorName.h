#pragma once

#include <prim/seadSafeString.h>
#include "Game/Actor/Action/actionSetFlag.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class SetGetFlagByActorName : public SetFlag {
    SEAD_RTTI_OVERRIDE(SetGetFlagByActorName, SetFlag)
public:
    explicit SetGetFlagByActorName(const InitArg& arg);
    ~SetGetFlagByActorName() override;

    bool oneShot_() override;
    bool init_(sead::Heap* heap) override;
    void loadParams_() override;

protected:
    const sead::SafeString& getFlagName() const override { return mFlagName; }
    void makeFlagName() override;

    // dynamic_param at offset 0x20
    sead::SafeString mActorName_d{};
    sead::FixedSafeString<128> mFlagName;
};

}  // namespace uking::action
