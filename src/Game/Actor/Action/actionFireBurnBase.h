#pragma once

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actChemical.h"

namespace uking::action {

class FireBurnBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(FireBurnBase, ksys::act::ai::Action)
public:
    explicit FireBurnBase(const InitArg& arg);
    ~FireBurnBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message* message) override;

protected:
    void calc_() override;

    /// Called whenever the actor starts or stops burning.
    virtual void setBurning(bool burning) { mIsBurning = burning; }

    bool isBurning() const {
        auto* chemical = mActor->getChemicalStuff();
        return chemical && chemical->getC0() == ksys::act::Chemical::Burn;
    }

    // static_param at offset 0x20
    const bool* mChemicalRigidOn_s{};
    // map_unit_param at offset 0x28
    const bool* mInitBurnState_m{};
    u8 mIsBurning{};
};

}  // namespace uking::action
