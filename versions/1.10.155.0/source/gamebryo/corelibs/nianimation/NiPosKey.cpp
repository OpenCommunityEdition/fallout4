#include "f4_common.h"
#include <stdint.h>

// @f4 0x141c2e470
// NiPosKey::RegisterLoader   niposkey.cpp:21
namespace f4m_141c2e480 {
typedef void (*Handler_141c2e480)();

extern uint8_t bRegistered;
extern uint8_t DAT_145c0b7e6;
extern void* DAT_145c0aa90;
extern void* DAT_145c0b4b0;
extern void* DAT_145c0b5d0;
extern void* DAT_145c0b150;
extern void* DAT_145c0b270;
extern void* DAT_145c0b390;
extern void* DAT_145c0abb0;
extern void* DAT_145c0acd0;
extern void* DAT_145c0adf0;
extern void* DAT_145c0af10;
extern void* DAT_145c0b030;
extern void* DAT_145c0b6f0;

int NiPosKey_CreateFromStream();
void NiPosKey_Equal();
extern uint8_t NiPosKey_SaveToStream[];
extern uint8_t NiPosKey_Copy[];
extern uint8_t NiPosKey_CreateArray[];
extern uint8_t NiPosKey_DeleteArray[];
extern uint8_t NiPosKey_ComputeMaxCurvature[];
extern uint8_t NiPosKey_Interpolate[];
extern uint8_t NiPosKey_InterpolateD1[];
extern uint8_t NiPosKey_InterpolateD2[];
extern uint8_t NiPosKey_FillDerivedVals[];

// Fills the dispatch tables once; returns 1 when this call did the setup.
int NiPosKey_RegisterLoader()
{
    if (bRegistered)
        return 0;
    bRegistered = 1;
    DAT_145c0b7e6 = 0x10;
    DAT_145c0aa90 = (void*)NiPosKey_CreateFromStream;
    DAT_145c0b4b0 = 0;
    DAT_145c0b5d0 = NiPosKey_SaveToStream;
    DAT_145c0b150 = NiPosKey_Copy;
    DAT_145c0b270 = NiPosKey_CreateArray;
    DAT_145c0b390 = NiPosKey_DeleteArray;
    DAT_145c0abb0 = NiPosKey_ComputeMaxCurvature;
    DAT_145c0acd0 = NiPosKey_Interpolate;
    DAT_145c0adf0 = NiPosKey_InterpolateD1;
    DAT_145c0af10 = NiPosKey_InterpolateD2;
    DAT_145c0b030 = (void*)NiPosKey_Equal;
    DAT_145c0b6f0 = NiPosKey_FillDerivedVals;
    return 1;
}
}   // namespace f4m_141c2e480

// @f4 0x141c2e540
// NiPosKey::RegisterSupportedFunctions   niposkey.cpp:31
namespace f4m_141c2e550 {
extern void* NiAnimationKey_ms_curves[];
extern char NiPosKey_ComputeMaxCurvature[];
extern unsigned __int64 NiAnimationKey_ms_inserts[];
extern void* NiAnimationKey_ms_interps[];
extern char NiPosKey_Interpolate[];
extern void* NiAnimationKey_ms_interpd1s[];
extern char NiPosKey_InterpolateD1[];
extern void* NiAnimationKey_ms_interpd2s[];
extern char NiPosKey_InterpolateD2[];
extern void* NiAnimationKey_ms_equals[];
extern void* NiAnimationKey_ms_fillderived[];
extern char NiPosKey_FillDerivedVals[];
void NiPosKey_Equal();

void NiPosKey_RegisterSupportedFunctions(unsigned int auiArg0, unsigned int auiArg1)
{
	NiAnimationKey_ms_curves[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiPosKey_ComputeMaxCurvature;
	NiAnimationKey_ms_inserts[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_interps[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiPosKey_Interpolate;
	NiAnimationKey_ms_interpd1s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiPosKey_InterpolateD1;
	NiAnimationKey_ms_interpd2s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiPosKey_InterpolateD2;
	NiAnimationKey_ms_equals[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiPosKey_Equal;
	NiAnimationKey_ms_fillderived[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiPosKey_FillDerivedVals;
}
}   // namespace f4m_141c2e550

// @f4 0x141c2e5d0
// NiPosKey::CreateFromStream   niposkey.cpp:202
namespace f4m_141c2e5e0 {
// Reports that no special handling is requested.
int NiPosKey_CreateFromStream()
{
    return 0;
}
}   // namespace f4m_141c2e5e0

// @f4 0x141c2e5e0
// NiPosKey::LoadBinary   niposkey.cpp:209
namespace f4m_141c2e5f0 {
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
void NiPoint3_LoadBinary(void*, unsigned __int64);

void NiPosKey_LoadBinary(Object* apThis, unsigned __int64 auiArg1)
{
	NiAnimationKey_LoadBinary();
	NiPoint3_LoadBinary(&apThis->k4, auiArg1);
}
}   // namespace f4m_141c2e5f0

// @f4 0x141c2e620
// NiPosKey::SaveToStream   niposkey.cpp:217
namespace f4m_141c2e630 {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiPosKey_SaveToStream_2()
{
}
}   // namespace f4m_141c2e630

// @f4 0x141c2e630
// NiPosKey::SaveBinary   niposkey.cpp:225
namespace f4m_141c2e640 {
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
void NiPoint3_SaveBinary(void*, unsigned __int64);

void NiPosKey_SaveBinary(unsigned __int64 auiArg0, Arg1* apArg1)
{
	NiAnimationKey_SaveBinary();
	NiPoint3_SaveBinary(&apArg1->k4, auiArg0);
}
}   // namespace f4m_141c2e640

// @f4 0x141c2ebe0
// NiPosKey::GenInterpDefault   niposkey.cpp:108
namespace f4m_141c2ebf0 {
struct Vec3_141c2ebf0
{
    float x, y, z;
};

struct Key_141c2ebf0
{
    float time;
    float x, y, z;
};

extern float NiPosKey_ms_kDefault;
extern float DAT_145c0b894;
extern float DAT_145c0b898;

Vec3_141c2ebf0* NiPosKey_GenInterp(Vec3_141c2ebf0* out, float t, const char* keys, uint32_t a, uint32_t count, uint32_t* index, uint8_t stride);

Vec3_141c2ebf0* NiPosKey_GenInterpDefault(Vec3_141c2ebf0* out, float t, const char* keys, uint32_t a, uint32_t count, uint8_t stride)
{
    if (count != 0)
    {
        const Key_141c2ebf0* first = (const Key_141c2ebf0*)keys;
        if (!(t >= first->time))
        {
            out->x = first->x;
            out->y = first->y;
            out->z = first->z;
            return out;
        }
        uint32_t offset = (count - 1) * stride;
        if (t > ((const Key_141c2ebf0*)(keys + offset))->time)
        {
            out->x = ((const Key_141c2ebf0*)(keys + offset))->x;
            out->y = ((const Key_141c2ebf0*)(keys + offset))->y;
            out->z = ((const Key_141c2ebf0*)(keys + offset))->z;
            return out;
        }
        uint32_t index = 0;
        NiPosKey_GenInterp(out, t, keys, a, count, &index, stride);
        return out;
    }
    out->x = NiPosKey_ms_kDefault;
    out->y = DAT_145c0b894;
    out->z = DAT_145c0b898;
    return out;
}
}   // namespace f4m_141c2ebf0

// @f4 0x141c2ecc0
// NiPosKeyautoloader::NiPosKeyautoloader   niposkey.cpp:21
namespace f4m_141c2ecd0 {
extern int NiPosKeyautoloaderresult;
int NiPosKey_RegisterLoader(void*);

void* NiPosKeyautoloader_ctor(void* apArg1)
{
    NiPosKeyautoloaderresult = NiPosKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace f4m_141c2ecd0

// @f4 0x141c2ece0
// NiPosKey::ComputeMaxCurvature   niposkey.inl:75
namespace f4m_141c2ecf0 {
// Same code as 0x14104dbb0 (matched). Original name unknown.
float NiPosKey_ComputeMaxCurvature_2()
{
    return 0.0f;
}
}   // namespace f4m_141c2ecf0

// @f4 0x141c2ecf0
// NiPosKey::Copy   niposkey.inl:82
namespace f4m_141c2ed00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiPosKey_Copy_2()
{
}
}   // namespace f4m_141c2ed00

// @f4 0x141c2ed00
// NiPosKey::CreateArray   niposkey.inl:88
namespace f4m_141c2ed10 {
// Same code as 0x1416dcfd0 (matched). Original name unknown.
int NiPosKey_CreateArray_2()
{
    return 0;
}
}   // namespace f4m_141c2ed10

// @f4 0x141c2ed10
// NiPosKey::DeleteArray   niposkey.inl:95
namespace f4m_141c2ed20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiPosKey_DeleteArray_2()
{
}
}   // namespace f4m_141c2ed20

// @f4 0x141c2ed20
// NiPosKey::FillDerivedVals   niposkey.inl:69
namespace f4m_141c2ed30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiPosKey_FillDerivedVals_2()
{
}
}   // namespace f4m_141c2ed30

// @f4 0x142af1330
// `dynamic initializer for 'NiPosKey::ms_fSampleDelta''   niposkey.cpp:25
namespace f4m_142af1340 {
extern int32_t NiPosKey_ms_iSampleSize;
extern float DAT_142c48d60;
extern float NiPosKey_ms_fSampleDelta;

// Stores the constant at 0x142c48d60 divided by the count at 0x14384ab00.
void init_ms_fSampleDelta()
{
    NiPosKey_ms_fSampleDelta = DAT_142c48d60 / static_cast<float>(NiPosKey_ms_iSampleSize);
}
}   // namespace f4m_142af1340

// @f4 0x142af1350
// `dynamic initializer for 'NiPosKey::ms_kDefault''   niposkey.cpp:26
namespace f4m_142af1360 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float NiPosKey_ms_kDefault;
extern float DAT_145c0b894;
extern float DAT_145c0b898;

void init_ms_kDefault()
{
    NiPosKey_ms_kDefault = NiPoint3_ZERO;
    DAT_145c0b894 = DAT_145c08da4;
    DAT_145c0b898 = DAT_145c08da8;
}
}   // namespace f4m_142af1360

// @f4 0x142af1390
// `dynamic initializer for 'theNiPosKeyautoloader''   niposkey.cpp:21
namespace f4m_142af13a0 {
extern uint32_t NiPosKeyautoloaderresult;
uint32_t NiPosKey_RegisterLoader();

void init_theNiPosKeyautoloader()
{
    NiPosKeyautoloaderresult = NiPosKey_RegisterLoader();
}
}   // namespace f4m_142af13a0
