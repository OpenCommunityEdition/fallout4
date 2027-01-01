#include "f4_common.h"
#include "BSTArray.h"
#include "BSExtraData.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include <atomic>
#include "NiObject.h"
#include <stdarg.h>
#include <stdio.h>
#include <wchar.h>
#include <memory>

// @f4 0x140043c00
// BSTSingletonSDM<ProcessLists,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_140043c00 {
extern uint64_t DAT_1458cee98;

uint64_t BSTSingletonSDM_QInstance_2()
{
    return DAT_1458cee98;
}
}   // namespace f4m_140043c00

// @f4 0x140043c20
// BSTSingletonSDMBase<BSTSDMTraits<ProcessLists,BSTSingletonSDMOpStaticBuffer<ProcessLists> > >::QInstance   bstsingleton.h:138
namespace f4m_140043c20 {
extern void* DAT_1458cee98;

void* BSTSingletonSDMBase_QInstance_2()
{
    return DAT_1458cee98;
}
}   // namespace f4m_140043c20

// @f4 0x140043c50
// BSTSingletonSDMBase<BSTSDMTraits<ProcessLists,BSTSingletonSDMOpStaticBuffer<ProcessLists> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_140043c50 {
// src: reasoned name

extern unsigned char DAT_1458cee98[];

void* BSTSingletonSDMBase_QInstancePtr_2()
{
    return DAT_1458cee98;
}
}   // namespace f4m_140043c50
