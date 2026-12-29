#pragma once

#include <container/seadPtrArray.h>

namespace evfl {
struct ResActor;
}

namespace sead {
class Heap;
}

namespace ksys::evt {

class ActorBinding;

class ActorBindings {
public:
    enum class Type : s32 {
        Timeline = 0,
        Flowchart = 1,
    };

    ActorBindings() = default;
    virtual ~ActorBindings();

    void allocBindings(sead::Heap* heap);
    void allocBindingsActions(sead::Heap* heap);
    void allocBindingsQueries(sead::Heap* heap);
    ActorBinding* bindActor(const evfl::ResActor* res_actor, sead::Heap* heap);

    Type getType() const { return mType; }
    void setType(Type type) { mType = type; }
    bool isAllocated() const { return mBindings.isBufferReady(); }
    int getNumBindings() const { return mBindings.size(); }
    ActorBinding* getBinding(int i) const { return mBindings[i]; }

private:
    sead::PtrArray<ActorBinding> mBindings;
    int mNumActorsToAlloc = 0;
    Type mType = Type::Timeline;
};

}  // namespace ksys::evt
