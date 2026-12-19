//-------------------------------------------------------------------------------------------------
// file:    Error.cpp
// author:  Andy Ellinger
// brief:   Handler for error messages
//
// Copyright © 2022 DigiPen, All rights reserved.
//-------------------------------------------------------------------------------------------------

#include "Error.h"

#include "DGL.h"
#include <iostream>
#include <sstream>

#if defined(_WIN32)
#include <Windows.h>
#elif defined(__APPLE__)
#include <csignal>
#include <sys/sysctl.h>
#include <unistd.h>
#else
#include <csignal>
#include <fstream>
#endif

#include "WindowSystem.h"

namespace DGL
{
ErrorHandler* gError = nullptr;

#if defined(_DEBUG)
//*************************************************************************************************
// Returns true if a debugger is attached, so that we only stop the program when someone can see it
static bool IsDebuggerAttached()
{
#if defined(_WIN32)
    return IsDebuggerPresent() != FALSE;
#elif defined(__APPLE__)
    int mib[4] = { CTL_KERN, KERN_PROC, KERN_PROC_PID, getpid() };
    struct kinfo_proc info {};
    size_t size = sizeof(info);
    if (sysctl(mib, 4, &info, &size, nullptr, 0) != 0)
        return false;
    return (info.kp_proc.p_flag & P_TRACED) != 0;
#else
    // On Linux, the TracerPid line is non-zero when a debugger is attached
    std::ifstream status("/proc/self/status");
    string line;
    while (std::getline(status, line))
    {
        if (line.rfind("TracerPid:", 0) == 0)
            return std::stoi(line.substr(10)) != 0;
    }
    return false;
#endif
}
#endif

//------------------------------------------------------------------------------------ ErrorHandler

//*************************************************************************************************
ErrorHandler::ErrorHandler()
{
    gError = this;
}

//*************************************************************************************************
const char* ErrorHandler::GetLastError() const
{
    return mLastError.c_str();
}

//*************************************************************************************************
void ErrorHandler::SetError(string_view text)
{
    mLastError = text;
#ifdef _DEBUG
    string msg = "DGL Error: ";
    msg += text;

    std::cerr << msg << std::endl;

#if defined(_WIN32)
    // Only show each message once, since an error that happens every frame would never stop showing them
    if (mShownMessages.insert(msg).second)
        MessageBox((HWND)gWinSys->GetNativeHandle(), msg.c_str(), "DGL Error", MB_ICONWARNING | MB_APPLMODAL);

    // Without a debugger, this would end the program
    if (IsDebuggerAttached())
        DebugBreak();
#else
    // There is no built-in message box, so the error is only printed to stderr.
    // Without a debugger, SIGTRAP would end the program, so only break when one is attached.
    if (IsDebuggerAttached())
        raise(SIGTRAP);
#endif
#endif
}

} // namespace DGL

using namespace DGL;

//*************************************************************************************************
const char* DGL_System_GetLastError(void)
{
    return gError->GetLastError();
}
