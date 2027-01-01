#pragma once
#include <windows.h>
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkCriticalSection {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkCriticalSection);
    hkCriticalSection(int);
    ~hkCriticalSection();
    void enter();
    void leave();
    static void setTimersEnabled();
    static void setTimersDisabled();
    static unsigned int atomicExchangeAdd(unsigned int *var, int value);
    static unsigned int waitForValueEqual(unsigned int *, unsigned int);
    static unsigned short waitForValueNotEqual(unsigned short *, unsigned short);
    static unsigned int waitForValueNotEqual(unsigned int *, unsigned int);
    _RTL_CRITICAL_SECTION m_section;
};

#include "havok/common/base/thread/criticalsection/win32/hkwin32criticalsection.inl"

// Holds the section as long as it lives.
class hkCriticalSectionLock {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkCriticalSectionLock);
    hkCriticalSectionLock(hkCriticalSection *section) : m_section(section) { m_section->enter(); }
    ~hkCriticalSectionLock() { m_section->leave(); }
protected:
    hkCriticalSection *m_section;
};
