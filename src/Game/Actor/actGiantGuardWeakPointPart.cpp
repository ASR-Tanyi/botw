#include "Game/Actor/actGiantGuardWeakPointPart.h"

namespace uking::act {

GiantGuardWeakPointPart::GiantGuardWeakPointPart(ksys::act::Actor* actor)
    : mActor(actor), mDisableMessageSender(actor), mEnableMessageSender(actor) {}

GiantGuardWeakPointPart::~GiantGuardWeakPointPart() = default;

}  // namespace uking::act
