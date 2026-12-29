#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::evt {

class OrderParam;

class Metadata {
public:
    /// Lower values take precedence.
    static constexpr s32 cDefaultPriority = 100;
    /// Events with this priority do not block other events.
    static constexpr s32 cAsyncPriority = 500;

    Metadata();
    Metadata(const char* event, const char* entry_point, const char* type = "");
    explicit Metadata(const char* event) : Metadata(event, event) {}
    virtual ~Metadata();

    Metadata(const Metadata& other) { *this = other; }
    Metadata& operator=(const Metadata& other);

    void init(const char* event, const char* entry_point, const char* type = "");
    void reset();

    act::Actor* getCurrentActor() const { return mCurrentActor; }
    void setCurrentActor(act::Actor* actor) { mCurrentActor = actor; }

    bool isSetNoDeleteCurrentActor() const { return mSetNoDeleteCurrentActor; }
    bool isSkipIsStartableAirCheck() const { return mSkipIsStartableAirCheck; }
    void setSkipIsStartableAirCheck(bool skip) { mSkipIsStartableAirCheck = skip; }
    bool isForceNoChild() const { return mForceNoChild; }
    bool is13() const { return _13; }
    void set13(bool value) { _13 = value; }
    void* get18() const { return _18; }
    u32 get20() const { return _20; }
    int getEventStartWaitFrame() const { return mEventStartWaitFrame; }
    const sead::SafeString& getEventName() const { return mEventName; }
    const sead::SafeString& getEntryPointName() const { return mEntryPointName; }
    const sead::SafeString& getType() const { return mType; }
    s32 getPriority() const { return mPriority; }
    void setPriority(s32 priority) { mPriority = priority; }
    OrderParam* getOrderParam() const { return mOrderParam; }
    bool isAsync() const { return mIsAsync; }
    void setAsync(bool async) { mIsAsync = async; }

private:
    void initOrderParam_();
    void initPriority_();
    void doAssign_(const Metadata& other);

    act::Actor* mCurrentActor;
    bool mSetNoDeleteCurrentActor;
    bool mSkipIsStartableAirCheck;
    bool mForceNoChild;
    bool _13;
    void* _18;
    u32 _20;
    int mEventStartWaitFrame;
    sead::FixedSafeString<64> mEventName;
    sead::FixedSafeString<128> mEntryPointName;
    sead::FixedSafeString<16> mType;
    s32 mPriority = cDefaultPriority;
    OrderParam* mOrderParam{};
    bool mIsAsync;
};
KSYS_CHECK_SIZE_NX150(Metadata, 0x158);

}  // namespace ksys::evt
