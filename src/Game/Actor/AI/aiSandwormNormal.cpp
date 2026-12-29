#include "Game/Actor/AI/aiSandwormNormal.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

SandwormNormal::SandwormNormal(const InitArg& arg) : AwnSeal(arg) {}

SandwormNormal::~SandwormNormal() = default;

bool SandwormNormal::init_(sead::Heap* heap) {
    return AwnSeal::init_(heap);
}

void SandwormNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    AwnSeal::enter_(params);
}

void SandwormNormal::calc_() {
    AwnSeal::calc_();
}

void SandwormNormal::leave_() {
    AwnSeal::leave_();
}

void SandwormNormal::loadParams_() {
    AwnSeal::loadParams_();
}

bool SandwormNormal::handleMessage_(const ksys::Message* message) {
    if (message->getType() == ksys::MessageType(0x8000006))
        return true;
    return EnemyNormal::handleMessage_(message);
}

}  // namespace uking::ai
