#include "Game/Actor/actAttentionBinder.h"
#include "Game/Actor/actActorUtil.h"

namespace uking::act {

bool AttentionBinder::receive(const ksys::Message& message) {
    if (message.getType() != ksys::MessageType(mActionCode))
        return false;

    mSender = getPlayerLink();
    auto* data = static_cast<const bool*>(message.getUserData());
    _38 = data ? *data : false;
    setReceived(message);
    return true;
}

}  // namespace uking::act
