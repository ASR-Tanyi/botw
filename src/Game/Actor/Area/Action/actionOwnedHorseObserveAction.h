#pragma once

#include "Game/Actor/Area/Action/actionAreaActionBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class OwnedHorseObserveAction : public AreaActionBase {
    SEAD_RTTI_OVERRIDE(OwnedHorseObserveAction, AreaActionBase)
public:
    explicit OwnedHorseObserveAction(const InitArg& arg);
    ~OwnedHorseObserveAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

    bool observeActor(const ksys::act::ActorLinkConstDataAccess& accessor) override;
    const ContactLayers* getContactLayers() const override { return &mContactLayers; }

protected:
    void calc_() override;

    // map_unit_param at offset 0x38
    sead::SafeString mSaveFlag_m{};
    ContactLayers mContactLayers;
    bool mIsHorseInArea{};
    /// The value that was last written to the save flag (0xff if nothing has been written yet).
    u8 mPreviousFlagValue = 0xff;
};

}  // namespace uking::action
