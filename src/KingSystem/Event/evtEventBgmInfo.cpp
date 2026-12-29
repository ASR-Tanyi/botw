#include "KingSystem/Event/evtEventBgmInfo.h"
#include "KingSystem/Sound/sndSoundMgr.h"
#include "KingSystem/Utils/Byaml/Byaml.h"

namespace ksys::evt {

EventBgmInfo::EventBgmInfo() = default;

EventBgmInfo::~EventBgmInfo() {
    for (s32 i = 0; i < mBgmNames.size(); ++i) {
        if (!mBgmNames[i].isEmpty())
            snd::SoundMgr::instance()->getMusicMgr()->event_bgm_mgr->unload(mBgmNames[i]);
    }
    mBgmNames.freeBuffer();

    if (!mEventName.isEmpty())
        snd::SoundMgr::instance()->getResourceMgr()->get828().sub_710105C96C(mEventName);
}

void EventBgmInfo::init(const sead::SafeString& event_name, sead::Heap* heap, bool is_timeline,
                        const al::ByamlIter& event_info, res::Handle* pack_handle) {
    if (is_timeline) {
        mEventName = event_name;
        snd::SoundMgr::instance()->get98()->loadEventSound(mEventName, pack_handle);
    }

    al::ByamlIter bgm_iter;
    if (!event_info.tryGetIterByKey(&bgm_iter, "bgm"))
        return;

    const s32 num_bgm = bgm_iter.getSize();
    if (num_bgm <= 0)
        return;

    mBgmNames.tryAllocBuffer(num_bgm, heap);
    for (s32 i = 0; i < num_bgm; ++i) {
        al::ByamlIter iter;
        if (!bgm_iter.tryGetIterByIndex(&iter, i))
            continue;

        const char* name;
        if (!iter.tryGetStringByKey(&name, "name"))
            continue;

        if (snd::SoundMgr::instance()->getMusicMgr()->event_bgm_mgr->load(name))
            mBgmNames[i].format(name);
    }
}

bool EventBgmInfo::finishLoad(const sead::SafeString&) {
    bool finished = true;
    if (!mEventName.isEmpty())
        finished = snd::SoundMgr::instance()->get98()->event_sound_loader.finishLoad(mEventName);

    for (s32 i = 0; i < mBgmNames.size(); ++i) {
        if (mBgmNames[i].isEmpty())
            continue;
        if (!snd::SoundMgr::instance()->getMusicMgr()->event_bgm_mgr->finishLoad(mBgmNames[i])) {
            finished = false;
            break;
        }
    }
    return finished;
}

}  // namespace ksys::evt
