#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141e15570
// bhkCharacterStateJumping::bhkCharacterStateJumping   bhkcharacterstatejumping.cpp:18
namespace f4m_141e15580 {
struct Object
{
	void** pVtable;
	unsigned int u8;
};
extern void* DAT_142e9a408[];

Object* bhkCharacterStateJumping_ctor(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = DAT_142e9a408;
	return apThis;
}
}   // namespace f4m_141e15580

// @f4 0x141e15590
// bhkCharacterStateJumping::getType   bhkcharacterstatejumping.cpp:26
namespace f4m_141e155a0 {
class bhkCharacterStateJumping;

unsigned int bhkCharacterStateJumping_getType(const bhkCharacterStateJumping*)
{
    return 0x1u;
}
}   // namespace f4m_141e155a0

// @f4 0x141e157a0
// bhkCharacterStateJumping::`scalar deleting destructor'
namespace f4m_141e157b0 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI bhkCharacterStateJumping; REASONED destroys the object and conditionally releases its storage.
void* DeletebhkCharacterStateJumping(void* object, uint32_t flags) {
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
}   // namespace f4m_141e157b0

// @f4 0x142b147a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142b147b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142b147b0

// @f4 0x142b147c0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142b147d0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_146577264;
extern float DAT_146577268;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_146577264 = fBS2HkScaleSC_f;
	DAT_146577268 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142b147d0
