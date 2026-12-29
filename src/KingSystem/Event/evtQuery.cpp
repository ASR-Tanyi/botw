#include "KingSystem/Event/evtQuery.h"
#include <evfl/ResActor.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiClassDef.h"
#include "KingSystem/ActorSystem/actAiQueries.h"
#include "KingSystem/ActorSystem/actAiQuery.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Event/evtActor.h"

namespace ksys::evt {

Query::Query(const evfl::ResQuery* query, ActorBase* actor) : mActor(actor), mRes(query) {
    if (AIClassDef::instance()->isSystemQuery(mRes->name.Get()->data()))
        mIsSystemQuery = true;
}

Query::~Query() = default;

int Query::doQuery(const evfl::QueryArg& arg) {
    auto* actor = sead::DynamicCast<act::Actor>(mActor->getLink().getProc(nullptr));
    if (!actor)
        return 0;

    auto* query = actor->getRootAi()->getQueries().getQuery(mRes->name.Get()->data());
    if (!query)
        return 0;

    query->loadParams(arg);
    return query->doQuery();
}

}  // namespace ksys::evt
