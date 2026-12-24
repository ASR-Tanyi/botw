#include "Game/Actor/AI/aiAmbushableWeaponShoot.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

AmbushableWeaponShoot::AmbushableWeaponShoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

AmbushableWeaponShoot::~AmbushableWeaponShoot() = default;

bool AmbushableWeaponShoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void AmbushableWeaponShoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::InlineParamPack child_params;
    child_params.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("投擲", &child_params);
}

void AmbushableWeaponShoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void AmbushableWeaponShoot::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
