#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class RumbleController : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(RumbleController, ksys::act::ai::Behavior)
public:
    explicit RumbleController(const InitArg& arg);
    ~RumbleController() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const f32* mReduceDist_s{};
};
KSYS_CHECK_SIZE_NX150(RumbleController, 0x30);

}  // namespace uking::behavior
