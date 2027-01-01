#include "f4_common.h"
#include <vector>
#include <new>


// 1.10.163: 0x1426286a0
namespace f4m_1426286a0 {
struct LargeObject
{
    uint8_t pad00[0x22648];
    void* unk22648;
};

void* FUN_14267f480();

void* FUN_1426286a0(LargeObject* obj)
{
    if (obj->unk22648 != 0)
        return (char*)obj->unk22648 + 0x248;
    return FUN_14267f480();
}
}   // namespace f4m_1426286a0

// 1.10.163: 0x1426286c0
namespace f4m_1426286c0 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_1426286c0(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_1426286c0

// 1.10.163: 0x1426286e0
namespace f4m_1426286e0 {
struct Obj {
    char m_pad_0x0[0x22668];
    void* m_value;
};

void* FUN_1426286e0(Obj* self) { return self->m_value; }
}   // namespace f4m_1426286e0

// 1.10.163: 0x1426286f0
namespace f4m_1426286f0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_1426286f0(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426286f0

// 1.10.163: 0x142628700
namespace f4m_142628700 {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint64_t SubtractQwordFieldsAt22670And22668(const uint64_t* fields) {
    return fields[17614] - fields[17613];
}
}   // namespace f4m_142628700

// 1.10.163: 0x142628710
namespace f4m_142628710 {
// Answers the block's secondary link.
void* FUN_142628710(void** block)
{
    return block[1];
}
}   // namespace f4m_142628710

// 1.10.163: 0x142628720
namespace f4m_142628720 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_142628720(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_142628720

// 1.10.163: 0x142628730
namespace f4m_142628730 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_142628730(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142628730

// 1.10.163: 0x142628740
namespace f4m_142628740 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* FUN_142628740(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_142628740

// 1.10.163: 0x142628750
namespace f4m_142628750 {
// Always true (a trivial override).
bool FUN_142628750()
{
    return true;
}
}   // namespace f4m_142628750

// 1.10.163: 0x142628760
namespace f4m_142628760 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_142628760(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_142628760

// 1.10.163: 0x142628770
namespace f4m_142628770 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_142628770() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_142628770() const
{
    return current - start != 0;
}
}   // namespace f4m_142628770

// 1.10.163: 0x142628780
namespace f4m_142628780 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void FUN_142628780(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace f4m_142628780

// 1.10.163: 0x1426287a0
namespace f4m_1426287a0 {
uint64_t FUN_14259b740(void* source);
uint64_t FUN_1426287e0(void* object, void* source, uint64_t count);

uint64_t FUN_1426287a0(void* object, void* source)
{
    uint64_t count = FUN_14259b740(source);
    return FUN_1426287e0(object, source, count + 1);
}
}   // namespace f4m_1426287a0

// 1.10.163: 0x142628980
namespace f4m_142628980 {
struct SubObject
{
    uint8_t unknown000[8];
    uint64_t unknown238;
    uint8_t unknown240;
};

struct Object
{
    uint8_t unknown000[0x238];
    SubObject sub;
};

struct Root
{
    uint8_t unknown000[0x22648];
    Object* unknown22648;
};

void FUN_14260caf0(SubObject* sub);

void FUN_142628980(Root* root)
{
    Object* object = root->unknown22648;
    if (object->sub.unknown238 != 0)
        return;
    SubObject* sub = &object->sub;
    sub->unknown238 = 0;
    sub->unknown240 = 0;
    FUN_14260caf0(sub);
}
}   // namespace f4m_142628980

// 1.10.163: 0x1426289b0
namespace f4m_1426289b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void FUN_1426289b0(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_1426289b0

// 1.10.163: 0x142628a00
namespace f4m_142628a00 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142628a00(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142628a00
