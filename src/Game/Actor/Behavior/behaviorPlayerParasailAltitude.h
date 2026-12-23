#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace ksys::phys {
class RayCastForRequest;
}  // namespace ksys::phys

namespace uking::behavior {

class PlayerParasailAltitude : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(PlayerParasailAltitude, ksys::act::ai::Behavior)
public:
    explicit PlayerParasailAltitude(const InitArg& arg);
    ~PlayerParasailAltitude() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    ksys::phys::RayCastForRequest* mRayCast = nullptr;
    f32 mAltitude = 0.0f;
    sead::Vector3f mRayStart;
    s32 _40 = 1;
    bool _44 = true;
};
KSYS_CHECK_SIZE_NX150(PlayerParasailAltitude, 0x48);

}  // namespace uking::behavior
