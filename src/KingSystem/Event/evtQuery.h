#pragma once

#include <prim/seadRuntimeTypeInfo.h>

namespace evfl {
struct QueryArg;
struct ResQuery;
}  // namespace evfl

namespace ksys::evt {

class ActorBase;

/// Performs an AI query of an event actor.
class Query {
    SEAD_RTTI_BASE(Query)
public:
    Query(const evfl::ResQuery* query, ActorBase* actor);
    virtual ~Query();

    int doQuery(const evfl::QueryArg& arg);

    ActorBase* getActor() const { return mActor; }
    const evfl::ResQuery* getRes() const { return mRes; }
    bool isSystemQuery() const { return mIsSystemQuery; }

private:
    ActorBase* mActor;
    const evfl::ResQuery* mRes;
    bool mIsSystemQuery = false;
};

}  // namespace ksys::evt
