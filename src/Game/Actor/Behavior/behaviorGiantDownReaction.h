#pragma once

#include <container/seadSafeArray.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class GiantDownReaction : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(GiantDownReaction, ksys::act::ai::Behavior)
public:
    explicit GiantDownReaction(const InitArg& arg);
    ~GiantDownReaction() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mIntervalTime_s{};
    sead::SafeString mDownCheckRagdollRbName_s{};
    sead::SafeArray<sead::SafeString, 3> mGroundCheckRagdollRbNames_s;
    bool _70 = false;
    f32 _74 = 0.0f;
};
KSYS_CHECK_SIZE_NX150(GiantDownReaction, 0x78);

}  // namespace uking::behavior
