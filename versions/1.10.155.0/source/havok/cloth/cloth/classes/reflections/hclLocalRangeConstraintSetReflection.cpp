#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <limits.h>
#include <stdint.h>

// @f4 0x141dfbfc0
// cleanupLoadedObjecthclLocalRangeConstraintSetLocalConstraint   hcllocalrangeconstraintsetreflection.cpp:95
namespace f4m_141dfbfd0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclLocalRangeConstraintSetLocalConstraint_f()
{
}
}   // namespace f4m_141dfbfd0

// @f4 0x141dfbfd0
// finishLoadedObjecthclLocalRangeConstraintSet   hcllocalrangeconstraintsetreflection.cpp:147
namespace f4m_141dfbfe0 {
struct Sub10 { int unk00; int unk04; }; // +0x10 subobject
extern "C" void hkStringPtr_ctor(Sub10* p);

// hclConstraintSet: Havok constraint container base (// src: RTTI ??_R0?AVhclConstraintSet@@@8)
struct hclConstraintSet
{
    virtual void vf();
    int unk08;
    int unk0c;
    Sub10 sub10; // +0x10
    hclConstraintSet() { hkStringPtr_ctor(&sub10); }
};

// hclLocalRangeConstraintSet: local-range constraint set (// src: RTTI ??_R0?AVhclLocalRangeConstraintSet@@@8)
struct hclLocalRangeConstraintSet : hclConstraintSet
{
    int field18; // +0x18
    hclLocalRangeConstraintSet() : field18(5) {}
};

void finishLoadedObjecthclLocalRangeConstraintSet_f(hclLocalRangeConstraintSet* p)
{
    if (p)
        new (p) hclLocalRangeConstraintSet();
}
}   // namespace f4m_141dfbfe0

// @f4 0x141dfc010
// cleanupLoadedObjecthclLocalRangeConstraintSet   hcllocalrangeconstraintsetreflection.cpp:153
namespace f4m_141dfc020 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclLocalRangeConstraintSet_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfc020

// @f4 0x141dfc020
// getVtablehclLocalRangeConstraintSet   hcllocalrangeconstraintsetreflection.cpp:157
namespace f4m_141dfc030 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e842b8[];
extern const void* const DAT_142e88af8[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141dfc030 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclLocalRangeConstraintSet_f()
{
    ConstraintSet141dfc030 object;
    object.vftable = DAT_142e842b8;
    hkStringPtr_ctor(object.name, 0);
    return DAT_142e88af8;
}
}   // namespace f4m_141dfc030

// @f4 0x141dfc090
// hclLocalRangeConstraintSet::hclLocalRangeConstraintSet   hcllocalrangeconstraintset.h:137
namespace f4m_141dfc0a0 {
// The default constructor of hclLocalRangeConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (5).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfc0a0 {
    NameString_141dfc0a0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141dfc0a0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclLocalRangeConstraintSet : public hclConstraintSet {
public:
    hclLocalRangeConstraintSet();
    virtual ~hclLocalRangeConstraintSet();
};

hclLocalRangeConstraintSet::hclLocalRangeConstraintSet()
{
    type = 5;
}
}   // namespace f4m_141dfc0a0

// @f4 0x141dfc0d0
// hkArray<hclLocalRangeConstraintSet::LocalConstraint,hkContainerHeapAllocator>::~hkArray<hclLocalRangeConstraintSet::LocalConstraint,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dfc0e0 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141dfc0e0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item141dfc0e0 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141dfc0e0 {
    Item141dfc0e0* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_dtor();
};

// hkArray::clearAndDeallocate.
void HavokArray141dfc0e0::hkArray_dtor()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141dfc0e0*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141dfc0e0)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141dfc0e0

// @f4 0x141dfc150
// hclLocalRangeConstraintSet::operator delete   hcllocalrangeconstraintset.h:30
namespace f4m_141dfc160 {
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
void hclLocalRangeConstraintSet_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfc160

// @f4 0x141dfc1a0
// hclLocalRangeConstraintSet::`scalar deleting destructor'
namespace f4m_141dfc1b0 {
void hclLocalRangeConstraintSet_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclLocalRangeConstraintSet; REASONED destroys the object and conditionally releases its storage.
void* DeletehclLocalRangeConstraintSet(void* object, uint32_t flags) {
    hclLocalRangeConstraintSet_dtor(object);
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
}   // namespace f4m_141dfc1b0

// @f4 0x141dfc200
// hkArrayBase<hclLocalRangeConstraintSet::LocalConstraint>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dfc210 {
struct Element { void* agent; void* collidable; };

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
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141dfc210

// @f4 0x141dfc270
// hkArray<hclLocalRangeConstraintSet::LocalConstraint,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dfc280 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141dfc280 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item141dfc280 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141dfc280 {
    Item141dfc280* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate();
};

// hkArray::clearAndDeallocate.
void HavokArray141dfc280::hkArray_clearAndDeallocate()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141dfc280*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141dfc280)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141dfc280

// @f4 0x142b0c8f0
// `dynamic initializer for 'hclLocalRangeConstraintSetClass''   hcllocalrangeconstraintsetreflection.cpp:137
namespace f4m_142b0c900 {
extern unsigned char hclLocalRangeConstraintSetEnums[];
extern unsigned char hclLocalRangeConstraintSetClass_Members_f[];
extern unsigned char hclConstraintSetClass[];
extern unsigned char hclLocalRangeConstraintSetClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclLocalRangeConstraintSetClass()
{
    hkClass_ctor(hclLocalRangeConstraintSetClass_f, "hclLocalRangeConstraintSet", hclConstraintSetClass, 64, 0, 0, hclLocalRangeConstraintSetEnums, 2, hclLocalRangeConstraintSetClass_Members_f, 5, 0, 0, 0, 3);
}
}   // namespace f4m_142b0c900

// @f4 0x142b0c960
// `dynamic initializer for 'hclLocalRangeConstraintSetClass_Members''   hcllocalrangeconstraintsetreflection.cpp:119
namespace f4m_142b0c970 {
extern uint64_t hclLocalRangeConstraintSetShapeTypeEnum;
extern uint64_t DAT_143860608;

// src: REASONED; Copies the static scalar value.
void init_hclLocalRangeConstraintSetClass_Members() {
    DAT_143860608 = hclLocalRangeConstraintSetShapeTypeEnum;
}
}   // namespace f4m_142b0c970

// @f4 0x142b0c970
// `dynamic initializer for 'hclLocalRangeConstraintSetLocalConstraintClass''   hcllocalrangeconstraintsetreflection.cpp:85
namespace f4m_142b0c980 {
extern unsigned char hclLocalRangeConstraintSet_LocalConstraintClass_Members[];
extern unsigned char hclLocalRangeConstraintSetLocalConstraintClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclLocalRangeConstraintSetLocalConstraintClass()
{
    hkClass_ctor(hclLocalRangeConstraintSetLocalConstraintClass_f, "hclLocalRangeConstraintSetLocalConstraint", 0, 16, 0, 0, 0, 0, hclLocalRangeConstraintSet_LocalConstraintClass_Members, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c980

// @f4 0x142b0c9d0
// `dynamic initializer for 'hclLocalRangeConstraintSetTypeInfo''   hcllocalrangeconstraintsetreflection.cpp:179
namespace f4m_142b0c9e0 {
typedef void (*FinishObject)(void*, int);
typedef void (*CleanupObject)(void*);

struct ClothTypeInfo
{
    const char* name;
    const char* scopedName;
    FinishObject finish;
    CleanupObject cleanup;
    const void* vtable;
    size_t size;

    void Initialize(const char* typeName, const char* scopedTypeName, FinishObject finishObject,
                    CleanupObject cleanupObject, const void* virtualTable, size_t objectSize)
    {
        name = typeName;
        scopedName = scopedTypeName;
        finish = finishObject;
        cleanup = cleanupObject;
        vtable = virtualTable;
        size = objectSize;
    }
};

extern ClothTypeInfo hclLocalRangeConstraintSetTypeInfo_f;
void finishLoadedObjecthclLocalRangeConstraintSet_f(void* object, int finishing);
void cleanupLoadedObjecthclLocalRangeConstraintSet_2(void* object);
const void* getVtablehclLocalRangeConstraintSet_f();

void init_hclLocalRangeConstraintSetTypeInfo()
{
    hclLocalRangeConstraintSetTypeInfo_f.Initialize("hclLocalRangeConstraintSet", "!hclLocalRangeConstraintSet",
                             finishLoadedObjecthclLocalRangeConstraintSet_f, cleanupLoadedObjecthclLocalRangeConstraintSet_2, getVtablehclLocalRangeConstraintSet_f(), 0x40);
}
}   // namespace f4m_142b0c9e0
