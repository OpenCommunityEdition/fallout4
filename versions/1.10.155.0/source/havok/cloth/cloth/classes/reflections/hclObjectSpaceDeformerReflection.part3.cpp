#include "f4_common.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x141e08d20
// hclObjectSpaceDeformer::operator new   hclobjectspacedeformer.h:27
namespace f4m_141e08d30 {
// src: PC_PDB_2019 0x141e08d30
class hclObjectSpaceDeformer {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hclObjectSpaceDeformer::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e08d30

// @f4 0x141e08d30
// hclObjectSpaceDeformer::operator delete   hclobjectspacedeformer.h:27
namespace f4m_141e08d40 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void *imp_TlsGetValue;

struct DeferredTask_141e08d40
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct ThreadContext_141e08d40
{
    uint8_t unk00[0x58];
    DeferredTask_141e08d40* unk58;
};

void hclObjectSpaceDeformer_op_delete(DeferredTask_141e08d40* task)
{
    if (task == 0)
        return;
    void* tls = ((void* (*)(uint32_t))imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
    ThreadContext_141e08d40* context = (ThreadContext_141e08d40*)tls;
    DeferredTask_141e08d40* queue = context->unk58;
    void** vtable = *(void***)queue;
    ((void (__stdcall *)(DeferredTask_141e08d40*, DeferredTask_141e08d40*, uint32_t))vtable[2])(queue, task, 0x58);
}
}   // namespace f4m_141e08d40
