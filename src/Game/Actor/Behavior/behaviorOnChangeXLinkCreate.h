#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class OnChangeXLinkCreate : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(OnChangeXLinkCreate, ksys::act::ai::Behavior)
public:
    explicit OnChangeXLinkCreate(const InitArg& arg);
    ~OnChangeXLinkCreate() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    void onChangeChild() override;
    virtual void emitXLink();

protected:
    const bool* mDoOnChangeAI_s{};
    sead::SafeString mKey_s{};
};
KSYS_CHECK_SIZE_NX150(OnChangeXLinkCreate, 0x40);

}  // namespace uking::behavior
