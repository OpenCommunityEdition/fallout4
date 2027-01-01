#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141e14dc0
// hkMath::quadReciprocalSquareRoot   hkssemathfuncs.inl:104
namespace f4m_141e14dd0 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_141e14dd0

// @f4 0x141e14df0
// bhkCharacterStateInAir::bhkCharacterStateInAir   bhkcharacterstateinair.cpp:34
namespace f4m_141e14e00 {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
};
extern void* DAT_142e9a278[];

Object* bhkCharacterStateInAir_ctor(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->u10 = 0x44fa0000;
	apThis->pVtable = DAT_142e9a278;
	return apThis;
}
}   // namespace f4m_141e14e00

// @f4 0x141e14e20
// bhkCharacterStateInAir::getType   bhkcharacterstateinair.cpp:43
namespace f4m_141e14e30 {
class bhkCharacterStateInAir;

unsigned int bhkCharacterStateInAir_getType(const bhkCharacterStateInAir*)
{
    return 0x2u;
}
}   // namespace f4m_141e14e30

// @f4 0x141e15410
// bhkCharacterStateInAir::`scalar deleting destructor'
namespace f4m_141e15420 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI bhkCharacterStateInAir; REASONED destroys the object and conditionally releases its storage.
void* DeletebhkCharacterStateInAir(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 24 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141e15420

// @f4 0x142b146e0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142b146f0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142b146f0

// @f4 0x142b14770
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142b14780 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_146577244;
extern float DAT_146577248;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_146577244 = fBS2HkScaleSC_f;
	DAT_146577248 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142b14780

// @f4 0x142c00910
// `anonymous namespace'::`dynamic atexit destructor for 'fInAirFallingCharGravityMult''
namespace f4m_142c00920 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143863688;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fInAirFallingCharGravityMult:Havok" (the key of the setting at DAT_143863688)
void DestroyINISetting_fInAirFallingCharGravityMult_Havok()
{
	DAT_143863688 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143863688));
	Setting_dtor(&DAT_143863688);
}
}   // namespace f4m_142c00920
