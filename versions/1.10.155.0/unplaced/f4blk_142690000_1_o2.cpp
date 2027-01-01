#include "f4_common.h"
#include <algorithm>
#include <cstring>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <vector>
#include <stdint.h>
#include <xutility>


// 1.10.163: 0x142691140
namespace f4m_142691140 {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern char DAT_1430383c0[];
extern void FUN_142577820(int32_t level, const char* tag, const char* msg);

struct DynFixedString_142691140 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x3e8];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x3e7);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void FUN_14259b0e0(DynFixedString_142691140* self, size_t needed);

void DynFixedString_142691140::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            FUN_14259b0e0(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace f4m_142691140

// 1.10.163: 0x1426916c0
namespace f4m_1426916c0 {
struct Inner_1426916c0 {
    char pad00[0x268];
    char member[1];  // 268
};
struct Object_1426916c0 {
    char pad00[0x22648];
    Inner_1426916c0* inner;  // 22648
};
void* FUN_14267f480(Object_1426916c0* object);

// The member at +0x268 of the inner object, or FUN_14267f480's answer when there is none.
void* FUN_1426916c0(Object_1426916c0* object)
{
    Inner_1426916c0* inner = object->inner;
    if (inner) {
        return inner->member;
    }
    return FUN_14267f480(object);
}
}   // namespace f4m_1426916c0

// 1.10.163: 0x1426916e0
namespace f4m_1426916e0 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_1426916e0(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_1426916e0

// 1.10.163: 0x142691700
namespace f4m_142691700 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_142691700(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_142691700

// 1.10.163: 0x142691710
namespace f4m_142691710 {
struct Range_142691710 {
    size_t start;  // 00
    size_t count;  // 08
};

// The last index of the range, or its start when it is empty.
size_t FUN_142691710(const Range_142691710* range)
{
    size_t start = range->start;
    if (range->count) {
        start = start - 1 + range->count;
    }
    return start;
}
}   // namespace f4m_142691710

// 1.10.163: 0x142691730
namespace f4m_142691730 {
class Class_142691730
{
public:
    void *FUN_142691730(void);

    void *unk00;
    void *ptr08;
};

static_assert(offsetof(Class_142691730, ptr08) == 8, "");

// Getters for the object's second field: the leaf at 0x142691730 loads the
// pointer at offset 8 and returns it.
void *Class_142691730::FUN_142691730(void)
{
    return this->ptr08;
}
}   // namespace f4m_142691730

// 1.10.163: 0x142691740
namespace f4m_142691740 {
void *FUN_142691740(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  void *nested = *reinterpret_cast<void *const *>(bytes + 0x22648);
  return *reinterpret_cast<void *const *>(static_cast<char *>(nested) + 8);
}
}   // namespace f4m_142691740

// 1.10.163: 0x142691750
namespace f4m_142691750 {
// Stand-in for the object whose field at +0x08 is handed back.
struct RefTarget {
    void* unk00;    // +0x00
    void* ptr08;    // +0x08
};

void* FUN_142691750(RefTarget* self)
{
    return self->ptr08;
}
}   // namespace f4m_142691750

// 1.10.163: 0x142691760
namespace f4m_142691760 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_142691760(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142691760

// 1.10.163: 0x142691770
namespace f4m_142691770 {
struct Object_142691770
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_142691770(const Object_142691770* object)
{
    return object->value;
}
}   // namespace f4m_142691770

// 1.10.163: 0x142691780
namespace f4m_142691780 {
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

void* FUN_142691780(UnkObject* self) {
    return &self->unk40;
}
}   // namespace f4m_142691780

// 1.10.163: 0x142691790
namespace f4m_142691790 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_142691790(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_142691790

// 1.10.163: 0x1426917a0
namespace f4m_1426917a0 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_1426917a0() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_1426917a0() const
{
    return current - start != 0;
}
}   // namespace f4m_1426917a0

// 1.10.163: 0x1426917b0
namespace f4m_1426917b0 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void FUN_1426917b0(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace f4m_1426917b0

// 1.10.163: 0x1426917d0
namespace f4m_1426917d0 {
// name: vtable bnet::VCCS::Catalog::ListItemsRequest slot 6

void FUN_14260caf0(void* list);

// src: reasoned name (clears a list on the manager and hands it to the reset routine)
void ListItemsRequest_ResetResponse(void* manager)
{
    char* owner = *(char**)((char*)manager + 0x22648);
    if (*(void**)(owner + 0x260) != 0)
        return;
    char* list = owner + 0x258;
    *(void**)(list + 8) = 0;
    *(uint8_t*)(list + 0x10) = 0;
    FUN_14260caf0(list);
}
}   // namespace f4m_1426917d0

// 1.10.163: 0x142691800
namespace f4m_142691800 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void FUN_142691800(UnkObject* self, void* value) {
    self->unk38 = value;
}
}   // namespace f4m_142691800

// 1.10.163: 0x142691810
namespace f4m_142691810 {
uint64_t FUN_14268d910(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t FUN_142691810(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x22648);
    *reinterpret_cast<uint64_t*>(value1 + 0x38) = arg3;
    FUN_14268d910(arg2, arg1 + 0x22648, arg3, arg4, 0);
    return arg2;
}
}   // namespace f4m_142691810

// 1.10.163: 0x142691850
namespace f4m_142691850 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142691850(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142691850

// 1.10.163: 0x1426919b0
namespace f4m_1426919b0 {
void FUN_1426919b0(void *object, void *value) {
  char *bytes = static_cast<char *>(object);
  *reinterpret_cast<void **>(bytes + 0x22660) = value;
}
}   // namespace f4m_1426919b0

// 1.10.163: 0x1426919c0
namespace f4m_1426919c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_1425fc200(void*);

void FUN_1426919c0(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m40);
}
}   // namespace f4m_1426919c0

// 1.10.163: 0x1426919d0
namespace f4m_1426919d0 {
struct Obj {
    char m_pad[1];
};
void* FUN_1426919d0(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x4f8; }
}   // namespace f4m_1426919d0

// 1.10.163: 0x1426919e0
namespace f4m_1426919e0 {
struct Obj {
    char m_pad[1];
};
void* FUN_1426919e0(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x198; }
}   // namespace f4m_1426919e0

// 1.10.163: 0x1426919f0
namespace f4m_1426919f0 {
struct Obj {
    char m_pad[1];
};
void* FUN_1426919f0(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x298; }
}   // namespace f4m_1426919f0

// 1.10.163: 0x142691a00
namespace f4m_142691a00 {
struct Obj {
    char m_pad[1];
};
void* FUN_142691a00(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x710; }
}   // namespace f4m_142691a00

// 1.10.163: 0x142691c70
namespace f4m_142691c70 {
// bnet::VCCS::Catalog::Item storage, 19416 bytes per element.  // src: PDB 1.10.155
struct CatalogItem
{
    unsigned char bytes[19416];
};

// std::vector<CatalogItem, StdAllocator<CatalogItem>>  // src: PDB 1.10.155
struct CatalogVector
{
    CatalogItem* first;
    CatalogItem* last;
    CatalogItem* endOfStorage;
};

// Grow the vector's capacity by 50%, or to the requested count, whichever is
// larger.  std::vector<CatalogItem>::_Grow_to  // src: PDB 1.10.155
size_t FUN_142691c70(CatalogVector* vec, size_t requested)
{
    size_t capacity = (size_t)(vec->endOfStorage - vec->first);
    const size_t maxCapacity = (size_t)-1 / sizeof(CatalogItem);
    capacity = maxCapacity - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < requested)
        capacity = requested;
    return capacity;
}
}   // namespace f4m_142691c70

// 1.10.163: 0x142691cd0
namespace f4m_142691cd0 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_142691cd0(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_142691cd0

// 1.10.163: 0x142691cf0
namespace f4m_142691cf0 {
// Does nothing (an empty override or callback).
void FUN_142691cf0()
{
}
}   // namespace f4m_142691cf0

// 1.10.163: 0x142691e90
namespace f4m_142691e90 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_142691e90 {
    uint64_t raw[0x4bd8 / 8];
};

struct Vec_142691e90 {
    Elem_142691e90* first;
    Elem_142691e90* last;
    Elem_142691e90* end;

    void FUN_142691e90();
};

void FUN_14268c030(Elem_142691e90* p);

// src: reasoned name (destroy and free element range)
void Vec_142691e90::FUN_142691e90() {
    Elem_142691e90* p = first;
    if (p) {
        for (Elem_142691e90* q = last; p != q; ++p) {
            if (p) {
                FUN_14268c030(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_142691e90
