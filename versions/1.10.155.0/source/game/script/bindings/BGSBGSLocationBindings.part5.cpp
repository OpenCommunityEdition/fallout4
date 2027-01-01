#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "TESForm.h"
#include <intrin.h>
#include <utility>
#include <new>
#include <cstdint>

// @f4 0x1413ab7e0
// `GameScript::BindBGSLocationToScript'::`6'::mem_Location_IsLoaded::Location_IsLoaded   bgsbgslocationbindings.cpp:239
namespace f4m_1413ab7f0 {
namespace BSScript {
class IVirtualMachine;
}

class BGSLocation : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unka0, unka8, unkb0, unkb8, unkc0, unkc8, unkd0, unkd8;
    uint64_t unke0, unke8, unkf0, unkf8, unk100;
    volatile int iLoadedCount;   // 0x108, changed by several threads
    unsigned int unk10c;
    uint64_t unk110, unk118, unk120, unk128;
    unsigned int unk130;
    bool bCleared;   // 0x134
    bool bEverCleared;   // 0x135
};

namespace GameScript {

// src: STRING "IsLoaded" (native function of the script class Location)
bool IsLoaded(BSScript::IVirtualMachine*, unsigned int, BGSLocation* apLocation)
{
    return apLocation->iLoadedCount > 0;
}

}
}   // namespace f4m_1413ab7f0

// @f4 0x1413ab800
// `GameScript::BindBGSLocationToScript'::`7'::mem_Location_Reset::Location_Reset   bgsbgslocationbindings.cpp:241
namespace f4m_1413ab810 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void BGSLocation_Reset(void*, void*, void*);

void f_7_mem_Location_Reset_Location_Reset_2(void* apArg1, void* apArg2, void* apArg3)
{
    BGSLocation_Reset(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1413ab810

// @f4 0x1413ab810
// `GameScript::BindBGSLocationToScript'::`8'::mem_Location_SetCleared::Location_SetCleared   bgsbgslocationbindings.cpp:242
namespace f4m_1413ab820 {
namespace BSScript {
class IVirtualMachine;
}

class BGSLocation
{
public:
    void SetLocationCleared(bool abCleared);
};

namespace GameScript {

// src: STRING "SetCleared" (native function of the script class Location)
void SetCleared(BSScript::IVirtualMachine*, unsigned int, BGSLocation* apLocation, bool abCleared)
{
    apLocation->SetLocationCleared(abCleared);
}

}
}   // namespace f4m_1413ab820
