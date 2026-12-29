#include "KingSystem/Event/evtEventXlinkInfo.h"
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcHeapMgr.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/XLink/xlinkHandles.h"

namespace ksys::evt {

EventXlinkInfo::EventXlinkInfo() = default;

EventXlinkInfo::~EventXlinkInfo() {
    if (auto* actor = sead::DynamicCast<act::Actor>(mActorLink.getProc(nullptr)))
        actor->deleteLater(act::BaseProc::DeleteReason::_0);
    mActorHandle.deleteProc();
    mHiddenEffects.freeBuffer();
    mHiddenSounds.freeBuffer();
}

void EventXlinkInfo::init(bool x, const al::ByamlIter& event_info, sead::Heap* heap,
                          res::Handle* pack_handle) {
    const char* elink_user_c = "";
    event_info.tryGetStringByKey(&elink_user_c, "elink_user");
    const sead::SafeString elink_user = elink_user_c;

    const char* slink_user_c = "";
    event_info.tryGetStringByKey(&slink_user_c, "slink_user");
    const sead::SafeString slink_user = slink_user_c;

    if (elink_user.isEmpty() && slink_user.isEmpty())
        return;

    mHeap = heap ? heap : act::BaseProcHeapMgr::instance()->getHeap();
    _180 = x;
    mSLinkUser = slink_user;
    mELinkUser = elink_user;

    if (!slink_user.isEmpty()) {
        snd::SoundMgr::instance()->getResourceMgr()->loadBars(slink_user, &mSoundResHandle, heap,
                                                              false, false, pack_handle);
        mIsLoadingSounds = true;
    }

    if (!elink_user.isEmpty()) {
        res::LoadRequest request;
        request.mLoadDataAlignment = 0x4000;
        request.mRequester = elink_user;
        request.mPackHandle = pack_handle;
        const sead::FormatFixedSafeString<128> path("Effect/%s.esetlist", elink_user.cstr());
        mEffectResHandle.requestLoad(path, &request);
        mIsLoadingEffects = true;
    }

    _181 = true;
}

bool EventXlinkInfo::finishLoad(bool x) {
    if (mELinkUser.isEmpty() && mSLinkUser.isEmpty())
        return true;

    if (!_181)
        return false;

    if (mIsLoadingEffects) {
        if (!mEffectResHandle.isReady())
            return false;
        mIsLoadingEffects = false;
    }

    bool skip_actor = false;
    if (!mIsActorRequested) {
        skip_actor = x;
        if (requestCreateActor()) {
            skip_actor = false;
            mIsActorRequested = true;
        }
    }

    if (mIsLoadingSounds) {
        if (!mSoundResHandle.finishLoad(mSLinkUser, nullptr))
            return false;
        mIsLoadingSounds = false;
    }

    if (skip_actor)
        return true;

    if (!mIsActorRequested)
        return false;

    if (!mActorHandle.isAllocatedOrFailed())
        return true;

    if (mActorHandle.isProcReady()) {
        auto* actor = static_cast<act::Actor*>(mActorHandle.releaseProc());
        actor->getActorFlags2().set(act::Actor::ActorFlag2::NoDistanceCheck);
        mActorLink.acquire(actor, false);
        if (mSoundResHandle.isLoaded()) {
            if (auto* xlink = getXLink())
                xlink->setAssetInfoReader(&mSoundResHandle);
        }
        return true;
    }

    const bool failed = mActorHandle.hasProcCreationFailed();
    if (x || !failed)
        return failed;

    mIsActorRequested = false;
    if (requestCreateActor())
        mIsActorRequested = true;
    return false;
}

bool EventXlinkInfo::requestCreateActor() {
    sead::FixedSafeString<128> user;
    user.appendWithFormat("xlink:%s,%s", mELinkUser.cstr(), mSLinkUser.cstr());

    act::InstParamPack params;
    params->add(user, "@MU");
    if (_180) {
        params->addSystemBits();
        act::BaseProcHeapMgr::instance()->getHeap();
    }

    if (mActorHandle.hasProcCreationFailed())
        mActorHandle.deleteProcIfFailed();

    return act::ActorCreator::instance()->requestCreateActor("DemoXLinkActor", mHeap, &mActorHandle,
                                                             &params, nullptr, 1);
}

xlink::XLink* EventXlinkInfo::getXLink() {
    if (mActorLink.hasProc()) {
        act::ActorLinkConstDataAccess accessor;
        if (act::acquireActor(&mActorLink, &accessor))
            return accessor.getXLink();
    }
    return nullptr;
}

void EventXlinkInfo::onEventStart(Event* event) {
    auto* actor = sead::DynamicCast<act::Actor>(mActorLink.getProc(nullptr));
    if (!actor)
        return;

    if (mActorHandle.isAllocatedOrFailed())
        mActorHandle.releaseAndWakeProc();
    else
        actor->wakeUp(act::BaseProc::SleepWakeReason::_0);
    actor->x_15(event, nullptr);
}

void EventXlinkInfo::reset() {
    auto* actor = sead::DynamicCast<act::Actor>(mActorLink.getProc(nullptr));
    if (!actor)
        return;

    actor->sleep(act::BaseProc::SleepWakeReason::_0);
    actor->sub_71011C98F8();
}

void EventXlinkInfo::initHiddenAssets(sead::Heap* heap, const al::ByamlIter& event_info,
                                      const sead::SafeString& event_name,
                                      const sead::SafeString& entry_point) {
    static constexpr const char* sLockOnKeys[] = {
        "LockOn",
        "LockOnCore",
        "LockOnCore_InBarrier",
        "LockOnSign",
    };

    const bool hide_lock_on = shouldHideCannonLockOn(event_name, entry_point);
    s32 num_sounds = hide_lock_on ? 4 : 0;
    s32 num_effects = num_sounds;

    al::ByamlIter hidden_iter;
    s32 num_assets = 0;
    if (event_info.tryGetIterByKey(&hidden_iter, "xlink_hidden")) {
        num_assets = hidden_iter.getSize();
        for (s32 i = 0; i < num_assets; ++i) {
            al::ByamlIter iter;
            hidden_iter.tryGetIterByIndex(&iter, i);
            bool is_effect = false;
            iter.tryGetBoolByKey(&is_effect, "is_effect");
            num_effects += is_effect;
            bool is_sound = false;
            iter.tryGetBoolByKey(&is_sound, "is_sound");
            num_sounds += is_sound;
        }
    }

    if (num_effects > 0)
        mHiddenEffects.tryAllocBuffer(num_effects, heap);
    if (num_sounds > 0)
        mHiddenSounds.tryAllocBuffer(num_sounds, heap);

    s32 effect_idx = 0;
    s32 sound_idx = 0;
    for (s32 i = 0; i < num_assets; ++i) {
        al::ByamlIter iter;
        hidden_iter.tryGetIterByIndex(&iter, i);

        const char* actor;
        iter.tryGetStringByKey(&actor, "actor");
        const char* instance;
        iter.tryGetStringByKey(&instance, "instance");
        const char* key;
        iter.tryGetStringByKey(&key, "key");
        bool is_effect = false;
        iter.tryGetBoolByKey(&is_effect, "is_effect");
        bool is_sound = false;
        iter.tryGetBoolByKey(&is_sound, "is_sound");

        if (is_effect) {
            mHiddenEffects[effect_idx].actor = actor;
            mHiddenEffects[effect_idx].instance = instance;
            mHiddenEffects[effect_idx].key = key;
            ++effect_idx;
        }
        if (is_sound) {
            mHiddenSounds[sound_idx].actor = actor;
            mHiddenSounds[sound_idx].instance = instance;
            mHiddenSounds[sound_idx].key = key;
            ++sound_idx;
        }
    }

    if (hide_lock_on) {
        for (s32 i = 0; i < 4; ++i) {
            mHiddenEffects[effect_idx].actor = "RemainsElectricCannon";
            mHiddenEffects[effect_idx].instance = "";
            mHiddenEffects[effect_idx].key = sLockOnKeys[i];
            mHiddenSounds[sound_idx].actor = "RemainsElectricCannon";
            mHiddenSounds[sound_idx].instance = "";
            mHiddenSounds[sound_idx].key = sLockOnKeys[i];
            ++effect_idx;
            ++sound_idx;
        }
    }
}

bool EventXlinkInfo::shouldHideCannonLockOn(const sead::SafeString& event_name,
                                            const sead::SafeString& entry_point) const {
    if (event_name == "Demo709_0" || event_name == "Demo721_0")
        return false;
    if (event_name == "Electric_Relic" && (entry_point == "Electric_Relic_BattleField01" ||
                                           entry_point == "Electric_Relic_BattleField02" ||
                                           entry_point == "Electric_Relic_BattleField03")) {
        return false;
    }
    return true;
}

bool EventXlinkInfo::isSoundHidden(const sead::SafeString& actor_name,
                                   const sead::SafeString& key) const {
    for (s32 i = 0; i < mHiddenSounds.size(); ++i) {
        if (mHiddenSounds[i].actor == actor_name && mHiddenSounds[i].key == key)
            return true;
    }
    return false;
}

const sead::SafeString& EventXlinkInfo::getHiddenEffectActor(s32 idx) const {
    return mHiddenEffects[idx].actor;
}

const sead::SafeString& EventXlinkInfo::getHiddenEffectInstance(s32 idx) const {
    return mHiddenEffects[idx].instance;
}

const sead::SafeString& EventXlinkInfo::getHiddenEffectKey(s32 idx) const {
    return mHiddenEffects[idx].key;
}

}  // namespace ksys::evt
