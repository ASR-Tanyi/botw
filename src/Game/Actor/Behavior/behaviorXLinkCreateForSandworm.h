#pragma once

#include <gsys/gsysModelAccessKey.h>
#include "Game/Actor/Behavior/behaviorOnStateXLinkCreate.h"

namespace uking::behavior {

class XLinkCreateForSandworm : public OnStateXLinkCreate {
    SEAD_RTTI_OVERRIDE(XLinkCreateForSandworm, OnStateXLinkCreate)
public:
    explicit XLinkCreateForSandworm(const InitArg& arg);
    ~XLinkCreateForSandworm() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void updateEmitterPosition();
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mPosType_s{};
    sead::SafeString mBoneKey_s{};
    gsys::BoneAccessKeyEx mBoneAccessKey;
};
KSYS_CHECK_SIZE_NX150(XLinkCreateForSandworm, 0xc8);

}  // namespace uking::behavior
