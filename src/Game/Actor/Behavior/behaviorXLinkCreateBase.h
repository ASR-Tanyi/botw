#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Behavior/behaviorOnStateXLinkCreate.h"

namespace uking::behavior {

class XLinkCreateBase : public OnStateXLinkCreate {
    SEAD_RTTI_OVERRIDE(XLinkCreateBase, OnStateXLinkCreate)
public:
    explicit XLinkCreateBase(const InitArg& arg);
    ~XLinkCreateBase() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void updateEmitterTransformBetweenPoints();
    void calc() override;
    void leave() override;
    void loadParams() override;
    virtual void getXLinkStartPos(sead::Vector3f* pos) {}
    virtual void getXLinkEndPos(sead::Vector3f* pos) {}
};

}  // namespace uking::behavior
