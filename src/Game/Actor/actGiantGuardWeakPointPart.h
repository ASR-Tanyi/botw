#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace uking::act {

// TODO: incomplete
class GiantGuardWeakPointPart {
public:
    explicit GiantGuardWeakPointPart(ksys::act::Actor* actor);
    ~GiantGuardWeakPointPart();

    void leave();

private:
    ksys::act::Actor* mActor;
    s32 _8 = 1;
    s32 _c = 0;
    sead::SafeString mStartAS;
    sead::SafeString mLoopAS;
    sead::SafeString mEndAS;
    MessageSenderDisableWeakPoint mDisableMessageSender;
    MessageSenderEnableWeakPoint mEnableMessageSender;
    void* _70 = nullptr;
    void* _78 = nullptr;
};
KSYS_CHECK_SIZE_NX150(GiantGuardWeakPointPart, 0x80);

}  // namespace uking::act
