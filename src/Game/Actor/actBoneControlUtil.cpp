#include "Game/Actor/actBoneControlUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorBoneControl.h"
#include "KingSystem/ActorSystem/actBoneControl.h"

namespace uking::act {

ksys::act::BoneControl* getBoneControlImpl(ksys::act::Actor* actor) {
    if (auto* control = actor->getBoneControl())
        return control->getControl();
    return nullptr;
}

ksys::act::BoneControlSpine* getBoneControlSpine(ksys::act::Actor* actor) {
    if (auto* control = actor->getBoneControl())
        return control->getControl() ? &control->getControl()->getSpine() : nullptr;
    return nullptr;
}

void pauseActorBoneControl(ksys::act::Actor* actor, bool reset_angles) {
    auto* control = actor->getBoneControl();
    if (control && control->getControl())
        control->getControl()->pauseAndReset(reset_angles);
}

void pauseBoneControl(ksys::act::Actor* actor) {
    auto* control = actor->getBoneControl();
    if (control && control->getControl())
        control->getControl()->pause();
}

void resumeBoneControl(ksys::act::Actor* actor) {
    auto* control = actor->getBoneControl();
    if (control && control->getControl())
        control->getControl()->resume();
}

}  // namespace uking::act
