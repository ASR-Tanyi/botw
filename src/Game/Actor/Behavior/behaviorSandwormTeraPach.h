#pragma once

#include <gsys/gsysModelAccessKey.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SandwormTeraPach : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SandwormTeraPach, ksys::act::ai::Behavior)
public:
    explicit SandwormTeraPach(const InitArg& arg);
    ~SandwormTeraPach() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    sead::SafeString mNode1_s{};
    gsys::BoneAccessKeyEx mBoneAccessKey;
    f32 _70 = 1.0f;
};
KSYS_CHECK_SIZE_NX150(SandwormTeraPach, 0x78);

}  // namespace uking::behavior
