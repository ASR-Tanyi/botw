#pragma once

#include <xlink2/xlink2Handle.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class WeaponEquipedAI : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WeaponEquipedAI, ksys::act::ai::Ai)
public:
    explicit WeaponEquipedAI(const InitArg& arg);

    bool isChangeable() const override { return true; }
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;

protected:
    bool _38 = false;
    bool mIsVisibleOffMaterialVisibleMaybe = false;
    s32 _3c = -1;
    xlink2::Handle _40;
    xlink2::Handle mSpearAttackELinkHandle;
};

}  // namespace uking::ai
