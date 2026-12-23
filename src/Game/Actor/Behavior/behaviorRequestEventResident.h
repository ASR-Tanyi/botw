#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Event/evtResidentEvent.h"

namespace uking::behavior {

class RequestEventResident : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(RequestEventResident, ksys::act::ai::Behavior)
public:
    explicit RequestEventResident(const InitArg& arg);
    ~RequestEventResident() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    sead::SafeString mEventName_s{};
    sead::SafeString mEntryPointName_s{};
    ksys::evt::ResidentEvent mEvent;
};
KSYS_CHECK_SIZE_NX150(RequestEventResident, 0x218);

}  // namespace uking::behavior
