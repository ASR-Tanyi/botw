#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class HitIceBlockBreak : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(HitIceBlockBreak, ksys::act::ai::Behavior)
public:
    explicit HitIceBlockBreak(const InitArg& arg);
    ~HitIceBlockBreak() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void sendBreakMsgToHitIceBlocks();
    void leave() override;
    void loadParams() override;

protected:
    sead::SafeString mRigidBodyName_s{};
    void* _38 = nullptr;
};
KSYS_CHECK_SIZE_NX150(HitIceBlockBreak, 0x40);

}  // namespace uking::behavior
