#pragma once

#include <xlink2/xlink2Handle.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class OnStateXLinkCreate : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(OnStateXLinkCreate, ksys::act::ai::Behavior)
public:
    explicit OnStateXLinkCreate(const InitArg& arg);
    ~OnStateXLinkCreate() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void killXLinkHandlesAndEmit();
    void loadParams() override;
    virtual bool shouldEmitXLink() { return true; }

protected:
    const bool* mIsEndKill_s{};
    const bool* mIsEndFade_s{};
    sead::SafeString mKey_s{};
    sead::SafeString mEndKey_s{};
    xlink2::Handle mHandle;
    xlink2::Handle mEndHandle;
};
KSYS_CHECK_SIZE_NX150(OnStateXLinkCreate, 0x78);

}  // namespace uking::behavior
