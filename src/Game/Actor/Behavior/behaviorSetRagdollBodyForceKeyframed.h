#pragma once

#include <container/seadSafeArray.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetRagdollBodyForceKeyframed : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetRagdollBodyForceKeyframed, ksys::act::ai::Behavior)
public:
    explicit SetRagdollBodyForceKeyframed(const InitArg& arg);
    ~SetRagdollBodyForceKeyframed() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    sead::SafeArray<sead::SafeString, 2> mRagdollBodyNames_s;
};
KSYS_CHECK_SIZE_NX150(SetRagdollBodyForceKeyframed, 0x48);

}  // namespace uking::behavior
