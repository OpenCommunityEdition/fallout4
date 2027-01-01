#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkMonitorStream;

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
        static unsigned int subtract(unsigned int, unsigned int);
        TimerCommand &operator+=(const TimerCommand &);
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
    static hkMonitorStream *getInstancePtr();
    static hkMonitorStream &getInstance();
    void reset();
    void resize(int);
    char *getStart();
    char *getEnd();
    char *getCapacityMinus16();
    char *getCapacity();
    hkBool memoryAvailable();
    int getCurrentMonitorDataSize();
    void *expandby(int);
    void setEnd(char *ptr);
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
