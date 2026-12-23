#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/physDefines.h"

namespace uking::behavior {

class DisableContactLayer : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(DisableContactLayer, ksys::act::ai::Behavior)
public:
    explicit DisableContactLayer(const InitArg& arg);
    ~DisableContactLayer() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    class ContactCallback : public ksys::phys::ContactPointInfo::ContactCallback {
    public:
        bool invoke(ksys::phys::ContactPointInfo::ShouldDisableContact* should_disable,
                    const ksys::phys::ContactPointInfo::Event& event) override;

        ksys::phys::ContactLayer layer;
    };

    const bool* mIgnoreContactPoint_s{};
    sead::SafeString mLayerNameToDisable_s{};
    ContactCallback mContactCallback;
    ksys::phys::ContactLayer mContactLayer;
};
KSYS_CHECK_SIZE_NX150(DisableContactLayer, 0x58);

}  // namespace uking::behavior
