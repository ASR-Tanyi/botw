#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Sound/sndSoundMgr.h"
#include "KingSystem/Utils/Types.h"

namespace al {
class ByamlIter;
}

namespace ksys::xlink {
class XLink;
}

namespace ksys::evt {

class Event;

/// Loads the effects and sounds of an event and creates an actor that plays them.
class EventXlinkInfo {
public:
    EventXlinkInfo();
    virtual ~EventXlinkInfo();

    /// Loads the effects and sounds asynchronously.
    void init(bool x, const al::ByamlIter& event_info, sead::Heap* heap, res::Handle* pack_handle);
    /// @return whether the load has finished.
    bool finishLoad(bool x);
    /// Initializes the lists of effects and sounds that are hidden during the event.
    void initHiddenAssets(sead::Heap* heap, const al::ByamlIter& event_info,
                          const sead::SafeString& event_name, const sead::SafeString& entry_point);

    void onEventStart(Event* event);
    void reset();

    xlink::XLink* getXLink();

    bool isSoundHidden(const sead::SafeString& actor_name, const sead::SafeString& key) const;
    s32 getNumHiddenEffects() const { return mHiddenEffects.size(); }
    const sead::SafeString& getHiddenEffectActor(s32 idx) const;
    const sead::SafeString& getHiddenEffectInstance(s32 idx) const;
    const sead::SafeString& getHiddenEffectKey(s32 idx) const;

    bool isLoading() const { return mIsLoadingEffects || mIsLoadingSounds; }

private:
    struct HiddenAsset {
        sead::SafeString actor;
        sead::SafeString instance;
        sead::SafeString key;
    };

    bool requestCreateActor();
    /// @return whether the lock-on effects of remains cannons need to be hidden.
    bool shouldHideCannonLockOn(const sead::SafeString& event_name,
                                const sead::SafeString& entry_point) const;

    act::BaseProcHandle mActorHandle;
    act::BaseProcLink mActorLink;
    sead::Buffer<HiddenAsset> mHiddenEffects;
    sead::Buffer<HiddenAsset> mHiddenSounds;
    sead::FixedSafeString<64> mSLinkUser;
    snd::SoundResHandle mSoundResHandle;
    bool mIsLoadingSounds = false;
    sead::FixedSafeString<64> mELinkUser;
    res::Handle mEffectResHandle;
    bool mIsLoadingEffects = false;
    sead::Heap* mHeap = nullptr;
    bool _180 = false;
    bool _181 = false;
    bool mIsActorRequested = false;
};
KSYS_CHECK_SIZE_NX150(EventXlinkInfo, 0x188);

}  // namespace ksys::evt
