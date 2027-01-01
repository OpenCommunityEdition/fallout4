#include "f4_common.h"
#include <limits.h>
#include <xmmintrin.h>

// @f4 0x141df5e70
// cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator   hclbonespacemeshmeshdeformpnoperatorreflection.cpp:78
namespace f4m_141df5e80 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df5e80

// @f4 0x141df5ff0
// hclBoneSpaceMeshMeshDeformOperator::hclBoneSpaceMeshMeshDeformOperator   hclbonespacemeshmeshdeformoperator.h:102
namespace f4m_141df6000 {
// The default constructor of hclBoneSpaceMeshMeshDeformOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (0).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df6000 {
    NameString_141df6000() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141df6000   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformOperator();
    virtual ~hclBoneSpaceMeshMeshDeformOperator();
};

hclBoneSpaceMeshMeshDeformOperator::hclBoneSpaceMeshMeshDeformOperator()
{
    type = 0;
}
}   // namespace f4m_141df6000

// @f4 0x141df6030
// hclBoneSpaceMeshMeshDeformPNOperator::hclBoneSpaceMeshMeshDeformPNOperator   hclbonespacemeshmeshdeformpnoperator.h:65
namespace f4m_141df6040 {
// The default constructor of hclBoneSpaceMeshMeshDeformPNOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (27).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df6040 {
    NameString_141df6040() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141df6040   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformPNOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPNOperator();
    virtual ~hclBoneSpaceMeshMeshDeformPNOperator();
};

hclBoneSpaceMeshMeshDeformPNOperator::hclBoneSpaceMeshMeshDeformPNOperator()
{
    type = 27;
}
}   // namespace f4m_141df6040

// @f4 0x141df6070
// hkArray<hclBoneSpaceDeformer::FourBlendEntryBlock,hkContainerHeapAllocator>::~hkArray<hclBoneSpaceDeformer::FourBlendEntryBlock,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df6080 {
struct ShapeAllocator
{
    virtual ~ShapeAllocator();
    virtual void* Allocate(uint32_t bytes);
    virtual void Free(void* memory, uint32_t bytes);
    virtual void* AllocateBuffer(uint32_t& bytes);
    virtual void FreeBuffer(void* memory, uint32_t bytes);
};

extern ShapeAllocator hkContainerHeapAllocator_s_alloc;

inline ShapeAllocator* ShapeHeap()
{
    return &hkContainerHeapAllocator_s_alloc;
}

struct ShapeArray
{
    void* storage;
    int32_t size;
    int32_t capacityAndFlags;

    void hkArray_dtor();
};

void ShapeArray::hkArray_dtor()
{
    size = 0;
    if (capacityAndFlags >= 0)
    {
        ShapeHeap()->FreeBuffer(storage, (capacityAndFlags & 0x3fffffff) * 48u);
    }
    storage = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df6080

// @f4 0x141df60d0
// hkArray<hclBoneSpaceDeformer::LocalBlockPN,hkContainerHeapAllocator>::~hkArray<hclBoneSpaceDeformer::LocalBlockPN,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df60e0 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 384);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df60e0

// @f4 0x141df6130
// hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPN,hkContainerHeapAllocator>::~hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPN,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df6140 {
class FUN_141df6140_Allocator;

class FUN_141df6140_Allocator {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Free(void* block, uint32_t size);
};

struct FUN_141df6140_Buffer {
    void* data;
    uint32_t used;
    int32_t capacity;
};

extern char hkContainerHeapAllocator_s_alloc;

// Releases the buffer's storage when it is heap-owned and resets it to the empty state.
void hkArray_dtor_3(FUN_141df6140_Buffer* buffer)
{
    buffer->used = 0;
    if (buffer->capacity >= 0) {
        ((FUN_141df6140_Allocator*)&hkContainerHeapAllocator_s_alloc)->Free(buffer->data, (buffer->capacity & 0x3fffffff) * 512);
    }
    buffer->data = 0;
    buffer->capacity = 0x80000000;
}
}   // namespace f4m_141df6140

// @f4 0x141df6190
// hkArray<hclBoneSpaceDeformer::OneBlendEntryBlock,hkContainerHeapAllocator>::~hkArray<hclBoneSpaceDeformer::OneBlendEntryBlock,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df61a0 {
// Base interface of the Havok memory system; only the virtuals up to bufFree
// matter for the array.  // src: PDB 1.10.155
struct hkMemoryAllocator
{
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

// Allocator that hands the request to the heap.  // src: PDB 1.10.155
struct hkContainerHeapAllocator : hkMemoryAllocator
{
	static hkContainerHeapAllocator s_alloc;
};

// Single bone-space blend entry; the buffer is freed in 64-byte blocks.
// src: PDB 1.10.155
struct OneBlendEntryBlock
{
	unsigned char m_pad[0x40];
};

// src: PDB 1.10.155
struct OneBlendEntryBlockArray
{
	OneBlendEntryBlock* m_data;   // 0x00
	int m_size;                   // 0x08
	int m_capacityAndFlags;       // 0x0C, top two bits carry flags
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

// Empties the array and returns its buffer to the heap.  A negative capacity
// means the array still uses inplace storage, so only the bookkeeping is reset.
// src: PDB 1.10.155  hkArray<hclBoneSpaceDeformer::OneBlendEntryBlock,
// hkContainerHeapAllocator>::~hkArray
void hkArray_dtor_4(OneBlendEntryBlockArray* array)
{
	hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
	int capacityAndFlags = array->m_capacityAndFlags;

	array->m_size = 0;
	if (capacityAndFlags >= 0)
	{
		allocator.bufFree(array->m_data, (capacityAndFlags & 0x3FFFFFFF) * 64);
		array->m_data = nullptr;
		array->m_capacityAndFlags = (int)0x80000000;
	}
	else
	{
		array->m_data = nullptr;
		array->m_capacityAndFlags = (int)0x80000000;
	}
}
}   // namespace f4m_141df61a0

// @f4 0x141df61f0
// hkArray<hclBoneSpaceDeformer::ThreeBlendEntryBlock,hkContainerHeapAllocator>::~hkArray<hclBoneSpaceDeformer::ThreeBlendEntryBlock,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df6200 {
struct Allocator {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Free(void* memory, int32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct ArrayEntry;

struct EntryArray {
    ArrayEntry* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void hkArray_dtor_5();
};

void EntryArray::hkArray_dtor_5()
{
    const int32_t entrySize = 48;
    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0) {
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Free(entries, (capacity & 0x3fffffff) * entrySize);
    }
    entries = nullptr;
    capacityAndFlags = INT_MIN;
}
}   // namespace f4m_141df6200

// @f4 0x141df6250
// hkArray<hclBoneSpaceDeformer::TwoBlendEntryBlock,hkContainerHeapAllocator>::~hkArray<hclBoneSpaceDeformer::TwoBlendEntryBlock,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df6260 {
struct ScratchAllocator
{
    virtual ~ScratchAllocator();
    virtual void* Allocate(uint32_t bytes);
    virtual void Reset();
    virtual void Trim();
    virtual void Release(void* memory, uint32_t bytes);
};

extern ScratchAllocator hkContainerHeapAllocator_s_alloc;

struct ScratchArray
{
    void* entries;
    uint32_t size;
    int32_t capacityAndFlags;

    void hkArray_dtor_6();
};

inline void ReleaseScratchBuffer(void* buffer, uint32_t bytes)
{
    ScratchAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->Release(buffer, bytes);
}

void ScratchArray::hkArray_dtor_6()
{
    int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
    {
        ReleaseScratchBuffer(entries, (capacity & 0x3fffffff) * 48u);
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df6260

// @f4 0x141df6310
// hclBoneSpaceDeformer::~hclBoneSpaceDeformer
namespace f4m_141df6320 {
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap hkContainerHeapAllocator_s_alloc;extern void* DAT_142c4a7c0[];struct Array{void* data;int count,capacity;void Clear(int stride){count=0;if(capacity>=0)hkContainerHeapAllocator_s_alloc.Free(data,(capacity&0x3fffffff)*stride);data=0;capacity=0x80000000u;}};struct Part{void* data;void hkStringPtr_dtor();};struct Object{Array a,b,c,d,e;void hclBoneSpaceDeformer_dtor();};void Object::hclBoneSpaceDeformer_dtor(){e.Clear(1);d.Clear(64);c.Clear(48);b.Clear(48);a.Clear(48);}
}   // namespace f4m_141df6320

// @f4 0x141df6450
// hclBoneSpaceMeshMeshDeformOperator::operator delete   hclbonespacemeshmeshdeformoperator.h:21
namespace f4m_141df6460 {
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
void hclBoneSpaceMeshMeshDeformOperator_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df6460

// @f4 0x141df64a0
// hclBoneSpaceMeshMeshDeformPNOperator::operator delete   hclbonespacemeshmeshdeformpnoperator.h:21
namespace f4m_141df64b0 {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long dwTlsIndex);

extern unsigned hkMemoryRouter_s_memoryRouter;

// src: PDB 1.10.155
struct Alloc_141df64b0
{
    virtual ~Alloc_141df64b0();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, unsigned int numBytes);
};

// src: PDB 1.10.155
struct Router_141df64b0
{
    Alloc_141df64b0* m_allocators[12];
};

// hclBoneSpaceMeshMeshDeformPNOperator::operator delete  // src: PDB 1.10.155
void hclBoneSpaceMeshMeshDeformPNOperator_op_delete(unsigned short* p, unsigned __int64 nbytes)
{
    unsigned short count = p[5];
    unsigned __int64 size = nbytes;
    if (count != 0xFFFF)
        size = count;

    Router_141df64b0* router = (Router_141df64b0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    router->m_allocators[11]->blockFree(p, (unsigned int)size);
}
}   // namespace f4m_141df64b0

// @f4 0x141df64f0
// hclBoneSpaceMeshMeshDeformOperator::`scalar deleting destructor'
namespace f4m_141df6500 {
void hclBoneSpaceMeshMeshDeformOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceMeshMeshDeformOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceMeshMeshDeformOperator(void* object, uint32_t flags) {
    hclBoneSpaceMeshMeshDeformOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 152 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141df6500

// @f4 0x141df6550
// hclBoneSpaceMeshMeshDeformPNOperator::`scalar deleting destructor'
namespace f4m_141df6560 {
void hclBoneSpaceMeshMeshDeformPNOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceMeshMeshDeformPNOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceMeshMeshDeformPNOperator(void* object, uint32_t flags) {
    hclBoneSpaceMeshMeshDeformPNOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 184 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141df6560

// @f4 0x141df65b0
// hkArrayBase<hclBoneSpaceDeformer::FourBlendEntryBlock>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df65c0 {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void hkArrayBase_clearAndDeallocate(MemoryInterface& memory);
};
void Buffer::hkArrayBase_clearAndDeallocate(MemoryInterface& memory) {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*48);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace f4m_141df65c0

// @f4 0x141df6600
// hkArrayBase<hclBoneSpaceDeformer::LocalBlockPN>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df6610 {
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

// class key unknown (no RTTI)
class hclBoneSpaceDeformer {
public:
    // class key unknown (no RTTI)
    struct LocalBlockPN {
        uint8_t data[0x180];  // src: reasoned (the size the code uses)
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
void hkArrayBase<hclBoneSpaceDeformer::LocalBlockPN>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclBoneSpaceDeformer::LocalBlockPN)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141df6610

// @f4 0x141df6650
// hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPN>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df6660 {
struct BlockAllocator {
    virtual void AllocateBlock();
    virtual void AllocateBlocks();
    virtual void GetAllocatedSize();
    virtual void ResizeBlock();
    virtual void FreeBlock(void* entries, uint32_t bytes);
};

struct BlockArray {
    void* entries;
    int32_t size;
    int32_t capacityAndFlags;

    void hkArrayBase_clearAndDeallocate_2(BlockAllocator* allocator);
};

void BlockArray::hkArrayBase_clearAndDeallocate_2(BlockAllocator* allocator)
{
    const int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
        allocator->FreeBlock(entries, (capacity & 0x3fffffff) * 512u);
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df6660

// @f4 0x141df66b0
// hkArrayBase<hclBoneSpaceDeformer::OneBlendEntryBlock>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df66c0 {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_3(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_3(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141df66c0

// @f4 0x141df6710
// hkArrayBase<hclBoneSpaceDeformer::ThreeBlendEntryBlock>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df6720 {
struct Element { unsigned int values[12]; };
struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_4(Allocator& allocator);
};

// src: New Vegas Havok array release reference.
void Array::hkArrayBase_clearAndDeallocate_4(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141df6720

// @f4 0x141df6760
// hkArrayBase<hclBoneSpaceDeformer::TwoBlendEntryBlock>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df6770 {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void hkArrayBase_clearAndDeallocate_5(MemoryInterface& memory);
};
void Buffer::hkArrayBase_clearAndDeallocate_5(MemoryInterface& memory) {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*48);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace f4m_141df6770

// @f4 0x141df6810
// hkArray<hclBoneSpaceDeformer::FourBlendEntryBlock,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df6820 {
// Havok memory allocator; slot 4 frees a buffer of a known size.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void bufFree(void* memory, int sizeInBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// A 0x30-byte array element.
struct ArrayItem
{
    uint8_t itemData[0x30];
};

// hkArray: data, size, capacity with the "do not deallocate" flag in bit 31.
struct ItemArray
{
    ArrayItem* data;
    int size;                 // 0x08
    int capacityAndFlags;     // 0x0c

    void hkArray_clearAndDeallocate();
};

// clearAndDeallocate: empties the array and frees its buffer unless it does not own it.
void ItemArray::hkArray_clearAndDeallocate()
{
    size = 0;
    if (capacityAndFlags >= 0)
    {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(ArrayItem)));
    }
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df6820

// @f4 0x141df6870
// hkArray<hclBoneSpaceDeformer::LocalBlockPN,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df6880 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 384);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df6880

// @f4 0x141df68d0
// hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPN,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df68e0 {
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

void hkArray_clearAndDeallocate_3(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 512);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df68e0

// @f4 0x141df6930
// hkArray<hclBoneSpaceDeformer::OneBlendEntryBlock,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df6940 {
// Base interface of the Havok memory system; only the virtuals up to bufFree
// matter for the array.  // src: PDB 1.10.155
struct hkMemoryAllocator
{
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

// Allocator that hands the request to the heap.  // src: PDB 1.10.155
struct hkContainerHeapAllocator : hkMemoryAllocator
{
	static hkContainerHeapAllocator s_alloc;
};

// Single bone-space blend entry; the buffer is freed in 64-byte blocks.
// src: PDB 1.10.155
struct OneBlendEntryBlock
{
	unsigned char m_pad[0x40];
};

// src: PDB 1.10.155
struct OneBlendEntryBlockArray
{
	OneBlendEntryBlock* m_data;   // 0x00
	int m_size;                   // 0x08
	int m_capacityAndFlags;       // 0x0C, top two bits carry flags
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

// Empties the array and returns its buffer to the heap.  A negative capacity
// means the array still uses inplace storage, so only the bookkeeping is reset.
// src: PDB 1.10.155  hkArray<hclBoneSpaceDeformer::OneBlendEntryBlock,
// hkContainerHeapAllocator>::clearAndDeallocate
void hkArray_clearAndDeallocate_4(OneBlendEntryBlockArray* array)
{
	hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
	int capacityAndFlags = array->m_capacityAndFlags;

	array->m_size = 0;
	if (capacityAndFlags >= 0)
	{
		allocator.bufFree(array->m_data, (capacityAndFlags & 0x3FFFFFFF) * 64);
		array->m_data = nullptr;
		array->m_capacityAndFlags = (int)0x80000000;
	}
	else
	{
		array->m_data = nullptr;
		array->m_capacityAndFlags = (int)0x80000000;
	}
}
}   // namespace f4m_141df6940

// @f4 0x141df6990
// hkArray<hclBoneSpaceDeformer::ThreeBlendEntryBlock,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df69a0 {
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

void hkArray_clearAndDeallocate_5(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df69a0

// @f4 0x141df69f0
// hkArray<hclBoneSpaceDeformer::TwoBlendEntryBlock,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df6a00 {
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

void hkArray_clearAndDeallocate_6(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df6a00

// @f4 0x142b0b3d0
// `dynamic initializer for 'hclBoneSpaceMeshMeshDeformPNOperatorClass''   hclbonespacemeshmeshdeformpnoperatorreflection.cpp:62
namespace f4m_142b0b3e0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hclBoneSpaceMeshMeshDeformPNOperatorClass_Members[];
extern unsigned char hclBoneSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclBoneSpaceMeshMeshDeformPNOperatorClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hclBoneSpaceMeshMeshDeformPNOperatorClass()
{
    hkClass_ctor(hclBoneSpaceMeshMeshDeformPNOperatorClass_f, "hclBoneSpaceMeshMeshDeformPNOperator", hclBoneSpaceMeshMeshDeformOperatorClass, 0xb8,
                  0, 0, 0, 0, hclBoneSpaceMeshMeshDeformPNOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0b3e0

// @f4 0x142b0b440
// `dynamic initializer for 'hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo''   hclbonespacemeshmeshdeformpnoperatorreflection.cpp:104
namespace f4m_142b0b450 {
extern const void* hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo_f;
extern const void* DAT_146571088;
extern void (*DAT_146571090)();
extern void (*DAT_146571098)();
extern void* DAT_1465710a0;
extern unsigned __int64 DAT_1465710a8;
extern char DAT_142e85d10[];
extern char DAT_142e85d38[];
void* getVtablehclBoneSpaceMeshMeshDeformPNOperator();
void finishLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator();
void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator_f();

void init_hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo()
{
	void* pResult = getVtablehclBoneSpaceMeshMeshDeformPNOperator();
	hclBoneSpaceMeshMeshDeformPNOperatorTypeInfo_f = DAT_142e85d10;
	DAT_146571088 = DAT_142e85d38;
	DAT_146571090 = finishLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator;
	DAT_146571098 = cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator_f;
	DAT_1465710a0 = pResult;
	DAT_1465710a8 = 0xb8;
}
}   // namespace f4m_142b0b450
