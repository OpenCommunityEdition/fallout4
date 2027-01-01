#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141e14ab0
// bhkCharacterStateFloating::bhkCharacterStateFloating   bhkcharacterstatefloating.cpp:23
namespace f4m_141e14ac0 {
struct Object
{
	void** pVtable;
	unsigned int u8;
};
extern void* DAT_142e9a108[];

Object* bhkCharacterStateFloating_ctor(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = DAT_142e9a108;
	return apThis;
}
}   // namespace f4m_141e14ac0

// @f4 0x141e14ad0
// bhkCharacterStateFloating::getType   bhkcharacterstatefloating.cpp:26
namespace f4m_141e14ae0 {
class bhkCharacterStateFloating;

unsigned int bhkCharacterStateFloating_getType(const bhkCharacterStateFloating*)
{
    return 0x6u;
}
}   // namespace f4m_141e14ae0

// @f4 0x141e14d30
// bhkCharacterStateFloating::`scalar deleting destructor'
namespace f4m_141e14d40 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI bhkCharacterStateFloating; REASONED destroys the object and conditionally releases its storage.
void* DeletebhkCharacterStateFloating(void* object, uint32_t flags) {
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
}   // namespace f4m_141e14d40

// @f4 0x142b146c0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142b146d0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142b146d0
