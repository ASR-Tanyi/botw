#include "Game/Actor/Behavior/behaviorSealNoticePlayerSound.h"

namespace uking::behavior {

SealNoticePlayerSound::SealNoticePlayerSound(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

SealNoticePlayerSound::~SealNoticePlayerSound() = default;

bool SealNoticePlayerSound::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SealNoticePlayerSound::enter() {}

void SealNoticePlayerSound::calc() {}

// FIXME: implement
void SealNoticePlayerSound::leave() {}

void SealNoticePlayerSound::loadParams() {
    getAITreeVariable(&mPlayerSoundSealRefCount_a, "PlayerSoundSealRefCount");
}

}  // namespace uking::behavior
