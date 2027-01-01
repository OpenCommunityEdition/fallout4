#pragma once
#include "havok/common/base/debugutil/multithreadcheck/hkmultithreadcheck.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/object/hksingleton.h"
#include "havok/common/base/thread/criticalsection/hkcriticalsection.h"

class hkReferencedObjectLock;

class hkReferencedObjectLock : public hkReferencedObject, public hkSingleton<hkReferencedObjectLock> {
public:
    typedef unsigned int ThreadId;
    HK_DECLARE_CLASS_ALLOCATOR(hkReferencedObjectLock);
    hkReferencedObjectLock();
    void lock();
    void unlock();
    hkReferencedObject::LockMode m_lockMode;
    int m_lockCount;
    hkMultiThreadCheck m_multiThreadCheck;
    hkCriticalSection m_criticalSection;
};
