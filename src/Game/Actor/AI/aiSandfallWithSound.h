#pragma once

#include <math/seadVector.h>
#include <xlink2/xlink2Handle.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace aal {
class Shape;
}  // namespace aal

namespace uking::ai {

class SandfallWithSound : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SandfallWithSound, ksys::act::ai::Ai)
public:
    explicit SandfallWithSound(const InitArg& arg);
    ~SandfallWithSound() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    aal::Shape* mSoundShape = nullptr;
    xlink2::Handle _40;
    xlink2::Handle _50;
    sead::Vector3f mSoundPos = sead::Vector3f::zero;
};

}  // namespace uking::ai
