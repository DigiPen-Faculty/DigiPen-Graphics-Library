//-------------------------------------------------------------------------------------------------
// file:    Error.h
// author:  Andy Ellinger
// brief:   Handler for error messages
//
// Copyright © 2022 DigiPen, All rights reserved.
//-------------------------------------------------------------------------------------------------

#pragma once

#include "CommonIncludes.h"
#include <unordered_set>

namespace DGL
{

//------------------------------------------------------------------------------------ ErrorHandler

class ErrorHandler
{
public:
    // Sets the global pointer
    ErrorHandler();

    // Returns the current error string
    const char* GetLastError() const;

    // Sets the current error string. Debug builds also report the error right away: it is printed to
    // stderr, shown in a message box the first time it happens (on Windows), and stops the debugger.
    void SetError(string_view text);

private:
    string mLastError;
#if defined(_DEBUG) && defined(_WIN32)
    // The messages that have already been shown in a message box
    std::unordered_set<string> mShownMessages;
#endif
};

// Global pointer for accessing the system
extern ErrorHandler* gError;

} // namepspace DGL
