#include "Game/Actor/AI/aiZoraHeroRelicBattleRidePlayer.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

ZoraHeroRelicBattleRidePlayer::ZoraHeroRelicBattleRidePlayer(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

ZoraHeroRelicBattleRidePlayer::~ZoraHeroRelicBattleRidePlayer() = default;

bool ZoraHeroRelicBattleRidePlayer::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ZoraHeroRelicBattleRidePlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void ZoraHeroRelicBattleRidePlayer::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ZoraHeroRelicBattleRidePlayer::loadParams_() {
    getAITreeVariable(&mZoraHeroShowMsgUnit_a, "ZoraHeroShowMsgUnit");
}

bool ZoraHeroRelicBattleRidePlayer::handleMessage_(const ksys::Message* message) {
    if (!_70.isReceived() && _70.receive(*message)) {
        updateCandidateTargetIfCloser(_70.mPayload.getData());
        _70.reset();
        return true;
    }
    if (message->getType() == ksys::MessageType(0x800006a)) {
        _c0 = true;
        return true;
    }
    return false;
}

}  // namespace uking::ai
