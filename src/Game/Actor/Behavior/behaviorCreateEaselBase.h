#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"

namespace uking::behavior {

class CreateEaselBase : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(CreateEaselBase, ksys::act::ai::Behavior)
public:
    explicit CreateEaselBase(const InitArg& arg);
    ~CreateEaselBase() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    virtual const char* getActorName() const { return mActorName_s.cstr(); }
    virtual bool shouldWakeCreatedActor() const { return true; }

protected:
    const bool* mIsNoSystemDelete_s{};
    sead::SafeString mActorName_s{};
    const sead::Vector3f* mOffset_s{};
    ksys::act::BaseProcHandle mHandle;
};

}  // namespace uking::behavior
