#include "Game/Actor/Action/actionEatWithAS.h"

namespace uking::action {

EatWithAS::EatWithAS(const InitArg& arg) : Eat(arg) {}

EatWithAS::~EatWithAS() = default;

void EatWithAS::playEatAS() {
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
}

void EatWithAS::loadParams_() {
    Eat::loadParams_();
    getStaticParam(&mASName_s, "ASName");
}

}  // namespace uking::action
