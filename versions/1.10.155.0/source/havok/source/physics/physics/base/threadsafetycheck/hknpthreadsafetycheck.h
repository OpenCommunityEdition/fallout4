#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

class hknpThreadSafetyCheck;

class hknpThreadSafetyCheck {
public:
    template <int T>
    struct Accessor {
        Accessor(hknpThreadSafetyCheck & owner);
        ~Accessor();
    private:
        hknpThreadSafetyCheck & m_owner;
    };
    struct State {
        hknpThreadSafetyCheck::State & operator=(const volatile hknpThreadSafetyCheck::State &);
        unsigned int m_numReaders : 5;  // 0x0
        unsigned int m_numWriters : 3;  // 0x0
        unsigned int m_writerThreadId : 24;  // 0x0
    };
    typedef hknpThreadSafetyCheck::Accessor<0> ?$Accessor@$0A@;
    typedef hknpThreadSafetyCheck::Accessor<0> ReadOnlyAccessor;
    typedef hknpThreadSafetyCheck::Accessor<1> ?$Accessor@$00;
    typedef hknpThreadSafetyCheck::Accessor<1> ReadWriteAccessor;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpThreadSafetyCheck();
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
    void setEnabled(bool);
private:
    static unsigned int getThreadId();
    hknpThreadSafetyCheck::State m_state;  // 0x0
    hkCriticalSection m_criticalSection;  // 0x8
    hkBool m_enabled;  // 0x30
};
