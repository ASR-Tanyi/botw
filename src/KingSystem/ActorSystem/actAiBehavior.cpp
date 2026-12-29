#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actAiClassDef.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/ActorSystem/behaviorDummyBehavior.h"
#include "KingSystem/Resource/Actor/resResourceAIProgram.h"

namespace ksys::act::ai {

Behavior::Behavior(const InitArg& arg)
    : mActor(arg.actor), mDefIdx(static_cast<s16>(arg.def_idx)) {}

inline res::AIProgram* Behavior::getAIProg() const {
    return mActor->getParam()->getRes().mAIProgram;
}

bool Behavior::init(sead::Heap* heap) {
    AIDefSet set;
    set.dynamic_params.num_params = 0;
    set.ai_tree_params.num_params = 0;

    auto* inst = AIClassDef::instance();
    const auto& def = getAIProg()->getBehaviors()[mDefIdx];
    inst->getDef(def.mClassName, &set, AIDefType::Behavior);

    if (!mActor->getRootAi()->loadMapUnitParams(set.map_unit_params, heap))
        return false;
    if (!mActor->getRootAi()->loadAITreeParams(set.ai_tree_params, heap))
        return false;

    loadParams();
    return init_(heap);
}

inline void Behavior::updatePendingState(Behavior** pending_list) {
    switch (mPendingState) {
    case PendingState::None:
    case PendingState::Cancelled:
        if (mNextPending == nullptr && mPendingState == PendingState::None) {
            mNextPending = *pending_list;
            *pending_list = this;
        }
        mPendingState = mActiveCount != 0 ? PendingState::Enter : PendingState::Leave;
        return;
    case PendingState::Enter:
        if (mActiveCount != 0)
            return;
        break;
    case PendingState::Leave:
        if (mActiveCount == 0)
            return;
        break;
    }
    // The pending enter/leave was undone before it could be processed.
    mPendingState = PendingState::Cancelled;
}

bool Behavior::activate(Behavior** active_list, Behavior** pending_list) {
    if (mActiveCount != 0) {
        ++mActiveCount;
        return false;
    }

    mNextActive = *active_list;
    *active_list = this;
    ++mActiveCount;
    updatePendingState(pending_list);
    return true;
}

bool Behavior::deactivate(Behavior** active_list, Behavior** pending_list) {
    if (mActiveCount != 0) {
        --mActiveCount;
        if (mActiveCount != 0)
            return false;
    }

    if (*active_list == this) {
        *active_list = mNextActive;
    } else {
        for (Behavior* it = *active_list; it != nullptr; it = it->mNextActive) {
            if (it->mNextActive == this) {
                it->mNextActive = mNextActive;
                break;
            }
        }
    }
    mNextActive = nullptr;
    updatePendingState(pending_list);
    return true;
}

Behavior* Behavior::processPendingLeave() {
    if (mPendingState == PendingState::Leave) {
        leave();
        mPendingState = PendingState::None;
    }
    return mNextPending;
}

Behavior* Behavior::processPendingEnter() {
    if (mPendingState == PendingState::Enter)
        enter();
    mPendingState = PendingState::None;
    return mNextPending;
}

void Behavior::processChangeChild() {
    if (mPendingState == PendingState::None || mPendingState == PendingState::Cancelled)
        onChangeChild();
}

s32 Behavior::getCalcTiming() const {
    return static_cast<s16>(getAIProg()->getBehaviors()[mDefIdx].mCalcTiming);
}

bool Behavior::isNoStop() const {
    return getAIProg()->getBehaviors()[mDefIdx].mNoStop != 0;
}

bool Behavior::getStaticParam(sead::SafeString* value, const sead::SafeString& key) const {
    return getAIProg()->getSInstParam(value, getAIProg()->getBehaviors()[mDefIdx], key);
}

bool Behavior::getStaticParam(const s32** value, const sead::SafeString& key) const {
    return getAIProg()->getSInstParam(value, getAIProg()->getBehaviors()[mDefIdx], key);
}

bool Behavior::getStaticParam(const f32** value, const sead::SafeString& key) const {
    return getAIProg()->getSInstParam(value, getAIProg()->getBehaviors()[mDefIdx], key);
}

bool Behavior::getStaticParam(const sead::Vector3f** value, const sead::SafeString& key) const {
    return getAIProg()->getSInstParam(value, getAIProg()->getBehaviors()[mDefIdx], key);
}

bool Behavior::getStaticParam(const bool** value, const sead::SafeString& key) const {
    return getAIProg()->getSInstParam(value, getAIProg()->getBehaviors()[mDefIdx], key);
}

bool Behavior::getMapUnitParam(const s32** value, const sead::SafeString& key) const {
    return mActor->getRootAi()->getMapUnitParam(value, key);
}

bool Behavior::getAITreeVariable(s32** value, const sead::SafeString& key) const {
    return mActor->getRootAi()->getAITreeVariable(value, key);
}

bool Behavior::getAITreeVariable(bool** value, const sead::SafeString& key) const {
    return mActor->getRootAi()->getAITreeVariable(value, key);
}

bool Behavior::getAITreeVariable(void** value, const sead::SafeString& key) const {
    return mActor->getRootAi()->getAITreeVariable(value, key);
}

sead::Buffer<BehaviorFactory> Behaviors::sFactories;

Behaviors::Behaviors() = default;

Behaviors::~Behaviors() {
    finalize();
}

void Behaviors::finalize() {
    for (s32 i = 0; i < mClasses.size(); ++i) {
        if (mClasses[i]) {
            delete mClasses[i];
            mClasses[i] = nullptr;
        }
    }

    mOnPreDeleteCbs.freeBuffer();
    mUpdateForPreDeleteCbs.freeBuffer();
    mClasses.freeBuffer();
}

bool Behaviors::init(Actor* actor, sead::Heap* heap) {
    const auto* aiprog = actor->getParam()->getRes().mAIProgram;

    const auto num_behaviors = aiprog->getBehaviors().size();
    if (num_behaviors == 0)
        return true;

    if (!mClasses.tryAllocBuffer(num_behaviors, heap))
        return false;
    for (s32 i = 0, n = mClasses.size(); i != n; ++i)
        mClasses(i) = nullptr;
    auto it_class = mClasses.begin();
    const auto it_class_end = mClasses.end();

    Behavior::InitArg arg;
    arg.actor = actor;
    s32 predelete_cb_num = 0;
    s32 update_cb_num = 0;
    for (; it_class != it_class_end; ++it_class) {
        arg.def_idx = it_class.getIndex();
        const char* name = aiprog->getBehaviors()[it_class.getIndex()].mClassName;

        auto* factory = getFactory(name);
        if (factory)
            *it_class = factory->create_fn(arg, heap);
        else
            *it_class = new (heap) DummyBehavior(arg);

        if (!*it_class)
            return false;

        update_cb_num += (*it_class)->hasUpdateForPreDeleteCb();
        predelete_cb_num += (*it_class)->hasPreDeleteCb();
    }

    // Allocate the callback lists.
    if (predelete_cb_num != 0) {
        if (!mOnPreDeleteCbs.tryAllocBuffer(predelete_cb_num, heap))
            return false;
        for (s32 i = 0; i < predelete_cb_num; ++i)
            mOnPreDeleteCbs(i) = nullptr;
    }

    if (update_cb_num != 0) {
        if (!mUpdateForPreDeleteCbs.tryAllocBuffer(update_cb_num, heap))
            return false;
        for (s32 i = 0; i < update_cb_num; ++i)
            mUpdateForPreDeleteCbs(i) = nullptr;
    }

    // Initialize each class.
    s32 idx_cb1 = 0, idx_cb2 = 0;
    for (auto it = mClasses.begin(), end = mClasses.end(); it != end; ++it) {
        if (!(*it)->init(heap))
            return false;

        if ((*it)->hasUpdateForPreDeleteCb()) {
            mUpdateForPreDeleteCbs[idx_cb2] = *it;
            ++idx_cb2;
        }

        if ((*it)->hasPreDeleteCb()) {
            mOnPreDeleteCbs[idx_cb1] = *it;
            ++idx_cb1;
        }
    }

    return true;
}

bool Behaviors::updateForPreDelete() const {
    bool ok = true;
    for (auto* cb : mUpdateForPreDeleteCbs) {
        if (cb)
            ok &= cb->updateForPreDelete();
    }
    return ok;
}

void Behaviors::onPreDelete() const {
    for (auto* cb : mOnPreDeleteCbs) {
        if (cb)
            cb->onPreDelete();
    }
}

BehaviorFactory* Behaviors::getFactory(const sead::SafeString& name) {
    const u32 name_hash = sead::HashCRC32::calcStringHash(name);
    const s32 idx = sFactories.binarySearch(
        name_hash, +[](const BehaviorFactory& factory, const u32& hash) {
            if (factory.hash < hash)
                return -1;
            if (factory.hash > hash)
                return 1;
            return 0;
        });
    if (idx < 0)
        return nullptr;
    return sFactories.get(idx);
}

void Behaviors::setFactories(int count, BehaviorFactory* factories) {
    sFactories.setBuffer(count, factories);
}

}  // namespace ksys::act::ai
