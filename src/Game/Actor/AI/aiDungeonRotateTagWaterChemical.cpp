#include "Game/Actor/AI/aiDungeonRotateTagWaterChemical.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

DungeonRotateTagWaterChemical::DungeonRotateTagWaterChemical(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

DungeonRotateTagWaterChemical::~DungeonRotateTagWaterChemical() = default;

bool DungeonRotateTagWaterChemical::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DungeonRotateTagWaterChemical::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void DungeonRotateTagWaterChemical::changeToClockwiseChild(f32 value, f32 value2) {
    _5c = 0.0f;
    _58 = 0;
    ksys::act::ai::InlineParamPack params;
    params.addFloat(value, "DynCurrentAngVel", -1);
    params.addFloat(value2, "DynAngAccel", -1);
    changeChild("時計回り", &params);
}

void DungeonRotateTagWaterChemical::changeToCounterClockwiseChild(f32 value, f32 value2) {
    _5c = 0.0f;
    _58 = 1;
    ksys::act::ai::InlineParamPack params;
    params.addFloat(value, "DynCurrentAngVel", -1);
    params.addFloat(value2, "DynAngAccel", -1);
    changeChild("反時計回り", &params);
}

void DungeonRotateTagWaterChemical::changeToDecelerateChild(f32 value, f32 value2) {
    _5c = 0.0f;
    ksys::act::ai::InlineParamPack params;
    params.addFloat(value, "DynCurrentAngVel", -1);
    params.addFloat(value2, "DynAngAccel", -1);
    changeChild("減速", &params);
}

void DungeonRotateTagWaterChemical::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DungeonRotateTagWaterChemical::loadParams_() {
    getStaticParam(&mSlowDownRotRadAccel_s, "SlowDownRotRadAccel");
    getStaticParam(&mSlowDownTimer_s, "SlowDownTimer");
    getStaticParam(&mRotRadAccel_s, "RotRadAccel");
    getStaticParam(&mReverseDotTh_s, "ReverseDotTh");
}

}  // namespace uking::ai
