#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class CreateBgm : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(CreateBgm, ksys::act::ai::Behavior)
public:
    explicit CreateBgm(const InitArg& arg);
    ~CreateBgm() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    sead::SafeString mBgmName_s{};
    s32 _38 = 41;
};
KSYS_CHECK_SIZE_NX150(CreateBgm, 0x40);

}  // namespace uking::behavior
