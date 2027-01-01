#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/thread/hkthreadlocaldata.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream *> hkMonitorStream__m_instance;

struct hkTimerData {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkTimerData);
    const char *m_streamBegin;
    const char *m_streamEnd;
};

class hkMonitorStream {
public:
    struct Command {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Command);
        const char *m_commandAndMonitor;
    };
    struct AddValueCommand : public Command {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AddValueCommand);
        float m_value;
    };
    struct TimerCommand : public Command {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TimerCommand);
        void setTime();
        
        // The counter starts again at zero.
        static unsigned int subtract(unsigned int a, unsigned int b) {
            if (b > a) {
                return a - b - 1;
            }
            return a - b;
        }

        TimerCommand &operator+=(const TimerCommand &other) {
            m_time0 += other.m_time0;
            m_time1 += other.m_time1;
            return *this;
        }

        TimerCommand &operator-=(const TimerCommand &);
        unsigned int m_time0;
        unsigned int m_time1;
    };
    struct MultiTimerCommand {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MultiTimerCommand);
        void clear();
        TimerCommand m_timerCommand;
        unsigned int m_callCount;
    };
    struct TimerBeginListCommand : public TimerCommand {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TimerBeginListCommand);
        const char *m_nameOfFirstSplit;
    };
    struct TimerBeginObjectNameCommand : public TimerCommand {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TimerBeginObjectNameCommand);
        const char *m_objectName;
    };
    struct MemoryCommand : public Command {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MemoryCommand);
        void *m_ptr;
        int m_sizeAndFlags;
    };
    typedef unsigned int TimerValue;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMonitorStream);
    static hkMonitorStream *getInstancePtr() { return hkMonitorStream__m_instance.getData(); }
    static hkMonitorStream &getInstance() { return *hkMonitorStream__m_instance.getData(); }
    void reset();
    void resize(int);
    char *getStart() { return m_start; }
    char *getEnd() { return m_end; }
    char *getCapacityMinus16() { return m_capacityMinus16; }
    char *getCapacity() { return m_capacity; }
    hkBool memoryAvailable() { return m_end.val() < m_capacityMinus16.val(); }
    int getCurrentMonitorDataSize();
    void *expandby(int);
    void setEnd(char *ptr) { m_end = ptr; }
    hkBool isBufferAllocatedOnTheHeap();
    void setStaticBuffer(char *, int, bool);
    void clear();
    static void init();
    void quit();
    hkPadSpu<char *> m_start;
    hkPadSpu<char *> m_end;
    hkPadSpu<char *> m_capacity;
    hkPadSpu<char *> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};
