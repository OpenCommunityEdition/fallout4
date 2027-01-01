#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "TESForm.h"
#include <typeinfo>

// @f4 0x140049b70
// BGSFeaturedItemMessage::CopyComponent   bgsfeatureditemmessage.cpp:51
namespace f4m_140049b70 {
struct BSTArrayBase_140049b70 {
    uint32_t size;
    uint64_t unk08;
};

void BGSFeaturedItemMessage_CopyComponent(BSTArrayBase_140049b70* dest, BSTArrayBase_140049b70* src)
{
    if (src != 0)
        dest->unk08 = src->unk08;
}
}   // namespace f4m_140049b70

// @f4 0x140049b90
// BGSFeaturedItemMessage::InitComponent   bgsfeatureditemmessage.cpp:60
namespace f4m_140049b90 {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436ce038[];
extern unsigned char DAT_1436cb140[];

void BGSFeaturedItemMessage_InitComponent(uint64_t arg1, uint64_t arg2)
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
            const uint64_t callResult881 = RTDynamicCast(callResult561, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436ce038), 0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult881;
        }
    }
}
}   // namespace f4m_140049b90

// @f4 0x140049c00
// BGSFeaturedItemMessage::GetFeaturedItemMessage   bgsfeatureditemmessage.cpp:73
namespace f4m_140049c00 {
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char DAT_1436ce008;
extern "C" char DAT_1436cb140;

void* BGSFeaturedItemMessage_GetFeaturedItemMessage(void* p)
{
    void* r = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436ce008, 0);
    if (r) return *(void**)((char*)r + 8);
    return nullptr;
}
}   // namespace f4m_140049c00

// @f4 0x140049d10
// BGSFeaturedItemMessage::`scalar deleting destructor'
namespace f4m_140049d10 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c4bf38[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSFeaturedItemMessage_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m8 = 0;
    apArg1->m0 = DAT_142c4bf38;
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
}   // namespace f4m_140049d10
