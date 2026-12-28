#include "KingSystem/ActorSystem/Awareness/actAITerror.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"

namespace ksys::act {

AwarenessSourceHolderBase::~AwarenessSourceHolderBase() {
    for (auto* terror = mFirstTerror; terror;) {
        auto* next = terror->mLinks.next;
        terror->unregister();
        terror = next;
    }
    mFirstTerror = nullptr;
}

void AwarenessSourceHolderBase::update(Actor* actor) {
    for (auto* terror = mFirstTerror; terror; terror = terror->mLinks.next)
        terror->update();
    getSource()->update(actor);
}

void AwarenessSourceHolderBase::addTerror(AITerror* terror) {
    if (AITerror* last = mFirstTerror) {
        while (last->mLinks.next)
            last = last->mLinks.next;
        terror->registerTo(this, last);
        return;
    }

    if (terror->registerTo(this, nullptr))
        mFirstTerror = terror;
}

void AwarenessSourceHolderBase::removeTerror(AITerror* terror) {
    if (mFirstTerror && mFirstTerror == terror)
        mFirstTerror = terror->mLinks.next;
    terror->unregister();
}

}  // namespace ksys::act
