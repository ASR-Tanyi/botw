#include "Game/Actor/Action/actionEquipedDeadlyBlowWeapon.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

EquipedDeadlyBlowWeapon::EquipedDeadlyBlowWeapon(const InitArg& arg) : EquipedAction(arg) {}

EquipedDeadlyBlowWeapon::~EquipedDeadlyBlowWeapon() = default;

bool EquipedDeadlyBlowWeapon::init_(sead::Heap* heap) {
    return EquipedAction::init_(heap);
}

void EquipedDeadlyBlowWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    EquipedAction::enter_(params);
}

void EquipedDeadlyBlowWeapon::leave_() {
    EquipedAction::leave_();
}

void EquipedDeadlyBlowWeapon::loadParams_() {
    EquipedAction::loadParams_();
}

void EquipedDeadlyBlowWeapon::calc_() {
    EquipedAction::calc_();
}

bool EquipedDeadlyBlowWeapon::handleMessage_(const ksys::Message* message) {
    if (message && message->getBrokerId() == u32(-1) &&
        message->getType() == ksys::MessageType(0x80000e0)) {
        if (auto* weapon = sead::DynamicCast<act::Weapon>(mActor)) {
            if (auto* energy = weapon->getChemicalEnergy())
                energy->consumeOnUse();
            return true;
        }
    }
    return false;
}

}  // namespace uking::action
