#include "Game/Actor/actNavSearchControl.h"

namespace uking::act {

void NavSearchControl::sub_7100710F04() {}

void NavSearchControl::reset() {
    state = State::None;
    _c = 0;
}

void NavSearchControl::update() {
    if (!character)
        return;

    [[maybe_unused]] const s32 status = character->get296();

    using PathStatus = ksys::phys::NavMeshCharacter::PathStatus;
    switch (character->getPathStatus()) {
    case PathStatus::Found:
        if (!character->isPathRequested() && state == State::Requested)
            state = State::Found;
        break;
    case PathStatus::Reached:
        if (!character->isPathRequested())
            state = State::Reached;
        break;
    case PathStatus::PartiallyFound:
        if (!character->isPathRequested() && (state == State::None || state == State::Requested))
            state = State::PartiallyFound;
        break;
    }
}

}  // namespace uking::act
