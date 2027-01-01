#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <float.h>
#include <intrin.h>

// @f4 0x141e16160
// bhkCharacterStateSwimming::bhkCharacterStateSwimming   bhkcharacterstateswimming.cpp:21
namespace f4m_141e16170 {
struct Object
{
	void** pVtable;
	unsigned int u8;
};
extern void* DAT_142e9a748[];

Object* bhkCharacterStateSwimming_ctor(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = DAT_142e9a748;
	return apThis;
}
}   // namespace f4m_141e16170

// @f4 0x141e16180
// bhkCharacterStateSwimming::getType   bhkcharacterstateswimming.cpp:26
namespace f4m_141e16190 {
class bhkCharacterStateSwimming;

unsigned int bhkCharacterStateSwimming_getType(const bhkCharacterStateSwimming*)
{
    return 0x5u;
}
}   // namespace f4m_141e16190

// @f4 0x141e16500
// bhkCharacterStateSwimming::`scalar deleting destructor'
namespace f4m_141e16510 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI bhkCharacterStateSwimming; REASONED destroys the object and conditionally releases its storage.
void* DeletebhkCharacterStateSwimming(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 16 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141e16510

// @f4 0x142b14980
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142b14990 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142b14990

// @f4 0x142b149a0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142b149b0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1465772a4;
extern float DAT_1465772a8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1465772a4 = fBS2HkScaleSC_f;
	DAT_1465772a8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142b149b0
