#pragma once

namespace evfl {
struct QueryArg;
}

namespace ksys::game {

/// Handles the event queries that are performed by the event system instead of an actor.
using EventSystemQueryHandler = int (*)(const evfl::QueryArg& arg);

void setEventSystemQueryHandler(EventSystemQueryHandler handler);
int doEventSystemQuery(const evfl::QueryArg& arg);

}  // namespace ksys::game
