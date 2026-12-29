#pragma once

#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class HeroSoulGiftRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(HeroSoulGiftRoot, ksys::act::ai::Ai)
public:
    explicit HeroSoulGiftRoot(const InitArg& arg);
    ~HeroSoulGiftRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message* message) override;

protected:
    void calc_() override;
    /// Calculates the matrix that the offsets are applied to.
    virtual bool calcBaseMtx(sead::Matrix34f* mtx) const;
    /// @return false if the matrix of the actor should not be changed.
    virtual bool calcMtx(sead::Matrix34f* mtx) const;
    virtual void changeToExit();
    /// @return whether the ability of the hero should be activated.
    virtual bool canActivate() { return false; }

    void sleepOrChangeToExit();
    void storePlayerMtx();

    // static_param at offset 0x38
    const bool* mUseInitMtxForBasePos_s{};
    // static_param at offset 0x40
    const bool* mUseInitMtxForBaseRot_s{};
    // static_param at offset 0x48
    const sead::Vector3f* mPosOffset_s{};
    // static_param at offset 0x50
    const sead::Vector3f* mRotOffset_s{};
    sead::Matrix34f mInitMtx = sead::Matrix34f::ident;
    bool mIsExitRequested = false;
};

}  // namespace uking::ai
