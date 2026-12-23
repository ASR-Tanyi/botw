#include "Game/Actor/Behavior/behaviorAcceptLSwordDamageDCCallback.h"

namespace uking::behavior {

AcceptLSwordDamageDCCallback::AcceptLSwordDamageDCCallback(const InitArg& arg)
    : SetDamageCallback(arg) {}

AcceptLSwordDamageDCCallback::~AcceptLSwordDamageDCCallback() = default;

}  // namespace uking::behavior
