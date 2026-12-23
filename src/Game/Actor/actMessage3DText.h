#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace uking::act {

/// A message that is shown in a balloon above an actor.
class Message3DText {
public:
    Message3DText();

    void init(ksys::act::Actor* actor, bool use_voice_folder);
    void set(const sead::SafeString& label_, f32 delay);
    void calc();

    void* _0 = nullptr;
    sead::FixedSafeString<80> message_file;
    sead::FixedSafeString<64> label;
    bool _c8 = true;
    bool _c9 = true;
    s32 _cc = 0;
    s32 _d0 = 0;
    s32 _d4 = 0;
};
KSYS_CHECK_SIZE_NX150(Message3DText, 0xd8);

}  // namespace uking::act
