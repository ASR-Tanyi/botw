#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys::phys {
class RigidBody;
}  // namespace ksys::phys

namespace uking::ai {

class SimpleBeamExplode : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SimpleBeamExplode, ksys::act::ai::Ai)
public:
    explicit SimpleBeamExplode(const InitArg& arg);
    ~SimpleBeamExplode() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const float* mMaxDistance_s{};
    // static_param at offset 0x40
    const bool* mIsDelete_s{};
    ksys::phys::RigidBody* mMainBody = nullptr;
    ksys::phys::RigidBody* _50 = nullptr;
};

}  // namespace uking::ai
