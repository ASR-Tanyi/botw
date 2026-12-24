#include "Game/Actor/AI/aiCountSelect.h"

namespace uking::ai {

CountSelect::CountSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

CountSelect::~CountSelect() = default;

bool CountSelect::init_(sead::Heap* heap) {
    mCount = 0;
    return true;
}

void CountSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (mCount++ < *mCounter_s)
        changeChild("以前", params);
    else
        changeChild("以後", params);
}

void CountSelect::calc_() {}

void CountSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void CountSelect::loadParams_() {
    getStaticParam(&mCounter_s, "Counter");
}

}  // namespace uking::ai
