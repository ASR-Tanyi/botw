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

bool AttentionBinder::receiveAnyPlayerAttentionMessageMaybe(const ksys::Message& message) {
    if (s32(message.getType()) >= 0x1800000 && s32(message.getType()) < 0x180002a) {
        mSender = getPlayerLink();
        setReceived(message);
        return true;
    }
    return false;
}

}  // namespace uking::act
