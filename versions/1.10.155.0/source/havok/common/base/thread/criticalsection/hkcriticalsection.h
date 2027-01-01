#pragma once
#include <windows.h>
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkCriticalSection;

class hkCriticalSection {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkCriticalSection);
    hkCriticalSection(int);
    ~hkCriticalSection();
    void enter();
    void leave();
    static void setTimersEnabled();
    static void setTimersDisabled();
    static unsigned int atomicExchangeAdd(unsigned int *, int);
    static unsigned int waitForValueEqual(unsigned int *, unsigned int);
    static unsigned short waitForValueNotEqual(unsigned short *, unsigned short);
    static unsigned int waitForValueNotEqual(unsigned int *, unsigned int);
    _RTL_CRITICAL_SECTION m_section;
};

class hkCriticalSectionLock {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkCriticalSectionLock);
    hkCriticalSectionLock(hkCriticalSection *);
    ~hkCriticalSectionLock();
protected:
    hkCriticalSection *m_section;
};
