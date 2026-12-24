#include "Game/Actor/Action/actionDeleteAllIceBlockForDemo.h"
#include "Game/IceMakerMgr.h"

namespace uking::action {

DeleteAllIceBlockForDemo::DeleteAllIceBlockForDemo(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

DeleteAllIceBlockForDemo::~DeleteAllIceBlockForDemo() = default;

bool DeleteAllIceBlockForDemo::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool DeleteAllIceBlockForDemo::oneShot_() {
    if (auto* mgr = IceMakerMgr::instance())
        mgr->deleteAllIceBlocks();
    return true;
}

void DeleteAllIceBlockForDemo::loadParams_() {}

}  // namespace uking::action
