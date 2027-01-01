#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141e0a4b0
// hknpWorldCinfo::operator delete   hknpworldcinfo.h:88
namespace f4m_141e0a4c0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* imp_TlsGetValue;

struct TaskContext_141e0a4c0
{
    uint8_t unk00[0x58];
    void* dispatcher;              
};

struct TaskDispatcher_141e0a4c0
{
    virtual void unk00();
    virtual void unk08();
    virtual void submit(void* task, uint32_t flags) = 0;
};

void hknpWorldCinfo_op_delete(void* task)
{
    if (task == 0)
        return;

    void* tls = ((void* (*)(uint32_t))imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
    TaskContext_141e0a4c0* context = (TaskContext_141e0a4c0*)tls;
    TaskDispatcher_141e0a4c0* dispatcher = (TaskDispatcher_141e0a4c0*)context->dispatcher;
    dispatcher->submit(task, 0x100);
}
}   // namespace f4m_141e0a4c0
