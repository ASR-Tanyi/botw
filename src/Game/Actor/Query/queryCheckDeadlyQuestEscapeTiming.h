#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"

namespace uking::query {

/// @param check_player_state Whether to also check that the player is ready for an event
/// @return 1 if the player has left the area of the One-Hit Obliterator quest, 0 otherwise.
int checkDeadlyQuestEscapeTiming(bool check_player_state);

class CheckDeadlyQuestEscapeTiming : public ksys::act::ai::Query {
    SEAD_RTTI_OVERRIDE(CheckDeadlyQuestEscapeTiming, Query)
public:
    explicit CheckDeadlyQuestEscapeTiming(const InitArg& arg);
    ~CheckDeadlyQuestEscapeTiming() override;
    int doQuery() override;

    void loadParams() override;
    void loadParams(const evfl::QueryArg& arg) override;
};

}  // namespace uking::query
