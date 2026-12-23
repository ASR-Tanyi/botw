#pragma once

#include <math/seadVector.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::act {
class NPC;
}

namespace uking::action {

class NPCAnchorWait : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(NPCAnchorWait, ksys::act::ai::Action)
public:
    explicit NPCAnchorWait(const InitArg& arg);
    ~NPCAnchorWait() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override { return false; }

protected:
    void calc_() override;
    virtual const char* getASName() const;

    // dynamic_param at offset 0x20
    bool* mIsRainAnchor_d{};
    // dynamic_param at offset 0x28
    bool* mIsStartSameAS_d{};
    // dynamic_param at offset 0x30
    sead::SafeString mASName_d{};
    act::NPC* mNPC{};
    bool mIsAnchorMessageSent = false;
    sead::CriticalSection mCS;
    sead::Vector3f _90;
};

}  // namespace uking::action
