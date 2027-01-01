#pragma once
#include <intrin.h>

inline hkCriticalSection::~hkCriticalSection() {
    DeleteCriticalSection(&m_section);
}

inline void hkCriticalSection::enter() {
    EnterCriticalSection(&m_section);
}

inline void hkCriticalSection::leave() {
    LeaveCriticalSection(&m_section);
}

// Returns the value before the addition.
inline unsigned int hkCriticalSection::atomicExchangeAdd(unsigned int *var, int value) {
    return _InterlockedExchangeAdd(reinterpret_cast<volatile long *>(var), value);
}
