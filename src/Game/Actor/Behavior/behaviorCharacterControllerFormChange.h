#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class CharacterControllerFormChange : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(CharacterControllerFormChange, ksys::act::ai::Behavior)
public:
    explicit CharacterControllerFormChange(const InitArg& arg);
    ~CharacterControllerFormChange() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mEnterState_s{};
    const bool* mIsRestoreWhenLeave_s{};
    s32 _38 = -1;
    s32 _3c = -1;
};
KSYS_CHECK_SIZE_NX150(CharacterControllerFormChange, 0x40);

}  // namespace uking::behavior
