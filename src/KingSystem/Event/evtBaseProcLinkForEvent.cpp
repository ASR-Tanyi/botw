#include "KingSystem/Event/evtBaseProcLinkForEvent.h"
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Event/evtCallArg.h"
#include "KingSystem/Event/evtInfoData.h"
#include "KingSystem/Utils/Byaml/Byaml.h"

namespace ksys::evt {

BaseProcLinkForEvent::BaseProcLinkForEvent() {
    reset();
}

void BaseProcLinkForEvent::init(const CallArg& arg) {
    mMtx = arg.mtx;
    mHasMtx = arg.has_mtx;
    _188 = arg._31;
    _178 = arg._32;
    _179 = arg._33;
    mMetadata = *arg.metadata;
    _180 = arg._40;
    mIsAcquired = arg.actor ? mLink.acquire(arg.actor, false) : true;

    al::ByamlIter iter;
    if (!InfoData::instance()->getEntry(&iter, arg.metadata->getEventName(),
                                        arg.metadata->getEntryPointName()))
        return;

    const char* mode = nullptr;
    if (iter.tryGetStringByKey(&mode, "mode") && sead::SafeString(mode) == "Async") {
        mMetadata.setPriority(Metadata::cAsyncPriority);
        mMetadata.setAsync(true);
    }

    if (arg.metadata->getEventName() == "SDemo_D-6" ||
        mMetadata.getPriority() == Metadata::cAsyncPriority ||
        arg.metadata->getEventName().startsWith("Demo")) {
        return;
    }

    bool is_pause_non_demo_member = true;
    iter.tryGetBoolByKey(&is_pause_non_demo_member, "is_pause_non_demo_member");
    if (!is_pause_non_demo_member)
        mMetadata.setPriority(Metadata::cAsyncPriority);
}

BaseProcLinkForEvent::BaseProcLinkForEvent(const Metadata& metadata, act::Actor* actor) {
    CallArg arg;
    arg.metadata = &metadata;
    arg.actor = actor;
    init(arg);
}

BaseProcLinkForEvent::BaseProcLinkForEvent(const CallArg& arg) {
    init(arg);
}

void BaseProcLinkForEvent::assign(const BaseProcLinkForEvent& other) {
    CallArg arg;
    arg.mtx = other.mMtx;
    arg.has_mtx = other.mHasMtx;
    arg._31 = other._188;
    arg._32 = other._178;
    arg._33 = other._179;
    arg.metadata = &other.mMetadata;
    arg._40 = other._180;
    auto* actor = sead::DynamicCast<act::Actor>(other.mLink.getProc(nullptr, nullptr));
    arg.actor = sead::DynamicCast<act::Actor>(actor);
    init(arg);
}

act::Actor* BaseProcLinkForEvent::getActor() const {
    auto* actor = sead::DynamicCast<act::Actor>(mLink.getProc(nullptr, nullptr));
    return sead::DynamicCast<act::Actor>(actor);
}

void BaseProcLinkForEvent::reset() {
    _188 = false;
    _178 = false;
    _179 = false;
    mHasMtx = false;
    mMtx.makeZero();
    mMetadata.reset();
    _180 = nullptr;
    mLink.reset();
    mIsAcquired = false;
}

void BaseProcLinkForEvent::init(act::Actor* actor, const Metadata& metadata) {
    CallArg arg;
    arg.metadata = &metadata;
    arg.actor = actor;
    init(arg);
}

}  // namespace ksys::evt
