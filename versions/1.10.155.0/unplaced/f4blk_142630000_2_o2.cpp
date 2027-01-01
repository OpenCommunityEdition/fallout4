#include "f4_common.h"
#include <new>
#include <type_traits>
#include <utility>
#include <memory>
#include <cstdint>
#include <vector>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <xutility>


// 1.10.163: 0x142632500
namespace f4m_142632500 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem_142632500 { uint64_t v[2]; };

struct DynArray_142632500;
extern void FUN_142630670(DynArray_142632500* self, size_t count);
extern void FUN_142630710(DynArray_142632500* self, size_t count);

static inline void Construct_142632500(Elem_142632500* dst, const Elem_142632500& src) { new (dst) Elem_142632500(src); }

struct DynArray_142632500 {
    Elem_142632500* m_first;
    Elem_142632500* m_last;
    Elem_142632500* m_end;
    size_t m_inlineSize;
    Elem_142632500 m_inlineBuf[1];

    // src: reasoned name (migrate inline POD buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_142632500::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xfffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142630670(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem_142632500& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                FUN_142630710(this, 1);
            }
            Construct_142632500(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                FUN_142630710(this, 1);
            }
            Construct_142632500(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace f4m_142632500

// 1.10.163: 0x142632600
namespace f4m_142632600 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_142632600();
};

void* DataContainer::FUN_142632600()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_142632600

// 1.10.163: 0x142632620
namespace f4m_142632620 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_142632620(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_142632620

// 1.10.163: 0x142632640
namespace f4m_142632640 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_142632640(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_142632640

// 1.10.163: 0x142632650
namespace f4m_142632650 {
// Answers the block's secondary link.
void* FUN_142632650(void** block)
{
    return block[1];
}
}   // namespace f4m_142632650

// 1.10.163: 0x142632660
namespace f4m_142632660 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_142632660(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_142632660

// 1.10.163: 0x142632670
namespace f4m_142632670 {
void* FUN_142632670(void* value)
{
    return value;
}
}   // namespace f4m_142632670

// 1.10.163: 0x142632680
namespace f4m_142632680 {
// Returns its argument unchanged.
void* FUN_142632680(void* object)
{
    return object;
}
}   // namespace f4m_142632680

// 1.10.163: 0x142632690
namespace f4m_142632690 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_142632690(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142632690

// 1.10.163: 0x1426326a0
namespace f4m_1426326a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_1426326a0(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1426326a0

// 1.10.163: 0x1426326b0
namespace f4m_1426326b0 {
// Always true (a trivial override).
bool FUN_1426326b0()
{
    return true;
}
}   // namespace f4m_1426326b0

// 1.10.163: 0x1426326c0
namespace f4m_1426326c0 {
// Always true (a trivial override).
bool FUN_1426326c0()
{
    return true;
}
}   // namespace f4m_1426326c0

// 1.10.163: 0x1426326d0
namespace f4m_1426326d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_1426326d0(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_1426326d0

// 1.10.163: 0x1426326e0
namespace f4m_1426326e0 {
class TESForm {
public:
    bool FUN_1426326e0();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_1426326e0()
{
    return vtable != unk08;
}
}   // namespace f4m_1426326e0

// 1.10.163: 0x1426326f0
namespace f4m_1426326f0 {
void FUN_14260caf0(void* apArg1);

void FUN_1426326f0(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_1426326f0

// 1.10.163: 0x142632720
namespace f4m_142632720 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_142632720(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_142632720

// 1.10.163: 0x142632730
namespace f4m_142632730 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_142631400(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_142632730(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_142631400(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_142632730

// 1.10.163: 0x142632770
namespace f4m_142632770 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142632770(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142632770

// 1.10.163: 0x1426328d0
namespace f4m_1426328d0 {
void FUN_1426328d0(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_1426328d0

// 1.10.163: 0x1426328e0
namespace f4m_1426328e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_1426328e0(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_1426328e0

// 1.10.163: 0x1426328f0
namespace f4m_1426328f0 {
struct Entry10
{
	void* pA;
	void* pB;
};

Entry10* FUN_1426328f0(Entry10* apThis, __int64 aiIndex)
{
	return &apThis[aiIndex + 2];
}
}   // namespace f4m_1426328f0

// 1.10.163: 0x142632900
namespace f4m_142632900 {
// Does nothing (an empty override or callback).
void FUN_142632900()
{
}
}   // namespace f4m_142632900

// 1.10.163: 0x142632910
namespace f4m_142632910 {
struct Range
{
    int64_t begin;
    uint8_t unknown008[0x8];
    int64_t end;
};

uint64_t FUN_142632910(const Range* range, uint64_t value)
{
    uint64_t count = (range->end - range->begin) >> 6;
    uint64_t half = count >> 1;
    uint64_t limit = 0x3ffffffffffffffULL - half;
    if (limit < count)
        count = 0;
    else
        count += half;
    if (count < value)
        count = value;
    return count;
}
}   // namespace f4m_142632910

// 1.10.163: 0x142632950
namespace f4m_142632950 {
struct Range { uint64_t lo; uint64_t hi; };
// Tests whether v lies in [lo, hi).
bool FUN_142632950(Range* r, uint64_t v)
{
    return v < r->hi && r->lo <= v;
}
}   // namespace f4m_142632950

// 1.10.163: 0x142632970
namespace f4m_142632970 {
// FUN_142632970: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result_142632970 {
    Result_142632970(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object_142632970 {
    uint64_t unk00;  // 00

    Result_142632970 FUN_142632970(void* a_value);
};

Result_142632970 Object_142632970::FUN_142632970(void* a_value)
{
    return Result_142632970(a_value);
}
}   // namespace f4m_142632970

// 1.10.163: 0x142632980
namespace f4m_142632980 {
// Does nothing (an empty override or callback).
void FUN_142632980()
{
}
}   // namespace f4m_142632980

// 1.10.163: 0x142632c60
namespace f4m_142632c60 {
struct Entry {
    void* object;
    void (*release)(void*);
};

struct IteratorTag {};

struct Iterator : IteratorTag {
    Entry* position;
    Iterator() : position(0) {}
    Iterator(Entry* start) : position(start) {}
};

struct EntryArray {
    Entry* first;
    Entry* last;
    Iterator FUN_142632c60(Iterator from, Iterator to);
};

Entry* FUN_142631630(Entry* from, Entry* to, Entry* dest, IteratorTag tag);
void FUN_142597da0(EntryArray* array, Entry* from, Entry* to);
void FUN_142599b00(EntryArray* array);

// Removes the entries in [from, to) and returns an iterator to the entry now at 'from'.
Iterator EntryArray::FUN_142632c60(Iterator from, Iterator to)
{
    if (from.position == first && to.position == last) {
        FUN_142599b00(this);
        return from;
    }
    if (from.position != to.position) {
        Entry* newLast = FUN_142631630(to.position, last, from.position, from);
        FUN_142597da0(this, newLast, last);
        last = newLast;
        return from;
    }
    return from;
}
}   // namespace f4m_142632c60
