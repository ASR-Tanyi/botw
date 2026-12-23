#include "Game/Actor/Action/actionNPCHorseReception.h"

namespace uking::action {

NPCHorseReception::NPCHorseReception(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCHorseReception::~NPCHorseReception() = default;

void NPCHorseReception::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsOpened = false;
}

void NPCHorseReception::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
