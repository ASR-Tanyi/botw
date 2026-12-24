#pragma once

namespace ksys::act {
class Actor;
class BoneControl;
class BoneControlSpine;
}  // namespace ksys::act

namespace uking::act {

ksys::act::BoneControl* getBoneControlImpl(ksys::act::Actor* actor);
/// @return null if the actor doesn't have any spine controller.
ksys::act::BoneControlSpine* getBoneControlSpine(ksys::act::Actor* actor);
void pauseActorBoneControl(ksys::act::Actor* actor, bool reset_angles);
void pauseBoneControl(ksys::act::Actor* actor);
void resumeBoneControl(ksys::act::Actor* actor);

}  // namespace uking::act
