#pragma once

#include <math/seadVector.h>
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class CharacterController;

// TODO: incomplete
class CharacterControllerContactListener {
public:
    // 0x0000007100f6693c
    void set6a(bool on);
    // 0x0000007100f66948
    bool get6b() const;

    virtual void collisionAddedCallback(void* event);
    virtual void registerForEndOfStepContactPointCallbacks(void* event);
    virtual void unregisterForEndOfStepContactPointCallbacks(void* event);
    virtual ~CharacterControllerContactListener();

    CharacterController* mController;
    u32 _10;
    u32 _14;
    MaterialMask mMaterialMask1;
    MaterialMask mMaterialMask2;
    sead::Vector3f _48;
    sead::Vector3f _54;
    f32 _60;
    u32 _64;
    bool _68;
    bool _69;
    bool _6a;
    bool _6b;
    bool _6c;
    bool _6d;
    bool _6e;
    bool _6f;
    bool _70;
    sead::Vector3f _74;
    sead::Vector3f _80;
    sead::Vector3f _8c;
    sead::Vector3f _98;
};
KSYS_CHECK_SIZE_NX150(CharacterControllerContactListener, 0xa8);

}  // namespace ksys::phys
