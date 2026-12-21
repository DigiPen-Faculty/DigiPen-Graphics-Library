//-------------------------------------------------------------------------------------------------
// file:    FrameRateController.cpp
// author:  Andy Ellinger
// brief:   Functionality for frame rate control
//
// Copyright © 2026 DigiPen, All rights reserved.
//-------------------------------------------------------------------------------------------------

#include "FrameRateController.h"
#include <algorithm>
#include <thread>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

// This is missing from older versions of the Windows SDK
#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif
#endif

// Included after windows.h, since GLFW defines APIENTRY if windows.h hasn't
#include "WindowSystem.h"

#if defined(_M_IX86) || defined(_M_X64) || defined(__i386__) || defined(__x86_64__)
#include <immintrin.h>
#elif defined(_MSC_VER)
#include <intrin.h>
#endif

namespace DGL
{

//*************************************************************************************************
// CPU-specific busy wait
static inline void CpuPause()
{
#if defined(_M_IX86) || defined(_M_X64) || defined(__i386__) || defined(__x86_64__)
    _mm_pause();
#elif defined(_MSC_VER)
    __yield();
#elif defined(__aarch64__) || defined(__arm__)
    __asm__ __volatile__("yield");
#endif
}


//----------------------------------------------------------------------------- FrameRateController

FrameRateController::~FrameRateController()
{
#ifdef _WIN32
    if (mTimer)
        CloseHandle(mTimer);
#endif
}

//*************************************************************************************************
void FrameRateController::Initialize(unsigned frameRateMax)
{
    // Save the max frame rate
    mFrameRateMax = frameRateMax;

#ifdef _WIN32
    // High resolution timers are accurate to under a millisecond without changing the system-wide
    // timer resolution, which would affect other processes. They require Windows 10 version 1803,
    // so if this fails then Sleep will use the standard library instead.
    if (!mTimer)
    {
        mTimer = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
            TIMER_MODIFY_STATE | SYNCHRONIZE);
    }
#endif

    Reset();
}

//*************************************************************************************************
void FrameRateController::Reset()
{
    // Reset the frame counter
    mFrameCounter = 0;

    // Restart timing from now
    mPrevFrameTime = Clock::now();
    mPrevTargetTime = mPrevFrameTime;

    // Check if the max frame rate is not zero
    if (mFrameRateMax)
    {
        // Calculate the delta time and minimum frame time
        mDeltaTime = 1.0 / mFrameRateMax;
        mFrameTimeMin = std::chrono::duration_cast<Clock::duration>(
            std::chrono::duration<double>(mDeltaTime));
    }
    else
    {
        mDeltaTime = 0.0;
        mFrameTimeMin = Clock::duration::zero();
    }
}

//*************************************************************************************************
void FrameRateController::StartFrame()
{
    // Increase the frame counter
    ++mFrameCounter;

    Clock::time_point timeNow;

    // Nothing is drawn while the window is minimized, so nothing waits for the monitor and the game would
    // run as fast as it can. Don't go faster than the monitor's refresh rate instead.
    Clock::duration frameTimeMin = mFrameTimeMin;
    if (gWinSys->GetIsMinimized())
    {
        const int refreshRate = gWinSys->GetRefreshRate();
        frameTimeMin = std::max(frameTimeMin, std::chrono::duration_cast<Clock::duration>(
            std::chrono::duration<double>(1.0 / (refreshRate > 0 ? refreshRate : cDefaultRefreshRate))));
    }

    if (frameTimeMin > Clock::duration::zero())
    {
        // Schedule this frame from when the previous one should have started, regardless
        // of when it actually began. Avoids accumulation of small errors
        Clock::time_point targetFrameTime = mPrevTargetTime + frameTimeMin;

        // Wait until the target time
        WaitUntil(targetFrameTime);
        timeNow = Clock::now();

        // If this frame is very late, restart the schedule
        if (timeNow - targetFrameTime > frameTimeMin / cMaxCatchUpDivisor)
            targetFrameTime = timeNow;

        // Save the target time
        mPrevTargetTime = targetFrameTime;
    }
    else
        timeNow = Clock::now();

    // Calculate the delta time
    mDeltaTime = std::chrono::duration<double>(timeNow - mPrevFrameTime).count();
    // Save the current time
    mPrevFrameTime = timeNow;
}

//*************************************************************************************************
double FrameRateController::GetDeltaTime() const
{
    return mDeltaTime;
}

//*************************************************************************************************
unsigned FrameRateController::GetFrameCount() const
{
    return mFrameCounter;
}

//*************************************************************************************************
void FrameRateController::WaitUntil(Clock::time_point targetTime)
{
    Clock::time_point timeNow = Clock::now();

    // If we're already past the target, just return
    if (timeNow > targetTime)
        return;

    // Sleep for less than the whole time because the system usually wakes us up late
    bool sleptTooLong{ false };
    Clock::time_point wakeTime = targetTime - mSleepMargin;
    // Make sure the wake time is in the future
    if (timeNow < wakeTime)
    {
        // Sleep for the difference between the target wake time and the time now
        Sleep(wakeTime - timeNow);

        timeNow = Clock::now();

        // Check if we overshot the time
        sleptTooLong = timeNow > targetTime;
    }

    // Adjust the margin for the next frame.
    // If there wasn't enough time to sleep, reduce the margin.
    mSleepMargin = std::max<Clock::duration>(cMarginMin, 
        std::chrono::duration_cast<Clock::duration>(
        mSleepMargin * (sleptTooLong ? cMarginGrowth : cMarginDecay)));

    // Busy wait for whatever short time is left.
    // We don't want to yield because that could lose us too much time.
    while (Clock::now() < targetTime)
        CpuPause();
}

//*************************************************************************************************
void FrameRateController::Sleep(Clock::duration sleepTime)
{
#ifdef _WIN32
    if (mTimer)
    {
        // The timer uses 100 nanosecond units, and negative values are relative to the current time
        LARGE_INTEGER dueTime;
        dueTime.QuadPart = -std::max<LONGLONG>(1,
            std::chrono::duration_cast<std::chrono::nanoseconds>(sleepTime).count() / 100);

        if (SetWaitableTimer(mTimer, &dueTime, 0, nullptr, nullptr, FALSE)
            && WaitForSingleObject(mTimer, INFINITE) == WAIT_OBJECT_0)
        {
            return;
        }
    }
#endif

    std::this_thread::sleep_for(sleepTime);
}

} // namepspace DGL
