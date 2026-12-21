#pragma once
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/Physics/physDefines.h"

namespace ksys::phys {

class CharacterController {
public:
    bool sub_7100F5E954();
    void sub_7100F5EC30();
    void sub_7100F5EC44();
    void sub_7100F5F6FC(const sead::Vector3f& velocity);
    void sub_7100F5F938(const sead::Matrix34f& mtx);
    void sub_7100F5FB24(const sead::Vector3f& velocity);
    void sub_7100F5FBE0(const sead::Vector3f& pos);
    void sub_7100F60398(const sead::Vector3f& impulse);
    void sub_7100F60464(const sead::Vector3f& pos);
    void sub_7100F60500(const sead::Matrix34f& mtx);
    void sub_7100F60604();
    void disableContactLayer(ContactLayer);
};

}  // namespace ksys::phys
