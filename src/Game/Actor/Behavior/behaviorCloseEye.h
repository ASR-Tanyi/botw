#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class CloseEye : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(CloseEye, ksys::act::ai::Behavior)
public:
    explicit CloseEye(const InitArg& arg);
    ~CloseEye() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    sead::SafeString mLeftEyeLidName_s{};
    sead::SafeString mRightEyeLidName_s{};
    const sead::Vector3f* mCloseOffset_s{};
};
KSYS_CHECK_SIZE_NX150(CloseEye, 0x50);

}  // namespace uking::behavior
