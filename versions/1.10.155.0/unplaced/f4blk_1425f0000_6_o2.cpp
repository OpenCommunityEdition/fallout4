#include "f4_common.h"
#include <stdexcept>
#include <intrin.h>
#include <windows.h>
#include <vector>
#include <memory>


// 1.10.163: 0x1425f6050
namespace f4m_1425f6050 {
// A vector of pointers whose storage comes from an allocation hook held in a global function pointer.
typedef void* (*AllocateHook_1425f6050)(unsigned long long a_size);
extern AllocateHook_1425f6050 DAT_1465a34b8;

struct PointerVector_1425f6050
{
	void** m_first;
	void** m_last;
	void** m_end;

	bool FUN_1425f6050(unsigned long long a_capacity);
};

// Buys fresh storage for a_capacity pointers (the vector starts empty); false when the capacity is zero.
bool PointerVector_1425f6050::FUN_1425f6050(unsigned long long a_capacity)
{
	m_first = 0;
	m_last = 0;
	m_end = 0;
	if (a_capacity == 0)
		return false;
	if (a_capacity > 0x1fffffffffffffffULL)
		std::_Xlength_error("vector<T> too long");
	m_first = static_cast<void**>(DAT_1465a34b8(a_capacity * sizeof(void*)));
	m_last = m_first;
	m_end = m_first + a_capacity;
	return true;
}
}   // namespace f4m_1425f6050

// 1.10.163: 0x1425f60f0
namespace f4m_1425f60f0 {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
    long weakCount;
};

struct RefHolder
{
    uint8_t unknown000[8];
    RefCounted* object;
};

void FUN_1425f60f0(RefHolder* holder)
{
    RefCounted* object = holder->object;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            object->unknown000();
            if (_InterlockedDecrement(&object->weakCount) == 0)
                object->unknown008();
        }
    }
}
}   // namespace f4m_1425f60f0

// 1.10.163: 0x1425f6130
namespace f4m_1425f6130 {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
    long weakCount;
};

struct RefHolder
{
    uint8_t unknown000[8];
    RefCounted* object;
};

void FUN_1425f6130(RefHolder* holder)
{
    RefCounted* object = holder->object;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            object->unknown000();
            if (_InterlockedDecrement(&object->weakCount) == 0)
                object->unknown008();
        }
    }
}
}   // namespace f4m_1425f6130

// 1.10.163: 0x1425f6190
namespace f4m_1425f6190 {
// An object destroyed through virtual 0x10.
class FUN_1425f6190_Object
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Destroy(int32_t flags); // 0x10
};

// Reasoned: destroys the object (flag 1), if there is one.
void FUN_1425f6190(FUN_1425f6190_Object* object)
{
    if (object)
        object->Destroy(1);
}
}   // namespace f4m_1425f6190

// 1.10.163: 0x1425f61b0
namespace f4m_1425f61b0 {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(bool flag);
};

extern void (*DAT_1465a34c0)(Object* object);

void FUN_1425f61b0(Object* object)
{
    if (object)
        object->unknown010(false);
    DAT_1465a34c0(object);
}
}   // namespace f4m_1425f61b0

// 1.10.163: 0x1425f61e0
namespace f4m_1425f61e0 {
// FUN_1425f61e0: virtual function slot 1 of
// ?$_Ref_count_del_alloc@PEAUHINSTANCE__@@U?$MemoryDeleter@PEAUHINSTANCE__@@@_impl@bnet@@V?$StdAllocator@X@34@@std
// src: RTTI (owner symbol).  Destroys the held object when the control block is non-null,
// then frees the control block through the global deallocator.

struct RefCountDelVTable {
    void* reserved0;
    void* reserved1;
    void (*destroy)(void* object, int flags);
};

struct RefCountDelBlock {
    RefCountDelVTable* vtable;
};

extern "C" void (*DAT_1465a34c0)(void* block);

void FUN_1425f61e0(RefCountDelBlock* self) {
    if (self) {
        self->vtable->destroy(self, 0);
    }
    DAT_1465a34c0(self);
}
}   // namespace f4m_1425f61e0

// 1.10.163: 0x1425f6210
namespace f4m_1425f6210 {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(bool flag);
};

extern void (*DAT_1465a34c0)(Object* object);

void FUN_1425f6210(Object* object)
{
    if (object)
        object->unknown010(false);
    DAT_1465a34c0(object);
}
}   // namespace f4m_1425f6210

// 1.10.163: 0x1425f6240
namespace f4m_1425f6240 {
void FreeDefaultAlignedAllocation(void* a_memory);

// An object owning an aligned allocation at +0x10.
struct AlignedOwner_1425f6240
{
	void* unk00;
	void* unk08;
	void* m_memory;  // 10

	void FUN_1425f6240();
};

// Frees the allocation.
void AlignedOwner_1425f6240::FUN_1425f6240()
{
	FreeDefaultAlignedAllocation(m_memory);
}
}   // namespace f4m_1425f6240

// 1.10.163: 0x1425f6250
namespace f4m_1425f6250 {
struct FUN_1425f6250_Base
{
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void* DAT_1465a34c0;

extern "C" void FUN_1425f6250(FUN_1425f6250_Base* rcx)
{
    void* unk10_val = rcx->unk10;

    if (unk10_val != nullptr)
    {
        void* target_func_ptr = DAT_1465a34c0;
        ((void (*)(void*))target_func_ptr)(unk10_val);
    }
}
}   // namespace f4m_1425f6250

// 1.10.163: 0x1425f6270
namespace f4m_1425f6270 {
struct FUN_1425f6250_Base
{
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void* DAT_1465a34c0;

extern "C" void FUN_1425f6270(FUN_1425f6250_Base* rcx)
{
    void* unk10_val = rcx->unk10;

    if (unk10_val != nullptr)
    {
        void* target_func_ptr = DAT_1465a34c0;
        ((void (*)(void*))target_func_ptr)(unk10_val);
    }
}
}   // namespace f4m_1425f6270

// 1.10.163: 0x1425f6290
namespace f4m_1425f6290 {
struct ModuleData
{
    HMODULE module;
};

struct Object
{
    uint8_t unknown000[0x10];
    ModuleData* library;
};

extern void (*DAT_1465a34c0)(ModuleData*);

void FUN_1425f6290(Object* object)
{
    ModuleData* library = object->library;
    if (library != NULL)
    {
        FreeLibrary(library->module);
        DAT_1465a34c0(library);
    }
}
}   // namespace f4m_1425f6290

// 1.10.163: 0x1425f62c0
namespace f4m_1425f62c0 {
struct CallbackEntry
{
    void *context;
    void (*handler)(void *);
};

// src: reasoned name - invokes and then clears each stored callback in a range of entries
void FUN_1425f62c0(void *owner, CallbackEntry *first, CallbackEntry *last)
{
    if (first == last)
        return;

    for (CallbackEntry *entry = first; entry != last; ++entry) {
        if (entry != 0) {
            if (entry->handler != 0) {
                void *context = entry->context;
                entry->handler(context);
            }
            entry->context = 0;
        }
    }
}
}   // namespace f4m_1425f62c0

// 1.10.163: 0x1425f6390
namespace f4m_1425f6390 {
extern "C" void* DAT_1438b64a0;
extern "C" bool (__fastcall* DAT_142c17ea0)(const void*, const void*);

extern "C" void* FUN_1425f6390(void* self, const void* typeInfo)
{
    if (DAT_142c17ea0(typeInfo, &DAT_1438b64a0)) {
        return reinterpret_cast<uint8_t*>(self) + 0x18;
    }
    return nullptr;
}
}   // namespace f4m_1425f6390

// 1.10.163: 0x1425f63d0
namespace f4m_1425f63d0 {
extern "C" void* DAT_1438b6450;
extern "C" bool (__fastcall* DAT_142c17ea0)(void* self, const void* other);

extern "C" void* FUN_1425f63d0(void* self, void* typeInfo)
{
    if ((*DAT_142c17ea0)(typeInfo, &DAT_1438b6450)) {
        return reinterpret_cast<uint8_t*>(self) + 0x18;
    }
    return nullptr;
}
}   // namespace f4m_1425f63d0

// 1.10.163: 0x1425f6410
namespace f4m_1425f6410 {
struct Object
{
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

extern unsigned char DAT_1438b6410[];
extern bool (*DAT_142c17ea0)(const void*, const void*);

void* FUN_1425f6410(Object* object, const void* type)
{
    if (DAT_142c17ea0(type, DAT_1438b6410))
        return &object->unknown018;
    return nullptr;
}
}   // namespace f4m_1425f6410

// 1.10.163: 0x1425f6450
namespace f4m_1425f6450 {
// Returns zero.
int FUN_1425f6450() { return 0; }
}   // namespace f4m_1425f6450

// 1.10.163: 0x1425f6460
namespace f4m_1425f6460 {
struct Record_1425f6460
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_1425f6460(const Record_1425f6460* record)
{
    return record->unk08;
}
}   // namespace f4m_1425f6460

// 1.10.163: 0x1425f6470
namespace f4m_1425f6470 {
void* FUN_1425f6470(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_1425f6470

// 1.10.163: 0x1425f6480
namespace f4m_1425f6480 {
// Returns its second argument unchanged.
void* FUN_1425f6480(void* object, void* value)
{
    return value;
}
}   // namespace f4m_1425f6480

// 1.10.163: 0x1425f6490
namespace f4m_1425f6490 {
void* FUN_1425f6490(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_1425f6490

// 1.10.163: 0x1425f64a0
namespace f4m_1425f64a0 {
struct PointerVector {
    __forceinline size_t capacity() const {
        return end - first;
    }
    __forceinline size_t max_size() const {
        return 0x1fffffffffffffffULL;
    }
    size_t FUN_1425f64a0(size_t count) const;

    void** first;
    void** last;
    void** end;
};

// std::vector::_Grow_to.
size_t PointerVector::FUN_1425f64a0(size_t count) const {
    size_t newCapacity = capacity();
    newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
    if (newCapacity < count) {
        newCapacity = count;
    }
    return newCapacity;
}
}   // namespace f4m_1425f64a0

// 1.10.163: 0x1425f64e0
namespace f4m_1425f64e0 {
struct Cls_1425f64e0 {
    uint8_t unk00[0x10];
    uint8_t* end;
};

extern "C" uint64_t FUN_1425f64e0(Cls_1425f64e0* self, uint64_t requested)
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
}   // namespace f4m_1425f64e0

// 1.10.163: 0x1425f6520
namespace f4m_1425f6520 {
size_t FUN_1425f6520(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 280);
    const size_t maxSize = 0xea0ea0ea0ea0eaULL;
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
}   // namespace f4m_1425f6520

// 1.10.163: 0x1425f6580
namespace f4m_1425f6580 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct PointerVector {
    __forceinline size_t capacity() const {
        return end - first;
    }
    __forceinline size_t max_size() const {
        return 0x1fffffffffffffffULL;
    }
    size_t FUN_1425f6580(size_t count) const;

    void** first;
    void** last;
    void** end;
};

// std::vector::_Grow_to.
size_t PointerVector::FUN_1425f6580(size_t count) const {
    size_t newCapacity = capacity();
    newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
    if (newCapacity < count) {
        newCapacity = count;
    }
    return newCapacity;
}
}   // namespace f4m_1425f6580

// 1.10.163: 0x1425f65c0
namespace f4m_1425f65c0 {
// Object with an intrusive reference count at 0x08.
struct CountedObject
{
    void* vtable;
    long refCount;  // 0x08

    void FUN_1425f65c0();
};

// Takes a reference.
void CountedObject::FUN_1425f65c0()
{
    _InterlockedIncrement(&refCount);
}
}   // namespace f4m_1425f65c0

// 1.10.163: 0x1425f65d0
namespace f4m_1425f65d0 {
// The reference-counted object.  src: reasoned name
struct Self
{
    char pad000[0x08];
    volatile long m_i8;  // 0x08
};

// Atomically exchanges when equal.  src: reasoned name
extern "C" long _InterlockedCompareExchange(volatile long* aValue, long aExchange, long aComparand);

// Increments the count if it is non-zero.
// src: reasoned name
bool FUN_1425f65d0(Self* self)
{
    for (;;)
    {
        unsigned int old = (unsigned int)self->m_i8;
        if (old == 0)
            return false;

        unsigned int next = old + 1;
        if ((unsigned int)_InterlockedCompareExchange(&self->m_i8, (long)next, (long)old) == old)
            return true;
    }
}
}   // namespace f4m_1425f65d0

// 1.10.163: 0x1425f6600
namespace f4m_1425f6600 {
// FUN_1425f6600: interlocked increment of the counter at offset 0xc.
// src: reasoned â€” lock inc [rcx+0xc] is an atomic counter bump.
struct Self1425f6600 {
    void* f00;
    int   f08;
    volatile long counter;
};

void FUN_1425f6600(Self1425f6600* self) {
    _InterlockedIncrement(&self->counter);
}
}   // namespace f4m_1425f6600

// 1.10.163: 0x1425f6610
namespace f4m_1425f6610 {
struct Range_1425f6610
{
    double first;                   // 0x00
    double second;                  // 0x08

    void FUN_1425f6610(double a, double b);
};

void Range_1425f6610::FUN_1425f6610(double a, double b)
{
    first = a;
    second = b;
}
}   // namespace f4m_1425f6610

// 1.10.163: 0x1425f6620
namespace f4m_1425f6620 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1425f6620 {
    int value;
};

// Stores the incoming value into the object's field.
void FUN_1425f6620(Owner_1425f6620* self, int value) { self->value = value; }
}   // namespace f4m_1425f6620

// 1.10.163: 0x1425f6630
namespace f4m_1425f6630 {
struct Range_1425f6630 {
    uintptr_t begin;
    uintptr_t end;
};

bool FUN_1425f6630(Range_1425f6630* range, uintptr_t address) {
    if (address < range->end && range->begin <= address)
        return true;
    return false;
}
}   // namespace f4m_1425f6630

// 1.10.163: 0x1425f6650
namespace f4m_1425f6650 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1425f6650(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1425f6650

// 1.10.163: 0x1425f6670
namespace f4m_1425f6670 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1425f6670(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1425f6670

// 1.10.163: 0x1425f6690
namespace f4m_1425f6690 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1425f6690(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1425f6690

// 1.10.163: 0x1425f66b0
namespace f4m_1425f66b0 {
struct Holder_1425f66b0
{
    void* value;
};

Holder_1425f66b0* FUN_1425f66b0(void* unused, Holder_1425f66b0* out, void* value)
{
    out->value = value;
    return out;
}
}   // namespace f4m_1425f66b0

// 1.10.163: 0x1425f66c0
namespace f4m_1425f66c0 {
// FUN_1425f66c0: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result_1425f66c0 {
    Result_1425f66c0(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object_1425f66c0 {
    uint64_t unk00;  // 00

    Result_1425f66c0 FUN_1425f66c0(void* a_value);
};

Result_1425f66c0 Object_1425f66c0::FUN_1425f66c0(void* a_value)
{
    return Result_1425f66c0(a_value);
}
}   // namespace f4m_1425f66c0

// 1.10.163: 0x1425f66d0
namespace f4m_1425f66d0 {
// Does nothing (an empty override or callback).
void FUN_1425f66d0()
{
}
}   // namespace f4m_1425f66d0

// 1.10.163: 0x1425f66e0
namespace f4m_1425f66e0 {
// Does nothing (an empty override or callback).
void FUN_1425f66e0()
{
}
}   // namespace f4m_1425f66e0

// 1.10.163: 0x1425f66f0
namespace f4m_1425f66f0 {
// Does nothing (an empty override or callback).
void FUN_1425f66f0()
{
}
}   // namespace f4m_1425f66f0

// 1.10.163: 0x1425f6700
namespace f4m_1425f6700 {
// Does nothing (an empty override or callback).
void FUN_1425f6700()
{
}
}   // namespace f4m_1425f6700

// 1.10.163: 0x1425f6c50
namespace f4m_1425f6c50 {
struct RefCounted_1425f6c50 {
    void** vtable;
    volatile long refCount;
    volatile long refCount2;
};

struct Holder_1425f6c50 {
    void* ptr;
    RefCounted_1425f6c50* ref;
};

extern "C" void FUN_1425f6c50(Holder_1425f6c50* self, void* a, RefCounted_1425f6c50* b)
{
    RefCounted_1425f6c50* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (*VFunc)(void*);
            reinterpret_cast<VFunc>(ref->vtable[0])(ref);
            if (_InterlockedDecrement(&ref->refCount2) == 0) {
                reinterpret_cast<VFunc>(ref->vtable[1])(ref);
            }
        }
    }
    self->ref = b;
    self->ptr = a;
}
}   // namespace f4m_1425f6c50

// 1.10.163: 0x1425f6cd0
namespace f4m_1425f6cd0 {
struct RefCounted_1425f6c50 {
    void** vtable;
    volatile long refCount;
    volatile long refCount2;
};

struct Holder_1425f6c50 {
    void* ptr;
    RefCounted_1425f6c50* ref;
};

extern "C" void FUN_1425f6cd0(Holder_1425f6c50* self, void* a, RefCounted_1425f6c50* b)
{
    RefCounted_1425f6c50* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (*VFunc)(void*);
            reinterpret_cast<VFunc>(ref->vtable[0])(ref);
            if (_InterlockedDecrement(&ref->refCount2) == 0) {
                reinterpret_cast<VFunc>(ref->vtable[1])(ref);
            }
        }
    }
    self->ref = b;
    self->ptr = a;
}
}   // namespace f4m_1425f6cd0

// 1.10.163: 0x1425f6e00
namespace f4m_1425f6e00 {
extern "C" void* DAT_1465a34c0;

struct Element_1425b0d40 {
    void* ptr;
    void (*dtor)(void*);
};

struct Container_1425b0d40 {
    Element_1425b0d40* begin;
    Element_1425b0d40* end;
    uint64_t unk10;
};

extern "C" void FUN_1425f6e00(Container_1425b0d40* self)
{
    Element_1425b0d40* begin = self->begin;
    if (begin != nullptr) {
        Element_1425b0d40* end = self->end;
        Element_1425b0d40* p = begin;
        while (p != end) {
            if (p != nullptr) {
                void (*dtor)(void*) = p->dtor;
                if (dtor != nullptr) {
                    dtor(p->ptr);
                }
                p->ptr = nullptr;
            }
            ++p;
        }
        void (*freeFn)(void*) = reinterpret_cast<void (*)(void*)>(DAT_1465a34c0);
        freeFn(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->unk10 = 0;
    }
}
}   // namespace f4m_1425f6e00
