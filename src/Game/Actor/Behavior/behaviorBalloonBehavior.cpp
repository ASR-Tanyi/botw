#include "Game/Actor/Behavior/behaviorBalloonBehavior.h"

namespace uking::behavior {

BalloonBehavior::BalloonBehavior(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

BalloonBehavior::~BalloonBehavior() = default;

void BalloonBehavior::enter() {}

// FIXME: implement
void BalloonBehavior::calc() {}

void BalloonBehavior::leave() {}

void BalloonBehavior::loadParams() {}

}  // namespace uking::behavior
