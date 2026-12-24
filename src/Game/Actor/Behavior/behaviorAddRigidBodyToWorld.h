#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class AddRigidBodyToWorld : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(AddRigidBodyToWorld, ksys::act::ai::Behavior)
public:
    explicit AddRigidBodyToWorld(const InitArg& arg);
    ~AddRigidBodyToWorld() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const bool* mEnableNavMeshCut_s{};
    sead::SafeString mRigidBodySetName_s{};
    bool mIsAddedToWorld{};
};
KSYS_CHECK_SIZE_NX150(AddRigidBodyToWorld, 0x48);

}  // namespace uking::behavior
