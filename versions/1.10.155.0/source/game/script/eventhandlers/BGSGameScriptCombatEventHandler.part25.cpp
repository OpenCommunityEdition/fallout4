#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <string.h>
#include <new>
#include <memory>
#include <utility>
#include "BSFixedString.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include <cstdint>

// @f4 0x1412f8360
// GameScript::ForceReleaseObjectMap<BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount> >   bgsgamescriptutils.h:402
namespace f4m_1412f8370 {
void BSTScatterTableBase_ConditionalRemoveImpl_8(char*, uint64_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GameScript_ForceReleaseObjectMap(uint64_t p0, char* p1)
{
    uint64_t l30;
    l30 = p0;
    BSTScatterTableBase_ConditionalRemoveImpl_8((p1 + 0x8), &l30);
}
}   // namespace f4m_1412f8370

// @f4 0x1412f8380
// GameScript::ForceReleaseObjectMap<BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount> >   bgsgamescriptutils.h:402
namespace f4m_1412f8390 {
extern "C" {
    void BSTScatterTableBase_ConditionalRemoveImpl_9(void* param_rcx, void* param_rdx);
}

void GameScript_ForceReleaseObjectMap_2(void* param_rcx, void* param_rdx)
{
    void* param_rcx_local = param_rcx;
    void* param_rdx_ptr = (uint8_t*)param_rdx + 8;

    BSTScatterTableBase_ConditionalRemoveImpl_9(param_rdx_ptr, &param_rcx_local);
}
}   // namespace f4m_1412f8390
