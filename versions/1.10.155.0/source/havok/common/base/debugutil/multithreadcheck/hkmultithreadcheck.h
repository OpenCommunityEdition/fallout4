#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/system/stacktracer/hkstacktracer.h"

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
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMultiThreadCheck);
    static const hkClass &staticClass();
    hkMultiThreadCheck();
    void init();
    void markForRead(ReadMode);
    void markForWrite();
    bool isMarkedForWrite();
    bool isMarkedForReadRecursive();
    void unmarkForRead();
    void unmarkForWrite();
    void disableChecks();
    void enableChecks();
    void reenableChecks();
    bool isCheckingEnabled() const;
    void accessCheck(AccessType) const;
    static void accessCheckWithParent(const hkMultiThreadCheck *, AccessType, const hkMultiThreadCheck &, AccessType);
    static void staticInit(hkMemoryAllocator *);
    static void staticQuit();
protected:
    void markForReadImpl(ReadMode);
    void markForWriteImpl();
    bool isMarkedForWriteImpl();
    void unmarkForReadImpl();
    void unmarkForWriteImpl();
public:
    static void globalCriticalSectionLock();
    static void globalCriticalSectionUnlock();
    static const hkInternalClassMember Members[];
    static hkStackTracer s_stackTracer;
    static hkStackTracer::CallTree *s_stackTree;
    static hkCriticalSection *m_criticalSection;
    unsigned int m_threadId;
    int m_stackTraceId;
    unsigned short m_markCount;
protected:
    unsigned short m_markBitStack;
};
