#include "Game/Actor/AI/aiDungeonMoveTagCont.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

DungeonMoveTagCont::DungeonMoveTagCont(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DungeonMoveTagCont::~DungeonMoveTagCont() = default;

bool DungeonMoveTagCont::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DungeonMoveTagCont::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void DungeonMoveTagCont::changeToReturnChild(f32 value, f32 value2) {
    ksys::act::ai::InlineParamPack params;
    params.addFloat(value, "DynMoveDis", -1);
    params.addFloat(value2, "DynMoveSpeed", -1);
    changeChild("戻る", &params);
}

void DungeonMoveTagCont::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DungeonMoveTagCont::loadParams_() {
    getMapUnitParam(&mMoveDis_m, "MoveDis");
    getMapUnitParam(&mReturnDisFromCurrentPos_m, "ReturnDisFromCurrentPos");
    getMapUnitParam(&mReturnSpeedFromCurrentPos_m, "ReturnSpeedFromCurrentPos");
}

}  // namespace uking::ai
