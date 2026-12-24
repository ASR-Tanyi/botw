#include "Game/Actor/actTimer.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/VFR.h"

namespace uking::act {

void SimpleActorTimer::update(f32 rate) {
    f32 delta = ksys::VFR::instance()->getDeltaFrame();
    if (actor) {
        if (auto* x = actor->get598())
            delta += x->_40;
    }
    value += delta * rate;
}

}  // namespace uking::act
