#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "havok_base.h"

// @f4 0x141f68aa0
// BSIsActiveModifier::BSIsActiveModifier   bsisactivemodifier.cpp:32
namespace f4m_141f68ab0 {
struct BSIsActiveModifier;

struct BSIsActiveModifier
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    __int64 m30; // +0x30
    uint8_t pad38[0x18];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    void* m58; // +0x58
    uint8_t m60;
    uint8_t m60_hi; // +0x60
    BSIsActiveModifier();
};

extern unsigned char DAT_142ea5198[];
void hkbNode_ctor(void*, int);

BSIsActiveModifier::BSIsActiveModifier()
{
    hkbNode_ctor(this, 0x71);
    this->m50 = 1;
    (&this->m0)[0] = DAT_142ea5198;
    (&this->m58)[0] = 0;
    this->m60 = 0x0; this->m60_hi = 0x0;
    (&this->m30)[0] |= 2;
}
}   // namespace f4m_141f68ab0

// @f4 0x141f68af0
// BSIsActiveModifier::BSIsActiveModifier   bsisactivemodifier.cpp:40
namespace f4m_141f68b00 {
// src: RTTI (??_7BSIsActiveModifier@@6B@ at DAT_142ea5198, the vtable installed here).
extern const void* const DAT_142ea5198;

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

// BSIsActiveModifier: the modifier with nothing of its own touched here.
struct IsActiveModifier_141f68b00 : HavokModifierBase
{
	IsActiveModifier_141f68b00* BSIsActiveModifier_ctor(HavokFinishLoadingFlag a_flag);
};

// The finish-loading constructor: builds the base, sets this class's flag bits, installs this class's vtable and, when
// finishing, writes the node type.
IsActiveModifier_141f68b00* IsActiveModifier_141f68b00::BSIsActiveModifier_ctor(HavokFinishLoadingFlag a_flag)
{
	hkbNode_ctor_2(this, a_flag);
	m_flags |= 2;
	m_vtable = &DAT_142ea5198;
	if (a_flag.m_finishing)
		m_type = 0x71;
	return this;
}
}   // namespace f4m_141f68b00

// @f4 0x141f68d70
// BSIsActiveModifier::`scalar deleting destructor'
namespace f4m_141f68d80 {
void hkbNode_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSIsActiveModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSIsActiveModifier(void* object, uint32_t flags) {
    hkbNode_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 104 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f68d80
