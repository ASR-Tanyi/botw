#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// An actor that was created in advance and is put to sleep while it is not used.
struct ActorPoolEntry {
    enum class State : u32 {
        Free = 0,
        /// The actor will be placed and woken up as soon as it is sleeping.
        WaitingForSleep = 1,
        Placed = 2,
    };

    ksys::act::BaseProcLink link;
    /// The entry is freed when this reaches zero.
    f32 timer = 0.0f;
    sead::Matrix34f mtx;
    State state = State::Free;
};
KSYS_CHECK_SIZE_NX150(ActorPoolEntry, 0x48);

using ActorPool = sead::Buffer<ActorPoolEntry>;

void updateActorPoolEntry(ActorPoolEntry* entry);
void resetActorPoolEntry(ActorPoolEntry* entry);

/// Creates sleeping actors.
/// @return false if one of the actors could not be created.
bool createActorPool(ActorPool* pool, sead::Heap* heap, const char* actor_name, s32 num);
void deleteActorPool(ActorPool* pool);
void updateActorPool(ActorPool* pool);
/// Places one of the actors, unless there is already an actor close to the position.
/// The actor that would be freed next is moved if there is no free actor.
/// @return the index of the actor that is used, or -1 if there is no actor.
s32 placeActorPoolEntryAtMtx(ActorPool* pool, const sead::Matrix34f& mtx, s32 time);

}  // namespace uking::act
