#pragma once

#include "Game/Actor/Behavior/behaviorOnChangeXLinkCreate.h"

namespace uking::behavior {

class OnChangeXLinkCreateTrgDrop : public OnChangeXLinkCreate {
    SEAD_RTTI_OVERRIDE(OnChangeXLinkCreateTrgDrop, OnChangeXLinkCreate)
public:
    explicit OnChangeXLinkCreateTrgDrop(const InitArg& arg);
    ~OnChangeXLinkCreateTrgDrop() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    void emitXLink() override;

protected:
    bool* mIsDrop_a{};
};
KSYS_CHECK_SIZE_NX150(OnChangeXLinkCreateTrgDrop, 0x48);

}  // namespace uking::behavior
