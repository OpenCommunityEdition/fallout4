#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkMonitorStream;

struct hkTimerData {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    const char * m_streamBegin;  // 0x0
    const char * m_streamEnd;  // 0x8
};

class hkMonitorStream {
public:
    struct Command {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const char * m_commandAndMonitor;  // 0x0
    };
    struct AddValueCommand : public hkMonitorStream::Command {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        float m_value;  // 0x8
    };
    struct TimerCommand : public hkMonitorStream::Command {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void setTime();
        static unsigned int subtract(unsigned int, unsigned int);
        hkMonitorStream::TimerCommand & operator+=(const hkMonitorStream::TimerCommand &);
        hkMonitorStream::TimerCommand & operator-=(const hkMonitorStream::TimerCommand &);
        unsigned int m_time0;  // 0x8
        unsigned int m_time1;  // 0xc
    };
    struct MultiTimerCommand {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void clear();
        hkMonitorStream::TimerCommand m_timerCommand;  // 0x0
        unsigned int m_callCount;  // 0x10
    };
    struct TimerBeginListCommand : public hkMonitorStream::TimerCommand {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const char * m_nameOfFirstSplit;  // 0x10
    };
    struct TimerBeginObjectNameCommand : public hkMonitorStream::TimerCommand {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const char * m_objectName;  // 0x10
    };
    struct MemoryCommand : public hkMonitorStream::Command {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void * m_ptr;  // 0x8
        int m_sizeAndFlags;  // 0x10
    };
    typedef unsigned int TimerValue;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static hkMonitorStream * getInstancePtr();
    static hkMonitorStream & getInstance();
    void reset();
    void resize(int);
    char * getStart();
    char * getEnd();
    char * getCapacityMinus16();
    char * getCapacity();
    hkBool memoryAvailable();
    int getCurrentMonitorDataSize();
    void * expandby(int);
    void setEnd(char * ptr);
    hkBool isBufferAllocatedOnTheHeap();
    void setStaticBuffer(char *, int, bool);
    void clear();
    static void init();
    void quit();
    hkPadSpu<char *> m_start;  // 0x0
    hkPadSpu<char *> m_end;  // 0x8
    hkPadSpu<char *> m_capacity;  // 0x10
    hkPadSpu<char *> m_capacityMinus16;  // 0x18
    hkBool m_isBufferAllocatedOnTheHeap;  // 0x20
};
