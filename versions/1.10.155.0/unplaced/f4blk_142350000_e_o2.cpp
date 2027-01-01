#include "f4_common.h"
#include <atomic>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <xmmintrin.h>


// 1.10.163: 0x14235e0f0
namespace f4m_14235e0f0 {
struct Object_14235e0f0;

extern void FUN_14235b340(Object_14235e0f0* object, void* arg2, void* arg3, void* arg4);
extern void FUN_14235dcf0(Object_14235e0f0* object, void* arg2, void* arg3, void* arg4);

struct Sub_14235e0f0 {
    uint8_t unk000[0x103];
    uint8_t flag103;                 
};

struct Object_14235e0f0 {
    uint8_t unk000[0x210];
    uint32_t mode210;                
    uint8_t unk214[0x4];
    void* handler218;                
    uint8_t unk220[0x88];
    Sub_14235e0f0* sub2a8;           
};

int FUN_142357b40(Object_14235e0f0* object);

void FUN_14235e0f0(Object_14235e0f0* object, void* arg2, void* arg3, void* arg4)
{
    if (FUN_142357b40(object) != 0)
        return;

    object->sub2a8->flag103 = 1;

    if (object->mode210 != 0)
    {
        object->handler218 = (void*)FUN_14235b340;
        FUN_14235b340(object, arg2, arg3, arg4);
    }
    else
    {
        object->handler218 = (void*)FUN_14235dcf0;
        FUN_14235dcf0(object, arg2, arg3, arg4);
    }
}
}   // namespace f4m_14235e0f0

// 1.10.163: 0x14235ee00
namespace f4m_14235ee00 {
void FUN_14293766c();

void FUN_14235ee00(void)
{
    FUN_14293766c();
    return;
}
}   // namespace f4m_14235ee00

// 1.10.163: 0x14235ee10
namespace f4m_14235ee10 {
void FUN_142937666();

void FUN_14235ee10(void)
{
    FUN_142937666();
    return;
}
}   // namespace f4m_14235ee10
