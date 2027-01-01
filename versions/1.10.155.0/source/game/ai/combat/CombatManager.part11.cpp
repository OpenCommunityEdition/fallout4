#include "f4_common.h"
#include "MemoryManager.h"
#include <type_traits>
#include <stdint.h>
#include <new>
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"

// @f4 0x141088e90
// CombatTargetMap::`scalar deleting destructor'
namespace f4m_141088ea0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatTargetMap_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatTargetMap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatTargetMap_dtor(apArg1, apArg2);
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
}   // namespace f4m_141088ea0

// @f4 0x141089930
// BSTSingletonSDM<CombatTargetMap,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141089940 {
extern unsigned char DAT_145ad8480[];
extern void* DAT_145ad8390;
void* CombatTargetMap_ctor(void*);

void BSTSingletonSDM_InitSDM_6()
{
    if (DAT_145ad8390 == 0)
    {
        DAT_145ad8390 = CombatTargetMap_ctor(DAT_145ad8480);
    }
}
}   // namespace f4m_141089940

// @f4 0x141089aa0
// BSTSingletonSDMBase<BSTSDMTraits<CombatTargetMap,BSTSingletonSDMOpStaticBuffer<CombatTargetMap> > >::InitSDM   bstsingleton.h:101
namespace f4m_141089ab0 {
extern unsigned char DAT_145ad8480[];
extern void* DAT_145ad8390;
void* CombatTargetMap_ctor(void*);

void BSTSingletonSDMBase_InitSDM_6()
{
    if (DAT_145ad8390 == 0)
    {
        DAT_145ad8390 = CombatTargetMap_ctor(DAT_145ad8480);
    }
}
}   // namespace f4m_141089ab0

// @f4 0x141089c00
// BSTSingletonSDM<CombatTargetMap,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141089c10 {
extern void* DAT_145ad8390;
void CombatTargetMap_dtor(void*);

void BSTSingletonSDM_KillSDM_5()
{
    if (DAT_145ad8390 != 0)
    {
        CombatTargetMap_dtor(DAT_145ad8390);
        DAT_145ad8390 = 0;
    }
}
}   // namespace f4m_141089c10

// @f4 0x141089d40
// BSTSingletonSDMBase<BSTSDMTraits<CombatTargetMap,BSTSingletonSDMOpStaticBuffer<CombatTargetMap> > >::KillSDM   bstsingleton.h:128
namespace f4m_141089d50 {
extern void* DAT_145ad8390;
void CombatTargetMap_dtor(void*);

void BSTSingletonSDMBase_KillSDM_5()
{
    if (DAT_145ad8390 != 0)
    {
        CombatTargetMap_dtor(DAT_145ad8390);
        DAT_145ad8390 = 0;
    }
}
}   // namespace f4m_141089d50

// @f4 0x141089e10
// BSTSingletonSDMOpStaticBuffer<CombatTargetMap>::QBuffer   bstsingleton.h:212
namespace f4m_141089e20 {
extern char DAT_145ad8480;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_QBuffer_6() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_QBuffer_6() const
{
    return &DAT_145ad8480;
}
}   // namespace f4m_141089e20

// @f4 0x141089e50
// BSTSingletonSDMBase<BSTSDMTraits<CombatTargetMap,BSTSingletonSDMOpStaticBuffer<CombatTargetMap> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_141089e60 {
extern char DAT_145ad8390;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr() const
{
    return &DAT_145ad8390;
}
}   // namespace f4m_141089e60

// @f4 0x141089e80
// CombatController::QLowMovementDelta   combatcontroller.h:217
namespace f4m_141089e90 {
// src: reasoned - float at offset 0x90
float CombatController_QLowMovementDelta(void* self)
{
    return *(float*)((char*)self + 0x90);
}
}   // namespace f4m_141089e90
