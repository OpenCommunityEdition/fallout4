#include "f4_common.h"


// 1.10.163: 0x14261d280
namespace f4m_14261d280 {
// src: reasoned name
struct Part {
    char unknown000[1];
};

struct Object {
    char unknown000[0x2f0];
    Part part;

    uint64_t FUN_14261d280();
};

int FUN_142699350(Part* part);

// The flag mask when the part reports set.
uint64_t Object::FUN_14261d280()
{
    return FUN_142699350(&part) ? 0x15000000000000ULL : 0;
}
}   // namespace f4m_14261d280

// 1.10.163: 0x14261d2f0
namespace f4m_14261d2f0 {
// A node whose link field sits at offset 0x28.
struct LinkedNodeA {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Returns the node's link field.
void* FUN_14261d2f0(LinkedNodeA* self)
{
    return self->unk28;
}
}   // namespace f4m_14261d2f0

// 1.10.163: 0x14261d300
namespace f4m_14261d300 {
// A node whose link field sits at offset 0x28.
struct LinkedNodeB {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Returns the node's link field.
void* FUN_14261d300(LinkedNodeB* self)
{
    return self->unk28;
}
}   // namespace f4m_14261d300

// 1.10.163: 0x14261d310
namespace f4m_14261d310 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void* FUN_14261d310(UnkObject* self) {
    return &self->unk40;
}
}   // namespace f4m_14261d310

// 1.10.163: 0x14261d320
namespace f4m_14261d320 {
void* FUN_14261d320(void* value)
{
    return value;
}
}   // namespace f4m_14261d320

// 1.10.163: 0x14261d330
namespace f4m_14261d330 {
// src: reasoned name

extern unsigned char DAT_1430520a0[];

void* FUN_14261d330()
{
    return DAT_1430520a0;
}
}   // namespace f4m_14261d330

// 1.10.163: 0x14261d340
namespace f4m_14261d340 {
extern "C" {
    void FUN_1425ddfd0(void*);
    void FUN_1425ddfe0(void*);
    size_t FUN_14261c8a0(void*, void*, size_t);
    void FUN_14261ce40(void*);
    void FUN_14261dfa0(void*);
    void FUN_14261e1c0(void*);
}

namespace bnet {

struct LockObj {
    char pad00[0x10];
    char cs[0x28];
};

struct AutoLock {
    LockObj* lock;
    AutoLock(LockObj* l) : lock(l) {
        if (lock) {
            FUN_1425ddfd0(lock->cs);
        }
    }
    ~AutoLock() {
        if (lock) {
            FUN_1425ddfe0(lock->cs);
        }
    }
};

struct IDownloader {
    virtual uint64_t Slot0(void* dst, size_t size) = 0;
};

struct DownloadFlowBase {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void f20(uint64_t);
    char pad008[0x198];
};

struct DownloadFlow : public DownloadFlowBase, public IDownloader {
    char pad1a8[0xe8];
    void* m_dst;
    size_t m_requested;
    size_t m_copied;
    char pad2a8[0x18];
    uint32_t m_state;
    char pad2c4[0x123c];
    void** m_handlePtr;
    char pad1508[0x18];
    size_t m_totalSize;
    char pad1528[0x100400];
    size_t m_offset;
    LockObj* m_lock;
    virtual uint64_t Slot0(void* dst, size_t size);
};

// src: RTTI (bnet::DownloadFlow, IDownloader virtual slot 0)
uint64_t DownloadFlow::Slot0(void* dst, size_t size) {
    if ((m_state & 0xFFFFFFFD) != 0) {
        uint64_t err = 0x17000000000002ULL;
        f20(err);
        return err;
    }
    DownloadFlow* self = static_cast<DownloadFlow*>(static_cast<DownloadFlowBase*>(this));
    {
        AutoLock guard(self->m_lock);
        if (self->m_handlePtr) {
            *self->m_handlePtr = 0;
            self->m_handlePtr = 0;
        }
    }
    m_dst = dst;
    m_requested = size;
    size_t copied = FUN_14261c8a0(self, dst, size);
    m_copied = copied;
    if (copied != size && m_state != 2) {
        m_state = 1;
        FUN_14261ce40(self);
        return 0;
    }
    if ((self->m_totalSize - self->m_offset) == 0 && m_state == 2) {
        FUN_14261e1c0(self);
    }
    FUN_14261dfa0(self);
    return 0;
}

}
}   // namespace f4m_14261d340

// 1.10.163: 0x14261d4c0
namespace f4m_14261d4c0 {
namespace bnet {

// The object reached through DownloadFlow's transfer field.  src: reasoned name
struct DownloadProgress {
    uint64_t field_0;
    uint64_t total;
};

// bnet::DownloadFlow, virtual function slot 1.  src: RTTI (??_7DownloadFlow@bnet@@6B@)
struct DownloadFlow {
    uint64_t field_000;
    uint64_t field_008;
    uint64_t field_010;
    uint64_t field_018;
    uint64_t field_020;
    uint64_t field_028;
    uint64_t field_030;
    uint64_t field_038;
    uint64_t field_040;
    uint64_t field_048;
    uint64_t field_050;
    uint64_t field_058;
    uint64_t field_060;
    uint64_t field_068;
    uint64_t field_070;
    uint64_t field_078;
    uint64_t field_080;
    uint64_t field_088;
    uint64_t field_090;
    uint64_t field_098;
    uint64_t field_0a0;
    uint64_t field_0a8;
    uint64_t field_0b0;
    uint64_t field_0b8;
    uint64_t field_0c0;
    uint64_t field_0c8;
    uint64_t field_0d0;
    uint64_t field_0d8;
    uint64_t field_0e0;
    uint64_t field_0e8;
    uint64_t field_0f0;
    uint64_t field_0f8;
    uint64_t field_100;
    uint64_t field_108;
    uint64_t field_110;
    uint64_t field_118;
    uint64_t field_120;
    uint64_t field_128;
    uint64_t field_130;
    uint64_t field_138;
    uint64_t field_140;
    uint32_t state;
    uint32_t field_14c;
    DownloadProgress* progress;
    uint64_t field_158;
    uint64_t field_160;

    float GetProgress();
};

float DownloadFlow::GetProgress() {
    if (state - 2u > 1u) {
        DownloadProgress* p = progress;
        if (!p)
            return 0.0f;

        uint64_t total = p->total;
        if (!total)
            return 1.0f;

        uint64_t done = field_128 - field_160 + total;
        float ratio = (float)done / (float)total;
        if (ratio > 0.95f)
            return 0.95f;
        return ratio;
    }
    return 1.0f;
}

}  // namespace bnet
}   // namespace f4m_14261d4c0

// 1.10.163: 0x14261d550
namespace f4m_14261d550 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_14261d550(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_14261d550

// 1.10.163: 0x14261d560
namespace f4m_14261d560 {
void* FUN_14261d560(void* value)
{
    return value;
}
}   // namespace f4m_14261d560

// 1.10.163: 0x14261d570
namespace f4m_14261d570 {
// Returns its argument unchanged.
void* FUN_14261d570(void* object)
{
    return object;
}
}   // namespace f4m_14261d570

// 1.10.163: 0x14261d580
namespace f4m_14261d580 {
void* FUN_14261d580(void* value)
{
    return value;
}
}   // namespace f4m_14261d580

// 1.10.163: 0x14261d590
namespace f4m_14261d590 {
void* FUN_14261d590(void* value)
{
    return value;
}
}   // namespace f4m_14261d590

// 1.10.163: 0x14261d5a0
namespace f4m_14261d5a0 {
void* FUN_14261d5a0(void* value)
{
    return value;
}
}   // namespace f4m_14261d5a0

// 1.10.163: 0x14261d5b0
namespace f4m_14261d5b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_14261d5b0(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_14261d5b0

// 1.10.163: 0x14261d5c0
namespace f4m_14261d5c0 {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x10];
    Item* first;
    char unknown018[0x8];
    Item* other;
    char unknown028[0x8];
    Item storage;

    Item* FUN_14261d5c0();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::FUN_14261d5c0()
{
    return other != first ? first : &storage;
}
}   // namespace f4m_14261d5c0

// 1.10.163: 0x14261d5d0
namespace f4m_14261d5d0 {
struct Object_14261d5d0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_14261d5d0(const Object_14261d5d0* object)
{
    return object->value;
}
}   // namespace f4m_14261d5d0

// 1.10.163: 0x14261d5e0
namespace f4m_14261d5e0 {
// Answers the block's secondary link.
void* FUN_14261d5e0(void** block)
{
    return block[1];
}
}   // namespace f4m_14261d5e0

// 1.10.163: 0x14261d5f0
namespace f4m_14261d5f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_14261d5f0(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_14261d5f0

// 1.10.163: 0x14261d600
namespace f4m_14261d600 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_14261d600(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_14261d600

// 1.10.163: 0x14261d610
namespace f4m_14261d610 {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x90];
    Item* first;
    char unknown098[0x8];
    Item* other;
    char unknown0a8[0x8];
    Item storage;

    Item* FUN_14261d610();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::FUN_14261d610()
{
    return other != first ? first : &storage;
}
}   // namespace f4m_14261d610

// 1.10.163: 0x14261d630
namespace f4m_14261d630 {
extern "C" {
    bool FUN_14261d630(void* param_rcx);
}

struct InnerStruct {
    uint8_t unk00[0x1a8];
    uint64_t field_1a8;
};

struct OuterStruct {
    uint8_t unk00[0x14a8];
    uint64_t field_14a8;
};

extern "C" bool FUN_14261d630(void* param_rcx) {
    OuterStruct* self = (OuterStruct*)param_rcx;
    InnerStruct* inner = *(InnerStruct**)(self->unk00 + 0x2c8);
    uint64_t rdx = inner->field_1a8;
    rdx -= 1;

    bool result = (self->field_14a8 == rdx);
    return result;
}
}   // namespace f4m_14261d630

// 1.10.163: 0x14261d650
namespace f4m_14261d650 {
// Reasoned: whether the read position (0x1520) has caught up with the write position (0x101928).
struct FUN_14261d650_Queue
{
    bool FUN_14261d650() const;

    uint8_t  unk000000[0x1520];
    volatile uint64_t readPosition; // 0x1520, advanced by the consumer thread
    uint8_t  unk001528[0x100400];
    uint64_t writePosition; // 0x101928
};

bool FUN_14261d650_Queue::FUN_14261d650() const
{
    return readPosition == writePosition ? true : false;
}
}   // namespace f4m_14261d650

// 1.10.163: 0x14261d670
namespace f4m_14261d670 {
// Always true (a trivial override).
bool FUN_14261d670()
{
    return true;
}
}   // namespace f4m_14261d670

// 1.10.163: 0x14261d680
namespace f4m_14261d680 {
class TESForm {
public:
    bool FUN_14261d680();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_14261d680()
{
    return vtable != unk08;
}
}   // namespace f4m_14261d680

// 1.10.163: 0x14261d690
namespace f4m_14261d690 {
class TESForm {
public:
    bool FUN_14261d690();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_14261d690()
{
    return vtable != unk08;
}
}   // namespace f4m_14261d690

// 1.10.163: 0x14261d6a0
namespace f4m_14261d6a0 {
class TESForm {
public:
    bool FUN_14261d6a0();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_14261d6a0()
{
    return vtable != unk08;
}
}   // namespace f4m_14261d6a0
