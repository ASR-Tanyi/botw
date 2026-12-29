#include "KingSystem/Game/gameEventSystemQuery.h"

namespace ksys::game {

EventSystemQueryHandler sEventSystemQueryHandler;

void setEventSystemQueryHandler(EventSystemQueryHandler handler) {
    sEventSystemQueryHandler = handler;
}

int doEventSystemQuery(const evfl::QueryArg& arg) {
    if (!sEventSystemQueryHandler)
        return 0;
    return sEventSystemQueryHandler(arg);
}

}  // namespace ksys::game
