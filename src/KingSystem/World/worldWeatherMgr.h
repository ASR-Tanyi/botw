#pragma once

#include "KingSystem/Utils/Types.h"
#include "KingSystem/World/worldDefines.h"
#include "KingSystem/World/worldJob.h"

namespace ksys::world {

constexpr u32 NumWeatherCycles = 3;

// This may be incorrect
struct ClimateWeathers {
    s32 weather[NumWeatherCycles];
};

// TODO
class WeatherMgr : public Job {
public:
    WeatherMgr();

    JobType getType() const override { return JobType::Weather; }

    void reset();
    void onUnload();
    void rerollClimateWindPowers();

    static bool isExposureZero();
    bool isRaining();
    void loadInfo();
    WeatherType rollNewWeather(Climate climate);
    bool x_0();

    WeatherType getWeather() const;
    WeatherType getWeather2() const { return mWeather2; }

    /// Overrides the time until the next lightning strike.
    void setLightningTimer(s32 time);
    /// Returns the time until the next lightning strike, or 0 if there is no lightning.
    s32 getLightningTimer() const;

    u8 _20[0x24 - 0x20];
    float _24;

private:
    WeatherType mWeather;   // 0x28
    WeatherType mWeather2;  // 0x32

public:
    WeatherType _2a[NumClimates * NumWeatherCycles * 6];
    u8 _193;
    ClimateWeathers mClimateWeathers[NumClimates];  // 0x194
    u8 _284[0x318 - 0x284];
    float mTimeBlock;  // 0x318
    u32 mWeekDay;      // 0x31c
    s32 mLightningState;     // 0x320
    s32 mLightningTimer;     // 0x324
    s32 mLightningTimerMax;  // 0x328
    u8 _32c[0x391 - 0x32c];
    bool mLightningEnabled;  // 0x391
    u8 _392[0x398 - 0x392];
};
KSYS_CHECK_SIZE_NX150(WeatherMgr, 0x398);

}  // namespace ksys::world
