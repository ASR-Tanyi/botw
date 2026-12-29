#pragma once

#include "Game/Actor/AI/aiHeroSoulGiftRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class ZoraHeroSoulGiftRoot : public HeroSoulGiftRoot {
    SEAD_RTTI_OVERRIDE(ZoraHeroSoulGiftRoot, HeroSoulGiftRoot)
public:
    explicit ZoraHeroSoulGiftRoot(const InitArg& arg);
    ~ZoraHeroSoulGiftRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message* message) override;

protected:
    void calc_() override;
    bool canActivate() override { return mCanActivate; }

    bool mCanActivate = true;
    /// The number of frames until the ability is activated automatically.
    s32 mTimer = 0;
};

}  // namespace uking::ai
