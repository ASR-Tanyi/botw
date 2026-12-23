#pragma once

#include <gsys/gsysModelAccessKey.h>
#include "Game/Actor/Behavior/behaviorXLinkCreateBase.h"

namespace uking::behavior {

class XLinkCreateModelTracks : public XLinkCreateBase {
    SEAD_RTTI_OVERRIDE(XLinkCreateModelTracks, XLinkCreateBase)
public:
    explicit XLinkCreateModelTracks(const InitArg& arg);
    ~XLinkCreateModelTracks() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    void getXLinkEndPos(sead::Vector3f* pos) override;
    void getXLinkStartPos(sead::Vector3f* pos) override;

protected:
    sead::Vector3f _78;
};
KSYS_CHECK_SIZE_NX150(XLinkCreateModelTracks, 0x88);

}  // namespace uking::behavior
