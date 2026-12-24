#pragma once

#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include "Game/Actor/actTimer.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

class EnemyNoticeTerror : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyNoticeTerror, ksys::act::ai::Ai)
public:
    explicit EnemyNoticeTerror(const InitArg& arg);
    ~EnemyNoticeTerror() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    struct TerrorSource {
        enum class Flag : u8 {
            Valid = 1,
            _2 = 2,
        };

        TerrorSource() = default;
        TerrorSource(const TerrorSource& other) { *this = other; }
        ~TerrorSource() = default;

        TerrorSource& operator=(const TerrorSource& other) {
            link = other.link;
            flags = other.flags;
            pos = other.pos;
            return *this;
        }

        bool operator==(const TerrorSource& other) const {
            return link == other.link || flags.getDirect() == other.flags.getDirect();
        }

        void reset() {
            link.reset();
            flags.makeAllZero();
        }

        void getPos(sead::Vector3f* out);

        ksys::act::BaseProcLink link;
        sead::Vector3f pos;
        sead::TypedBitFlag<Flag> flags;
    };

    virtual bool findTerrorSource(TerrorSource* source);
    virtual void changeToEscape();
    virtual void noticeTerrorSource();

    bool isTerrorSourceGone() const;
    /// @return false if there is no terror source.
    bool getSourcePos(sead::Vector3f* pos);
    void changeToGaze();
    void changeToNotice();
    void onSourceChanged(TerrorSource source) {}

    // static_param at offset 0x38
    const int* mWaitTime_s{};
    // static_param at offset 0x40
    const float* mNoWarnDist_s{};
    // static_param at offset 0x48
    const float* mNoWarnHeightMin_s{};
    // static_param at offset 0x50
    const float* mNoWarnHeightMax_s{};
    // static_param at offset 0x58
    const float* mNoTerrorDist_s{};
    TerrorSource mSource;
    TerrorSource mPrevSource;
    act::RandomTimer mWaitTimer;
};

}  // namespace uking::ai
