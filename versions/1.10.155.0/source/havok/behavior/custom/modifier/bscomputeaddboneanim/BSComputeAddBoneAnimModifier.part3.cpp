#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x141f62a30
// BSComputeAddBoneAnimModifier::BSComputeAddBoneAnimModifier   bscomputeaddboneanimmodifier.cpp:31
namespace f4m_141f62a40 {
struct Object;

struct Object
{
    void* __restrict m0;
    char pad8[40];
    __int64 m30;
    int8_t pad38[0x18];
    unsigned char m50;
    bool pad51[0x7u];
    int16_t m58;
    uint8_t pad5a[0x6];
    __m128 m60;
    __m128 m70;
    __m128 m80;
    void* m90;
};

extern __m128 DAT_142c66aa0;
extern __m128 DAT_142de1f50;
extern unsigned char DAT_142ea4198[];
void hkbNode_ctor(void*, int) throw();
void* BSComputeAddBoneAnimModifier_ctor(Object* __restrict apArg1)
{
    hkbNode_ctor(apArg1, 0x68);
    apArg1->m50 = 1;
    (&apArg1->m0)[0] = DAT_142ea4198;
    apArg1->m58 = 0xffffu;
    (&apArg1->m60)[0] = _mm_setzero_ps();
    (&apArg1->m70)[0] = DAT_142de1f50;
    (&apArg1->m80)[0] = DAT_142c66aa0;
    apArg1->m30 |= 1;
    apArg1->m90 = 0;
    return apArg1;
}
}   // namespace f4m_141f62a40

// @f4 0x141f62aa0
// BSComputeAddBoneAnimModifier::BSComputeAddBoneAnimModifier   bscomputeaddboneanimmodifier.cpp:39
namespace f4m_141f62ab0 {
// src: RTTI (??_7BSComputeAddBoneAnimModifier@@6B@ at DAT_142ea4198, the vtable installed here).
extern const void* const DAT_142ea4198;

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

// BSComputeAddBoneAnimModifier: the modifier with nothing of its own touched here.
struct ComputeAddBoneAnimModifier_141f62ab0 : HavokModifierBase
{
	ComputeAddBoneAnimModifier_141f62ab0* BSComputeAddBoneAnimModifier_ctor_2(HavokFinishLoadingFlag a_flag);
};

// The finish-loading constructor: builds the base, sets this class's flag bits, installs this class's vtable and, when
// finishing, writes the node type.
ComputeAddBoneAnimModifier_141f62ab0* ComputeAddBoneAnimModifier_141f62ab0::BSComputeAddBoneAnimModifier_ctor_2(HavokFinishLoadingFlag a_flag)
{
	hkbNode_ctor_2(this, a_flag);
	m_flags |= 1;
	m_vtable = &DAT_142ea4198;
	if (a_flag.m_finishing)
		m_type = 0x68;
	return this;
}
}   // namespace f4m_141f62ab0

// @f4 0x141f632c0
// BSComputeAddBoneAnimModifier::`scalar deleting destructor'
namespace f4m_141f632d0 {
void hkbNode_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSComputeAddBoneAnimModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSComputeAddBoneAnimModifier(void* object, uint32_t flags) {
    hkbNode_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 160 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f632d0
