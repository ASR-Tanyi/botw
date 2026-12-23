#pragma once

#include "Game/Actor/Behavior/behaviorShowMessage3D.h"

namespace uking::behavior {

class ShowRandomMessage3D : public ShowMessage3D {
    SEAD_RTTI_OVERRIDE(ShowRandomMessage3D, ShowMessage3D)
public:
    explicit ShowRandomMessage3D(const InitArg& arg);
    ~ShowRandomMessage3D() override;

    void calc() override;
    void loadParams() override;
    void buildMessageLabel(sead::BufferedSafeString* label) override;

protected:
    const s32* mRandomWidth_s{};
};
KSYS_CHECK_SIZE_NX150(ShowRandomMessage3D, 0x130);

}  // namespace uking::behavior
