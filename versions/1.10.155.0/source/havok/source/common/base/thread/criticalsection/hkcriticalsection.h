#pragma once
#include <windows.h>

class hkCriticalSection;

class hkCriticalSection {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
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
    _RTL_CRITICAL_SECTION m_section;  // 0x0
};

class hkCriticalSectionLock {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkCriticalSectionLock(hkCriticalSection *);
    ~hkCriticalSectionLock();
protected:
    hkCriticalSection * m_section;  // 0x0
};
