#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "BSSimpleList.h"
#include "Setting.h"

// @f4 0x140164d10
// TESRaceForm::CopyComponent   tesraceform.cpp:65
namespace f4m_140164d20 {
// src: FO4 RTTI identifies BaseFormComponent and TESRaceForm.
class BaseFormComponent{public:virtual ~BaseFormComponent();};class TESRaceForm:public BaseFormComponent{public:void* race;void TESRaceForm_CopyComponent(BaseFormComponent*);};void TESRaceForm::TESRaceForm_CopyComponent(BaseFormComponent* value){TESRaceForm* other=dynamic_cast<TESRaceForm*>(value);if(other)race=other->race;}
}   // namespace f4m_140164d20

// @f4 0x140164d60
// TESRaceForm::InitComponent   tesraceform.cpp:115
namespace f4m_140164d70 {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
typedef uint64_t (*MemberCallback140164d70_73)(uint64_t);

extern unsigned char DAT_1436d7e80[];
extern unsigned char DAT_1436cb140[];

void TESRaceForm_InitComponent(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value101 == 0)) {
        const uint32_t value231 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
        outputValue1 = value231;
        const uint64_t callResult361 = TESForm_GetFile(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
        TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult361);
        const uint32_t value541 = outputValue1;
        const uint64_t callResult581 = TESForm_GetFormByNumericID(value541);
        const uint64_t callResult901 = RTDynamicCast(callResult581, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436d7e80), 0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult901;
        if (!(callResult901 != 0)) {
            if (!(arg2 == 0)) {
                const uint64_t value1091 = *reinterpret_cast<const uint64_t*>(arg2);
                (*reinterpret_cast<const MemberCallback140164d70_73*>(value1091 + 0x1c8))(arg2);
            }
        }
    }
}
}   // namespace f4m_140164d70

// @f4 0x140164e20
// TESRaceForm::GetFormRace   tesraceform.cpp:146
namespace f4m_140164e30 {
extern "C" void* DAT_1436d62a0;
extern "C" void* DAT_1436cb140;
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* dstType, int flag);

extern "C" void* TESRaceForm_GetFormRace(void* obj)
{
    void* result = RTDynamicCast(obj, nullptr, &DAT_1436cb140, &DAT_1436d62a0, 0);
    if (result != nullptr) {
        return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 8);
    }
    return nullptr;
}
}   // namespace f4m_140164e30

// @f4 0x140164e60
// TESRaceForm::GetFormRaceEditorID   tesraceform.cpp:163
namespace f4m_140164e70 {
extern "C" void* DAT_1436d62a0;
extern "C" void* DAT_1436cb140;
extern "C" void* DAT_142c4bb83;
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* targetType, int flag);

extern "C" void* TESRaceForm_GetFormRaceEditorID(void* obj)
{
    void* p = RTDynamicCast(obj, nullptr, &DAT_1436cb140, &DAT_1436d62a0, 0);
    if (p != nullptr) {
        void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 8);
        if (q != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(q);
            return reinterpret_cast<void*(*)(void*)>(vtbl[0x3a])(q);
        }
    }
    return &DAT_142c4bb83;
}
}   // namespace f4m_140164e70
