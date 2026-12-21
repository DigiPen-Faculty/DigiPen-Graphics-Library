//-------------------------------------------------------------------------------------------------
// file:    FrameRateController.h
// author:  Andy Ellinger
// brief:   Functionality for frame rate control
//
// Copyright © 2026 DigiPen, All rights reserved.
//-------------------------------------------------------------------------------------------------

#pragma once

#include <chrono>

namespace DGL
{

//----------------------------------------------------------------------------- FrameRateController

class FrameRateController
{
public:
    FrameRateController() = default;
    ~FrameRateController();

    // Should not be copied
    FrameRateController(const FrameRateController&) = delete;
    FrameRateController& operator=(const FrameRateController&) = delete;

    // Sets the max frame rate and resets the controller
    void Initialize(unsigned frameRateMax);

    // Resets the frame counter and the frame rate variables
    void Reset();

    // Increases the frame counter and delays to match the max frame rate
    void StartFrame();

    // Returns the time between the previous frame and this frame, in seconds
    double GetDeltaTime() const;

    // Returns the current frame count
    unsigned GetFrameCount() const;

private:
    using Clock = std::chrono::steady_clock;

    // Waits until the specified time, sleeping as much as possible
    void WaitUntil(Clock::time_point targetTime);

    // Sleeps for approximately the specified time (usually a little longer)
    void Sleep(Clock::duration sleepTime);

    // The maximum desired frame rate
    double mFrameRateMax{ 0.0 };
    // The number of frames since the controller was reset
    unsigned mFrameCounter{ 0 };
    // The time between the previous frame and this frame
    double mDeltaTime{ 0.0 };
    // The minimum time that should elapse between frames
    Clock::duration mFrameTimeMin{ 0 };
    // The time when the previous frame actually started
    Clock::time_point mPrevFrameTime;
    // The time when the previous frame was scheduled to start
    Clock::time_point mPrevTargetTime;
    // How long before target time to stop sleeping. Adapts to how late we wake up.
    Clock::duration mSleepMargin{ std::chrono::milliseconds(1) };
    // System timer used for sleeping -- only on Windows
    void* mTimer{ nullptr };

    // If we're late by more than this fraction of the frame time, restart the schedule
    // instead of shortening a frame to catch up
    static constexpr int cMaxCatchUpDivisor{ 10 };

    // The frame rate to use while the window is minimized, if the monitor's refresh rate isn't known
    static constexpr int cDefaultRefreshRate{ 60 };

    // Controls sleep margin so it ends up where roughly 1% of sleeps are late
    // and a single very late wake-up can't cause long busy waiting
    static constexpr double cMarginGrowth{ 1.25 };
    static constexpr double cMarginDecay{ 0.9975 };
    static constexpr std::chrono::microseconds cMarginMin{ 50 };
};

} // namepspace DGL
