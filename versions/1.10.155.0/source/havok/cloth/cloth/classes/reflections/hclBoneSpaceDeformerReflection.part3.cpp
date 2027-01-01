#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141e06230
// hclBoneSpaceDeformer::operator new   hclbonespacedeformer.h:28
namespace f4m_141e06240 {
// src: PC_PDB_2019 0x141e06240
class hclBoneSpaceDeformer {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hclBoneSpaceDeformer::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e06240

// @f4 0x141e06240
// hclBoneSpaceDeformer::operator delete   hclbonespacedeformer.h:28
namespace f4m_141e06250 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void *imp_TlsGetValue;

struct DeferredTask_141e06250
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct ThreadContext_141e06250
{
    uint8_t unk00[0x58];
    DeferredTask_141e06250* unk58;
};

void hclBoneSpaceDeformer_op_delete(DeferredTask_141e06250* task)
{
    if (task == 0)
        return;
    void* tls = ((void* (*)(uint32_t))imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
    ThreadContext_141e06250* context = (ThreadContext_141e06250*)tls;
    DeferredTask_141e06250* queue = context->unk58;
    void** vtable = *(void***)queue;
    ((void (__stdcall *)(DeferredTask_141e06250*, DeferredTask_141e06250*, uint32_t))vtable[2])(queue, task, 0x58);
}
}   // namespace f4m_141e06250
