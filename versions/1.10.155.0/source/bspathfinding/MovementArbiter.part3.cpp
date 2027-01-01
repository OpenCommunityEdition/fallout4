#include "f4_common.h"
#include <string.h>
#include <new>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14253a3c0
// MovementArbiter::RegisterSaveType   movementarbiter.cpp:128
namespace f4m_14253a3d0 {
extern int32_t DAT_146594b54;
extern uint32_t DAT_146594c28;
extern uint8_t DAT_1438a92f0[];
extern char DAT_146594b48[];
extern void* DAT_146594b4c;
extern void* __restrict DAT_146594b58;
extern void* __restrict DAT_146594c20;
void* BSTScatterTableBase_SetAtImpl(void*, void*, void*) throw();
void* atexit_f(void (*)(), void*);
void QRegisteredArbiterTypesMap_2_destroy_kRegisteredTypes();

void MovementArbiter_RegisterSaveType(char apArg1, void* apArg2)
{
    if ((DAT_146594c28 & 0x1) == 0)
    {
        DAT_146594b4c = 0;
        DAT_146594b54 = 0;
        DAT_146594c28 = DAT_146594c28 | 1u;
        DAT_146594b58 = DAT_1438a92f0;
        DAT_146594c20 = 0;
        atexit_f(QRegisteredArbiterTypesMap_2_destroy_kRegisteredTypes, apArg2);
    }
    BSTScatterTableBase_SetAtImpl(DAT_146594b48, &apArg1, apArg2);
}
}   // namespace f4m_14253a3d0

// @f4 0x14253a430
// MovementArbiter::GetTypeFromSaveType   movementarbiter.cpp:142
namespace f4m_14253a440 {
extern int32_t DAT_146594b54;
extern uint32_t DAT_146594c28;
extern uint8_t DAT_1438a92f0[];
extern char DAT_146594b48[];
extern void* DAT_146594b4c;
extern void* __restrict DAT_146594b58;
extern void* __restrict DAT_146594c20;
void* BSTScatterTableBase_GetAtImpl(void*, void*, void*) throw();
void* atexit_f(void (*)(), void*);
void QRegisteredArbiterTypesMap_2_destroy_kRegisteredTypes();

void MovementArbiter_GetTypeFromSaveType(char apArg1, void* apArg2)
{
    if ((DAT_146594c28 & 0x1) == 0)
    {
        DAT_146594b4c = 0;
        DAT_146594b54 = 0;
        DAT_146594c28 = DAT_146594c28 | 1u;
        DAT_146594b58 = DAT_1438a92f0;
        DAT_146594c20 = 0;
        atexit_f(QRegisteredArbiterTypesMap_2_destroy_kRegisteredTypes, apArg2);
    }
    BSTScatterTableBase_GetAtImpl(DAT_146594b48, &apArg1, apArg2);
}
}   // namespace f4m_14253a440

// @f4 0x14253a4a0
// `anonymous namespace'::QRegisteredArbiterTypesMap   movementarbiter.cpp:117
namespace f4m_14253a4b0 {
extern uint32_t DAT_146594c28;
extern uint64_t DAT_146594b4c;
extern uint32_t DAT_146594b54;
extern uint64_t DAT_146594c20;
extern void* DAT_146594b58;
extern uint8_t kRegisteredTypes_f;
extern uint8_t DAT_1438a92f0;
extern uint8_t QRegisteredArbiterTypesMap_2_destroy_kRegisteredTypes_2;

void atexit_f(void* arg);

void* QRegisteredArbiterTypesMap_f()
{
    if ((DAT_146594c28 & 1) == 0)
    {
        DAT_146594b4c = 0;
        DAT_146594b54 = 0;
        DAT_146594c20 = 0;
        DAT_146594c28 |= 1;
        DAT_146594b58 = &DAT_1438a92f0;
        atexit_f(&QRegisteredArbiterTypesMap_2_destroy_kRegisteredTypes_2);
    }
    return &kRegisteredTypes_f;
}
}   // namespace f4m_14253a4b0

// @f4 0x142c032b0
// ``anonymous namespace'::QRegisteredArbiterTypesMap'::`2'::`dynamic atexit destructor for 'kRegisteredTypes''
namespace f4m_142c032c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594b48;
void BSTScatterTableBase_dtor(void *object);

void QRegisteredArbiterTypesMap_2_destroy_kRegisteredTypes() { BSTScatterTableBase_dtor(&DAT_146594b48); }
}   // namespace f4m_142c032c0
