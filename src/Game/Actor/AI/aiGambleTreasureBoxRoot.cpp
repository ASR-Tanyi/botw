#include "Game/Actor/AI/aiGambleTreasureBoxRoot.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

GambleTreasureBoxRoot::GambleTreasureBoxRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GambleTreasureBoxRoot::~GambleTreasureBoxRoot() = default;

bool GambleTreasureBoxRoot::init_(sead::Heap* heap) {
    *mIsOpenTreasureBox_a = false;
    return true;
}

void GambleTreasureBoxRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void GambleTreasureBoxRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GambleTreasureBoxRoot::loadParams_() {
    getAITreeVariable(&mIsOpenTreasureBox_a, "IsOpenTreasureBox");
    getAITreeVariable(&mDropActorName_a, "DropActorName");
}

bool GambleTreasureBoxRoot::handleMessage_(const ksys::Message* message) {
    if (isCurrentChild("クローズ待機") && _48.receive(*message))
        return true;
    return false;
}

}  // namespace uking::ai
