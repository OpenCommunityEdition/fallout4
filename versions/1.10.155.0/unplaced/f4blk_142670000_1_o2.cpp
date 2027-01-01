#include "f4_common.h"
#include <new>
#include <vector>
#include <stdexcept>


// 1.10.163: 0x142671b80
namespace f4m_142671b80 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_142671b80();
};

void* DataContainer::FUN_142671b80()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_142671b80

// 1.10.163: 0x142671ba0
namespace f4m_142671ba0 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_142671ba0(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_142671ba0

// 1.10.163: 0x142671bc0
namespace f4m_142671bc0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_142671bc0(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_142671bc0

// 1.10.163: 0x142671bd0
namespace f4m_142671bd0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_142671bd0(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_142671bd0

// 1.10.163: 0x142671be0
namespace f4m_142671be0 {
// Returns its argument unchanged.
void* FUN_142671be0(void* object)
{
    return object;
}
}   // namespace f4m_142671be0

// 1.10.163: 0x142671bf0
namespace f4m_142671bf0 {
// Returns its argument unchanged.
void* FUN_142671bf0(void* object)
{
    return object;
}
}   // namespace f4m_142671bf0

// 1.10.163: 0x142671c00
namespace f4m_142671c00 {
// Returns its argument unchanged.
void* FUN_142671c00(void* object)
{
    return object;
}
}   // namespace f4m_142671c00

// 1.10.163: 0x142671c10
namespace f4m_142671c10 {
// Returns its argument unchanged.
void* FUN_142671c10(void* object)
{
    return object;
}
}   // namespace f4m_142671c10

// 1.10.163: 0x142671c20
namespace f4m_142671c20 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_142671c20(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142671c20

// 1.10.163: 0x142671c30
namespace f4m_142671c30 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_142671c30(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_142671c30

// 1.10.163: 0x142671c40
namespace f4m_142671c40 {
class TESForm {
public:
    bool FUN_142671c40();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142671c40()
{
    return vtable != unk08;
}
}   // namespace f4m_142671c40

// 1.10.163: 0x142671c50
namespace f4m_142671c50 {
class TESForm {
public:
    bool FUN_142671c50();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142671c50()
{
    return vtable != unk08;
}
}   // namespace f4m_142671c50

// 1.10.163: 0x142671c60
namespace f4m_142671c60 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void FUN_142671c60(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace f4m_142671c60

// 1.10.163: 0x142671c80
namespace f4m_142671c80 {
void FUN_14260caf0(void* apArg1);

void FUN_142671c80(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_142671c80

// 1.10.163: 0x142671cb0
namespace f4m_142671cb0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_142671cb0(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_142671cb0

// 1.10.163: 0x142671cc0
namespace f4m_142671cc0 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_14266fff0(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_142671cc0(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_14266fff0(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_142671cc0

// 1.10.163: 0x142671d00
namespace f4m_142671d00 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142671d00(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142671d00

// 1.10.163: 0x142671e60
namespace f4m_142671e60 {
void FUN_142671e60(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_142671e60

// 1.10.163: 0x142671e70
namespace f4m_142671e70 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_142671e70(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_142671e70

// 1.10.163: 0x142671e80
namespace f4m_142671e80 {
struct Object_142671e80
{
    uint32_t* FUN_142671e80(uint64_t index);

    uint8_t unk00[0x20];
    uint32_t items[1]; // 0x20
};

// The address of the item at the index.
uint32_t* Object_142671e80::FUN_142671e80(uint64_t index)
{
    return &items[index];
}
}   // namespace f4m_142671e80

// 1.10.163: 0x142671e90
namespace f4m_142671e90 {
struct Object_142671e90
{
    uint32_t* FUN_142671e90(uint64_t index);

    uint8_t unk00[0x20];
    uint32_t items[1]; // 0x20
};

// The address of the item at the index.
uint32_t* Object_142671e90::FUN_142671e90(uint64_t index)
{
    return &items[index];
}
}   // namespace f4m_142671e90

// 1.10.163: 0x142671ea0
namespace f4m_142671ea0 {
struct Object_142671ea0
{
    uint32_t* FUN_142671ea0(uint64_t index);

    uint8_t unk00[0x20];
    uint32_t items[1]; // 0x20
};

// The address of the item at the index.
uint32_t* Object_142671ea0::FUN_142671ea0(uint64_t index)
{
    return &items[index];
}
}   // namespace f4m_142671ea0

// 1.10.163: 0x142671eb0
namespace f4m_142671eb0 {
struct Object_142671eb0
{
    uint32_t* FUN_142671eb0(uint64_t index);

    uint8_t unk00[0x20];
    uint32_t items[1]; // 0x20
};

// The address of the item at the index.
uint32_t* Object_142671eb0::FUN_142671eb0(uint64_t index)
{
    return &items[index];
}
}   // namespace f4m_142671eb0

// 1.10.163: 0x142671ec0
namespace f4m_142671ec0 {
// A vector of 32-bit values whose storage comes from an allocation hook held in a global function pointer.
typedef void* (*AllocateHook_14267fa60)(unsigned long long a_size);
extern AllocateHook_14267fa60 DAT_1465a34b8;

struct DwordVector_142671ec0
{
	unsigned int* m_first;
	unsigned int* m_last;
	unsigned int* m_end;

	bool FUN_142671ec0(unsigned long long a_capacity);
};

// Buys fresh storage for a_capacity values (the vector starts empty); false when the capacity is zero.
bool DwordVector_142671ec0::FUN_142671ec0(unsigned long long a_capacity)
{
	m_first = 0;
	m_last = 0;
	m_end = 0;
	if (a_capacity == 0)
		return false;
	if (a_capacity > 0x3fffffffffffffffULL)
		std::_Xlength_error("vector<T> too long");
	m_first = static_cast<unsigned int*>(DAT_1465a34b8(a_capacity * sizeof(unsigned int)));
	m_last = m_first;
	m_end = m_first + a_capacity;
	return true;
}
}   // namespace f4m_142671ec0

// 1.10.163: 0x142671f90
namespace f4m_142671f90 {
size_t FUN_142671f90(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 1304);
    const size_t maxSize = 0x3241f693a1c451ULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace f4m_142671f90

// 1.10.163: 0x142671ff0
namespace f4m_142671ff0 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_142671ff0(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_142671ff0
