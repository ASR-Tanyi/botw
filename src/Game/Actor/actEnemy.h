#pragma once

#include <basis/seadTypes.h>

namespace ksys::act {
class ActorLinkConstDataAccess;
class BaseProcAccessor;
}  // namespace ksys::act

namespace uking::act {

// TODO: incomplete
class Enemy {
public:
    static bool testEnemyFlagsMaybe(const ksys::act::ActorLinkConstDataAccess& accessor, s32 flags);
    static bool isEnemyTargetAccMaybe(const ksys::act::ActorLinkConstDataAccess& accessor,
                                      ksys::act::BaseProcAccessor* target);
};

}  // namespace uking::act
