#include "Game/Actor/actActorOption.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"

namespace uking::act {

ksys::act::BaseProc* ActorOption::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) ActorOption(arg);
}

ActorOption::ActorOption(const CreateArg& arg) : DynamicActor(arg) {
    _1c0 = 1;
}

bool ActorOption::prepareInit_(sead::Heap* heap, PrepareArg& arg) {
    if (!constructActorAtk(heap))
        return false;
    if (!initContactCollector(heap))
        return false;
    if (getContactCollector() && mContactCollector && !mContactCollector->init(heap, nullptr))
        return false;
    if (!createDamageMgr(heap))
        return false;

    auto* model_bind = new (heap) ksys::act::ModelBindInfo;
    mModelBind = model_bind;
    if (!mModelBind)
        return false;
    setModelBindInfo(model_bind);

    if (getDamageMgr())
        mDamageInfo = new DamageInfo;
    return true;
}

void ActorOption::preDelete2_(const PreDeleteArg& arg) {
    if (mDamageInfo) {
        delete mDamageInfo;
        mDamageInfo = nullptr;
    }

    if (mModelBind) {
        resetModelBindInfo(mModelBind);
        delete mModelBind;
        mModelBind = nullptr;
    }

    if (mContactCollector) {
        mContactCollector->free();
        delete mContactCollector;
        mContactCollector = nullptr;
    }

    destroyDamageMgr();
    destroyActorAtk();
}

void ActorOption::attachToBone(ksys::act::Actor* parent, const sead::SafeString& bone_name,
                               const sead::Vector3f& translate, const sead::Vector3f& rotate) {
    mParentLink.acquire(parent, false);

    auto* model_bind = sead::DynamicCast<ksys::act::ModelBindInfo>(mModelBind);
    if (!model_bind)
        return;
    model_bind->acquire(parent);
    model_bind->setBone(bone_name);
    model_bind->setOffsetMtx(rotate, translate);
}

bool ActorOption::shouldUnload(void* x) {
    if (mParentLink.hasProc())
        return false;
    return shouldUnloadBecauseOfDistance(x);
}

ksys::act::BaseProcLink&
ActorOption::getParentLink(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* proc = accessor.getProc();
    if (!sead::IsDerivedFrom<ActorOption>(proc))
        return ksys::act::getDummyBaseProcLink();
    return static_cast<ActorOption*>(proc)->mParentLink;
}

ksys::act::Actor* ActorOption::m31() {
    return sead::DynamicCast<ksys::act::Actor>(mParentLink.getProc(nullptr, nullptr));
}

ksys::act::Actor* ActorOption::m48() {
    return sead::DynamicCast<ksys::act::Actor>(mParentLink.getProc(nullptr, nullptr));
}

}  // namespace uking::act
