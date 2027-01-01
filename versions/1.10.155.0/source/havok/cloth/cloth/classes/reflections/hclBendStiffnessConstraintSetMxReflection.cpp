#include "f4_common.h"


// @f4 0x141df50e0
// cleanupLoadedObjecthclBendStiffnessConstraintSetMxBatch   hclbendstiffnessconstraintsetmxreflection.cpp:81
namespace f4m_141df50f0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclBendStiffnessConstraintSetMxBatch_f()
{
}
}   // namespace f4m_141df50f0

// @f4 0x141df50f0
// cleanupLoadedObjecthclBendStiffnessConstraintSetMxSingle   hclbendstiffnessconstraintsetmxreflection.cpp:139
namespace f4m_141df5100 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclBendStiffnessConstraintSetMxSingle_f()
{
}
}   // namespace f4m_141df5100

// @f4 0x141df5140
// cleanupLoadedObjecthclBendStiffnessConstraintSetMx   hclbendstiffnessconstraintsetmxreflection.cpp:195
namespace f4m_141df5150 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBendStiffnessConstraintSetMx_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df5150

// @f4 0x141df51e0
// hclBendStiffnessConstraintSetMx::hclBendStiffnessConstraintSetMx   hclbendstiffnessconstraintsetmx.h:126
namespace f4m_141df51f0 {
// The default constructor of hclBendStiffnessConstraintSetMx: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (16).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df51f0 {
    NameString_141df51f0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141df51f0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBendStiffnessConstraintSetMx : public hclConstraintSet {
public:
    hclBendStiffnessConstraintSetMx();
    virtual ~hclBendStiffnessConstraintSetMx();
};

hclBendStiffnessConstraintSetMx::hclBendStiffnessConstraintSetMx()
{
    type = 16;
}
}   // namespace f4m_141df51f0

// @f4 0x141df5220
// hkArray<hclBendStiffnessConstraintSetMx::Batch,hkContainerHeapAllocator>::~hkArray<hclBendStiffnessConstraintSetMx::Batch,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df5230 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 768);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df5230

// @f4 0x141df5280
// hkArray<hclBendStiffnessConstraintSetMx::Single,hkContainerHeapAllocator>::~hkArray<hclBendStiffnessConstraintSetMx::Single,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df5290 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df5290

// @f4 0x141df5300
// hclBendStiffnessConstraintSetMx::~hclBendStiffnessConstraintSetMx
namespace f4m_141df5310 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
struct Object{void* field00;void* field08;void* field10;void* field18;ArrayStorage first;ArrayStorage second;void hclConstraintSet_dtor();void hclBendStiffnessConstraintSetMx_dtor();};void Object::hclBendStiffnessConstraintSetMx_dtor(){second.release(48);first.release(768);hclConstraintSet_dtor();}
}   // namespace f4m_141df5310

// @f4 0x141df53a0
// hclBendStiffnessConstraintSetMx::operator delete   hclbendstiffnessconstraintsetmx.h:31
namespace f4m_141df53b0 {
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
void hclBendStiffnessConstraintSetMx_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df53b0

// @f4 0x141df53f0
// hclBendStiffnessConstraintSetMx::`scalar deleting destructor'
namespace f4m_141df5400 {
void hclBendStiffnessConstraintSetMx_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBendStiffnessConstraintSetMx; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBendStiffnessConstraintSetMx(void* object, uint32_t flags) {
    hclBendStiffnessConstraintSetMx_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 72 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141df5400

// @f4 0x141df5450
// hkArrayBase<hclBendStiffnessConstraintSetMx::Batch>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df5460 {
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
class hclBendStiffnessConstraintSetMx {
public:
    // class key unknown (no RTTI)
    struct Batch {
        uint8_t data[0x300];  // src: reasoned (the size the code uses)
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
void hkArrayBase<hclBendStiffnessConstraintSetMx::Batch>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclBendStiffnessConstraintSetMx::Batch)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141df5460

// @f4 0x141df54a0
// hkArrayBase<hclBendStiffnessConstraintSetMx::Single>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df54b0 {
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
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};

// src: New Vegas Havok array release reference.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141df54b0

// @f4 0x141df5510
// hkArray<hclBendStiffnessConstraintSetMx::Batch,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df5520 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 768);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df5520

// @f4 0x141df5570
// hkArray<hclBendStiffnessConstraintSetMx::Single,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df5580 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141df5580

// @f4 0x142b0afe0
// `dynamic initializer for 'hclBendStiffnessConstraintSetMxBatchClass''   hclbendstiffnessconstraintsetmxreflection.cpp:71
namespace f4m_142b0aff0 {
extern unsigned char hclBendStiffnessConstraintSetMx_BatchClass_Members[];
extern unsigned char hclBendStiffnessConstraintSetMxBatchClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBendStiffnessConstraintSetMxBatchClass()
{
    hkClass_ctor(hclBendStiffnessConstraintSetMxBatchClass_f, "hclBendStiffnessConstraintSetMxBatch", 0, 768, 0, 0, 0, 0, hclBendStiffnessConstraintSetMx_BatchClass_Members, 14, 0, 0, 0, 0);
}
}   // namespace f4m_142b0aff0

// @f4 0x142b0b040
// `dynamic initializer for 'hclBendStiffnessConstraintSetMxClass''   hclbendstiffnessconstraintsetmxreflection.cpp:179
namespace f4m_142b0b050 {
extern unsigned char hclBendStiffnessConstraintSetMxClass_Members[];
extern unsigned char hclConstraintSetClass[];
extern unsigned char hclBendStiffnessConstraintSetMxClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBendStiffnessConstraintSetMxClass()
{
    hkClass_ctor(hclBendStiffnessConstraintSetMxClass_f, "hclBendStiffnessConstraintSetMx", hclConstraintSetClass, 72, 0, 0, 0, 0, hclBendStiffnessConstraintSetMxClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b0b050

// @f4 0x142b0b0b0
// `dynamic initializer for 'hclBendStiffnessConstraintSetMxSingleClass''   hclbendstiffnessconstraintsetmxreflection.cpp:129
namespace f4m_142b0b0c0 {
extern unsigned char hclBendStiffnessConstraintSetMx_SingleClass_Members[];
extern unsigned char hclBendStiffnessConstraintSetMxSingleClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBendStiffnessConstraintSetMxSingleClass()
{
    hkClass_ctor(hclBendStiffnessConstraintSetMxSingleClass_f, "hclBendStiffnessConstraintSetMxSingle", 0, 48, 0, 0, 0, 0, hclBendStiffnessConstraintSetMx_SingleClass_Members, 14, 0, 0, 0, 0);
}
}   // namespace f4m_142b0b0c0

// @f4 0x142b0b110
// `dynamic initializer for 'hclBendStiffnessConstraintSetMxTypeInfo''   hclbendstiffnessconstraintsetmxreflection.cpp:221
namespace f4m_142b0b120 {
extern const void* hclBendStiffnessConstraintSetMxTypeInfo_f;
extern const void* DAT_146570e68;
extern void (*DAT_146570e70)();
extern void (*DAT_146570e78)();
extern void* DAT_146570e80;
extern unsigned __int64 DAT_146570e88;
extern char DAT_142e85680[];
extern char DAT_142e856a0[];
void* getVtablehclBendStiffnessConstraintSetMx();
void finishLoadedObjecthclBendStiffnessConstraintSetMx();
void cleanupLoadedObjecthclBendStiffnessConstraintSetMx_f();

void init_hclBendStiffnessConstraintSetMxTypeInfo()
{
	void* pResult = getVtablehclBendStiffnessConstraintSetMx();
	hclBendStiffnessConstraintSetMxTypeInfo_f = DAT_142e85680;
	DAT_146570e68 = DAT_142e856a0;
	DAT_146570e70 = finishLoadedObjecthclBendStiffnessConstraintSetMx;
	DAT_146570e78 = cleanupLoadedObjecthclBendStiffnessConstraintSetMx_f;
	DAT_146570e80 = pResult;
	DAT_146570e88 = 0x48;
}
}   // namespace f4m_142b0b120
