#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class ArmorSearchKorokRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(ArmorSearchKorokRoot, ksys::act::ai::Ai)
public:
    explicit ArmorSearchKorokRoot(const InitArg& arg);
    ~ArmorSearchKorokRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const float* mSearchKorokDis_s{};
    // static_param at offset 0x40
    const float* mSearchRefreshFrame_s{};
    bool _48 = false;
    bool _49 = false;
    f32 mSearchTimer = 0.0f;
    sead::Vector3f mKorokPosMaybe = sead::Vector3f::zero;
};

}  // namespace uking::ai
