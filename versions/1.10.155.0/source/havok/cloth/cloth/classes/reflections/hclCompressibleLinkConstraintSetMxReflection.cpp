#include "f4_common.h"
#include <stdint.h>
#include <limits.h>
#include <xmmintrin.h>

// @f4 0x141dfa770
// cleanupLoadedObjecthclCompressibleLinkConstraintSetMxBatch   hclcompressiblelinkconstraintsetmxreflection.cpp:73
namespace f4m_141dfa780 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclCompressibleLinkConstraintSetMxBatch_f()
{
}
}   // namespace f4m_141dfa780

// @f4 0x141dfa780
// cleanupLoadedObjecthclCompressibleLinkConstraintSetMxSingle   hclcompressiblelinkconstraintsetmxreflection.cpp:123
namespace f4m_141dfa790 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclCompressibleLinkConstraintSetMxSingle_f()
{
}
}   // namespace f4m_141dfa790

// @f4 0x141dfa7d0
// cleanupLoadedObjecthclCompressibleLinkConstraintSetMx   hclcompressiblelinkconstraintsetmxreflection.cpp:178
namespace f4m_141dfa7e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclCompressibleLinkConstraintSetMx_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfa7e0

// @f4 0x141dfa7e0
// getVtablehclCompressibleLinkConstraintSetMx   hclcompressiblelinkconstraintsetmxreflection.cpp:182
namespace f4m_141dfa7f0 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e842b8[];
extern const void* const DAT_142e879c8[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141dfa7f0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclCompressibleLinkConstraintSetMx_f()
{
    ConstraintSet141dfa7f0 object;
    object.vftable = DAT_142e842b8;
    hkStringPtr_ctor(object.name, 0);
    return DAT_142e879c8;
}
}   // namespace f4m_141dfa7f0

// @f4 0x141dfa870
// hclCompressibleLinkConstraintSetMx::hclCompressibleLinkConstraintSetMx   hclcompressiblelinkconstraintsetmx.h:101
namespace f4m_141dfa880 {
// The default constructor of hclCompressibleLinkConstraintSetMx: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (21).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfa880 {
    NameString_141dfa880() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141dfa880   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclCompressibleLinkConstraintSetMx : public hclConstraintSet {
public:
    hclCompressibleLinkConstraintSetMx();
    virtual ~hclCompressibleLinkConstraintSetMx();
};

hclCompressibleLinkConstraintSetMx::hclCompressibleLinkConstraintSetMx()
{
    type = 21;
}
}   // namespace f4m_141dfa880

// @f4 0x141dfa8b0
// hkArray<hclCompressibleLinkConstraintSetMx::Batch,hkContainerHeapAllocator>::~hkArray<hclCompressibleLinkConstraintSetMx::Batch,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dfa8c0 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 320);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfa8c0

// @f4 0x141dfa910
// hkArray<hclCompressibleLinkConstraintSetMx::Single,hkContainerHeapAllocator>::~hkArray<hclCompressibleLinkConstraintSetMx::Single,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dfa920 {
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

void hkArray_dtor_2(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 20);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfa920

// @f4 0x141dfa990
// hclCompressibleLinkConstraintSetMx::~hclCompressibleLinkConstraintSetMx
namespace f4m_141dfa9a0 {
// Allocator interface; only the buffer free (slot 4) is used here.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator shared by Havok arrays.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Array whose capacity word keeps flag bits at the top; bit 31 means the storage is not owned.
template <class T>
struct hkArray
{
    T* data;
    int size;
    int capacityAndFlags;

    static hkMemoryAllocator* Allocator() { return &hkContainerHeapAllocator_s_alloc; }

    void ClearAndDeallocate()
    {
        size = 0;
        if (capacityAndFlags >= 0)
            Allocator()->bufFree(data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

// 20-byte element.
struct SmallRecord
{
    uint8_t bytes[20];
};

// 320-byte element.
struct LargeRecord
{
    uint8_t bytes[320];
};

// Object holding two Havok arrays after its base part.
struct RecordHolder
{
    uint8_t base[0x20];
    hkArray<LargeRecord> largeRecords;  // 0x20
    hkArray<SmallRecord> smallRecords;  // 0x30

    void hclCompressibleLinkConstraintSetMx_dtor();
};

void hclConstraintSet_dtor(RecordHolder* holder);

// Destructor body: frees both arrays in reverse order, then destroys the base part.
void RecordHolder::hclCompressibleLinkConstraintSetMx_dtor()
{
    smallRecords.ClearAndDeallocate();
    largeRecords.ClearAndDeallocate();
    hclConstraintSet_dtor(this);
}
}   // namespace f4m_141dfa9a0

// @f4 0x141dfaa30
// hclCompressibleLinkConstraintSetMx::operator delete   hclcompressiblelinkconstraintsetmx.h:30
namespace f4m_141dfaa40 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclCompressibleLinkConstraintSetMx_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfaa40

// @f4 0x141dfaa80
// hclCompressibleLinkConstraintSetMx::`scalar deleting destructor'
namespace f4m_141dfaa90 {
void hclCompressibleLinkConstraintSetMx_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclCompressibleLinkConstraintSetMx; REASONED destroys the object and conditionally releases its storage.
void* DeletehclCompressibleLinkConstraintSetMx(void* object, uint32_t flags) {
    hclCompressibleLinkConstraintSetMx_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 64 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dfaa90

// @f4 0x141dfaae0
// hkArrayBase<hclCompressibleLinkConstraintSetMx::Batch>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dfaaf0 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// src: RTTI (class key)
class hclCompressibleLinkConstraintSetMx {
public:
    // class key unknown (no RTTI)
    struct Batch {
        uint8_t data[0x140];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hclCompressibleLinkConstraintSetMx::Batch>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclCompressibleLinkConstraintSetMx::Batch)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141dfaaf0

// @f4 0x141dfab30
// hkArrayBase<hclCompressibleLinkConstraintSetMx::Single>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dfab40 {
struct BlockAllocator;

struct AllocationDispatch
{
    void* destroy;
    void* allocate;
    void* resize;
    void* allocateBuffer;
    void (*freeBlock)(BlockAllocator*, void*, int32_t);
};

struct BlockAllocator
{
    const AllocationDispatch* dispatch;
};

struct RecordArray
{
    void* data;
    int32_t count;
    int32_t capacityAndFlags;

    void hkArrayBase_clearAndDeallocate(BlockAllocator* allocator);
};

void RecordArray::hkArrayBase_clearAndDeallocate(BlockAllocator* allocator)
{
    count = 0;
    const int32_t storage = capacityAndFlags;
    if (storage >= 0)
    {
        allocator->dispatch->freeBlock(allocator, data, (storage & 0x3fffffff) * 20u);
    }
    data = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dfab40

// @f4 0x141dfaba0
// hkArray<hclCompressibleLinkConstraintSetMx::Batch,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dfabb0 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 320);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfabb0

// @f4 0x141dfac00
// hkArray<hclCompressibleLinkConstraintSetMx::Single,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dfac10 {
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

void hkArray_clearAndDeallocate_2(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 20);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfac10

// @f4 0x142b0c150
// `dynamic initializer for 'hclCompressibleLinkConstraintSetMxBatchClass''   hclcompressiblelinkconstraintsetmxreflection.cpp:63
namespace f4m_142b0c160 {
extern unsigned char hclCompressibleLinkConstraintSetMx_BatchClass_Members[];
extern unsigned char hclCompressibleLinkConstraintSetMxBatchClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclCompressibleLinkConstraintSetMxBatchClass()
{
    hkClass_ctor(hclCompressibleLinkConstraintSetMxBatchClass_f, "hclCompressibleLinkConstraintSetMxBatch", 0, 320, 0, 0, 0, 0, hclCompressibleLinkConstraintSetMx_BatchClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c160

// @f4 0x142b0c1b0
// `dynamic initializer for 'hclCompressibleLinkConstraintSetMxClass''   hclcompressiblelinkconstraintsetmxreflection.cpp:162
namespace f4m_142b0c1c0 {
extern unsigned char hclCompressibleLinkConstraintSetMxClass_Members[];
extern unsigned char hclConstraintSetClass[];
extern unsigned char hclCompressibleLinkConstraintSetMxClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclCompressibleLinkConstraintSetMxClass()
{
    hkClass_ctor(hclCompressibleLinkConstraintSetMxClass_f, "hclCompressibleLinkConstraintSetMx", hclConstraintSetClass, 64, 0, 0, 0, 0, hclCompressibleLinkConstraintSetMxClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c1c0

// @f4 0x142b0c220
// `dynamic initializer for 'hclCompressibleLinkConstraintSetMxSingleClass''   hclcompressiblelinkconstraintsetmxreflection.cpp:113
namespace f4m_142b0c230 {
extern unsigned char hclCompressibleLinkConstraintSetMx_SingleClass_Members[];
extern unsigned char hclCompressibleLinkConstraintSetMxSingleClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclCompressibleLinkConstraintSetMxSingleClass()
{
    hkClass_ctor(hclCompressibleLinkConstraintSetMxSingleClass_f, "hclCompressibleLinkConstraintSetMxSingle", 0, 20, 0, 0, 0, 0, hclCompressibleLinkConstraintSetMx_SingleClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c230

// @f4 0x142b0c280
// `dynamic initializer for 'hclCompressibleLinkConstraintSetMxTypeInfo''   hclcompressiblelinkconstraintsetmxreflection.cpp:204
namespace f4m_142b0c290 {
extern const char* hclCompressibleLinkConstraintSetMxTypeInfo_f;
extern const char* DAT_146571998;
extern void* DAT_1465719a0;
extern void* DAT_1465719a8;
extern void* DAT_1465719b0;
extern unsigned __int64 DAT_1465719b8;
void* getVtablehclCompressibleLinkConstraintSetMx_f();
void finishLoadedObjecthclCompressibleLinkConstraintSetMx(void* apObject);
void cleanupLoadedObjecthclCompressibleLinkConstraintSetMx_f(void* apObject);

void init_hclCompressibleLinkConstraintSetMxTypeInfo()
{
	void* pType = getVtablehclCompressibleLinkConstraintSetMx_f();
	hclCompressibleLinkConstraintSetMxTypeInfo_f = "hclCompressibleLinkConstraintSetMx";
	DAT_146571998 = "!hclCompressibleLinkConstraintSetMx";
	DAT_1465719a0 = finishLoadedObjecthclCompressibleLinkConstraintSetMx;
	DAT_1465719a8 = cleanupLoadedObjecthclCompressibleLinkConstraintSetMx_f;
	DAT_1465719b0 = pType;
	DAT_1465719b8 = 0x40;
}
}   // namespace f4m_142b0c290
