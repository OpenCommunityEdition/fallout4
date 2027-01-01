#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141e03d40
// cleanupLoadedObjecthclTransitionConstraintSetPerParticle   hcltransitionconstraintsetreflection.cpp:72
namespace f4m_141e03d50 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclTransitionConstraintSetPerParticle_f()
{
}
}   // namespace f4m_141e03d50

// @f4 0x141e03d90
// cleanupLoadedObjecthclTransitionConstraintSet   hcltransitionconstraintsetreflection.cpp:130
namespace f4m_141e03da0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclTransitionConstraintSet_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e03da0

// @f4 0x141e03e00
// hclTransitionConstraintSet::hclTransitionConstraintSet   hcltransitionconstraintset.h:181
namespace f4m_141e03e10 {
// The default constructor of hclTransitionConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (8).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e03e10 {
    NameString_141e03e10() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141e03e10   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclTransitionConstraintSet : public hclConstraintSet {
public:
    hclTransitionConstraintSet();
    virtual ~hclTransitionConstraintSet();
};

hclTransitionConstraintSet::hclTransitionConstraintSet()
{
    type = 8;
}
}   // namespace f4m_141e03e10

// @f4 0x141e03e40
// hkArray<hclTransitionConstraintSet::PerParticle,hkContainerHeapAllocator>::~hkArray<hclTransitionConstraintSet::PerParticle,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e03e50 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141e03e50 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item141e03e50 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141e03e50 {
    Item141e03e50* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_dtor();
};

// hkArray::clearAndDeallocate.
void HavokArray141e03e50::hkArray_dtor()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141e03e50*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141e03e50)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141e03e50

// @f4 0x141e03ec0
// hclTransitionConstraintSet::operator delete   hcltransitionconstraintset.h:87
namespace f4m_141e03ed0 {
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
void hclTransitionConstraintSet_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e03ed0

// @f4 0x141e03f10
// hclTransitionConstraintSet::`scalar deleting destructor'
namespace f4m_141e03f20 {
class HavokHeap
{
public:
    virtual void* BlockAlloc(int32_t size);
    virtual void* BufferAlloc(int32_t& size);
    virtual void BlockFree(void* block, int32_t size);
};

struct HavokThreadMemory
{
    uint8_t routerState[0x58];
    HavokHeap* heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hclTransitionConstraintSet
{
    const void* dispatch;
    uint16_t referenceCount;
    uint16_t allocationSize;
    uint8_t transitionState[0x20 - 0xc];
    void* constraints;
    uint32_t constraintCount;
    int32_t capacityAndFlags;
    uint8_t remainingState[0x48 - 0x30];

    void hclTransitionConstraintSet_dtor();
    hclTransitionConstraintSet* hclTransitionConstraintSet_scalar_deleting_destructor(uint32_t deleteFlags);
};

hclTransitionConstraintSet* hclTransitionConstraintSet::hclTransitionConstraintSet_scalar_deleting_destructor(uint32_t deleteFlags)
{
    hclTransitionConstraintSet_dtor();
    if (deleteFlags & 1)
    {
        const uint16_t storedSize = allocationSize;
        const int32_t size = storedSize == 0xffff ? sizeof(*this) : storedSize;
        HavokThreadMemory* memory = static_cast<HavokThreadMemory*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        memory->heap->BlockFree(this, size);
    }
    return this;
}
}   // namespace f4m_141e03f20

// @f4 0x141e03f70
// hkArrayBase<hclTransitionConstraintSet::PerParticle>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e03f80 {
// Empties a Havok array of 16-byte elements and gives its buffer back to the allocator (unless the buffer is not
// owned), leaving it with no storage.

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* a_data, int32_t a_numBytes);
};

struct hkVector4
{
	float x, y, z, w;
};

struct hkVector4Array
{
	void hkArrayBase_clearAndDeallocate(hkMemoryAllocator* a_allocator);

	hkVector4* data;            // 00
	int32_t size;               // 08
	int32_t capacityAndFlags;   // 0C
};

void hkVector4Array::hkArrayBase_clearAndDeallocate(hkMemoryAllocator* a_allocator)
{
	size = 0;
	if (capacityAndFlags >= 0)
		a_allocator->bufFree(data, (int32_t)((capacityAndFlags & 0x3FFFFFFF) * sizeof(hkVector4)));
	data = 0;
	capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141e03f80

// @f4 0x141e03fe0
// hkArray<hclTransitionConstraintSet::PerParticle,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e03ff0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141e03ff0

// @f4 0x142b0f9c0
// `dynamic initializer for 'hclTransitionConstraintSetClass''   hcltransitionconstraintsetreflection.cpp:114
namespace f4m_142b0f9d0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hclTransitionConstraintSetClass_Members[];
extern unsigned char hclConstraintSetClass[];
extern unsigned char hclTransitionConstraintSetClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hclTransitionConstraintSetClass()
{
    hkClass_ctor(hclTransitionConstraintSetClass_f, "hclTransitionConstraintSet", hclConstraintSetClass, 0x48,
                  0, 0, 0, 0, hclTransitionConstraintSetClass_Members, 6, 0, 0, 0, 1);
}
}   // namespace f4m_142b0f9d0

// @f4 0x142b0fa30
// `dynamic initializer for 'hclTransitionConstraintSetPerParticleClass''   hcltransitionconstraintsetreflection.cpp:62
namespace f4m_142b0fa40 {
extern unsigned char hclTransitionConstraintSet_PerParticleClass_Members[];
extern unsigned char hclTransitionConstraintSetPerParticleClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclTransitionConstraintSetPerParticleClass()
{
    hkClass_ctor(hclTransitionConstraintSetPerParticleClass_f, "hclTransitionConstraintSetPerParticle", 0, 16, 0, 0, 0, 0, hclTransitionConstraintSet_PerParticleClass_Members, 5, 0, 0, 0, 1);
}
}   // namespace f4m_142b0fa40

// @f4 0x142b0faa0
// `dynamic initializer for 'hclTransitionConstraintSetTypeInfo''   hcltransitionconstraintsetreflection.cpp:156
namespace f4m_142b0fab0 {
extern const void* hclTransitionConstraintSetTypeInfo_f;
extern const void* DAT_146573ed8;
extern void (*DAT_146573ee0)();
extern void (*DAT_146573ee8)();
extern void* DAT_146573ef0;
extern unsigned __int64 DAT_146573ef8;
extern char DAT_142ddf4f0[];
extern char DAT_142e8ef18[];
void* getVtablehclTransitionConstraintSet();
void finishLoadedObjecthclTransitionConstraintSet();
void cleanupLoadedObjecthclTransitionConstraintSet_f();

void init_hclTransitionConstraintSetTypeInfo()
{
	void* pResult = getVtablehclTransitionConstraintSet();
	hclTransitionConstraintSetTypeInfo_f = DAT_142ddf4f0;
	DAT_146573ed8 = DAT_142e8ef18;
	DAT_146573ee0 = finishLoadedObjecthclTransitionConstraintSet;
	DAT_146573ee8 = cleanupLoadedObjecthclTransitionConstraintSet_f;
	DAT_146573ef0 = pResult;
	DAT_146573ef8 = 0x48;
}
}   // namespace f4m_142b0fab0
