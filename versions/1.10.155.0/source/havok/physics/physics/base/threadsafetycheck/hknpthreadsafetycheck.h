#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/common/base/thread/thread/hkthread.h"
#include "havok/common/base/types/hkbasetypes.h"

class hknpThreadSafetyCheck;

class hknpThreadSafetyCheck {
public:
    template <int T>
    struct Accessor {
        Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) {
            if (T) {
                m_owner.acquireWriteAccess();
            } else {
                m_owner.acquireReadAccess();
            }
        }
        ~Accessor() {
            if (T) {
                m_owner.releaseWriteAccess();
            } else {
                m_owner.releaseReadAccess();
            }
        }
    private:
        hknpThreadSafetyCheck &m_owner;
    };
    struct State {
        State &operator=(const volatile State &other) {
            *reinterpret_cast<unsigned int *>(this) = *reinterpret_cast<const volatile unsigned int *>(&other);
            return *this;
        }
        unsigned int m_numReaders : 5;
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    typedef Accessor<0> ReadOnlyAccessor;
    typedef Accessor<1> ReadWriteAccessor;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpThreadSafetyCheck);
    hknpThreadSafetyCheck();
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
    void setEnabled(bool);
private:
    static unsigned int getThreadId() { return static_cast<unsigned int>(hkThread::getMyThreadId()) & 0xFFFFFF; }
    State m_state;
    hkCriticalSection m_criticalSection;
    hkBool m_enabled;
};
