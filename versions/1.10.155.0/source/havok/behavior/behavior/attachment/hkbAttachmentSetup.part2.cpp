#include "f4_common.h"
#include <new>
#include <atomic>

// @f4 0x141fc8720
// hkbAttachmentSetup::hkbAttachmentSetup   hkbattachmentsetup.cpp:21
namespace f4m_141fc8730 {
extern "C" void* DAT_142e48b20;

struct hkbAttachmentSetup_141fc8730 {
    void* vtable;
    uint32_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint8_t unk2c;
};

extern "C" hkbAttachmentSetup_141fc8730* hkbAttachmentSetup_ctor(hkbAttachmentSetup_141fc8730* self)
{
    self->vtable = &DAT_142e48b20;
    self->unk08 = 0xffff0001;
    self->unk10 = 0;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x18) = 0x3e99999aULL;
    self->unk20 = 0;
    self->unk24 = 0x3f800000;
    self->unk28 = 0x43340000;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk2c = 0;
    return self;
}
}   // namespace f4m_141fc8730

// @f4 0x141fc8760
// hkbAttachmentSetup::hkbAttachmentSetup   hkbattachmentsetup.cpp:26
namespace f4m_141fc8770 {
struct Object;
struct Arg1;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Object k10;
};

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x10];
	Member10_Arg1 k10;
};

extern void* DAT_142e48b20[];
void hkString_memCpy(void*, void*, unsigned int);

Object* hkbAttachmentSetup_ctor_2(Object* apThis, Arg1* apArg1)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = DAT_142e48b20;
	hkString_memCpy(&apThis->k10, &apArg1->k10, 0x1d);
	return apThis;
}
}   // namespace f4m_141fc8770
