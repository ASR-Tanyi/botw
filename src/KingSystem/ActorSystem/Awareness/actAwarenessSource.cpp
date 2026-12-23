#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAITerror.h"

namespace ksys::act {

void AwarenessSource::setLevel(s32 type, f32 level) {
    mLevels[type] = level;
}

void AwarenessSourceHolder::addTerror(AITerror* terror) {
    if (AITerror* last = mFirstTerror) {
        while (last->mLinks.next)
            last = last->mLinks.next;
        terror->registerTo(this, last);
        return;
    }

    if (terror->registerTo(this, nullptr))
        mFirstTerror = terror;
}

void AwarenessSourceHolder::removeTerror(AITerror* terror) {
    if (mFirstTerror && mFirstTerror == terror)
        mFirstTerror = terror->mLinks.next;
    terror->unregister();
}

}  // namespace ksys::act
