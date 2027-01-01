#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0b30
// finishLoadedObjecthkMultipleVertexBufferVertexBufferInfo   hkmultiplevertexbufferreflection.cpp:75
namespace f4m_141df0b40 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkMultipleVertexBufferVertexBufferInfo_f()
{
}
}   // namespace f4m_141df0b40

// @f4 0x141df0b40
// cleanupLoadedObjecthkMultipleVertexBufferVertexBufferInfo   hkmultiplevertexbufferreflection.cpp:81
namespace f4m_141df0b50 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void cleanupLoadedObjecthkMultipleVertexBufferVertexBufferInfo_f(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_141df0b50

// @f4 0x141df0bb0
// cleanupLoadedObjecthkMultipleVertexBufferElementInfo   hkmultiplevertexbufferreflection.cpp:127
namespace f4m_141df0bc0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkMultipleVertexBufferElementInfo_f()
{
}
}   // namespace f4m_141df0bc0

// @f4 0x141df0bc0
// cleanupLoadedObjecthkMultipleVertexBufferLockedElement   hkmultiplevertexbufferreflection.cpp:178
namespace f4m_141df0bd0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkMultipleVertexBufferLockedElement_f()
{
}
}   // namespace f4m_141df0bd0

// @f4 0x141df0bd0
// finishLoadedObjecthkMultipleVertexBuffer   hkmultiplevertexbufferreflection.cpp:235
namespace f4m_141df0be0 {
void hkMultipleVertexBuffer_ctor(void* apThis);

void finishLoadedObjecthkMultipleVertexBuffer_f(void* apThis)
{
	if (apThis)
		hkMultipleVertexBuffer_ctor(apThis);
}
}   // namespace f4m_141df0be0

// @f4 0x141df0bf0
// cleanupLoadedObjecthkMultipleVertexBuffer   hkmultiplevertexbufferreflection.cpp:241
namespace f4m_141df0c00 {
struct Object_141df0c00
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthkMultipleVertexBuffer_f();
};

// Calls virtual function 0 with 0.
void Object_141df0c00::cleanupLoadedObjecthkMultipleVertexBuffer_f()
{
    Call(0);
}
}   // namespace f4m_141df0c00

// @f4 0x141df0c00
// getVtablehkMultipleVertexBuffer   hkmultiplevertexbufferreflection.cpp:245
namespace f4m_141df0c10 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x158];
};

void hkMultipleVertexBuffer_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehkMultipleVertexBuffer_f()
{
    Result result;
    hkMultipleVertexBuffer_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df0c10

// @f4 0x141df0c30
// hkMultipleVertexBuffer::VertexBufferInfo::~VertexBufferInfo
namespace f4m_141df0c40 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkMultipleVertexBuffer_VertexBufferInfo_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_141df0c40

// @f4 0x141df0cb0
// hkMultipleVertexBuffer::VertexBufferInfo::operator delete   hkmultiplevertexbuffer.h:128
namespace f4m_141df0cc0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkMultipleVertexBuffer_VertexBufferInfo_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141df0cc0

// @f4 0x141df0cf0
// hkMultipleVertexBuffer::VertexBufferInfo::`scalar deleting destructor'
namespace f4m_141df0d00 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct VertexBufferInfo;
struct hkMemoryRouter;
struct hkMemoryAllocator;

struct VertexBufferInfo
{
    void* m0; // +0x0
};

struct hkMemoryRouter
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m_heap; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void vf1();
    virtual void blockFree(VertexBufferInfo*, int);
};


extern int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) hkMemoryRouter* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void blockFree();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

// src: PC_PDB_2019 0x141df0d00 (hkMultipleVertexBuffer::VertexBufferInfo scalar deleting destructor)
VertexBufferInfo* VertexBufferInfo_ScalarDeletingDestructor(VertexBufferInfo* self, int flags)
{
    if (self->m0 != 0)
    {
        HkRemoveReference(self->m0);
    }
    self->m0 = 0;
    if ((flags & 1) != 0)
    {
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m_heap->blockFree(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141df0d00

// @f4 0x142b06480
// `dynamic initializer for 'hkMultipleVertexBufferClass''   hkmultiplevertexbufferreflection.cpp:225
namespace f4m_142b06490 {
extern const char hkMultipleVertexBuffer_Members[];
extern unsigned char hkMeshVertexBufferClass[];
extern unsigned char hkMultipleVertexBufferClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void init_hkMultipleVertexBufferClass()
{
    hkClass_ctor(hkMultipleVertexBufferClass_f, "hkMultipleVertexBuffer", hkMeshVertexBufferClass, 352, 0, 0, 0, 0, hkMultipleVertexBuffer_Members, 11, 0, 0, 0, 0);
}
}   // namespace f4m_142b06490

// @f4 0x142b064f0
// `dynamic initializer for 'hkMultipleVertexBufferElementInfoClass''   hkmultiplevertexbufferreflection.cpp:117
namespace f4m_142b06500 {
extern unsigned char hkMultipleVertexBuffer_ElementInfoClass_Members[];
extern unsigned char hkMultipleVertexBufferElementInfoClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMultipleVertexBufferElementInfoClass()
{
    hkClass_ctor(hkMultipleVertexBufferElementInfoClass_f, "hkMultipleVertexBufferElementInfo", 0, 2, 0, 0, 0, 0, hkMultipleVertexBuffer_ElementInfoClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b06500

// @f4 0x142b06550
// `dynamic initializer for 'hkMultipleVertexBufferLockedElementClass''   hkmultiplevertexbufferreflection.cpp:168
namespace f4m_142b06560 {
extern unsigned char hkMultipleVertexBuffer_LockedElementClass_Members[];
extern unsigned char hkMultipleVertexBufferLockedElementClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMultipleVertexBufferLockedElementClass()
{
    hkClass_ctor(hkMultipleVertexBufferLockedElementClass_f, "hkMultipleVertexBufferLockedElement", 0, 7, 0, 0, 0, 0, hkMultipleVertexBuffer_LockedElementClass_Members, 7, 0, 0, 0, 0);
}
}   // namespace f4m_142b06560

// @f4 0x142b065b0
// `dynamic initializer for 'hkMultipleVertexBufferTypeInfo''   hkmultiplevertexbufferreflection.cpp:267
namespace f4m_142b065c0 {
extern const void* hkMultipleVertexBufferTypeInfo_f;
extern const void* DAT_14656dd58;
extern void (*DAT_14656dd60)();
extern void (*DAT_14656dd68)();
extern void* DAT_14656dd70;
extern unsigned __int64 DAT_14656dd78;
extern char DAT_142e74588[];
extern char DAT_142e745a0[];
void* getVtablehkMultipleVertexBuffer_f();
void finishLoadedObjecthkMultipleVertexBuffer_f();
void cleanupLoadedObjecthkMultipleVertexBuffer_f();

void init_hkMultipleVertexBufferTypeInfo()
{
	void* pResult = getVtablehkMultipleVertexBuffer_f();
	hkMultipleVertexBufferTypeInfo_f = DAT_142e74588;
	DAT_14656dd58 = DAT_142e745a0;
	DAT_14656dd60 = finishLoadedObjecthkMultipleVertexBuffer_f;
	DAT_14656dd68 = cleanupLoadedObjecthkMultipleVertexBuffer_f;
	DAT_14656dd70 = pResult;
	DAT_14656dd78 = 0x160;
}
}   // namespace f4m_142b065c0

// @f4 0x142b06610
// `dynamic initializer for 'hkMultipleVertexBufferVertexBufferInfoClass''   hkmultiplevertexbufferreflection.cpp:65
namespace f4m_142b06620 {
extern unsigned char hkMultipleVertexBuffer_VertexBufferInfoClass_Members[];
extern unsigned char hkMultipleVertexBufferVertexBufferInfoClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMultipleVertexBufferVertexBufferInfoClass()
{
    hkClass_ctor(hkMultipleVertexBufferVertexBufferInfoClass_f, "hkMultipleVertexBufferVertexBufferInfo", 0, 24, 0, 0, 0, 0, hkMultipleVertexBuffer_VertexBufferInfoClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b06620
