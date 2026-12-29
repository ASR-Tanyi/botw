#pragma once

#include "Game/Actor/actMessageReceiver.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class KeyLockedShutter : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(KeyLockedShutter, ksys::act::ai::Ai)
public:
    explicit KeyLockedShutter(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message* message) override;

protected:
protected:
    act::MessageReceiverOpenDoor _38;
};

}  // namespace uking::ai
