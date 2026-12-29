#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys::phys {
class RigidBody;
class ContactPointInfo;
}  // namespace ksys::phys

namespace ksys::map {
class Object;
}  // namespace ksys::map

namespace uking::ai {

class StoneStickRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(StoneStickRoot, ksys::act::ai::Ai)
public:
    explicit StoneStickRoot(const InitArg& arg);
    ~StoneStickRoot() override;

    bool hasUpdateForPreDeleteCb() override { return true; }
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message* message) override;

protected:
    // static_param at offset 0x38
    const sead::Vector3f* mFixPoint_s{};
    bool _40 = false;
    void* _48 = nullptr;
    ksys::map::Object* mLinkedObj = nullptr;
    void* _58 = nullptr;
    ksys::phys::RigidBody* _60 = nullptr;
    ksys::phys::RigidBody* _68 = nullptr;
    ksys::phys::ContactPointInfo* mContactPointInfo = nullptr;
    s32 _78 = 0;
};

}  // namespace uking::ai
