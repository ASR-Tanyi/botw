#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class BeastGanonBgmCtrl : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(BeastGanonBgmCtrl, ksys::act::ai::Behavior)
public:
    explicit BeastGanonBgmCtrl(const InitArg& arg);
    ~BeastGanonBgmCtrl() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    bool updateForPreDelete() override;
    bool hasUpdateForPreDeleteCb() override { return true; }

protected:
    const s32* mLevel_s{};
    bool _30{};
};
KSYS_CHECK_SIZE_NX150(BeastGanonBgmCtrl, 0x38);

}  // namespace uking::behavior
