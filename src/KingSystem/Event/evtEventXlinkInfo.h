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

namespace ksys::evt {

class Event;

// TODO: incomplete
class EventXlinkInfo {
public:
    // 0x0000007100dc8ca8
    EventXlinkInfo();
    virtual ~EventXlinkInfo();

    // 0x0000007100dc8ee8
    void init(bool x, const al::ByamlIter& event_info, sead::Heap* heap, res::Handle* pack_handle);
    // 0x0000007100dc9208
    bool finishLoad(bool x);
    // 0x0000007100dc9828
    void sub_7100DC9828(sead::Heap* heap, const al::ByamlIter& event_info,
                        const sead::SafeString& event_name, const sead::SafeString& entry_point);

    // 0x0000007100dc96a0
    void onEventStart(Event* event);
    // 0x0000007100dc9780
    void reset();

    bool isLoading() const { return mIsLoadingEffects || mIsLoadingSounds; }

private:
    act::BaseProcHandle mActorHandle;
    act::BaseProcLink mActorLink;
    u8 _28[0x48 - 0x28];
    sead::FixedSafeString<64> mSLinkUser;
    u8 _a0[0xc0 - 0xa0];
    bool mIsLoadingSounds = false;
    sead::FixedSafeString<64> mELinkUser;
    res::Handle mEffectResHandle;
    bool mIsLoadingEffects = false;
    sead::Heap* mHeap = nullptr;
    bool _180 = false;
    bool _181 = false;
    bool _182 = false;
};
KSYS_CHECK_SIZE_NX150(EventXlinkInfo, 0x188);

}  // namespace ksys::evt
