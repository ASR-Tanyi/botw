#include "KingSystem/ActorSystem/actLODMgr.h"
#include "KingSystem/Map/mapPlacementActors.h"
#include "KingSystem/Map/mapPlacementAreaMgr.h"
#include "KingSystem/Map/mapPlacementMgr.h"

namespace ksys::act {

bool LODMgr::checkPlacementAreaFlag5() const {
    auto* mgr = map::PlacementMgr::instance();
    if (!mgr || !mgr->mPlacementActors || !mgr->mPlacementActors->mStruct1)
        return false;
    return mgr->mPlacementActors->mStruct1->_2d5c8.isOnBit(5);
}

}  // namespace ksys::act
