#pragma once

#include "Game/Actor/AI/aiEnemyNormal.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SwimEnemyNormal : public EnemyNormal {
    SEAD_RTTI_OVERRIDE(SwimEnemyNormal, EnemyNormal)
public:
    explicit SwimEnemyNormal(const InitArg& arg);
    ~SwimEnemyNormal() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    enum class Form : u8 {
        Standing = 0,
        Swimming = 1,
    };

    void getNoticeResponse(NoticeResponse* response, s32 idx) override;
    void getNoticeResponseOnChildEnd(NoticeResponse* response, s32 idx) override;
    NoticeType getNoticeType(s32 idx) const override;
    s32 getNumNoticeTypes() const override { return 4; }
    void getNextStateOnChildEnd(NextStateInfo* next) override;
    void getNextStateOnChildChangeable(NextStateInfo* next) override;
    bool shouldGiveUpMaybe() override;

    void updateForm();
    void changeForm(Form form, const char* name);
    bool isForwardPathClear() const;

    Form mForm = Form::Standing;
};

}  // namespace uking::ai
