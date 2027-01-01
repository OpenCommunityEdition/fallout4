#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df7ec0
// hclBoneSpaceSkinPOperator::operator delete   hclbonespaceskinpoperator.h:28
namespace f4m_141df7ed0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct OperatorVtbl
{
    void (*unk00)(void*);
    void (*unk08)(void*);
    void (*Rebind)(void* heap, void* op, uint32_t index);
};

struct ThreadHeap
{
    OperatorVtbl* vtbl;
};

struct ThreadContext
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    ThreadHeap* heap;
};

struct ClothOperator
{
    uint32_t unk00;
    uint32_t unk04;
    uint16_t unk08;
    uint16_t binding;
};

// Points an operator at one of the per-thread heap's scratch binding slots.
// src: reasoned name (Havok Cloth hclOperator binding through the thread-local heap)
void hclBoneSpaceSkinPOperator_op_delete(ClothOperator* op, uint64_t arg)
{
    uint16_t binding = op->binding;
    uint32_t index = (binding != 0xFFFF) ? binding : (uint32_t)arg;

    ThreadContext* ctx = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ctx->heap->vtbl->Rebind(ctx->heap, op, index);
}
}   // namespace f4m_141df7ed0
