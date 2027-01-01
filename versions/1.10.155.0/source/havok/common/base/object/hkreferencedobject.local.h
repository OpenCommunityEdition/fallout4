#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/debugutil/multithreadcheck/hkmultithreadcheck.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

class hkReferencedObjectLock;

class hkReferencedObjectLock : public hkReferencedObject, public hkSingleton<hkReferencedObjectLock> {
public:
    typedef unsigned int ThreadId;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkReferencedObjectLock();
    void lock();
    void unlock();
    hkReferencedObject::LockMode m_lockMode;  // 0x10
    int m_lockCount;  // 0x14
    hkMultiThreadCheck m_multiThreadCheck;  // 0x18
    hkCriticalSection m_criticalSection;  // 0x28
};
