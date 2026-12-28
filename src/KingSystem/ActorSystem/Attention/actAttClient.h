#pragma once

#include <container/seadBuffer.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include <prim/seadSizedEnum.h>
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/Resource/Actor/resResourceAttClient.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::act {

class Actor;
class ActorLinkConstDataAccess;

class AttClient {
public:
    enum class ForceState : u32 {
        None = 0,
        Enabled = 1,
        Disabled = 2,
    };

    struct CheckArg {
        Actor* actor;
        const res::AttPlayerParam* player_param;
        bool _10;
        bool _11;
    };

    AttClient();
    ~AttClient();

    bool init(Actor* actor, const res::AttClientList::Client* client, sead::Heap* heap);

    const sead::SafeString& getName() const;
    /// Checks whether the name of this client starts with "SystemOn". These clients are disabled by
    /// default. The actor enables one of them while it is activated by the corresponding map link.
    bool isSystemClient() const;
    bool isInitialized() const;

    void resetEnabled();
    void updateCheckMtx();
    void calc();
    void remove();

    void setActionCallback(sead::IDelegate* callback);
    bool hasActionCallback() const;
    void invokeActionCallback();

    void enable();
    void disable();
    void setEnabled(bool enabled);
    bool isEnabled() const;
    void setForceState(ForceState state);
    /// @param name Name without the "SystemOn" prefix
    bool isSystemClientFor(const sead::SafeString& name) const;

    u32 getPrevFlags() const;
    void setFlags(u32 flags);
    void resetFlags(u32 flags);
    bool checkPrevFlags(u32 flags) const;

    Actor* getActor() const;
    AttType getAttType() const;
    sead::SizedEnum<AttActionCode, u32> getActionCode() const;

    bool check(Actor* player, const res::AttPlayerParam* player_param, bool x) const;
    f32 calcMaxRange() const;
    bool check(const CheckArg* arg) const;

    void setAppealCallback(sead::IDelegate1<Actor*>* callback);

private:
    void initPriority();
    bool isNearCamera() const;
    void updateAppeal(bool active);
    f32 calcScore(ActorLinkConstDataAccess& player) const;

    Actor* mActor = nullptr;
    const res::AttClientList::Client* mClient = nullptr;
    AttPriorityType mPriority = AttPriorityType::Obj;
    f32 mScore = 0;
    f32 mScoreMin = 0;
    f32 mScoreMax = 1;
    f32 mAppealTimer = 0;
    sead::IDelegate1<Actor*>* mAppealCallback = nullptr;
    sead::IDelegate* mActionCallback = nullptr;
    sead::Buffer<sead::Matrix34f> mCheckMtx;
    sead::Vector3f mActorScale;
    sead::BitFlag32 mFlags;
    sead::BitFlag32 mPrevFlags;
    ForceState mForceState = ForceState::None;
    bool mEnabled = true;
    bool mRemoved = false;
    bool _62 = false;
};
KSYS_CHECK_SIZE_NX150(AttClient, 0x68);

}  // namespace ksys::act
