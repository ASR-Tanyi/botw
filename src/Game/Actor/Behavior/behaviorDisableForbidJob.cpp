#include "Game/Actor/Behavior/behaviorDisableForbidJob.h"

namespace uking::behavior {

DisableForbidJob::DisableForbidJob(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

DisableForbidJob::~DisableForbidJob() = default;

bool DisableForbidJob::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void DisableForbidJob::enter() {}

void DisableForbidJob::calc() {}

// FIXME: implement
void DisableForbidJob::leave() {}

void DisableForbidJob::loadParams() {}

}  // namespace uking::behavior
