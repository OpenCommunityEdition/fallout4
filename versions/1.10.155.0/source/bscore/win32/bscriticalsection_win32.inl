#pragma once
#include "bscore/bscriticalsection.h"

inline BSCriticalSection::BSCriticalSection(bool) { InitializeCriticalSection(&CriticalSection); }
inline BSCriticalSection::~BSCriticalSection() { DeleteCriticalSection(&CriticalSection); }
inline void BSCriticalSection::Lock(const char *) { EnterCriticalSection(&CriticalSection); }
inline bool BSCriticalSection::TryLock() { return TryEnterCriticalSection(&CriticalSection) != 0; }
inline void BSCriticalSection::Unlock() { LeaveCriticalSection(&CriticalSection); }
