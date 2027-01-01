#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x1414b00f0
// hkStringPtr::hkStringPtr   hkstringptr.cpp:65
namespace f4m_1414b0100 {
struct Pointer {
    void* ptr;
};

Pointer* hkStringPtr_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_1414b0100

// @f4 0x1414b0110
// hkStringPtr::hkStringPtr   hkstringptr.cpp:70
namespace f4m_1414b0120 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void assign_f(Object*, unsigned __int64, unsigned int);

Object* hkStringPtr_ctor_2(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	apThis->u0 = 0;
	assign_f(apThis, auiArg1, (unsigned int)auiArg2 | 0xffffffff);
	return apThis;
}
}   // namespace f4m_1414b0120

// @f4 0x1414b0140
// hkStringPtr::hkStringPtr   hkstringptr.cpp:76
namespace f4m_1414b0150 {
// src: reasoned layout: a pointer cleared before assign_f runs
struct Object_1414b0150 {
    void* value;  // 00
};

void assign_f(void* object, void* a, int count);

// src: reasoned; clears the pointer, calls assign_f with the other arguments, returns the object. Name unknown.
Object_1414b0150* hkStringPtr_ctor_3(Object_1414b0150* object, void* a, int count)
{
    object->value = 0;
    assign_f(object, a, count);
    return object;
}
}   // namespace f4m_1414b0150

// @f4 0x1414b0170
// hkStringPtr::hkStringPtr   hkstringptr.cpp:82
namespace f4m_1414b0180 {
extern "C" void* assign_f(uint64_t* counter, void* value, int count);

// Initializes a lock-tagged pointer holder to empty and installs the
// untagged pointer from the source holder.
uint64_t* hkStringPtr_ctor_4(uint64_t* counter, void** src)
{
    *counter = 0;
    void* value = *src;
    value = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(value) & ~static_cast<uintptr_t>(1));
    assign_f(counter, value, -1);
    return counter;
}
}   // namespace f4m_1414b0180

// @f4 0x1414b01a0
// hkStringPtr::hkStringPtr   hkstringptr.cpp:87
namespace f4m_1414b01b0 {
void* hkStringPtr_ctor_5(void* value)
{
    return value;
}
}   // namespace f4m_1414b01b0

// @f4 0x1414b01b0
// hkStringPtr::~hkStringPtr   hkstringptr.cpp:91
namespace f4m_1414b01c0 {
void assign_f(void* a_object, int a_start, int a_count);

// Calls assign_f on the object with 0 and -1 (from the start, no limit).
void hkStringPtr_dtor(void* a_object)
{
	assign_f(a_object, 0, -1);
}
}   // namespace f4m_1414b01c0

// @f4 0x1414b01d0
// hkStringPtr::operator=   hkstringptr.cpp:96
namespace f4m_1414b01e0 {
void assign_f(void* object, void* a, int count);

// src: reasoned; assign_f with count -1 (whole string), returns the object. Name unknown.
void* hkStringPtr_op_assign(void* object, void* a)
{
    assign_f(object, a, -1);
    return object;
}
}   // namespace f4m_1414b01e0

// @f4 0x1414b0200
// hkStringPtr::operator=   hkstringptr.cpp:102
namespace f4m_1414b0210 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

void assign_f(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 hkStringPtr_op_assign_2(unsigned __int64 auiArg0, Arg1* apArg1, unsigned int auiArg2)
{
	assign_f(auiArg0, apArg1->u0 & 0xfffffffffffffffe, (unsigned int)auiArg2 | 0xffffffff);
	return auiArg0;
}
}   // namespace f4m_1414b0210

// @f4 0x1414b0230
// hkStringPtr::getLength   hkstringptr.cpp:108
namespace f4m_1414b0240 {
void* hkString_strLen(void* object);

// src: reasoned layout: a tagged pointer (bit 0 is a flag)
struct Tagged_1414b0240 {
    unsigned long long bits;  // 00
};

// src: reasoned; hkString_strLen on the untagged pointer, or null. Name unknown.
void* hkStringPtr_getLength(const Tagged_1414b0240* tagged)
{
    void* p = (void*)(tagged->bits & ~1ull);
    if (p) {
        return hkString_strLen(p);
    }
    return 0;
}
}   // namespace f4m_1414b0240

// @f4 0x1414b03a0
// hkStringPtr::set   hkstringptr.cpp:146
namespace f4m_1414b03b0 {
void assign_f();

void hkStringPtr_set(void)
{
    assign_f();
    return;
}
}   // namespace f4m_1414b03b0

// @f4 0x1414b03b0
// hkStringPtr::setPointerAligned   hkstringptr.cpp:152
namespace f4m_1414b03c0 {
// Reference-counted pointer slot: bit 0 of the stored word marks a threaded reference.
struct RefPtrSlot {
    uintptr_t value;
};

// Releases the slot's current reference (delta -1) before the slot is overwritten.
void assign_f(RefPtrSlot* slot, void* value, int delta);

// Assigns a new reference to the slot, dropping the previous one.
void hkStringPtr_setPointerAligned(RefPtrSlot* slot, uintptr_t value)
{
    if ((slot->value & ~(uintptr_t)1) == value)
        return;
    assign_f(slot, 0, -1);
    slot->value = value;
}
}   // namespace f4m_1414b03c0

// @f4 0x1414b03f0
// strDup   hkstringptr.cpp:17
namespace f4m_1414b0400 {
extern int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern void* hkMemoryRouter_easyAlloc(void* allocator, int size);
extern void hkString_strCpy(char* dst, const char* src);
extern int hkString_strLen(const char* src);

struct StrDupTlsData
{
    uint8_t pad00[0x58];
    void* allocator;
};

// src: PC_PDB_2019 0x1414b0400
char* strDup(const char* src)
{
    char* dst;
    int length;

    length = hkString_strLen(src);
    dst = (char*)hkMemoryRouter_easyAlloc(((StrDupTlsData*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->allocator, length + 1);
    hkString_strCpy(dst, src);
    return dst;
}
}   // namespace f4m_1414b0400

// @f4 0x1414b0440
// strNdup   hkstringptr.cpp:25
namespace f4m_1414b0450 {
int hkString_strLen(void* source);
void* hkMemoryRouter_easyAlloc(void* threadContext, uint32_t size);
void hkString_strNcpy(void* destination, void* source, int count);

struct ThreadContext_1414b0450
{
    uint8_t unk00[0x58];
    void* unk58;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

char* strNdup_f(void* source, int maxLength)
{
    int length = hkString_strLen(source);
    int copyLength = length;
    if (length > maxLength)
        copyLength = maxLength;

    ThreadContext_1414b0450* threadContext = (ThreadContext_1414b0450*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    char* buffer = (char*)hkMemoryRouter_easyAlloc(threadContext->unk58, copyLength + 1);

    hkString_strNcpy(buffer, source, copyLength);
    buffer[copyLength] = 0;
    return buffer;
}
}   // namespace f4m_1414b0450

// @f4 0x1414b04b0
// assign   hkstringptr.cpp:39
namespace f4m_1414b04c0 {
char* strDup(const char* src);
// This file's own strNdup, whose decorated name is not in the symbol map.
char* strNdup_f(const char* src, int maxlen);

// The low bit of a string pointer marks a string the pointer owns.
enum
{
    OWNED_FLAG = 1
};

// src: PC_PDB_2019 0x1414b04c0
// Points ptr at a copy of src, freeing the string it owned before.
void assign(const char*& ptr, const char* src, int len)
{
    if (reinterpret_cast<const char*>(reinterpret_cast<hkUlong>(ptr) & ~static_cast<hkUlong>(OWNED_FLAG)) != src)
    {
        if (reinterpret_cast<hkUlong>(ptr) & OWNED_FLAG)
        {
            hkDeallocate<char>(const_cast<char*>(ptr) - 1);
        }
        if (src)
        {
            ptr = (len == -1 ? strDup(src) : strNdup_f(src, len)) + 1;
        }
        else
        {
            ptr = 0;
        }
    }
}
}   // namespace f4m_1414b04c0

// @f4 0x1414b0550
// hkAllocate<char>   hkmemoryrouter.h:288
namespace f4m_1414b0560 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// src: reasoned; the per-thread context keeps its allocator at +0x58
struct ThreadContext_1414b0560 {
    char unk00[0x58];
    void* allocator;  // 58
};

void hkMemoryRouter_easyAlloc(void* allocator, unsigned int value);

// src: Windows import (TlsGetValue); hkMemoryRouter_easyAlloc on this thread context +0x58 allocator with the value. Name unknown.
void hkAllocate_f(unsigned int value)
{
    ThreadContext_1414b0560* context = static_cast<ThreadContext_1414b0560*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    hkMemoryRouter_easyAlloc(context->allocator, value);
}
}   // namespace f4m_1414b0560

// @f4 0x1414b05e0
// hkArray<char,hkContainerHeapAllocator>::~hkArray<char,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1414b05f0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff));
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1414b05f0

// @f4 0x1414b0650
// hkInplaceArray<char,255,hkContainerHeapAllocator>::~hkInplaceArray<char,255,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_1414b0660 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkInplaceArray_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff));
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1414b0660

// @f4 0x1414b06b0
// hkArrayBase<char>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1414b06c0 {
// A handle holding a heap block: a data pointer, a word at +8 cleared on release,
// and a flags word whose sign bit marks the block as already released.
// The allocator's fifth virtual slot frees the block given the pointer and a
// 30-bit size (the top two bits are status flags).  // src: reasoned name
struct ReleaseAllocator {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void release(void* ptr, uint32_t count) = 0;
};

struct ReleaseHandle {
    void* data;
    uint32_t word;
    int32_t flags;
};

void releaseHandle(ReleaseHandle* self, ReleaseAllocator* alloc)
{
    int32_t flags = self->flags;
    ReleaseAllocator* a = alloc;
    ReleaseHandle* h = self;
    self->word = 0;
    if (flags >= 0) {
        void* p = self->data;
        flags &= 0x3fffffff;
        a->release(p, (uint32_t)flags);
        h->data = nullptr;
        h->flags = 0x80000000;
    } else {
        self->data = nullptr;
        self->flags = 0x80000000;
    }
}
}   // namespace f4m_1414b06c0

// @f4 0x1414b0710
// hkArrayBase<char>::_reserve   hkarray.inl:76
namespace f4m_1414b0720 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 1);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1414b0720

// @f4 0x1414b0780
// hkArray<char,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1414b0790 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff));
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1414b0790

// @f4 0x1414b07f0
// hkArray<char,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_1414b0800 {
// A buffer whose storage is (re)allocated through the shared allocator functor.
// The two flag bits at the top of capacityFlags are separate from the count.
struct GrowableBuffer
{
    void* data;             // +0x00
    uint32_t count;         // +0x08
    uint32_t capacityFlags; // +0x0c
};

extern void* hkContainerHeapAllocator_s_alloc;

// Grows the buffer's storage to at least `capacity` elements.
void hkArrayUtil_reserve(uint32_t* result, void* allocator, GrowableBuffer* buffer, int capacity, uint32_t itemSize);

uint32_t* hkArray_reserve(GrowableBuffer* buffer, uint32_t* result, int count)
{
    int capacity = (int)(buffer->capacityFlags & 0x3fffffff);
    if (capacity < count)
    {
        capacity += capacity;
        if (count < capacity)
            count = capacity;

        hkArrayUtil_reserve(result, &hkContainerHeapAllocator_s_alloc, buffer, count, 1);
        return result;
    }

    *result = 0;
    return result;
}
}   // namespace f4m_1414b0800
