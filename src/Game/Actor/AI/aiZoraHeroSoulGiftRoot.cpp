#include "Game/Actor/AI/aiZoraHeroSoulGiftRoot.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

ZoraHeroSoulGiftRoot::ZoraHeroSoulGiftRoot(const InitArg& arg) : HeroSoulGiftRoot(arg) {}

ZoraHeroSoulGiftRoot::~ZoraHeroSoulGiftRoot() = default;

bool ZoraHeroSoulGiftRoot::init_(sead::Heap* heap) {
    return HeroSoulGiftRoot::init_(heap);
}

void ZoraHeroSoulGiftRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    mCanActivate = ui::isPauseMenuScreenNotClosed();
    mTimer = 30;
    HeroSoulGiftRoot::enter_(params);
}

void ZoraHeroSoulGiftRoot::calc_() {
    HeroSoulGiftRoot::calc_();
    if (mTimer != 0) {
        --mTimer;
        if (mTimer == 1)
            mCanActivate = true;
    }
}

bool ZoraHeroSoulGiftRoot::handleMessage_(const ksys::Message* message) {
    if (message->getType() == ksys::MessageType(0x800007b)) {
        mCanActivate = true;
        return true;
    }
    return HeroSoulGiftRoot::handleMessage_(message);
}

void ZoraHeroSoulGiftRoot::leave_() {
    HeroSoulGiftRoot::leave_();
}

void ZoraHeroSoulGiftRoot::loadParams_() {
    HeroSoulGiftRoot::loadParams_();
}

}  // namespace uking::ai
