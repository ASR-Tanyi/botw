#pragma once

#include "Game/Actor/Action/actionASController.h"

namespace ksys::act {
class Actor;
}

namespace uking::action {

/// Places an actor that has just been created when the animation has an event for that.
class PlaceIgniteActorASController : public ASController {
    SEAD_RTTI_OVERRIDE(PlaceIgniteActorASController, ASController)
public:
    explicit PlaceIgniteActorASController(ksys::act::ai::ActionBase* action);
    ~PlaceIgniteActorASController() override;

    bool init(sead::Heap* heap) override;
    void enter(ksys::act::ai::InlineParamPack* params) override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    bool handleMessage(const ksys::Message& message) override;

protected:
    virtual void getIgnitePos(sead::Vector3f* pos);
    virtual void onActorPlaced(ksys::act::Actor* actor) {}

    void placeActor(ksys::act::BaseProcHandle* handle);

    /// Optional. See ksys::act::PartsActorList.
    sead::SafeString mMemoryPartsName_s{};
    ksys::act::BaseProcHandle** mIgniteHandle_d{};
    bool _30 = false;
};
KSYS_CHECK_SIZE_NX150(PlaceIgniteActorASController, 0x38);

}  // namespace uking::action
