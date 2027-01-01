#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stdint.h>
#include <functional>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <bitset>

// @f4 0x1425e6910
// BSPlatform::BSAsyncRequestBase::operator=   bsasyncrequest.h:75
namespace f4m_1425e6920 {
extern "C" void bnet_AsyncOperationProxy_op_assign(void* a, void* b);
extern "C" void BSFixedString_op_assign(void* a, void* b);

struct Cls_1425e6920 {
    uint8_t unk00[0x28];
    uint64_t f28;
    uint8_t unk30[8];
    uint32_t f38;
};

extern "C" Cls_1425e6920* BSPlatform_BSAsyncRequestBase_op_assign(Cls_1425e6920* self, Cls_1425e6920* other)
{
    if (self != other) {
        bnet_AsyncOperationProxy_op_assign(reinterpret_cast<uint8_t*>(self) + 8, reinterpret_cast<uint8_t*>(other) + 8);
        self->f28 = other->f28;
        BSFixedString_op_assign(&self->unk30, &other->unk30);
        self->f38 = other->f38;
    }
    return self;
}
}   // namespace f4m_1425e6920

// @f4 0x1425e6960
// BSPlatform::BSDownloadRequest::`scalar deleting destructor'
namespace f4m_1425e6970 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSDownloadRequest_dtor(void*, int);

void* BSPlatform_BSDownloadRequest_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSPlatform_BSDownloadRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1425e6970
