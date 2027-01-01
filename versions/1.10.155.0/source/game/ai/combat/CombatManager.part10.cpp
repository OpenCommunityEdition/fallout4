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

// @f4 0x141088dd0
// CombatPathManager::`scalar deleting destructor'
namespace f4m_141088de0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatPathManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatPathManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_141088de0

// @f4 0x1410898d0
// BSTSingletonSDM<CombatPathManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_1410898e0 {
extern unsigned char DAT_145ad8400[];
extern void* DAT_145a5c770;
void* CombatPathManager_ctor(void*);

void BSTSingletonSDM_InitSDM_4()
{
    if (DAT_145a5c770 == 0)
    {
        DAT_145a5c770 = CombatPathManager_ctor(DAT_145ad8400);
    }
}
}   // namespace f4m_1410898e0

// @f4 0x141089a40
// BSTSingletonSDMBase<BSTSDMTraits<CombatPathManager,BSTSingletonSDMOpStaticBuffer<CombatPathManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_141089a50 {
extern unsigned char DAT_145ad8400[];
extern void* DAT_145a5c770;
void* CombatPathManager_ctor(void*);

void BSTSingletonSDMBase_InitSDM_4()
{
    if (DAT_145a5c770 == 0)
    {
        DAT_145a5c770 = CombatPathManager_ctor(DAT_145ad8400);
    }
}
}   // namespace f4m_141089a50

// @f4 0x141089ba0
// BSTSingletonSDM<CombatPathManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141089bb0 {
extern void* DAT_145a5c770;
void CombatPathManager_dtor(void*);

void BSTSingletonSDM_KillSDM_3()
{
    if (DAT_145a5c770 != 0)
    {
        CombatPathManager_dtor(DAT_145a5c770);
        DAT_145a5c770 = 0;
    }
}
}   // namespace f4m_141089bb0

// @f4 0x141089ce0
// BSTSingletonSDMBase<BSTSDMTraits<CombatPathManager,BSTSingletonSDMOpStaticBuffer<CombatPathManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_141089cf0 {
extern void* DAT_145a5c770;
void CombatPathManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_3()
{
    if (DAT_145a5c770 != 0)
    {
        CombatPathManager_dtor(DAT_145a5c770);
        DAT_145a5c770 = 0;
    }
}
}   // namespace f4m_141089cf0

// @f4 0x141089df0
// BSTSingletonSDMOpStaticBuffer<CombatPathManager>::QBuffer   bstsingleton.h:212
namespace f4m_141089e00 {
extern char DAT_145ad8400;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_QBuffer_4() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_QBuffer_4() const
{
    return &DAT_145ad8400;
}
}   // namespace f4m_141089e00
