#pragma once

#include <container/seadBuffer.h>
#include <gsys/gsysModelAccessKey.h>
#include "KingSystem/ActorSystem/actActorBind.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// Copies the transforms of the bones of another actor to the bones with the same names.
class BoneCopyActorBind : public ActorBind {
public:
    BoneCopyActorBind();
    ~BoneCopyActorBind() override { finalize(); }

    // 0x0000007100e4da54
    void init(sead::Heap* heap, gsys::Model* model);
    // 0x0000007100e4db7c
    void finalize();

    bool update(Actor* actor) override;
    bool updateAfterWorldMatrix(Actor* actor) override;

private:
    enum class State {
        Uninitialized = 0,
        SearchBones = 1,
        Ready = 2,
    };

    struct BonePair {
        gsys::BoneAccessKeyEx src;
        gsys::BoneAccessKeyEx dest;
    };

    /* 0x28 */ sead::Buffer<BonePair> mBones;
    /* 0x38 */ s32 mNumBones = 0;
    /* 0x3c */ State mState = State::Uninitialized;
    /* 0x40 */ bool mIgnoreScale = false;
};
KSYS_CHECK_SIZE_NX150(BoneCopyActorBind, 0x48);

}  // namespace ksys::act
