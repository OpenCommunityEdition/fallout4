#pragma once
#include "bscore/bseventflags.h"
#include <windows.h>

inline BSEventFlag::BSEventFlag(bool abManual, bool abInitialState, const char *apName) {
    hEvent = CreateEventA(nullptr, abManual, abInitialState, apName);
}

inline BSEventFlag::~BSEventFlag() { CloseHandle(hEvent); }
inline void BSEventFlag::Signal() const { SetEvent(hEvent); }
inline bool BSEventFlag::Test() const { return WaitForSingleObject(hEvent, 0) == WAIT_OBJECT_0; }

inline unsigned int BSEventFlag::Wait(unsigned int auiWaitTime, bool abAlertable) const {
    return WaitForSingleObjectEx(hEvent, auiWaitTime, abAlertable);
}

inline void BSEventFlag::Reset() const { ResetEvent(hEvent); }
