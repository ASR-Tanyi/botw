#include "Game/Actor/Action/actionRequestCreateHCIModel.h"
#include "Game/HorseColorInfoMgr.h"

namespace uking::action {

RequestCreateHCIModel::RequestCreateHCIModel(const InitArg& arg) : ksys::act::ai::Action(arg) {}

RequestCreateHCIModel::~RequestCreateHCIModel() = default;

bool RequestCreateHCIModel::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool RequestCreateHCIModel::oneShot_() {
    if (auto* mgr = HorseColorInfoMgr::instance())
        mgr->requestCreateModel();
    return true;
}

void RequestCreateHCIModel::loadParams_() {}

}  // namespace uking::action
