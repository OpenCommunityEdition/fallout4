#include "f4_common.h"
#include <vector>
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <memory>


// 1.10.163: 0x142636160
namespace f4m_142636160 {
extern void (*DAT_1465a34c0)(void* object);

struct ChunkedEntry_142636160 {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
};

struct EntryTable_142636160 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t count;
    ChunkedEntry_142636160 entries[1];
};

void FUN_142636160(EntryTable_142636160* table)
{
    for (uint64_t i = 0; i < table->count; ++i) {
        ChunkedEntry_142636160* entry = &table->entries[i];
        if (entry->unk00 != 0) {
            DAT_1465a34c0(entry->unk00);
            entry->unk00 = 0;
            entry->unk08 = 0;
            entry->unk10 = 0;
        }
    }
}
}   // namespace f4m_142636160

// 1.10.163: 0x1426361d0
namespace f4m_1426361d0 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

}

extern void (*DAT_1465a34c0)(void* ptr);


struct Elem_1426361d0 {
    void* ptr;
    void* last;
    void* end;
    uint8_t post[0x88];
};

struct DynArray_1426361d0;
extern void FUN_142636650(DynArray_1426361d0* self, size_t count);
extern void FUN_142636ab0(DynArray_1426361d0* self, const Elem_1426361d0& val);

struct DynArray_1426361d0 {
    Elem_1426361d0* m_first;
    Elem_1426361d0* m_last;
    Elem_1426361d0* m_end;
    size_t m_inlineSize;
    Elem_1426361d0 m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_1426361d0::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x199999999999999ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142636650(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        FUN_142636ab0(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        if (m_inlineBuf[i].ptr) {
            DAT_1465a34c0(m_inlineBuf[i].ptr);
            m_inlineBuf[i].ptr = 0;
            m_inlineBuf[i].last = 0;
            m_inlineBuf[i].end = 0;
        }
    }
}
}   // namespace f4m_1426361d0

// 1.10.163: 0x1426362b0
namespace f4m_1426362b0 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_1426362b0();
};

void* DataContainer::FUN_1426362b0()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_1426362b0

// 1.10.163: 0x1426362d0
namespace f4m_1426362d0 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_1426362d0(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_1426362d0

// 1.10.163: 0x1426362f0
namespace f4m_1426362f0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_1426362f0(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426362f0

// 1.10.163: 0x142636300
namespace f4m_142636300 {
// Answers the block's secondary link.
void* FUN_142636300(void** block)
{
    return block[1];
}
}   // namespace f4m_142636300

// 1.10.163: 0x142636310
namespace f4m_142636310 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_142636310(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_142636310

// 1.10.163: 0x142636320
namespace f4m_142636320 {
void* FUN_142636320(void* value)
{
    return value;
}
}   // namespace f4m_142636320

// 1.10.163: 0x142636330
namespace f4m_142636330 {
// Returns its argument unchanged.
void* FUN_142636330(void* object)
{
    return object;
}
}   // namespace f4m_142636330

// 1.10.163: 0x142636340
namespace f4m_142636340 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_142636340(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142636340

// 1.10.163: 0x142636350
namespace f4m_142636350 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_142636350(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_142636350

// 1.10.163: 0x142636360
namespace f4m_142636360 {
// Always true (a trivial override).
bool FUN_142636360()
{
    return true;
}
}   // namespace f4m_142636360

// 1.10.163: 0x142636370
namespace f4m_142636370 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_142636370(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_142636370

// 1.10.163: 0x142636380
namespace f4m_142636380 {
class TESForm {
public:
    bool FUN_142636380();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142636380()
{
    return vtable != unk08;
}
}   // namespace f4m_142636380

// 1.10.163: 0x142636390
namespace f4m_142636390 {
void FUN_14260caf0(void* apArg1);

void FUN_142636390(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_142636390

// 1.10.163: 0x1426363c0
namespace f4m_1426363c0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_1426363c0(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_1426363c0

// 1.10.163: 0x1426363d0
namespace f4m_1426363d0 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_142634f60(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_1426363d0(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_142634f60(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_1426363d0

// 1.10.163: 0x142636410
namespace f4m_142636410 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142636410(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142636410

// 1.10.163: 0x142636570
namespace f4m_142636570 {
void FUN_142636570(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_142636570

// 1.10.163: 0x142636580
namespace f4m_142636580 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_142636580(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_142636580

// 1.10.163: 0x142636590
namespace f4m_142636590 {
// Address of entry a_index in a run of 160-byte entries that starts 0x20 bytes into the owner.
void* FUN_142636590(void* a_owner, unsigned __int64 a_index)
{
	return static_cast<char*>(a_owner) + 0x20 + a_index * 160;
}
}   // namespace f4m_142636590

// 1.10.163: 0x1426365a0
namespace f4m_1426365a0 {
// Empty stub: performs no work and returns to the caller.
void __stdcall FUN_1426365a0() {}
}   // namespace f4m_1426365a0

// 1.10.163: 0x1426365b0
namespace f4m_1426365b0 {
// 160-byte element; its fields are not touched here.
struct ReservedElement
{
    uint64_t m_words[20];
};

// src: reasoned name. The caller is the bound ReservedElementVector::Reserve, which grows the storage to
// the size this returns (the std::vector _Grow_to rule: capacity * 1.5, at least count).
class ReservedElementVector
{
public:
    size_t capacity() const { return m_end - m_first; }
    size_t max_size() const { return (size_t)-1 / sizeof(ReservedElement); }

    size_t GrowTo(size_t count) const;

    ReservedElement* m_first;  // 0x00
    ReservedElement* m_last;   // 0x08
    ReservedElement* m_end;    // 0x10
};

size_t ReservedElementVector::GrowTo(size_t count) const
{
    size_t newCapacity = capacity();
    newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
    if (newCapacity < count)
        newCapacity = count;
    return newCapacity;
}
}   // namespace f4m_1426365b0

// 1.10.163: 0x142636610
namespace f4m_142636610 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_142636610(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_142636610

// 1.10.163: 0x142636630
namespace f4m_142636630 {
// An eight-byte result returned through memory.
struct Result_142636630
{
    Result_142636630(void* value) : value(value) {}

    void* value;
};

struct Object_142636630
{
    Result_142636630 FUN_142636630(void* value);
};

// Wraps the value.
Result_142636630 Object_142636630::FUN_142636630(void* value)
{
    return Result_142636630(value);
}
}   // namespace f4m_142636630

// 1.10.163: 0x142636640
namespace f4m_142636640 {
// Does nothing (an empty override or callback).
void FUN_142636640()
{
}
}   // namespace f4m_142636640

// 1.10.163: 0x1426369c0
namespace f4m_1426369c0 {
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
    Iterator FUN_1426369c0(Iterator from, Iterator to);
};

Entry* FUN_142635190(Entry* from, Entry* to, Entry* dest, IteratorTag tag);
void FUN_142597e80(EntryArray* array, Entry* from, Entry* to);
void FUN_142599c20(EntryArray* array);

// Removes the entries in [from, to) and returns an iterator to the entry now at 'from'.
Iterator EntryArray::FUN_1426369c0(Iterator from, Iterator to)
{
    if (from.position == first && to.position == last) {
        FUN_142599c20(this);
        return from;
    }
    if (from.position != to.position) {
        Entry* newLast = FUN_142635190(to.position, last, from.position, from);
        FUN_142597e80(this, newLast, last);
        last = newLast;
        return from;
    }
    return from;
}
}   // namespace f4m_1426369c0
