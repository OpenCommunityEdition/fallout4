#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "TESForm.h"

// @f4 0x1400544c0
// BGSNativeTerminalForm::BGSNativeTerminalForm   bgsnativeterminalform.cpp:27
namespace f4m_1400544c0 {
class BGSNativeTerminalForm;
extern void (*DAT_142c4c400)(BGSNativeTerminalForm*);
class BGSNativeTerminalForm {
public:
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();

};

// src: RTTI for BGSNativeTerminalForm; initializes the component state.
BGSNativeTerminalForm::BGSNativeTerminalForm()
{
    DAT_142c4c400(this);
}
}   // namespace f4m_1400544c0

// @f4 0x140054510
// BGSNativeTerminalForm::InitComponent   bgsnativeterminalform.cpp:49
namespace f4m_140054510 {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436ce3b0[];
extern unsigned char DAT_1436cb140[];

void BGSNativeTerminalForm_InitComponent(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    outputValue1 = value61;
    if (!(value61 == 0)) {
        if (!(arg2 == 0)) {
            const uint64_t callResult341 = TESForm_GetFile(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult341);
            const uint32_t value521 = outputValue1;
            const uint64_t callResult561 = TESForm_GetFormByNumericID(value521);
            const uint64_t callResult881 = RTDynamicCast(callResult561, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436ce3b0), 0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult881;
            if (!(callResult881 != 0)) {
                *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult881;
            }
        }
    }
}
}   // namespace f4m_140054510

// @f4 0x140054590
// BGSNativeTerminalForm::CopyComponent   bgsnativeterminalform.cpp:61
namespace f4m_140054590 {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436ce380[];
extern unsigned char DAT_1436cdee8[];

void BGSNativeTerminalForm_CopyComponent(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = RTDynamicCast(arg2, 0, reinterpret_cast<uintptr_t>(DAT_1436cdee8), reinterpret_cast<uintptr_t>(DAT_1436ce380), 0);
    if (callResult1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value2;
    return;
}
}   // namespace f4m_140054590

// @f4 0x1400545e0
// BGSNativeTerminalForm::CopyComponent   bgsnativeterminalform.cpp:71
namespace f4m_1400545e0 {
struct FormComponent {
    virtual void Initialize();
    virtual uint32_t GetComponentType() const;
};

struct NativeTerminalForm : FormComponent {
    void* terminal;
    void BGSNativeTerminalForm_CopyComponent_2(const FormComponent* source);
};

void NativeTerminalForm::BGSNativeTerminalForm_CopyComponent_2(const FormComponent* source)
{
    if (source) {
        const uint32_t sourceType = source->GetComponentType();
        if (sourceType == GetComponentType())
            terminal = static_cast<const NativeTerminalForm*>(source)->terminal;
    }
}
}   // namespace f4m_1400545e0

// @f4 0x1400546d0
// <lambda_d640e40fda8b8e52c252765df004c1c2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1400546d0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_d640e40f_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400546d0

// @f4 0x140054850
// <lambda_351b1729fcd04fd09e5ca783fd9e479f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140054850 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_351b1729_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140054850

// @f4 0x140054870
// <lambda_351b1729fcd04fd09e5ca783fd9e479f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140054870 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_351b1729(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140054870
