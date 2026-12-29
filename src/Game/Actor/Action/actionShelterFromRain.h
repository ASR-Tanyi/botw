#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/Area/Action/actionAreaActionBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ShelterFromRain : public AreaActionBase {
    SEAD_RTTI_OVERRIDE(ShelterFromRain, AreaActionBase)
public:
    explicit ShelterFromRain(const InitArg& arg);
    ~ShelterFromRain() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleAck_(const ksys::MessageAck* message) override;

    bool observeActor(const ksys::act::ActorLinkConstDataAccess& accessor) override;
    const ContactLayers* getContactLayers() const override { return &mContactLayers; }
    bool handleMessage_(const ksys::Message* message) override;

protected:
    void calc_() override;

    // map_unit_param at offset 0x38
    const int* mShelterFromRainTagType_m{};
    ContactLayers mContactLayers;
    /// Set while an NPC is using the shelter.
    bool mIsOccupied = false;
    /// Set if the shelter has been offered to an NPC during the current frame.
    bool mIsMessageSent = false;
    sead::Matrix34f mShelterMtx;
};

}  // namespace uking::action
