#include "f4_common.h"
#include <memory>
#include <new>


// 1.10.163: 0x142639050
namespace f4m_142639050 {
extern "C" void FUN_142638a70(void* self);

struct Container_142639050 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t count;
};

extern "C" void FUN_142639050(Container_142639050* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x20;
        do {
            FUN_142638a70(p);
            ++i;
            p += 0x200;
        } while (i < self->count);
    }
}
}   // namespace f4m_142639050

// 1.10.163: 0x1426390a0
namespace f4m_1426390a0 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_1426390a0();
};

void* DataContainer::FUN_1426390a0()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_1426390a0

// 1.10.163: 0x1426390c0
namespace f4m_1426390c0 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_1426390c0(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_1426390c0

// 1.10.163: 0x1426390e0
namespace f4m_1426390e0 {
struct Value_1426390e0;

struct Object_1426390e0
{
    Value_1426390e0* FUN_1426390e0() const;

    uint8_t          unk00000[0x215F0];
    Value_1426390e0* value; // 0x215F0
};

// Returns the value at 0x215F0.
Value_1426390e0* Object_1426390e0::FUN_1426390e0() const
{
    return value;
}
}   // namespace f4m_1426390e0

// 1.10.163: 0x1426390f0
namespace f4m_1426390f0 {
struct StorageView
{
    const void* owner;
    void* data;

    void* FUN_1426390f0() const;
};

void* StorageView::FUN_1426390f0() const
{
    return data;
}
}   // namespace f4m_1426390f0

// 1.10.163: 0x142639100
namespace f4m_142639100 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_142639100(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_142639100

// 1.10.163: 0x142639230
namespace f4m_142639230 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_142639230(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142639230

// 1.10.163: 0x142639240
namespace f4m_142639240 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_142639240(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_142639240

// 1.10.163: 0x142639250
namespace f4m_142639250 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_142639250(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_142639250

// 1.10.163: 0x142639260
namespace f4m_142639260 {
class TESForm {
public:
    bool FUN_142639260();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142639260()
{
    return vtable != unk08;
}
}   // namespace f4m_142639260

// 1.10.163: 0x142639270
namespace f4m_142639270 {
void FUN_14260caf0(void* apArg1);

void FUN_142639270(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_142639270

// 1.10.163: 0x1426392a0
namespace f4m_1426392a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_1426392a0(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_1426392a0

// 1.10.163: 0x1426392f0
namespace f4m_1426392f0 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_1426392f0(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_1426392f0

// 1.10.163: 0x1426394d0
namespace f4m_1426394d0 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_1426394d0 {
    uint64_t raw[0x200 / 8];
};

struct Vec_1426394d0 {
    Elem_1426394d0* first;
    Elem_1426394d0* last;
    Elem_1426394d0* end;

    void FUN_1426394d0();
};

void FUN_142638a70(Elem_1426394d0* p);

// src: reasoned name (destroy and free element range)
void Vec_1426394d0::FUN_1426394d0() {
    Elem_1426394d0* p = first;
    if (p) {
        for (Elem_1426394d0* q = last; p != q; ++p) {
            if (p) {
                FUN_142638a70(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_1426394d0

// 1.10.163: 0x142639540
namespace f4m_142639540 {
struct Block_142639540
{
    char data[0x200];
};

struct BlockRange_1426395c0
{
    void* begin;                // 0x00
    void* end;                  // 0x08
    char pad10[8];
    size_t count;               // 0x18
    Block_142639540 blocks[1];  // 0x20
};

void FUN_142638a70(Block_142639540* block);
void FUN_1426395c0(BlockRange_1426395c0* range);

void FUN_142639540(BlockRange_1426395c0* range)
{
    if (range->begin == range->end)
    {
        for (size_t i = 0; i < range->count; ++i)
            FUN_142638a70(&range->blocks[i]);
    }
    else
    {
        FUN_1426395c0(range);
    }
    range->count = 0;
}
}   // namespace f4m_142639540
