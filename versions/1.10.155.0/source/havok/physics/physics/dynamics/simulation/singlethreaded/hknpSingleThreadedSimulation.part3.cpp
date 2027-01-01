#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <xmmintrin.h>
#include <new>
#include <emmintrin.h>

// @f4 0x141776f50
// hknpDeactivationStepInfo::`scalar deleting destructor'
namespace f4m_141776f60 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hknpDeactivationStepInfo_dtor(void* object);

struct TaskQueue_141776f60
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct ThreadData_141776f60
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
    TaskQueue_141776f60* taskQueue;  
};

void* hknpDeactivationStepInfo_scalar_deleting_destructor(void* object, uint32_t flags)
{
    hknpDeactivationStepInfo_dtor(object);

    if ((flags & 1) != 0 && object != 0)
    {
        ThreadData_141776f60* threadData = (ThreadData_141776f60*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        threadData->taskQueue->unk10(object, 0x1a0);
    }

    return object;
}
}   // namespace f4m_141776f60
