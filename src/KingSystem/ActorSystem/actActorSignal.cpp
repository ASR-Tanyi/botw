#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Map/mapObjectLink.h"

namespace ksys::act {

void Actor::emitBasicSigOn() {
    emitSignal(map::MapLinkDefType::BasicSig, true);
    emitSignal(map::MapLinkDefType::BasicSigOnOnly, true);
}

void Actor::emitBasicSigOff() {
    emitSignal(map::MapLinkDefType::BasicSig, false);
}

bool Actor::checkBasicSig() const {
    return checkSignal(map::MapLinkDefType::BasicSig);
}

bool Actor::checkLinkBasicSig() const {
    return checkLinkSignal(map::MapLinkDefType::BasicSig);
}

bool Actor::hasPlacementLinkForBasicSig() const {
    return findPlacementLinkWithType(map::MapLinkDefType::BasicSig) != nullptr;
}

bool Actor::checkRemainsSignal() const {
    return checkSignal(map::MapLinkDefType::Remains);
}

bool Actor::hasPlacementLinkWithTypeRemains() const {
    return findPlacementLinkWithType(map::MapLinkDefType::Remains) != nullptr;
}

bool Actor::checkAxisXSignal() const {
    return checkSignal(map::MapLinkDefType::AxisX);
}

void Actor::emitSignalAxisYOn() {
    emitSignal(map::MapLinkDefType::AxisY, true);
}

void Actor::emitSignalAxisYOff() {
    emitSignal(map::MapLinkDefType::AxisY, false);
}

bool Actor::checkAxisYSignal() const {
    return checkSignal(map::MapLinkDefType::AxisY);
}

bool Actor::hasPlacementLinkWithTypeAxisY() const {
    return findPlacementLinkWithType(map::MapLinkDefType::AxisY) != nullptr;
}

bool Actor::checkAxisZSignal() const {
    return checkSignal(map::MapLinkDefType::AxisZ);
}

bool Actor::checkNAxisXSignal() const {
    return checkSignal(map::MapLinkDefType::NAxisX);
}

void Actor::emitSignalNAxisYOn() {
    emitSignal(map::MapLinkDefType::NAxisY, true);
}

void Actor::emitSignalNAxisYOff() {
    emitSignal(map::MapLinkDefType::NAxisY, false);
}

bool Actor::checkNAxisYSignal() const {
    return checkSignal(map::MapLinkDefType::NAxisY);
}

bool Actor::hasPlacementLinkWithTypeNAxisY() const {
    return findPlacementLinkWithType(map::MapLinkDefType::NAxisY) != nullptr;
}

bool Actor::checkNAxisZSignal() const {
    return checkSignal(map::MapLinkDefType::NAxisZ);
}

void Actor::emitGimmickSuccessSignalOn() {
    emitSignal(map::MapLinkDefType::GimmickSuccess, true);
}

void Actor::emitGimmickSuccessSignalOff() {
    emitSignal(map::MapLinkDefType::GimmickSuccess, false);
}

bool Actor::checkGimmickSuccessSignal() const {
    return checkSignal(map::MapLinkDefType::GimmickSuccess);
}

bool Actor::checkLinkGimmickSuccessSignal() const {
    return checkLinkSignal(map::MapLinkDefType::GimmickSuccess);
}

bool Actor::checkVelocityControlSignal() const {
    return checkSignal(map::MapLinkDefType::VelocityControl);
}

bool Actor::checkFreezeSignal() const {
    return checkSignal(map::MapLinkDefType::Freeze);
}

bool Actor::hasPlacementLinkWithTypeFreeze() const {
    return findPlacementLinkWithType(map::MapLinkDefType::Freeze) != nullptr;
}

bool Actor::checkForbidAttentionSignal() const {
    return hasForbidAttentionLink() && checkSignal(map::MapLinkDefType::ForbidAttention);
}

bool Actor::hasForbidAttentionLink_0() const {
    return hasForbidAttentionLink();
}

}  // namespace ksys::act
