#include "f4_common.h"
#include <new>
#include <stdexcept>
#include <vector>
#include <memory>


// 1.10.163: 0x142630130
namespace f4m_142630130 {
// src: reasoned name unknown; kept as the placeholder.

struct Elem142630130
{
	uint64_t unk00;
	uint64_t unk08;
};

// Layout of a std::vector<Elem142630130>: first, last, end of storage.
struct Vec142630130
{
	Elem142630130* first;   // 00
	Elem142630130* last;    // 08
	Elem142630130* end;     // 10

	inline void push_back(const Elem142630130& item);
};

void FUN_142630670(Vec142630130* vec, uint64_t count);   // reallocates to exactly count elements
void FUN_142630710(Vec142630130* vec, uint64_t count);   // grows so that count more elements fit

inline void Construct142630130(Elem142630130* where, const Elem142630130& item)
{
	::new ((void*)where) Elem142630130(item);
}

inline void Vec142630130::push_back(const Elem142630130& item)
{
	if (&item < last && first <= &item)
	{
		ptrdiff_t idx = &item - first;
		if (last == end)
			FUN_142630710(this, 1);
		Construct142630130(last, first[idx]);
		++last;
	}
	else
	{
		if (last == end)
			FUN_142630710(this, 1);
		Construct142630130(last, item);
		++last;
	}
}

// A vector followed by a counted inline array; copies the inline items into the vector.
struct Holder142630130
{
	Vec142630130 items;              // 00
	uint64_t count;                  // 18
	Elem142630130 inlineItems[1];    // 20

	void FUN_142630130(uint64_t reserveCount);
};

void Holder142630130::FUN_142630130(uint64_t reserveCount)
{
	if ((uint64_t)(items.end - items.first) < reserveCount)
	{
		if (reserveCount > 0x0fffffffffffffffull)
			std::_Xlength_error("vector<T> too long");
		FUN_142630670(&items, reserveCount);
	}
	for (uint64_t i = 0; i < count; ++i)
		items.push_back(inlineItems[i]);
}
}   // namespace f4m_142630130

// 1.10.163: 0x1426302c0
namespace f4m_1426302c0 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_1426302c0();
};

void* DataContainer::FUN_1426302c0()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_1426302c0

// 1.10.163: 0x1426302e0
namespace f4m_1426302e0 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_1426302e0(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_1426302e0

// 1.10.163: 0x142630300
namespace f4m_142630300 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_142630300(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_142630300

// 1.10.163: 0x142630310
namespace f4m_142630310 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_142630310(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_142630310

// 1.10.163: 0x142630320
namespace f4m_142630320 {
// Returns its argument unchanged.
void* FUN_142630320(void* object)
{
    return object;
}
}   // namespace f4m_142630320

// 1.10.163: 0x142630330
namespace f4m_142630330 {
void* FUN_142630330(void* value)
{
    return value;
}
}   // namespace f4m_142630330

// 1.10.163: 0x142630340
namespace f4m_142630340 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_142630340(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142630340

// 1.10.163: 0x142630350
namespace f4m_142630350 {
// Stand-in for the owner class until include/ defines it.
struct Owner_142630350 {
    int value;
};

// Returns the object's value field.
int FUN_142630350(Owner_142630350* self) { return self->value; }
}   // namespace f4m_142630350

// 1.10.163: 0x142630360
namespace f4m_142630360 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_142630360(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_142630360

// 1.10.163: 0x142630370
namespace f4m_142630370 {
// Always true (a trivial override).
bool FUN_142630370()
{
    return true;
}
}   // namespace f4m_142630370

// 1.10.163: 0x142630380
namespace f4m_142630380 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_142630380(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_142630380

// 1.10.163: 0x142630390
namespace f4m_142630390 {
class TESForm {
public:
    bool FUN_142630390();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142630390()
{
    return vtable != unk08;
}
}   // namespace f4m_142630390

// 1.10.163: 0x1426303a0
namespace f4m_1426303a0 {
struct Object_1426303a0
{
    void FUN_1426303a0(void* first, void* second);

    void* first; // 0x00
    void* second; // 0x08
};

// Sets both values.
void Object_1426303a0::FUN_1426303a0(void* first, void* second)
{
    this->first = first;
    this->second = second;
}
}   // namespace f4m_1426303a0

// 1.10.163: 0x1426303b0
namespace f4m_1426303b0 {
void FUN_14260caf0(void* apArg1);

void FUN_1426303b0(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_1426303b0

// 1.10.163: 0x1426303e0
namespace f4m_1426303e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_1426303e0(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_1426303e0

// 1.10.163: 0x1426303f0
namespace f4m_1426303f0 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_14262f1a0(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_1426303f0(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_14262f1a0(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_1426303f0

// 1.10.163: 0x142630430
namespace f4m_142630430 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142630430(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142630430

// 1.10.163: 0x142630590
namespace f4m_142630590 {
void FUN_142630590(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_142630590

// 1.10.163: 0x1426305a0
namespace f4m_1426305a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_1426305a0(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_1426305a0

// 1.10.163: 0x1426305b0
namespace f4m_1426305b0 {
struct Entry10
{
	void* pA;
	void* pB;
};

Entry10* FUN_1426305b0(Entry10* apThis, __int64 aiIndex)
{
	return &apThis[aiIndex + 2];
}
}   // namespace f4m_1426305b0

// 1.10.163: 0x1426305c0
namespace f4m_1426305c0 {
// Does nothing (an empty override or callback).
void FUN_1426305c0()
{
}
}   // namespace f4m_1426305c0

// 1.10.163: 0x1426305d0
namespace f4m_1426305d0 {
// Does nothing (an empty override or callback).
void FUN_1426305d0()
{
}
}   // namespace f4m_1426305d0

// 1.10.163: 0x1426305e0
namespace f4m_1426305e0 {
void* FUN_1426305e0(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_1426305e0

// 1.10.163: 0x1426305f0
namespace f4m_1426305f0 {
struct Cls_1425f64e0 {
    uint8_t unk00[0x10];
    uint8_t* end;
};

extern "C" uint64_t FUN_1426305f0(Cls_1425f64e0* self, uint64_t requested)
{
    int64_t count = self->end - *reinterpret_cast<uint8_t**>(self);
    count >>= 4;
    uint64_t r8 = static_cast<uint64_t>(count);
    uint64_t half = r8 >> 1;
    uint64_t max = 0xfffffffffffffffULL - half;
    if (max < r8) {
        r8 = 0;
    } else {
        r8 += half;
    }
    if (r8 < requested) {
        r8 = requested;
    }
    return r8;
}
}   // namespace f4m_1426305f0

// 1.10.163: 0x142630630
namespace f4m_142630630 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_142630630(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_142630630

// 1.10.163: 0x142630650
namespace f4m_142630650 {
// FUN_142630650: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result_142630650 {
    Result_142630650(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object_142630650 {
    uint64_t unk00;  // 00

    Result_142630650 FUN_142630650(void* a_value);
};

Result_142630650 Object_142630650::FUN_142630650(void* a_value)
{
    return Result_142630650(a_value);
}
}   // namespace f4m_142630650

// 1.10.163: 0x142630660
namespace f4m_142630660 {
// Does nothing (an empty override or callback).
void FUN_142630660()
{
}
}   // namespace f4m_142630660

// 1.10.163: 0x142630950
namespace f4m_142630950 {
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
    Iterator FUN_142630950(Iterator from, Iterator to);
};

Entry* FUN_14262f2b0(Entry* from, Entry* to, Entry* dest, IteratorTag tag);
void FUN_142597e10(EntryArray* array, Entry* from, Entry* to);
void FUN_142599b90(EntryArray* array);

// Removes the entries in [from, to) and returns an iterator to the entry now at 'from'.
Iterator EntryArray::FUN_142630950(Iterator from, Iterator to)
{
    if (from.position == first && to.position == last) {
        FUN_142599b90(this);
        return from;
    }
    if (from.position != to.position) {
        Entry* newLast = FUN_14262f2b0(to.position, last, from.position, from);
        FUN_142597e10(this, newLast, last);
        last = newLast;
        return from;
    }
    return from;
}
}   // namespace f4m_142630950
