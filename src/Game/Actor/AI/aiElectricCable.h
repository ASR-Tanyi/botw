#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace aal {
class Shape;
}  // namespace aal

namespace ksys::map {
class Rail;
}  // namespace ksys::map

namespace uking::ai {

class ElectricCable : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(ElectricCable, ksys::act::ai::Ai)
public:
    explicit ElectricCable(const InitArg& arg);
    ~ElectricCable() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // map_unit_param at offset 0x38
    const bool* mIsDisplayOnUI_m{};
    void* _40 = nullptr;
    void* _48 = nullptr;
    ksys::map::Rail* mRail = nullptr;
    sead::Vector3f mStartPos = sead::Vector3f::zero;
    sead::Vector3f mEndPos = sead::Vector3f::zero;
    aal::Shape* mSoundShape = nullptr;
    bool _78 = false;
};

}  // namespace uking::ai
