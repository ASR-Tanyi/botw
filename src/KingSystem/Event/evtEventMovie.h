#pragma once

#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {
class DemoVoiceTrigger;
}

namespace ksys::evt {

/// An event that plays a movie.
class EventMovie : public Event {
    SEAD_RTTI_OVERRIDE(EventMovie, Event)
public:
    explicit EventMovie(const InitArg& arg);
    ~EventMovie() override;

    void m4() override;
    f32 getFrameCount() const override;
    s32 getType() const override;
    void printStatus(sead::BufferedSafeString* status) override;

    void init_() override;
    void calc_() override;
    void start_() override;
    bool isFinished_() override;
    void createResource() override;
    void m16() override;
    void m17() override;

private:
    enum class TriggerType : s32 {
        TimelineVoice = 0,
        XlinkEmits = 1,
        UiTexts = 2,
        FadeOuts = 3,
        TimelineRumble = 4,
    };

    struct Voice {
        uking::action::DemoVoiceTrigger* action = nullptr;
        bool used = false;
    };

    struct Trigger {
        enum class State : s32 {
            NotStarted = 0,
            Started = 1,
            Finished = 2,
        };

        State state = State::NotStarted;
        Voice* voice = nullptr;
    };

    // 0x0000007100dbc07c
    void handleMovieEvent(TriggerType type, Trigger* trigger, const al::ByamlIter& iter);

    /// This is empty for text only movies.
    sead::FixedSafeString<64> mMoviePath;
    sead::SafeArray<sead::Buffer<Trigger>, 5> mTriggers;
    sead::Buffer<Voice> mVoices;
    sead::SafeArray<al::ByamlIter, 5> mTriggerIters;
    f32 mTextOnlyFrameCount;
    s32 mNumFinishedFrames;
};
KSYS_CHECK_SIZE_NX150(EventMovie, 0x730);

}  // namespace ksys::evt
