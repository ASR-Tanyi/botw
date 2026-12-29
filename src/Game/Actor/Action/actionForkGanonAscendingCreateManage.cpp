#include "Game/Actor/Action/actionForkGanonAscendingCreateManage.h"

namespace uking::action {

ForkGanonAscendingCreateManage::ForkGanonAscendingCreateManage(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

ForkGanonAscendingCreateManage::~ForkGanonAscendingCreateManage() = default;

bool ForkGanonAscendingCreateManage::init_(sead::Heap* heap) {
    act::createActorPool(&mActorPool, heap, mCreateGrudgeName_s.cstr(), *mMaxNum_s);
    return true;
}

void ForkGanonAscendingCreateManage::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void ForkGanonAscendingCreateManage::leave_() {
    auto* entry = mActorPool.getBufferPtr();
    for (s32 i = 0; i != mActorPool.size(); ++i, ++entry)
        act::resetActorPoolEntry(entry);
}

void ForkGanonAscendingCreateManage::loadParams_() {
    getStaticParam(&mMaxNum_s, "MaxNum");
    getStaticParam(&mCreateGrudgeName_s, "CreateGrudgeName");
}

bool ForkGanonAscendingCreateManage::hasUpdateForPreDeleteCb() {
    return true;
}

void ForkGanonAscendingCreateManage::calc_() {
    act::updateActorPool(&mActorPool);
}

bool ForkGanonAscendingCreateManage::updateForPreDelete() {
    act::deleteActorPool(&mActorPool);
    return true;
}

bool ForkGanonAscendingCreateManage::handleMessage_(const ksys::Message* message) {
    if (!mMessageReceiver.receive(*message))
        return false;
    const auto& data = mMessageReceiver.mPayload.getData();
    act::placeActorPoolEntryAtMtx(&mActorPool, data.mtx, data.time);
    mMessageReceiver.reset();
    return true;
}

}  // namespace uking::action
