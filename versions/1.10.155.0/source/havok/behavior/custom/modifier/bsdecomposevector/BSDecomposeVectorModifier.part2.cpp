#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <stdint.h>
#include <atomic>
#include <xmmintrin.h>

// @f4 0x141f64f90
// BSDecomposeVectorModifier::BSDecomposeVectorModifier   bsdecomposevectormodifier.cpp:22
namespace f4m_141f64fa0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    __int64 m30; // +0x30
    uint8_t pad38[0x18];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    __m128 m60; // +0x60
    void* m70; // +0x70
    void* m78; // +0x78
};


extern unsigned char DAT_142ea4598[];
void hkbNode_ctor(void*, int);

void* BSDecomposeVectorModifier_ctor(Object* apArg1)
{
    hkbNode_ctor(apArg1, 0x69);
    apArg1->m50 = 1;
    apArg1->m0 = DAT_142ea4598;
    (&apArg1->m60)[0] = _mm_setzero_ps();
    apArg1->m70 = 0;
    apArg1->m30 |= 2;
    (&apArg1->m78)[0] = 0;
    return apArg1;
}
}   // namespace f4m_141f64fa0

// @f4 0x141f64fe0
// BSDecomposeVectorModifier::BSDecomposeVectorModifier   bsdecomposevectormodifier.cpp:30
namespace f4m_141f64ff0 {
// src: RTTI (??_7BSDecomposeVectorModifier@@6B@ at DAT_142ea4598, the vtable installed here).
extern const void* const DAT_142ea4598;

// hkbModifier as far as this constructor touches it: vtable, the node flags at 0x30 and the node type byte at 0x43.
struct HavokModifierBase
{
	const void* const* m_vtable;  // 00
	uint64_t m_unk08;             // 08
	uint64_t m_unk10;             // 10
	uint64_t m_unk18;             // 18
	uint32_t m_unk20;             // 20
	uint32_t m_unk24;             // 24
	uint64_t m_unk28;             // 28
	uint64_t m_flags;             // 30
	uint64_t m_unk38;             // 38
	uint8_t m_unk40;              // 40
	uint8_t m_unk41;              // 41
	uint8_t m_unk42;              // 42
	uint8_t m_type;               // 43
};

// hkFinishLoadingFlag: Havok's finish-loading constructor tag (m_finishing is non-zero when an object loaded in place
// is being finished).
struct HavokFinishLoadingFlag
{
	int m_finishing;  // 00
};

// The base constructor taking the finish-loading flag.
void hkbNode_ctor_2(HavokModifierBase* a_modifier, HavokFinishLoadingFlag a_flag);

// BSDecomposeVectorModifier: the modifier with nothing of its own touched here.
struct DecomposeVectorModifier_141f64ff0 : HavokModifierBase
{
	DecomposeVectorModifier_141f64ff0* BSDecomposeVectorModifier_ctor_2(HavokFinishLoadingFlag a_flag);
};

// The finish-loading constructor: builds the base, sets this class's flag bits, installs this class's vtable and, when
// finishing, writes the node type.
DecomposeVectorModifier_141f64ff0* DecomposeVectorModifier_141f64ff0::BSDecomposeVectorModifier_ctor_2(HavokFinishLoadingFlag a_flag)
{
	hkbNode_ctor_2(this, a_flag);
	m_flags |= 2;
	m_vtable = &DAT_142ea4598;
	if (a_flag.m_finishing)
		m_type = 0x69;
	return this;
}
}   // namespace f4m_141f64ff0

// @f4 0x141f65020
// BSDecomposeVectorModifier::cloneNode   bsdecomposevectormodifier.cpp:56
namespace f4m_141f65030 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSDecomposeVectorModifier_ctor_3(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f65030(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x80);
    return mem ? BSDecomposeVectorModifier_ctor_3(mem, arg) : 0;
}
}   // namespace f4m_141f65030

// @f4 0x141f65070
// BSDecomposeVectorModifier::update   bsdecomposevectormodifier.cpp:64
namespace f4m_141f65080 {
// Four floats (a colour or a vector of four).
struct Float4
{
	float m_x;
	float m_y;
	float m_z;
	float m_w;
};

// An object keeping a present and a previous value of four floats.
struct Float4History
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	uint64_t m_unk40;
	uint64_t m_unk48;
	uint64_t m_unk50;
	uint64_t m_unk58;
	Float4 m_current;
	Float4 m_previous;

	void BSDecomposeVectorModifier_update();
};

// Keeps the present value as the previous one.
void Float4History::BSDecomposeVectorModifier_update()
{
	m_previous = m_current;
}
}   // namespace f4m_141f65080

// @f4 0x141f65090
// BSDecomposeVectorModifier::BSDecomposeVectorModifier   bsdecomposevectormodifier.cpp:48
namespace f4m_141f650a0 {
uint64_t hkbNode_ctor_3();

extern unsigned char DAT_142def588[];
extern unsigned char DAT_142ea4598[];

uint64_t BSDecomposeVectorModifier_ctor_3(uint64_t arg1, uint64_t arg2)
{
    hkbNode_ctor_3();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142def588);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg2 + 0x50);
    *reinterpret_cast<uint8_t*>(arg1 + 0x50) = static_cast<uint8_t>(static_cast<uint32_t>(value3));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142ea4598);
    const __m128 value6 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x60));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x60), value6);
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg2 + 0x70);
    *reinterpret_cast<uint32_t*>(arg1 + 0x70) = value8;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(arg2 + 0x74);
    *reinterpret_cast<uint32_t*>(arg1 + 0x74) = value10;
    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(arg2 + 0x78);
    *reinterpret_cast<uint32_t*>(arg1 + 0x78) = value12;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(arg2 + 0x7c);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x30) | 2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x7c) = value14;
    return arg1;
}
}   // namespace f4m_141f650a0

// @f4 0x141f65190
// BSDecomposeVectorModifier::`scalar deleting destructor'
namespace f4m_141f651a0 {
void hkbNode_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSDecomposeVectorModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSDecomposeVectorModifier(void* object, uint32_t flags) {
    hkbNode_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 128 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f651a0
