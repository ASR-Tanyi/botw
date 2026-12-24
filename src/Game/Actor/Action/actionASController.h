#pragma once

#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys {
class Message;
}

namespace ksys::act {
class BaseProcHandle;

namespace ai {
class ActionBase;
struct InlineParamPack;
}  // namespace ai
}  // namespace ksys::act

namespace uking::action {

/// Reacts to the animation events of an actor on behalf of an action, so that the logic can be
/// shared by actions that do not have a common base class. The parameters are those of the action.
class ASController {
    SEAD_RTTI_BASE(ASController)
public:
    explicit ASController(ksys::act::ai::ActionBase* action) : mAction(action) {}
    virtual ~ASController() = default;

    virtual bool isFailed() const { return mFlags.isOn(Flag::Failed); }
    virtual bool isFinished() const { return mFlags.isOn(Flag::Finished); }
    virtual bool isChangeable() const { return mFlags.isOn(Flag::Changeable); }

    virtual bool init(sead::Heap* heap) { return true; }
    virtual void enter(ksys::act::ai::InlineParamPack* params) = 0;
    virtual void calc() = 0;
    virtual void leave() = 0;
    virtual void loadParams() = 0;
    virtual bool handleMessage(const ksys::Message& message) { return true; }

    void resetFlags() { mFlags.makeAllZero(); }

protected:
    enum class Flag : u8 {
        Finished = 1,
        Failed = 2,
        Changeable = 4,
    };

    void setFailed() {
        mFlags.reset(Flag::Finished);
        mFlags.set(Flag::Failed);
    }

    bool getStaticParam(sead::SafeString* value, const sead::SafeString& key) const;
    bool getStaticParam(const s32** value, const sead::SafeString& key) const;
    bool getStaticParam(const f32** value, const sead::SafeString& key) const;
    bool getStaticParam(const sead::Vector3f** value, const sead::SafeString& key) const;
    bool getStaticParam(const bool** value, const sead::SafeString& key) const;
    bool getDynamicParam(s32** value, const sead::SafeString& key) const;
    bool getDynamicParam(sead::Vector3f** value, const sead::SafeString& key) const;
    bool getDynamicParam(ksys::act::BaseProcHandle*** value, const sead::SafeString& key) const;

    ksys::act::ai::ActionBase* mAction;
    sead::TypedBitFlag<Flag> mFlags;
};
KSYS_CHECK_SIZE_NX150(ASController, 0x18);

}  // namespace uking::action
