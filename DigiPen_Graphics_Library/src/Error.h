//-------------------------------------------------------------------------------------------------
// file:    Error.h
// author:  Andy Ellinger
// brief:   Handler for error messages
//
// Copyright © 2022 DigiPen, All rights reserved.
//-------------------------------------------------------------------------------------------------

#pragma once

#include "CommonIncludes.h"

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

    // Sets the current error string
    void SetError(string_view text);

private:
    string mLastError;
};

// Global pointer for accessing the system
extern ErrorHandler* gError;

} // namepspace DGL
