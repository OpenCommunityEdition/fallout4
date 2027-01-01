#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141df4d00
// cleanupLoadedObjecthclBendStiffnessConstraintSetLink   hclbendstiffnessconstraintsetreflection.cpp:76
namespace f4m_141df4d10 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclBendStiffnessConstraintSetLink_f()
{
}
}   // namespace f4m_141df4d10

// @f4 0x141df4d50
// cleanupLoadedObjecthclBendStiffnessConstraintSet   hclbendstiffnessconstraintsetreflection.cpp:131
namespace f4m_141df4d60 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBendStiffnessConstraintSet_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df4d60

// @f4 0x141df4d60
// getVtablehclBendStiffnessConstraintSet   hclbendstiffnessconstraintsetreflection.cpp:135
namespace f4m_141df4d70 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e842b8[];
extern const void* const DAT_142e84f08[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141df4d70 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclBendStiffnessConstraintSet_f()
{
    ConstraintSet141df4d70 object;
    object.vftable = DAT_142e842b8;
    hkStringPtr_ctor(object.name, 0);
    return DAT_142e84f08;
}
}   // namespace f4m_141df4d70

// @f4 0x141df4dc0
// hclBendStiffnessConstraintSet::hclBendStiffnessConstraintSet   hclbendstiffnessconstraintset.h:103
namespace f4m_141df4dd0 {
// The default constructor of hclBendStiffnessConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (4).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df4dd0 {
    NameString_141df4dd0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141df4dd0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBendStiffnessConstraintSet : public hclConstraintSet {
public:
    hclBendStiffnessConstraintSet();
    virtual ~hclBendStiffnessConstraintSet();
};

hclBendStiffnessConstraintSet::hclBendStiffnessConstraintSet()
{
    type = 4;
}
}   // namespace f4m_141df4dd0

// @f4 0x141df4e00
// hkArray<hclBendStiffnessConstraintSet::Link,hkContainerHeapAllocator>::~hkArray<hclBendStiffnessConstraintSet::Link,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df4e10 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df4e10

// @f4 0x141df4e70
// hclBendStiffnessConstraintSet::~hclBendStiffnessConstraintSet
namespace f4m_141df4e80 {
// One element of the Havok array (0x20 bytes).  src: reasoned name
struct HavokElement {
    char pad00[0x20];
};

// A Havok dynamic array: data, element count and the packed
// capacity-and-flags word.  src: reasoned name
struct HavokArray {
    HavokElement* data;    // +0x00
    int32_t size;          // +0x08
    int32_t capacityAndFlags;  // +0x0c
};

// The memory system's virtual interface; slot 4 releases a block.
// src: reasoned name
struct MemorySystemVtable {
    void* slot0;
    void* slot1;
    void* slot2;
    void* slot3;
    void (*deallocate)(void* self, void* block, uint32_t bytes);  // +0x20
};

// The global memory system.  src: reasoned name
struct MemorySystem {
    MemorySystemVtable* vtable;
};

extern "C" char hkContainerHeapAllocator_s_alloc[];

// Continues the base class destruction.  src: reasoned name
extern "C" void hclConstraintSet_dtor(void* self);

// An object holding the array at +0x20.  src: reasoned name
struct ArrayOwner {
    char pad00[0x20];
    HavokArray array;  // +0x20
};

// Releases the array's block and resets it to the empty state, then destroys
// the base object.  src: reasoned name
void ReleaseArray(ArrayOwner* self)
{
    self->array.size = 0;

    if (self->array.capacityAndFlags >= 0) {
        int32_t capacity = self->array.capacityAndFlags & 0x3fffffff;
        ((MemorySystem*)hkContainerHeapAllocator_s_alloc)->vtable->deallocate(
            hkContainerHeapAllocator_s_alloc, self->array.data,
            (uint32_t)(capacity * sizeof(HavokElement)));
    }

    self->array.data = NULL;
    self->array.capacityAndFlags = (int32_t)0x80000000;
    hclConstraintSet_dtor(self);
}
}   // namespace f4m_141df4e80

// @f4 0x141df4ee0
// hclBendStiffnessConstraintSet::operator delete   hclbendstiffnessconstraintset.h:31
namespace f4m_141df4ef0 {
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
void hclBendStiffnessConstraintSet_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df4ef0

// @f4 0x141df4f30
// hclBendStiffnessConstraintSet::`scalar deleting destructor'
namespace f4m_141df4f40 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern unsigned hkMemoryRouter_s_memoryRouter;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct Callback{virtual void v0();virtual void v1();virtual void Notify(void*,unsigned);};struct ThreadData{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;Callback* callback;};struct Owner{void* vtable;unsigned short field08,size;unsigned field0c;void* field10;void* field18;ArrayStorage array;void* field30;void hclConstraintSet_dtor();Owner* hclBendStiffnessConstraintSet_scalar_deleting_destructor(unsigned);};Owner* Owner::hclBendStiffnessConstraintSet_scalar_deleting_destructor(unsigned flags){array.release(32);hclConstraintSet_dtor();if(flags&1){unsigned bytes=size==0xffff?0x38:size;ThreadData* thread=(ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);thread->callback->Notify(this,bytes);}return this;}
}   // namespace f4m_141df4f40

// @f4 0x141df4fd0
// hkArrayBase<hclBendStiffnessConstraintSet::Link>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df4fe0 {
struct Element { const char* name; int type; const char* valueClass; int flags; };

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
}   // namespace f4m_141df4fe0

// @f4 0x141df5040
// hkArray<hclBendStiffnessConstraintSet::Link,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df5050 {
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
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df5050

// @f4 0x142b0aea0
// `dynamic initializer for 'hclBendStiffnessConstraintSetClass''   hclbendstiffnessconstraintsetreflection.cpp:115
namespace f4m_142b0aeb0 {
extern unsigned char hclBendStiffnessConstraintSetClass_Members[];
extern unsigned char hclConstraintSetClass[];
extern unsigned char hclBendStiffnessConstraintSetClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBendStiffnessConstraintSetClass()
{
    hkClass_ctor(hclBendStiffnessConstraintSetClass_f, "hclBendStiffnessConstraintSet", hclConstraintSetClass, 56, 0, 0, 0, 0, hclBendStiffnessConstraintSetClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0aeb0

// @f4 0x142b0af10
// `dynamic initializer for 'hclBendStiffnessConstraintSetLinkClass''   hclbendstiffnessconstraintsetreflection.cpp:66
namespace f4m_142b0af20 {
struct HavokClass;
struct HavokMember;

extern HavokClass hclBendStiffnessConstraintSetLinkClass_f;
extern const HavokMember hclBendStiffnessConstraintSet_LinkClass_Members[];

void hkClass_ctor(HavokClass* type, const char* name, const HavokClass* parent,
    int32_t objectSize, const void* implementedInterfaces, int32_t interfaceCount,
    const void* enums, int32_t enumCount, const HavokMember* members, int32_t memberCount,
    const void* defaults, const void* attributes, uint32_t flags, int32_t version);

void init_hclBendStiffnessConstraintSetLinkClass()
{
    hkClass_ctor(&hclBendStiffnessConstraintSetLinkClass_f, "hclBendStiffnessConstraintSetLink",
        0, 32, 0, 0, 0, 0, hclBendStiffnessConstraintSet_LinkClass_Members, 10, 0, 0, 0, 1);
}
}   // namespace f4m_142b0af20

// @f4 0x142b0af80
// `dynamic initializer for 'hclBendStiffnessConstraintSetTypeInfo''   hclbendstiffnessconstraintsetreflection.cpp:157
namespace f4m_142b0af90 {
extern const void* hclBendStiffnessConstraintSetTypeInfo_f;
extern const void* DAT_146570d48;
extern void (*DAT_146570d50)();
extern void (*DAT_146570d58)();
extern void* DAT_146570d60;
extern unsigned __int64 DAT_146570d68;
extern char DAT_142e84fa8[];
extern char DAT_142e84fc8[];
void* getVtablehclBendStiffnessConstraintSet_f();
void finishLoadedObjecthclBendStiffnessConstraintSet();
void cleanupLoadedObjecthclBendStiffnessConstraintSet_f();

void init_hclBendStiffnessConstraintSetTypeInfo()
{
	void* pResult = getVtablehclBendStiffnessConstraintSet_f();
	hclBendStiffnessConstraintSetTypeInfo_f = DAT_142e84fa8;
	DAT_146570d48 = DAT_142e84fc8;
	DAT_146570d50 = finishLoadedObjecthclBendStiffnessConstraintSet;
	DAT_146570d58 = cleanupLoadedObjecthclBendStiffnessConstraintSet_f;
	DAT_146570d60 = pResult;
	DAT_146570d68 = 0x38;
}
}   // namespace f4m_142b0af90
