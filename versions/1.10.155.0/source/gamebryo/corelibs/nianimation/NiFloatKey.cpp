#include "f4_common.h"
#include <stdint.h>

// @f4 0x141c2cf60
// NiFloatKey::RegisterLoader   nifloatkey.cpp:22
namespace f4m_141c2cf70 {
extern uint8_t bRegistered;
extern unsigned char NiFloatKey_CreateFromStream[];
extern uint64_t NiAnimationKey_ms_loaders;
extern unsigned char NiFloatKey_SaveToStream[];
extern uint8_t NiAnimationKey_ms_keysizes;
extern uint64_t NiAnimationKey_ms_saves;
extern unsigned char NiFloatKey_Copy[];
extern uint64_t NiAnimationKey_ms_curves;
extern uint64_t NiAnimationKey_ms_copies;
extern unsigned char NiFloatKey_CreateArray[];
extern uint64_t NiAnimationKey_ms_interpd1s;
extern uint64_t NiAnimationKey_ms_arrays;
extern unsigned char NiFloatKey_DeleteArray[];
extern uint64_t NiAnimationKey_ms_interpd2s;
extern uint64_t NiAnimationKey_ms_deletes;
extern unsigned char NiFloatKey_Interpolate[];
extern uint64_t NiAnimationKey_ms_inserts;
extern uint64_t NiAnimationKey_ms_interps;
extern unsigned char NiFloatKey_Equal[];
extern uint64_t NiAnimationKey_ms_equals;
extern unsigned char NiFloatKey_FillDerivedVals[];
extern uint64_t NiAnimationKey_ms_fillderived;

uint32_t NiFloatKey_RegisterLoader()
{
    const uint8_t value1 = bRegistered;
    if (!(value1 == 0)) {
        return 0;
    }
    bRegistered = 1;
    NiAnimationKey_ms_loaders = reinterpret_cast<uintptr_t>(NiFloatKey_CreateFromStream);
    NiAnimationKey_ms_keysizes = 8;
    NiAnimationKey_ms_saves = reinterpret_cast<uintptr_t>(NiFloatKey_SaveToStream);
    NiAnimationKey_ms_curves = static_cast<uint64_t>(0);
    NiAnimationKey_ms_copies = reinterpret_cast<uintptr_t>(NiFloatKey_Copy);
    NiAnimationKey_ms_interpd1s = static_cast<uint64_t>(0);
    NiAnimationKey_ms_arrays = reinterpret_cast<uintptr_t>(NiFloatKey_CreateArray);
    NiAnimationKey_ms_interpd2s = static_cast<uint64_t>(0);
    NiAnimationKey_ms_deletes = reinterpret_cast<uintptr_t>(NiFloatKey_DeleteArray);
    NiAnimationKey_ms_inserts = static_cast<uint64_t>(0);
    NiAnimationKey_ms_interps = reinterpret_cast<uintptr_t>(NiFloatKey_Interpolate);
    NiAnimationKey_ms_equals = reinterpret_cast<uintptr_t>(NiFloatKey_Equal);
    NiAnimationKey_ms_fillderived = reinterpret_cast<uintptr_t>(NiFloatKey_FillDerivedVals);
    return static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1);
}
}   // namespace f4m_141c2cf70

// @f4 0x141c2d020
// NiFloatKey::RegisterSupportedFunctions   nifloatkey.cpp:28
namespace f4m_141c2d030 {
extern void* NiAnimationKey_ms_interps[];
extern char NiFloatKey_Interpolate[];
extern unsigned __int64 NiAnimationKey_ms_curves[];
extern void* NiAnimationKey_ms_equals[];
extern unsigned __int64 NiAnimationKey_ms_interpd1s[];
extern unsigned __int64 NiAnimationKey_ms_interpd2s[];
extern unsigned __int64 NiAnimationKey_ms_inserts[];
extern void* NiAnimationKey_ms_fillderived[];
extern char NiFloatKey_FillDerivedVals[];
void NiFloatKey_Equal_2();

void NiFloatKey_RegisterSupportedFunctions(unsigned int auiArg0, unsigned int auiArg1)
{
	NiAnimationKey_ms_interps[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiFloatKey_Interpolate;
	NiAnimationKey_ms_curves[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_equals[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiFloatKey_Equal_2;
	NiAnimationKey_ms_interpd1s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_interpd2s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_inserts[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_fillderived[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiFloatKey_FillDerivedVals;
}
}   // namespace f4m_141c2d030

// @f4 0x141c2d090
// NiFloatKey::CreateFromStream   nifloatkey.cpp:154
namespace f4m_141c2d0a0 {
int NiFloatKey_CreateFromStream_2()
{
    return 0;
}
}   // namespace f4m_141c2d0a0

// @f4 0x141c2d0a0
// NiFloatKey::LoadBinary   nifloatkey.cpp:161
namespace f4m_141c2d0b0 {
uint64_t NiAnimationKey_LoadBinary();
class DispatchInterface141c2d0b0_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiFloatKey_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    NiAnimationKey_LoadBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c2d0b0_2c*>(value2)->Invoke(arg1 + 0x4, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    return callResult2;
}
}   // namespace f4m_141c2d0b0

// @f4 0x141c2d0f0
// NiFloatKey::SaveToStream   nifloatkey.cpp:169
namespace f4m_141c2d100 {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiFloatKey_SaveToStream_2()
{
}
}   // namespace f4m_141c2d100

// @f4 0x141c2d100
// NiFloatKey::SaveBinary   nifloatkey.cpp:177
namespace f4m_141c2d110 {
uint64_t NiAnimationKey_SaveBinary();
class DispatchInterface141c2d110_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiFloatKey_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    NiAnimationKey_SaveBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c2d110_2c*>(value2)->Invoke(arg2 + 0x4, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    return callResult2;
}
}   // namespace f4m_141c2d110

// @f4 0x141c2d150
// NiFloatKey::Interpolate   nifloatkey.cpp:116
namespace f4m_141c2d160 {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiFloatKey_Interpolate_2()
{
}
}   // namespace f4m_141c2d160

// @f4 0x141c2d400
// NiFloatKeyautoloader::NiFloatKeyautoloader   nifloatkey.cpp:22
namespace f4m_141c2d410 {
int NiFloatKey_RegisterLoader(void* object);
extern int NiFloatKeyautoloaderresult;

void* NiFloatKeyautoloader_ctor(void* object)
{
    NiFloatKeyautoloaderresult = NiFloatKey_RegisterLoader(object);
    return object;
}
}   // namespace f4m_141c2d410

// @f4 0x141c2d420
// NiFloatKey::Copy   nifloatkey.inl:72
namespace f4m_141c2d430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiFloatKey_Copy_2()
{
}
}   // namespace f4m_141c2d430

// @f4 0x141c2d430
// NiFloatKey::CreateArray   nifloatkey.inl:78
namespace f4m_141c2d440 {
// Same code as 0x1416dcfd0 (matched). Original name unknown.
int NiFloatKey_CreateArray_2()
{
    return 0;
}
}   // namespace f4m_141c2d440

// @f4 0x141c2d440
// NiFloatKey::DeleteArray   nifloatkey.inl:85
namespace f4m_141c2d450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiFloatKey_DeleteArray_2()
{
}
}   // namespace f4m_141c2d450

// @f4 0x141c2d450
// NiFloatKey::FillDerivedVals   nifloatkey.inl:66
namespace f4m_141c2d460 {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiFloatKey_FillDerivedVals_2()
{
}
}   // namespace f4m_141c2d460

// @f4 0x142af1200
// `dynamic initializer for 'theNiFloatKeyautoloader''   nifloatkey.cpp:22
namespace f4m_142af1210 {
extern int NiFloatKeyautoloaderresult;
int NiFloatKey_RegisterLoader();

void init_theNiFloatKeyautoloader()
{
    NiFloatKeyautoloaderresult = NiFloatKey_RegisterLoader();
}
}   // namespace f4m_142af1210
