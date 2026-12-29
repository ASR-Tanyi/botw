#include "Game/Actor/AI/aiKeeseHangOnCeil.h"
#include <random/seadGlobalRandom.h>
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

KeeseHangOnCeil::KeeseHangOnCeil(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

KeeseHangOnCeil::~KeeseHangOnCeil() = default;

bool KeeseHangOnCeil::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void KeeseHangOnCeil::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void KeeseHangOnCeil::leave_() {
    ksys::act::ai::Ai::leave_();
}

void KeeseHangOnCeil::loadParams_() {}

bool KeeseHangOnCeil::handleMessage_(const ksys::Message* message) {
    if (!_90.isReceived() && _90.receive(*message)) {
        _108 = sead::GlobalRandom::instance()->getF32() * 8.0f;
        return true;
    }
    return false;
}

}  // namespace uking::ai
