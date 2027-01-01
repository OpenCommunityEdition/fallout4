#include "f4_common.h"
#include <intrin.h>

// @f4 0x141f67b00
// BSGetTimeStepModifier::BSGetTimeStepModifier   bsgettimestepmodifier.cpp:26
namespace f4m_141f67b10 {
// src: RTTI (??_7BSGetTimeStepModifier@@6B@ at DAT_142ea4de8, the vtable installed here).
extern const void* const DAT_142ea4de8;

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

// BSGetTimeStepModifier: the modifier with nothing of its own touched here.
struct GetTimeStepModifier_141f67b10 : HavokModifierBase
{
	GetTimeStepModifier_141f67b10* BSGetTimeStepModifier_ctor_2(HavokFinishLoadingFlag a_flag);
};

// The finish-loading constructor: builds the base, sets this class's flag bits, installs this class's vtable and, when
// finishing, writes the node type.
GetTimeStepModifier_141f67b10* GetTimeStepModifier_141f67b10::BSGetTimeStepModifier_ctor_2(HavokFinishLoadingFlag a_flag)
{
	hkbNode_ctor_2(this, a_flag);
	m_flags |= 2;
	m_vtable = &DAT_142ea4de8;
	if (a_flag.m_finishing)
		m_type = 0x6f;
	return this;
}
}   // namespace f4m_141f67b10

// @f4 0x141f67ba0
// BSGetTimeStepModifier::BSGetTimeStepModifier   bsgettimestepmodifier.cpp:40
namespace f4m_141f67bb0 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 u30;
	char pad38[0x18];
	unsigned char u50;
	char pad51[0x7];
	unsigned int u58;
};

struct Arg1
{
	char pad00[0x50];
	unsigned char u50;
	char pad51[0x7];
	unsigned int u58;
};

extern void* DAT_142def588[];
extern void* DAT_142ea4de8[];
void hkbNode_ctor_3();

Object* BSGetTimeStepModifier_ctor_3(Object* apThis, Arg1* apArg1)
{
	hkbNode_ctor_3();
	apThis->pVtable = DAT_142def588;
	apThis->u50 = (unsigned char)apArg1->u50;
	apThis->pVtable = DAT_142ea4de8;
	unsigned int v0 = apArg1->u58;
	apThis->u30 = apThis->u30 | 2;
	apThis->u58 = v0;
	return apThis;
}
}   // namespace f4m_141f67bb0

// @f4 0x141f67c80
// BSGetTimeStepModifier::`scalar deleting destructor'
namespace f4m_141f67c90 {
void hkbNode_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSGetTimeStepModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSGetTimeStepModifier(void* object, uint32_t flags) {
    hkbNode_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 96 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f67c90
