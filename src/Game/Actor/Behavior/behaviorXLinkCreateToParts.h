#pragma once

#include "Game/Actor/Behavior/behaviorXLinkCreateBase.h"

namespace uking::behavior {

class XLinkCreateToParts : public XLinkCreateBase {
    SEAD_RTTI_OVERRIDE(XLinkCreateToParts, XLinkCreateBase)
public:
    explicit XLinkCreateToParts(const InitArg& arg);
    ~XLinkCreateToParts() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    void getXLinkEndPos(sead::Vector3f* pos) override;
    void getXLinkStartPos(sead::Vector3f* pos) override;

protected:
    sead::SafeString mPartsName_s{};
    const sead::Vector3f* mOffset_s{};
};
KSYS_CHECK_SIZE_NX150(XLinkCreateToParts, 0x90);

}  // namespace uking::behavior
