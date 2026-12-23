#pragma once

#include <prim/seadSafeString.h>
#include "Game/Actor/Action/actionSetFlag.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class SetGetFlag : public SetFlag {
    SEAD_RTTI_OVERRIDE(SetGetFlag, SetFlag)
public:
    explicit SetGetFlag(const InitArg& arg);
    ~SetGetFlag() override;

    bool oneShot_() override;
    bool init_(sead::Heap* heap) override;
    void loadParams_() override;

protected:
    const sead::SafeString& getFlagName() const override { return mFlagName; }
    void makeFlagName() override;

    sead::FixedSafeString<128> mFlagName;
};

}  // namespace uking::action
