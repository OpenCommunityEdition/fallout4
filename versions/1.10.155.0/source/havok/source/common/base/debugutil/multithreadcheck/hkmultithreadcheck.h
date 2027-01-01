#pragma once
#include "havok/source/common/base/system/stacktracer/hkstacktracer.h"

class hkClass;
class hkCriticalSection;
class hkMemoryAllocator;
class hkMultiThreadCheck;
struct hkInternalClassMember;

class hkMultiThreadCheck {
public:
    enum AccessType {
        HK_ACCESS_IGNORE,
        HK_ACCESS_RO,
        HK_ACCESS_RW,
    };
    enum ReadMode {
        THIS_OBJECT_ONLY,
        RECURSIVE,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkMultiThreadCheck();
    void init();
    void markForRead(hkMultiThreadCheck::ReadMode);
    void markForWrite();
    bool isMarkedForWrite();
    bool isMarkedForReadRecursive();
    void unmarkForRead();
    void unmarkForWrite();
    void disableChecks();
    void enableChecks();
    void reenableChecks();
    bool isCheckingEnabled() const;
    void accessCheck(hkMultiThreadCheck::AccessType) const;
    static void accessCheckWithParent(const hkMultiThreadCheck *, hkMultiThreadCheck::AccessType, const hkMultiThreadCheck &, hkMultiThreadCheck::AccessType);
    static void staticInit(hkMemoryAllocator *);
    static void staticQuit();
protected:
    void markForReadImpl(hkMultiThreadCheck::ReadMode);
    void markForWriteImpl();
    bool isMarkedForWriteImpl();
    void unmarkForReadImpl();
    void unmarkForWriteImpl();
public:
    static void globalCriticalSectionLock();
    static void globalCriticalSectionUnlock();
    static const hkInternalClassMember Members[0];
    static hkStackTracer s_stackTracer;
    static hkStackTracer::CallTree * s_stackTree;
    static hkCriticalSection * m_criticalSection;
    unsigned int m_threadId;  // 0x0
    int m_stackTraceId;  // 0x4
    unsigned short m_markCount;  // 0x8
protected:
    unsigned short m_markBitStack;  // 0xa
};
