#pragma once

#include <container/seadBuffer.h>
#include <gsys/gsysModelAccessKey.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/Attention/actAttClient.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::res {
class AttClientList;
}

namespace ksys::act {

class Actor;
class ActorParam;

/// Holds the attention clients of an actor.
class ActorAttention {
public:
    struct CreateArg {
        ActorParam* param;
        sead::Heap* heap;
        Actor* actor;
    };

    static ActorAttention* make(const CreateArg& arg);

    ActorAttention() = default;
    ~ActorAttention();

    void updateMaxRange();

    s32 getNumClients() const;
    const AttClient* getClientByName(const sead::SafeString& name) const;
    AttClient* getClientByName(const sead::SafeString& name);
    const AttClient* getClient(s32 idx) const;
    AttClient* getClient(s32 idx);

    void calcAttPos(sead::Vector3f* pos) const;

    bool isClientEnabled(const sead::SafeString& name) const;
    bool enableClient(const sead::SafeString& name);
    bool disableClient(const sead::SafeString& name);
    void enableAllClients();
    void disableAllClients();

    void updateCheckMtx();
    void calc();
    void removeAllClients();
    void resetAllClients();
    void nullsub_3794();

private:
    bool init(const res::AttClientList* res, const CreateArg& arg);

    const res::AttClientList* mRes = nullptr;
    Actor* mActor = nullptr;
    sead::Buffer<AttClient> mClients;
    gsys::BoneAccessKeyEx mBoneAccessKey;
    f32 mMaxRange = -1;
};
KSYS_CHECK_SIZE_NX150(ActorAttention, 0x60);

}  // namespace ksys::act
