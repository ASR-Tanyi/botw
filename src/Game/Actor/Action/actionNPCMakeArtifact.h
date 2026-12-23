#pragma once

#include "Game/Actor/actNpcShopData.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class NPCMakeArtifact : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(NPCMakeArtifact, ksys::act::ai::Action)
public:
    explicit NPCMakeArtifact(const InitArg& arg);
    ~NPCMakeArtifact() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    act::NpcShopData mShopData;
    bool mHasShopData = false;
    bool mIsOpened = false;
};

}  // namespace uking::action
