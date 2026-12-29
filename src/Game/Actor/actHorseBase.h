#pragma once

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::act {

// TODO: incomplete
class HorseBase {
public:
    // 0x0000007100e6dc50
    static bool isHorse(const ksys::act::ActorLinkConstDataAccess& accessor);
};

}  // namespace uking::act
