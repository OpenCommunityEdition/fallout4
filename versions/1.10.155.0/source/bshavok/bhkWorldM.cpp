#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141db5040
// hkMath::quadFabs   hkssemathfuncs.inl:691
namespace f4m_141db5050 {
// Returns the vector with the sign bit of every 32-bit lane cleared.
__m128i hkMath_quadFabs(const __m128i* value)
{
    return _mm_srli_epi32(_mm_slli_epi32(*value, 1), 1);
}
}   // namespace f4m_141db5050

// @f4 0x141db5060
// bhkWorldM::bhkWorldM   bhkworldm.cpp:18
namespace f4m_141db5070 {
// src: PC_PDB_2019 0x141db5070 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hknpWorldCinfo;

class bhkWorld
{
public:
    bhkWorld(hknpWorldCinfo const&);
    virtual ~bhkWorld();
    uint8_t pad08[0x178];
};

struct hkVector4f
{
    hkVector4f(__m128 aunk00) : unk00(aunk00) {}

    __m128 unk00;   // 00
};

struct hkVector4f_190
{
    hkVector4f_190(__m128 aunk00) : unk00(aunk00) {}

    __m128 unk00;   // 00
};

struct hkVector4f_1A0
{
    hkVector4f_1A0(__m128 aunk00) : unk00(aunk00) {}

    __m128 unk00;   // 00
};

class bhkWorldM : public bhkWorld
{
public:
    bhkWorldM(hknpWorldCinfo const&, hkVector4f const&, hkVector4f const&);

    hkVector4f WorldTotalSize;   // 180 hkVector4f
    hkVector4f_190 BorderSize;   // 190 hkVector4f
    hkVector4f_1A0 BroadPhaseSize;   // 1A0 hkVector4f
};

bhkWorldM::bhkWorldM(hknpWorldCinfo const& arInfo, hkVector4f const& arWorldSize, hkVector4f const& arBorderSize)
    : bhkWorld(arInfo), WorldTotalSize(*(const __m128*)((const uint8_t*)&arWorldSize + 0x0)), BorderSize(*(const __m128*)((const uint8_t*)&arBorderSize + 0x0)), BroadPhaseSize(*(const __m128*)((const uint8_t*)&arInfo + 0x90))
{
}
}   // namespace f4m_141db5070

// @f4 0x141db52b0
// bhkWorldM::`scalar deleting destructor'
namespace f4m_141db52c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e433c8[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* bhkWorld_dtor(Object*, int);

void* bhkWorldM_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e433c8;
    bhkWorld_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141db52c0

// @f4 0x141db5310
// bhkWorldM::GetRTTI   bhkworldm.h:32
namespace f4m_141db5320 {
struct NiRTTI;
extern const NiRTTI bhkWorldM_ms_RTTI;

class bhkWorldM {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* bhkWorldM::GetRTTI() const
{
    return &bhkWorldM_ms_RTTI;
}
}   // namespace f4m_141db5320

// @f4 0x142af83c0
// `dynamic initializer for 'bhkWorldM::ms_RTTI''   bhkworldm.cpp:12
namespace f4m_142af83d0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration bhkWorldM_ms_RTTI;
extern TypeInfo bhkWorld_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkWorldM type by name.  src: STRING "bhkWorldM"
void init_ms_RTTI()
{
    NiRTTI_ctor(&bhkWorldM_ms_RTTI, "bhkWorldM", &bhkWorld_ms_RTTI);
}
}   // namespace f4m_142af83d0

// @f4 0x142af83e0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142af83f0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142af83f0

// @f4 0x142af8400
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142af8410 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_146544294;
extern float DAT_146544298;

void bhkConvert_init_vBS2HkScaleSC()
{
    const float component = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = component;
    DAT_146544294 = component;
    DAT_146544298 = component;
}
}   // namespace f4m_142af8410
