#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SendControlFireMessage : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SendControlFireMessage, ksys::act::ai::Behavior)
public:
    explicit SendControlFireMessage(const InitArg& arg);
    ~SendControlFireMessage() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const bool* mIsIgnite_s{};
    void* _30 = nullptr;
    s32 _38 = 0;
};
KSYS_CHECK_SIZE_NX150(SendControlFireMessage, 0x40);

}  // namespace uking::behavior
