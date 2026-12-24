#pragma once

#include <xlink2/xlink2Handle.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace aal {
class Shape;
}  // namespace aal

namespace uking::ai {

class IbutsuWaterFallRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(IbutsuWaterFallRoot, ksys::act::ai::Ai)
public:
    explicit IbutsuWaterFallRoot(const InitArg& arg);
    ~IbutsuWaterFallRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void fadeWaterfallEffects();

    bool _38 = false;
    aal::Shape* mSoundShapes[3]{};
    xlink2::Handle _58;
    xlink2::Handle _68;
    xlink2::Handle _78;
};

}  // namespace uking::ai
