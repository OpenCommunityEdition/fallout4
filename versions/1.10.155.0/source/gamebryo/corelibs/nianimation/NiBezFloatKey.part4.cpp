#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <math.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiPoint3.h"

// @f4 0x141c4abb0
// NiBezFloatKey::RegisterLoader   nibezfloatkey.cpp:23
namespace f4m_141c4abc0 {
extern uint8_t bRegistered;
extern uint8_t DAT_145c0b7e2;

typedef void (*Fn)();
void NiBezFloatKey_CreateFromStream();
void NiBezFloatKey_SaveToStream();
void NiBezFloatKey_CreateArray();
void NiBezFloatKey_DeleteArray();
void NiBezFloatKey_Interpolate();
void NiBezFloatKey_Equal();
void NiBezFloatKey_Insert();
extern char NiBezFloatKey_Copy[];
extern char NiBezFloatKey_FillDerivedVals[];

extern Fn DAT_145c0aa70;
extern Fn DAT_145c0b5b0;
extern void* DAT_145c0ab90;
extern void* DAT_145c0b130;
extern void* DAT_145c0add0;
extern Fn DAT_145c0b250;
extern void* DAT_145c0aef0;
extern Fn DAT_145c0b370;
extern Fn DAT_145c0acb0;
extern Fn DAT_145c0b010;
extern void* DAT_145c0b6d0;
extern Fn DAT_145c0b490;

int NiBezFloatKey_RegisterLoader()
{
    if (bRegistered)
        return 0;
    bRegistered = 1;
    DAT_145c0aa70 = NiBezFloatKey_CreateFromStream;
    DAT_145c0b7e2 = 0x10;
    DAT_145c0b5b0 = NiBezFloatKey_SaveToStream;
    DAT_145c0ab90 = 0;
    DAT_145c0b130 = NiBezFloatKey_Copy;
    DAT_145c0add0 = 0;
    DAT_145c0b250 = NiBezFloatKey_CreateArray;
    DAT_145c0aef0 = 0;
    DAT_145c0b370 = NiBezFloatKey_DeleteArray;
    DAT_145c0acb0 = NiBezFloatKey_Interpolate;
    DAT_145c0b010 = NiBezFloatKey_Equal;
    DAT_145c0b6d0 = NiBezFloatKey_FillDerivedVals;
    DAT_145c0b490 = NiBezFloatKey_Insert;
    return 1;
}
}   // namespace f4m_141c4abc0

// @f4 0x141c4ac70
// NiBezFloatKey::RegisterSupportedFunctions   nibezfloatkey.cpp:28
namespace f4m_141c4ac80 {
// Fills one slot of the per-category callback tables with this module's handlers.
typedef void (*SlotCallback)();

void NiBezFloatKey_Interpolate();
void NiBezFloatKey_Equal();
void NiBezFloatKey_Insert();
extern char NiBezFloatKey_FillDerivedVals[];

extern SlotCallback NiAnimationKey_ms_interps[][6];
extern void* NiAnimationKey_ms_curves[][6];
extern SlotCallback NiAnimationKey_ms_equals[][6];
extern void* NiAnimationKey_ms_interpd1s[][6];
extern void* NiAnimationKey_ms_fillderived[][6];
extern void* NiAnimationKey_ms_interpd2s[][6];
extern SlotCallback NiAnimationKey_ms_inserts[][6];

void NiBezFloatKey_RegisterSupportedFunctions(int category, int slot)
{
    NiAnimationKey_ms_interps[category][slot] = NiBezFloatKey_Interpolate;
    NiAnimationKey_ms_curves[category][slot] = 0;
    NiAnimationKey_ms_equals[category][slot] = NiBezFloatKey_Equal;
    NiAnimationKey_ms_interpd1s[category][slot] = 0;
    NiAnimationKey_ms_fillderived[category][slot] = NiBezFloatKey_FillDerivedVals;
    NiAnimationKey_ms_interpd2s[category][slot] = 0;
    NiAnimationKey_ms_inserts[category][slot] = NiBezFloatKey_Insert;
}
}   // namespace f4m_141c4ac80

// @f4 0x141c4ae20
// NiBezFloatKey::LoadBinary   nibezfloatkey.cpp:186
namespace f4m_141c4ae30 {
uint64_t NiFloatKey_LoadBinary();
class DispatchInterface141c4ae30_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c4ae30_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiBezFloatKey_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    NiFloatKey_LoadBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c4ae30_31*>(value2)->Invoke(arg1 + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c4ae30_4f*>(value6)->Invoke(arg1 + 0xc, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    return callResult3;
}
}   // namespace f4m_141c4ae30

// @f4 0x141c4ae90
// NiBezFloatKey::SaveToStream   nibezfloatkey.cpp:194
namespace f4m_141c4aea0 {
class Stream_141c4aea0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual uint64_t unk30(void* destination, uint32_t size);

    uint64_t position;
};

struct Loader_141c4aea0 {
    uint8_t field00[0x3a0];
    Stream_141c4aea0* stream;
};

struct Record_141c4aea0 {
    uint8_t field00[0x8];
    uint32_t first;
    uint32_t second;
};

void NiFloatKey_SaveBinary(Loader_141c4aea0* loader, Record_141c4aea0* record);

void NiBezFloatKey_SaveToStream(Loader_141c4aea0* loader, Record_141c4aea0* records, uint32_t count)
{
    for (uint32_t i = 0; i < count; i++)
    {
        Record_141c4aea0* record = &records[i];
        NiFloatKey_SaveBinary(loader, record);
        Stream_141c4aea0* stream = loader->stream;
        stream->position += stream->unk30(&record->first, 4);
        stream = loader->stream;
        stream->position += stream->unk30(&record->second, 4);
    }
}
}   // namespace f4m_141c4aea0

// @f4 0x141c4af30
// NiBezFloatKey::SaveBinary   nibezfloatkey.cpp:204
namespace f4m_141c4af40 {
uint64_t NiFloatKey_SaveBinary();
class DispatchInterface141c4af40_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c4af40_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiBezFloatKey_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    NiFloatKey_SaveBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c4af40_31*>(value2)->Invoke(arg2 + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c4af40_4f*>(value6)->Invoke(arg2 + 0xc, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    return callResult3;
}
}   // namespace f4m_141c4af40

// @f4 0x141c4afa0
// NiBezFloatKey::Copy   nibezfloatkey.cpp:70
namespace f4m_141c4afb0 {
// Same code as 0x141d28110 (matched). Original name unknown.

struct FourU32 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

void NiBezFloatKey_Copy_2(FourU32* dst, const FourU32* src) {
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
}
}   // namespace f4m_141c4afb0

// @f4 0x141c4b060
// NiBezFloatKey::DeleteArray   nibezfloatkey.cpp:85
namespace f4m_141c4b070 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiBezFloatKey_DeleteArray(void* apArg1)
{
    if (apArg1 != 0)
    {
        void* rbx = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) - 4);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, rbx, 0);
    }
}
}   // namespace f4m_141c4b070

// @f4 0x141c4b3a0
// NiBezFloatKey::Interpolate   nibezfloatkey.cpp:59
namespace f4m_141c4b3b0 {
// Wrapper that evaluates a cubic blend from two float vectors and writes the
// result through the caller's out pointer.

struct Float4 {
    float x;
    float y;
    float z;
    float w;
};

float NiInterpScalar_Bezier(float scale, float a, float b, float c, float d);

float NiBezFloatKey_Interpolate(float scale, const Float4 *a, const Float4 *b, float *out)
{
    float y = a->y;
    float w = a->w;
    float v = b->y;
    float z = b->z;
    return *out = NiInterpScalar_Bezier(scale, y, w, v, z);
}
}   // namespace f4m_141c4b3b0

// @f4 0x141c4b440
// NiBezFloatKey::FillDerivedVals   nibezfloatkey.cpp:40
namespace f4m_141c4b450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiBezFloatKey_FillDerivedVals_2()
{
}
}   // namespace f4m_141c4b450

// @f4 0x141c4b460
// NiBezFloatKeyautoloader::NiBezFloatKeyautoloader   nibezfloatkey.cpp:23
namespace f4m_141c4b470 {
extern int NiBezFloatKeyautoloaderresult;
int NiBezFloatKey_RegisterLoader(void*);

void* NiBezFloatKeyautoloader_ctor(void* apArg1)
{
    NiBezFloatKeyautoloaderresult = NiBezFloatKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace f4m_141c4b470

// @f4 0x141c4b490
// NiBezFloatKey::`vector deleting destructor'
namespace f4m_141c4b4a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiBezFloatKey_vector_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 2) != 0)
    {
        if ((apArg2 & 1) != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, (void*)((uintptr_t)apArg1 - 4), 0);
        }
        return (void*)((uintptr_t)apArg1 - 4);
    }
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
}   // namespace f4m_141c4b4a0

// @f4 0x142af1f10
// `dynamic initializer for 'theNiBezFloatKeyautoloader''   nibezfloatkey.cpp:23
namespace f4m_142af1f20 {
extern uint32_t NiBezFloatKeyautoloaderresult;
uint32_t NiBezFloatKey_RegisterLoader();

void init_theNiBezFloatKeyautoloader()
{
    NiBezFloatKeyautoloaderresult = NiBezFloatKey_RegisterLoader();
}
}   // namespace f4m_142af1f20
