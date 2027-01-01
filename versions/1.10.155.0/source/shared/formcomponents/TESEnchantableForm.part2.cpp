#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x140150470
// TESEnchantableForm::InitComponent   tesenchantableform.cpp:126
namespace f4m_140150480 {
class EnchantmentItem : public TESForm
{
};
struct FormOperations
{
    void* baseOperations[57];
    void (*ResolveMissingEnchantment)(TESForm* form);
};
struct PluginFile;
struct EnchantmentSlot
{
    void* vtable;
    union
    {
        uintptr_t serializedFormId;
        EnchantmentItem* enchantment;
    };
};

PluginFile* TESForm_GetFile(TESForm* form, int32_t index);
void TESForm_AddCompileIndex(uint32_t* formId, PluginFile* file);
TESForm* TESForm_GetFormByNumericID(uint32_t formId);
bool EnchantmentItem_IsValidEnchantForObject(EnchantmentItem* enchantment, TESForm* form);

void TESEnchantableForm_InitComponent(EnchantmentSlot* slot, TESForm* form)
{
    if (slot->serializedFormId)
    {
        uint32_t formId = static_cast<uint32_t>(slot->serializedFormId);
        if (form)
        {
            PluginFile* file = TESForm_GetFile(form, -1);
            TESForm_AddCompileIndex(&formId, file);
        }
        slot->enchantment = dynamic_cast<EnchantmentItem*>(TESForm_GetFormByNumericID(formId));
        if (!slot->enchantment && form)
        {
            const FormOperations* operations = *reinterpret_cast<const FormOperations* const*>(form);
            operations->ResolveMissingEnchantment(form);
        }
        if (slot->enchantment && form && !EnchantmentItem_IsValidEnchantForObject(slot->enchantment, form))
            slot->enchantment = 0;
    }
}
}   // namespace f4m_140150480

// @f4 0x140150590
// TESEnchantableForm::GetFormEnchanting   tesenchantableform.cpp:173
namespace f4m_1401505a0 {
extern "C" void* DAT_1436d61f8;
extern "C" void* DAT_1436cb140;
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* targetType, int flags);
extern "C" void* ExtraDataList_GetEnchantment(void* self);

extern "C" void* TESEnchantableForm_GetFormEnchanting(void* self, void* arg)
{
    void* rbx = nullptr;
    void* rax = RTDynamicCast(self, nullptr, &DAT_1436cb140, &DAT_1436d61f8, 0);
    if (rax != nullptr) {
        rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 8);
        if (rbx != nullptr) {
            return rbx;
        }
    }
    if (arg != nullptr) {
        return ExtraDataList_GetEnchantment(arg);
    }
    return rbx;
}
}   // namespace f4m_1401505a0

// @f4 0x140150600
// TESEnchantableForm::GetFormBaseCharge   tesenchantableform.cpp:188
namespace f4m_140150610 {
// addr: 0x140150610
// src: RTTI

extern "C" void* __cdecl __RTDynamicCast(void* inptr, long VfDelta, void* SrcType, void* TargetType, int isReference);
extern uint8_t DAT_1436cb140[];
extern uint8_t DAT_1436d61f8[];

struct EnchantableFormData_140150610 {
    uint8_t unk00[0x12];
    uint16_t enchantmentId;
};

uint16_t ExtraDataList_GetBaseCharge(void* form);

uint16_t TESEnchantableForm_GetFormBaseCharge(void* form, void* fallback)
{
    uint16_t enchantmentId = 0;
    EnchantableFormData_140150610* enchantable =
        (EnchantableFormData_140150610*)__RTDynamicCast(form, 0, DAT_1436cb140, DAT_1436d61f8, 0);
    if (enchantable != 0) {
        enchantmentId = enchantable->enchantmentId;
    }
    if (enchantmentId == 0 && fallback != 0) {
        return ExtraDataList_GetBaseCharge(fallback);
    }
    return enchantmentId;
}
}   // namespace f4m_140150610
