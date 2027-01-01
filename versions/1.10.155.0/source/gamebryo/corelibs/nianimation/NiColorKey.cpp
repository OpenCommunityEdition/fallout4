#include "f4_common.h"
#include <stdint.h>

// @f4 0x141c2d610
// NiColorKey::RegisterLoader   nicolorkey.cpp:22
namespace f4m_141c2d620 {
extern uint8_t bRegistered;
extern unsigned char NiColorKey_CreateFromStream[];
extern uint64_t DAT_145c0aaf0;
extern unsigned char NiColorKey_SaveToStream[];
extern uint8_t DAT_145c0b7f2;
extern uint64_t DAT_145c0b630;
extern unsigned char NiColorKey_Copy[];
extern uint64_t DAT_145c0ac10;
extern uint64_t DAT_145c0b1b0;
extern unsigned char NiColorKey_CreateArray[];
extern uint64_t DAT_145c0ae50;
extern uint64_t DAT_145c0b2d0;
extern unsigned char NiColorKey_DeleteArray[];
extern uint64_t DAT_145c0af70;
extern uint64_t DAT_145c0b3f0;
extern unsigned char NiColorKey_Interpolate[];
extern uint64_t DAT_145c0b750;
extern uint64_t DAT_145c0ad30;
extern unsigned char NiColorKey_Equal[];
extern uint64_t DAT_145c0b510;
extern uint64_t DAT_145c0b090;

uint32_t NiColorKey_RegisterLoader()
{
    const uint8_t value1 = bRegistered;
    if (!(value1 == 0)) {
        return 0;
    }
    bRegistered = 1;
    DAT_145c0aaf0 = reinterpret_cast<uintptr_t>(NiColorKey_CreateFromStream);
    DAT_145c0b7f2 = 0x14;
    DAT_145c0b630 = reinterpret_cast<uintptr_t>(NiColorKey_SaveToStream);
    DAT_145c0ac10 = static_cast<uint64_t>(0);
    DAT_145c0b1b0 = reinterpret_cast<uintptr_t>(NiColorKey_Copy);
    DAT_145c0ae50 = static_cast<uint64_t>(0);
    DAT_145c0b2d0 = reinterpret_cast<uintptr_t>(NiColorKey_CreateArray);
    DAT_145c0af70 = static_cast<uint64_t>(0);
    DAT_145c0b3f0 = reinterpret_cast<uintptr_t>(NiColorKey_DeleteArray);
    DAT_145c0b750 = static_cast<uint64_t>(0);
    DAT_145c0ad30 = reinterpret_cast<uintptr_t>(NiColorKey_Interpolate);
    DAT_145c0b510 = static_cast<uint64_t>(0);
    DAT_145c0b090 = reinterpret_cast<uintptr_t>(NiColorKey_Equal);
    return static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1);
}
}   // namespace f4m_141c2d620

// @f4 0x141c2d6c0
// NiColorKey::RegisterSupportedFunctions   nicolorkey.cpp:29
namespace f4m_141c2d6d0 {
typedef void (*Handler)();
typedef Handler HandlerTable[6][6];

extern HandlerTable NiAnimationKey_ms_interps;
extern HandlerTable NiAnimationKey_ms_curves;
extern HandlerTable NiAnimationKey_ms_interpd1s;
extern HandlerTable NiAnimationKey_ms_interpd2s;
extern HandlerTable NiAnimationKey_ms_fillderived;
extern HandlerTable NiAnimationKey_ms_equals;
extern HandlerTable NiAnimationKey_ms_inserts;

void NiColorKey_Interpolate();
void NiColorKey_Equal_2();

void NiColorKey_RegisterSupportedFunctions(int32_t row, int32_t column)
{
    NiAnimationKey_ms_interps[row][column] = NiColorKey_Interpolate;
    NiAnimationKey_ms_curves[row][column] = nullptr;
    NiAnimationKey_ms_interpd1s[row][column] = nullptr;
    NiAnimationKey_ms_interpd2s[row][column] = nullptr;
    NiAnimationKey_ms_fillderived[row][column] = nullptr;
    NiAnimationKey_ms_equals[row][column] = NiColorKey_Equal_2;
    NiAnimationKey_ms_inserts[row][column] = nullptr;
}
}   // namespace f4m_141c2d6d0

// @f4 0x141c2d730
// NiColorKey::CreateFromStream   nicolorkey.cpp:143
namespace f4m_141c2d740 {
// Returns zero.
int NiColorKey_CreateFromStream_2()
{
    return 0;
}
}   // namespace f4m_141c2d740

// @f4 0x141c2d740
// NiColorKey::LoadBinary   nicolorkey.cpp:150
namespace f4m_141c2d750 {
struct Object;

struct Member4_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x4];
	Member4_Object k4;
};

void NiAnimationKey_LoadBinary();
void NiColorA_LoadBinary(void*, unsigned __int64);

void NiColorKey_LoadBinary(Object* apThis, unsigned __int64 auiArg1)
{
	NiAnimationKey_LoadBinary();
	NiColorA_LoadBinary(&apThis->k4, auiArg1);
}
}   // namespace f4m_141c2d750

// @f4 0x141c2d780
// NiColorKey::SaveToStream   nicolorkey.cpp:158
namespace f4m_141c2d790 {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiColorKey_SaveToStream_2()
{
}
}   // namespace f4m_141c2d790

// @f4 0x141c2d790
// NiColorKey::SaveBinary   nicolorkey.cpp:166
namespace f4m_141c2d7a0 {
struct Arg1;

struct Member4_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x4];
	Member4_Arg1 k4;
};

void NiAnimationKey_SaveBinary();
void NiColorA_SaveBinary(void*, unsigned __int64);

void NiColorKey_SaveBinary(unsigned __int64 auiArg0, Arg1* apArg1)
{
	NiAnimationKey_SaveBinary();
	NiColorA_SaveBinary(&apArg1->k4, auiArg0);
}
}   // namespace f4m_141c2d7a0

// @f4 0x141c2db50
// NiColorKeyautoloader::NiColorKeyautoloader   nicolorkey.cpp:22
namespace f4m_141c2db60 {
extern int NiColorKeyautoloaderresult;
int NiColorKey_RegisterLoader(void*);

void* NiColorKeyautoloader_ctor(void* apArg1)
{
    NiColorKeyautoloaderresult = NiColorKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace f4m_141c2db60

// @f4 0x141c2db70
// NiColorKey::Copy   nicolorkey.inl:44
namespace f4m_141c2db80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiColorKey_Copy_2()
{
}
}   // namespace f4m_141c2db80

// @f4 0x141c2db80
// NiColorKey::CreateArray   nicolorkey.inl:50
namespace f4m_141c2db90 {
// Same code as 0x1416dcfd0 (matched). Original name unknown.
int NiColorKey_CreateArray_2()
{
    return 0;
}
}   // namespace f4m_141c2db90

// @f4 0x141c2db90
// NiColorKey::DeleteArray   nicolorkey.inl:57
namespace f4m_141c2dba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiColorKey_DeleteArray_2()
{
}
}   // namespace f4m_141c2dba0

// @f4 0x141c2dbb0
// NiColorKey::Interpolate   nicolorkey.inl:64
namespace f4m_141c2dbc0 {
struct NiColorA
{
    float r, g, b, a;
};
extern const NiColorA NiColorA_BLACK;    // black with full alpha

class NiAnimationKey
{
protected:
    float time;         // 0x00
};
class NiColorKey : public NiAnimationKey
{
protected:
    NiColorA color;     // 0x04
    static void Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result);
};

// src: TABLE (Interpolate slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiColorKey::Interpolate(float /*fraction*/, const NiAnimationKey* /*startKey*/, const NiAnimationKey* /*endKey*/, void* result)
{
    *static_cast<NiColorA*>(result) = NiColorA_BLACK;
}
}   // namespace f4m_141c2dbc0

// @f4 0x142af1220
// `dynamic initializer for 'NiColorKey::ms_kDefault''   nicolorkey.cpp:24
namespace f4m_142af1230 {
extern int NiColorA_BLACK;
extern int DAT_143848cb4;
extern int DAT_143848cb8;
extern int DAT_143848cbc;
extern int NiColorKey_ms_kDefault;
extern int DAT_145c0b844;
extern int DAT_145c0b848;
extern int DAT_145c0b84c;

int init_ms_kDefault()
{
    NiColorKey_ms_kDefault = NiColorA_BLACK;
    DAT_145c0b844 = DAT_143848cb4;
    DAT_145c0b848 = DAT_143848cb8;
    DAT_145c0b84c = DAT_143848cbc;
    return DAT_143848cbc;
}
}   // namespace f4m_142af1230

// @f4 0x142af1260
// `dynamic initializer for 'theNiColorKeyautoloader''   nicolorkey.cpp:22
namespace f4m_142af1270 {
extern uint32_t NiColorKeyautoloaderresult;
uint32_t NiColorKey_RegisterLoader();

void init_theNiColorKeyautoloader()
{
    NiColorKeyautoloaderresult = NiColorKey_RegisterLoader();
}
}   // namespace f4m_142af1270
