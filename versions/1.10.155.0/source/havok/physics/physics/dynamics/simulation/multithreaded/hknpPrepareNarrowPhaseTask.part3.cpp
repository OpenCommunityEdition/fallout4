#include "f4_common.h"
#include <cstdint>
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418f9620
// hknpPrepareNarrowPhaseTask::hknpPrepareNarrowPhaseTask   hknppreparenarrowphasetask.cpp:22
namespace f4m_1418f9630 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
};

extern unsigned char DAT_142dd4628[];

Object* hknpPrepareNarrowPhaseTask_ctor(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = apArg2;
    apArg1->m0 = DAT_142dd4628;
    apArg1->m18 = apArg3;
    return apArg1;
}
}   // namespace f4m_1418f9630

// @f4 0x1418f9a50
// hknpPrepareNarrowPhaseTask::getName   hknppreparenarrowphasetask.cpp:26
namespace f4m_1418f9a60 {
void hkStringBuf_op_assign(void*, const char*);

void hknpPrepareNarrowPhaseTask_getName(void* apArg1, void* apArg2)
{
    hkStringBuf_op_assign(apArg2, "Prepare Narrow Phase 1");
}
}   // namespace f4m_1418f9a60

// @f4 0x1418f9a60
// hknpCollideTaskContext::hknpCollideTaskContext   hknpsimulationtaskcontext.h:26
namespace f4m_1418f9a70 {
extern unsigned long hkThreadNumber, hkMonitorStream_m_instance;
extern "C" void* (__stdcall *imp_TlsGetValue)(unsigned long);

class hkMonitorStream
{
    struct TimerCommand {const char* command;unsigned int time0,time1;};
public:
    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;
    bool memoryAvailable() const {return m_end.val()<m_capacityMinus16.val();}
    char* getEnd() const {return m_end.val();}
    void setEnd(char* end) {m_end=end;}
    void TimerBegin(const char* name)
    {
        {
            TimerCommand* timer=reinterpret_cast<TimerCommand*>(getEnd());
            timer->command=name;
            timer->time0=static_cast<unsigned int>(__rdtsc());
            setEnd(reinterpret_cast<char*>(timer+1));
        }
    }
};

struct hknpSolveTaskContext_1418f9a70
{
    const int m_threadIndex;
    hkMonitorStream& m_monitorStream;
    hknpSolveTaskContext_1418f9a70();
};

hknpSolveTaskContext_1418f9a70::hknpSolveTaskContext_1418f9a70()
    : m_threadIndex(static_cast<int>(reinterpret_cast<intptr_t>(imp_TlsGetValue(hkThreadNumber)))),
      m_monitorStream(*static_cast<hkMonitorStream*>(imp_TlsGetValue(hkMonitorStream_m_instance)))
{
    if(m_threadIndex>0) {
        if(m_monitorStream.memoryAvailable()) m_monitorStream.TimerBegin("TtPhysics");
        if(m_monitorStream.memoryAvailable()) m_monitorStream.TimerBegin("TtCollide");
    }
}
}   // namespace f4m_1418f9a70
