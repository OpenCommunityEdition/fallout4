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

// @f4 0x1418f9b80
// hknpSolverData::operator new   hknpsolverdata.h:55
namespace f4m_1418f9b90 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpSolverData_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x160));
  return;
}
}   // namespace f4m_1418f9b90

// @f4 0x1418f9bb0
// hknpPrepareNarrowPhaseTask::operator delete   hknppreparenarrowphasetask.h:20
namespace f4m_1418f9bc0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpPrepareNarrowPhaseTask_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418f9bc0

// @f4 0x1418f9c00
// hknpPrepareNarrowPhaseTask::`scalar deleting destructor'
namespace f4m_1418f9c10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1418f9c10(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418f9c10
