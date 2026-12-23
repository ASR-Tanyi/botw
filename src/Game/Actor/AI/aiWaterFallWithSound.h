#pragma once

#include <xlink2/xlink2Handle.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace aal {
class Shape;
}  // namespace aal

namespace uking::ai {

class WaterFallWithSound : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WaterFallWithSound, ksys::act::ai::Ai)
public:
    explicit WaterFallWithSound(const InitArg& arg);
    ~WaterFallWithSound() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    aal::Shape* mSoundShape = nullptr;
    xlink2::Handle _40;
};

}  // namespace uking::ai
