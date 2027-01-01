#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <stdint.h>
#include "BSTArray.h"
#include <atomic>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1406c90e0
// BGSPackageDataTypeCheck<BGSPackageDataTopic,BGSPackageDataTopic>::`scalar deleting destructor'
namespace f4m_1406c90f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49858;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSPackageDataTypeCheck_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49858;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406c90f0

// @f4 0x1406c9300
// BGSPackageDataTypeCheck<BGSPackageDataTopic,BGSPackageDataTopic>::GetDefaultTypeName   ipackagedata.h:148
namespace f4m_1406c9310 {
// src: reasoned name

extern unsigned char BGSPackageDataTopic_Type[];

void* BGSPackageDataTypeCheck_GetDefaultTypeName()
{
    return BGSPackageDataTopic_Type;
}
}   // namespace f4m_1406c9310

// @f4 0x1406c9340
// BGSPackageDataTypeCheck<BGSPackageDataTopic,BGSPackageDataTopic>::GetTypeName   ipackagedata.h:143
namespace f4m_1406c9350 {
// src: reasoned name

extern unsigned char BGSPackageDataTopic_Type[];

void* BGSPackageDataTypeCheck_GetTypeName()
{
    return BGSPackageDataTopic_Type;
}
}   // namespace f4m_1406c9350

// @f4 0x1406c93e0
// BGSPackageDataTypeCheck<BGSPackageDataTopic,BGSPackageDataTopic>::QInstanceS   ipackagedata.h:153
namespace f4m_1406c93f0 {
extern "C" void atexit_f(void* self);
extern "C" void* DAT_142cf2910;
extern "C" uint32_t DAT_145a050b8;
extern "C" void* DAT_145a050b0;
extern "C" void* QInstanceS_2_destroy_Instance;

extern "C" void* BGSPackageDataTypeCheck_QInstanceS()
{
    uint32_t flags = DAT_145a050b8;
    if ((flags & 1) == 0) {
        DAT_145a050b8 = flags | 1;
        DAT_145a050b0 = &DAT_142cf2910;
        atexit_f(&QInstanceS_2_destroy_Instance);
    }
    return &DAT_145a050b0;
}
}   // namespace f4m_1406c93f0

// @f4 0x142a588c0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a588d0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a588d0

// @f4 0x142a588e0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a588f0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a588f0

// @f4 0x142bb9690
// `BGSPackageDataTypeCheck<BGSPackageDataTopic,BGSPackageDataTopic>::QInstanceS'::`2'::`dynamic atexit destructor for 'Instance''
namespace f4m_142bb96a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49858;
extern void* DAT_145a050b0;

void QInstanceS_2_destroy_Instance_4()
{
    DAT_145a050b0 = &DAT_142c49858;
}
}   // namespace f4m_142bb96a0
