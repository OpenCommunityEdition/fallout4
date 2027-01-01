#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141dfdbe0
// cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator   hclobjectspacemeshmeshdeformpntboperatorreflection.cpp:78
namespace f4m_141dfdbf0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfdbf0

// @f4 0x141dfdc80
// hclObjectSpaceMeshMeshDeformPNTBOperator::hclObjectSpaceMeshMeshDeformPNTBOperator   hclobjectspacemeshmeshdeformpntboperator.h:65
namespace f4m_141dfdc90 {
// The default constructor of hclObjectSpaceMeshMeshDeformPNTBOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (33).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfdc90 {
    NameString_141dfdc90() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfdc90   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceMeshMeshDeformPNTBOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPNTBOperator();
    virtual ~hclObjectSpaceMeshMeshDeformPNTBOperator();
};

hclObjectSpaceMeshMeshDeformPNTBOperator::hclObjectSpaceMeshMeshDeformPNTBOperator()
{
    type = 33;
}
}   // namespace f4m_141dfdc90

// @f4 0x141dfdcc0
// hkArray<hclObjectSpaceDeformer::LocalBlockPNTB,hkContainerHeapAllocator>::~hkArray<hclObjectSpaceDeformer::LocalBlockPNTB,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dfdcd0 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 512);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfdcd0

// @f4 0x141dfdd20
// hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,hkContainerHeapAllocator>::~hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dfdd30 {
class hkMemoryAllocator {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void bufFree(void* memory, int32_t numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The container heap allocator.  src: modding community (hkContainerHeapAllocator::s_alloc)
inline hkMemoryAllocator& ContainerAllocator() { return hkContainerHeapAllocator_s_alloc; }

struct Block1K {
    uint8_t bytes[0x400];
};

// A Havok-style array.  src: modding community (hkArray)
struct Block1KArray {
    Block1K* data;
    int32_t size;
    int32_t capacityAndFlags;
};

// Empties the array and frees its buffer unless the buffer is not owned.
void hkArray_dtor_2(Block1KArray* array) {
    array->size = 0;
    if ((array->capacityAndFlags & 0x80000000) == 0) {
        ContainerAllocator().bufFree(array->data, (array->capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(Block1K)));
    }
    array->data = 0;
    array->capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfdd30

// @f4 0x141dfddb0
// hclObjectSpaceMeshMeshDeformPNTBOperator::operator delete   hclobjectspacemeshmeshdeformpntboperator.h:21
namespace f4m_141dfddc0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct Block;

// Per-thread handler of blocks.
class BlockHandler
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Handle(Block* block, uint32_t tag);
};

// Thread-local context: handler at 0x58.
struct ThreadContext
{
    uint8_t unk00[0x58];
    BlockHandler* handler;  // 0x58
};

// A block with an optional 16-bit tag at 0x0a (0xffff = none).
struct Block
{
    uint8_t unk00[0x0a];
    uint16_t tag;  // 0x0a
};

// Passes the block to this thread's handler, using its own tag when it has one.
void hclObjectSpaceMeshMeshDeformPNTBOperator_op_delete(Block* block, uint64_t tag)
{
    if (block->tag != 0xffff)
        tag = block->tag;
    ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    context->handler->Handle(block, static_cast<uint32_t>(tag));
}
}   // namespace f4m_141dfddc0

// @f4 0x141dfde00
// hclObjectSpaceMeshMeshDeformPNTBOperator::`scalar deleting destructor'
namespace f4m_141dfde10 {
void hclObjectSpaceMeshMeshDeformPNTBOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclObjectSpaceMeshMeshDeformPNTBOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclObjectSpaceMeshMeshDeformPNTBOperator(void* object, uint32_t flags) {
    hclObjectSpaceMeshMeshDeformPNTBOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 200 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dfde10

// @f4 0x141dfde60
// hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNTB>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dfde70 {
// Memory allocator interface; slot 4 frees a buffer of a given size.
class BufferAllocator
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void FreeBuffer(void* buffer, int size);
};

// A 0x200-byte element.
struct LargeElement
{
    uint8_t data[0x200];
};

// Dynamic array; bit 31 of the capacity word marks storage it does not own.
struct LargeElementArray
{
    LargeElement* data;
    int size;              // 0x08
    int capacityAndFlags;  // 0x0c

    void hkArrayBase_clearAndDeallocate(BufferAllocator* allocator);
};

// Empties the array and releases its storage when owned, leaving it with no buffer.
void LargeElementArray::hkArrayBase_clearAndDeallocate(BufferAllocator* allocator)
{
    size = 0;
    if ((capacityAndFlags & 0x80000000) == 0)
        allocator->FreeBuffer(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(LargeElement));
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfde70

// @f4 0x141dfdec0
// hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dfded0 {
class hkDataAllocator
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Free(void* p, uint32_t count);     // 0x20
};

struct Element_141dfded0
{
    char bytes[1024];
};

struct hkArray_141dfded0
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void hkArrayBase_clearAndDeallocate_2(hkDataAllocator& alloc);

    Element_141dfded0* m_data;          // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0c
};

void hkArray_141dfded0::hkArrayBase_clearAndDeallocate_2(hkDataAllocator& alloc)
{
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(Element_141dfded0));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141dfded0

// @f4 0x141dfdf40
// hkArray<hclObjectSpaceDeformer::LocalBlockPNTB,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dfdf50 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 512);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfdf50

// @f4 0x141dfdfa0
// hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dfdfb0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Elem_141dfdfb0 { char data[1024]; };

struct Arr_141dfdfb0
{
    Elem_141dfdfb0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArray_clearAndDeallocate_2();
};

void Arr_141dfdfb0::hkArray_clearAndDeallocate_2()
{
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(Elem_141dfdfb0));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfdfb0

// @f4 0x142b0cec0
// `dynamic initializer for 'hclObjectSpaceMeshMeshDeformPNTBOperatorClass''   hclobjectspacemeshmeshdeformpntboperatorreflection.cpp:62
namespace f4m_142b0ced0 {
extern const char hclObjectSpaceMeshMeshDeformPNTBOperatorClass_Members[];
extern unsigned char hclObjectSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclObjectSpaceMeshMeshDeformPNTBOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclObjectSpaceMeshMeshDeformPNTBOperatorClass()
{
    hkClass_ctor(hclObjectSpaceMeshMeshDeformPNTBOperatorClass_f, "hclObjectSpaceMeshMeshDeformPNTBOperator", hclObjectSpaceMeshMeshDeformOperatorClass, 200, 0, 0, 0, 0, hclObjectSpaceMeshMeshDeformPNTBOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0ced0

// @f4 0x142b0cf30
// `dynamic initializer for 'hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo''   hclobjectspacemeshmeshdeformpntboperatorreflection.cpp:104
namespace f4m_142b0cf40 {
extern const char* hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo_f;
extern const char* DAT_1465721a8;
extern void* DAT_1465721b0;
extern void* DAT_1465721b8;
extern void* DAT_1465721c0;
extern unsigned __int64 DAT_1465721c8;
void* getVtablehclObjectSpaceMeshMeshDeformPNTBOperator();
void finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator(void* apObject);
void cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator_f(void* apObject);

void init_hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo()
{
	void* pType = getVtablehclObjectSpaceMeshMeshDeformPNTBOperator();
	hclObjectSpaceMeshMeshDeformPNTBOperatorTypeInfo_f = "hclObjectSpaceMeshMeshDeformPNTBOperator";
	DAT_1465721a8 = "!hclObjectSpaceMeshMeshDeformPNTBOperator";
	DAT_1465721b0 = finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator;
	DAT_1465721b8 = cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator_f;
	DAT_1465721c0 = pType;
	DAT_1465721c8 = 0xc8;
}
}   // namespace f4m_142b0cf40
