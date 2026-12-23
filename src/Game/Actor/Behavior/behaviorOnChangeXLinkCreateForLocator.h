#pragma once

#include "Game/Actor/Behavior/behaviorOnChangeXLinkCreate.h"

namespace uking::behavior {

class OnChangeXLinkCreateForLocator : public OnChangeXLinkCreate {
    SEAD_RTTI_OVERRIDE(OnChangeXLinkCreateForLocator, OnChangeXLinkCreate)
public:
    explicit OnChangeXLinkCreateForLocator(const InitArg& arg);
    ~OnChangeXLinkCreateForLocator() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void emitXLink() override;
    void loadParams() override;

protected:
    const s32* mEmitSourceType_s{};
    sead::SafeString mTargetLocaterName_s{};
    s32 _58 = 0;
    void* _60 = nullptr;
    bool _68 = false;
};
KSYS_CHECK_SIZE_NX150(OnChangeXLinkCreateForLocator, 0x70);

}  // namespace uking::behavior
