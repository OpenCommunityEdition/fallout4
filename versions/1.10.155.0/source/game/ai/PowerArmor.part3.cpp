#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <new>
#include "Actor.h"
#include "BSSpinLock.h"
#include <emmintrin.h>
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <cstdint>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"

// @f4 0x1409d64c0
// <lambda_41933b2e48bd6a975122981dcd6c8075>::operator()   tesobjectrefr.h:1072
namespace f4m_1409d64d0 {
extern "C" bool BGSInventoryItem_IsEquipped(void*, int);
extern "C" int lambda_e1854635_op_call(void*, void*);
int lambda_41933b2e_op_call(void** self, void* arg2) {
    if (BGSInventoryItem_IsEquipped(arg2, 0)) {
        return lambda_e1854635_op_call(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_1409d64d0
