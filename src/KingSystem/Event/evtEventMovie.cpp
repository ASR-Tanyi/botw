#include "KingSystem/Event/evtEventMovie.h"
#include "Game/Actor/Action/actionDemoVoiceTrigger.h"
#include "KingSystem/AOC/aocManager.h"
#include "KingSystem/Event/evtIGameEventSystem.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Movie/movMoviePlayer.h"

namespace ksys::evt {

EventMovie::EventMovie(const InitArg& arg) : Event(arg) {
    if (arg.text_only_movie) {
        mMoviePath.clear();
    } else {
        mMoviePath.format("Movie/%s", arg.movie);
        if (auto* mgr = aoc::Manager::instance())
            mgr->changeMoviePath(mMoviePath);
    }

    if (arg.info) {
        const char* keys[] = {"timeline_voice", "xlink_emits", "ui_texts", "fade_outs",
                              "timeline_rumble"};
        for (s32 i = 0; i < 5; ++i) {
            auto& iter = mTriggerIters.mBuffer[i];
            if (!arg.info->tryGetIterByKey(&iter, keys[i]))
                continue;
            const s32 num_triggers = iter.getSize();
            if (num_triggers > 0)
                mTriggers.mBuffer[i].tryAllocBuffer(num_triggers, arg.heap);
        }
    }

    mVoices.tryAllocBuffer(4, arg.heap);
    for (s32 i = 0; i < mVoices.size(); ++i) {
        act::ai::ActionBase::InitArg action_arg;
        action_arg.actor = nullptr;
        mVoices[i].action = new (arg.heap) uking::action::DemoVoiceTrigger(action_arg);
        mVoices[i].action->allocVoiceEmitter(arg.heap);
        mVoices[i].used = false;
    }

    mTextOnlyFrameCount = 0;
    mNumFinishedFrames = 0;
}

EventMovie::~EventMovie() {
    for (auto& triggers : mTriggers.mBuffer)
        triggers.freeBuffer();

    if (mVoices.isBufferReady()) {
        for (s32 i = 0; i < mVoices.size(); ++i) {
            if (mVoices[i].action)
                delete mVoices[i].action;
        }
        mVoices.freeBuffer();
    }
}

void EventMovie::start_() {
    if (mMoviePath.isEmpty())
        return;

    MoviePlayer::instance()->play(mMoviePath);
    mFlags.reset(Flag::_2000);
    mFlags.set(Flag::_400);

    for (auto& triggers : mTriggers.mBuffer) {
        if (!triggers.isBufferReady())
            continue;
        for (s32 i = 0; i < triggers.size(); ++i)
            triggers(i).state = Trigger::State::NotStarted;
    }
}

bool EventMovie::isFinished_() {
    if (mMoviePath.isEmpty())
        return mNumFinishedFrames > 120;
    return MoviePlayer::instance()->isFinished();
}

f32 EventMovie::getFrameCount() const {
    if (mMoviePath.isEmpty())
        return mTextOnlyFrameCount;
    return MoviePlayer::instance()->getFrameCount();
}

void EventMovie::printStatus(sead::BufferedSafeString* status) {
    if (isPlaying())
        status->format("%5.2f 【ムービー再生】", getFrameCount());
    else
        status->format(mHandler->getStatus());
}

s32 EventMovie::getType() const {
    return mMoviePath.isEmpty() ? 3 : 2;
}

void EventMovie::init_() {}

void EventMovie::createResource() {}

void EventMovie::m16() {}

void EventMovie::m17() {}

}  // namespace ksys::evt
