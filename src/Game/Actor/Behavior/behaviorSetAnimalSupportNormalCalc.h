#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetAnimalSupportNormalCalc : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetAnimalSupportNormalCalc, ksys::act::ai::Behavior)
public:
    explicit SetAnimalSupportNormalCalc(const InitArg& arg);
    ~SetAnimalSupportNormalCalc() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const f32* mRayCastLength_s{};
    const f32* mPriorRayCastLength_s{};
    const sead::Vector3f* mPosteriorLimbOffset_s{};
    const sead::Vector3f* mPriorLimbOffset_s{};
};
KSYS_CHECK_SIZE_NX150(SetAnimalSupportNormalCalc, 0x48);

}  // namespace uking::behavior
