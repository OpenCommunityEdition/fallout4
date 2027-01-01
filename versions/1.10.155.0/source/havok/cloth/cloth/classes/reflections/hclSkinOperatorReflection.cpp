#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141e014f0
// cleanupLoadedObjecthclSkinOperatorBoneInfluence   hclskinoperatorreflection.cpp:84
namespace f4m_141e01500 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclSkinOperatorBoneInfluence_f()
{
}
}   // namespace f4m_141e01500

// @f4 0x141e01540
// cleanupLoadedObjecthclSkinOperator   hclskinoperatorreflection.cpp:153
namespace f4m_141e01550 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclSkinOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e01550

// @f4 0x141e015b0
// hclSkinOperator::hclSkinOperator   hclskinoperator.h:173
namespace f4m_141e015c0 {
// The default constructor of hclSkinOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (8).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e015c0 {
    NameString_141e015c0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141e015c0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclSkinOperator : public hclOperator {
public:
    hclSkinOperator();
    virtual ~hclSkinOperator();
};

hclSkinOperator::hclSkinOperator()
{
    type = 8;
}
}   // namespace f4m_141e015c0

// @f4 0x141e015f0
// hkArray<hclSkinOperator::BoneInfluence,hkContainerHeapAllocator>::~hkArray<hclSkinOperator::BoneInfluence,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e01600 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 2);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141e01600

// @f4 0x141e01670
// hclSkinOperator::operator delete   hclskinoperator.h:37
namespace f4m_141e01680 {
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
void hclSkinOperator_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e01680

// @f4 0x141e016c0
// hclSkinOperator::`scalar deleting destructor'
namespace f4m_141e016d0 {
void hclSkinOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclSkinOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclSkinOperator(void* object, uint32_t flags) {
    hclSkinOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 120 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141e016d0

// @f4 0x141e01720
// hkArrayBase<hclSkinOperator::BoneInfluence>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e01730 {
typedef unsigned short Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, unsigned);
};
struct Array {
    Element* data;
    int count;
    unsigned capacity;
    void hkArrayBase_clearAndDeallocate(Allocator* allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate(Allocator* allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator->ReturnMemory(data, (capacity & 0x3fffffff) * 2);
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141e01730

// @f4 0x141e01790
// hkArray<hclSkinOperator::BoneInfluence,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e017a0 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 2);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141e017a0

// @f4 0x142b0e800
// `dynamic initializer for 'hclSkinOperatorBoneInfluenceClass''   hclskinoperatorreflection.cpp:74
namespace f4m_142b0e810 {
extern unsigned char hclSkinOperator_BoneInfluenceClass_Members[];
extern unsigned char hclSkinOperatorBoneInfluenceClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclSkinOperatorBoneInfluenceClass()
{
    hkClass_ctor(hclSkinOperatorBoneInfluenceClass_f, "hclSkinOperatorBoneInfluence", 0, 2, 0, 0, 0, 0, hclSkinOperator_BoneInfluenceClass_Members, 2, 0, 0, 0, 2);
}
}   // namespace f4m_142b0e810

// @f4 0x142b0e870
// `dynamic initializer for 'hclSkinOperatorClass''   hclskinoperatorreflection.cpp:137
namespace f4m_142b0e880 {
extern unsigned char hclSkinOperatorEnums[];
extern unsigned char hclSkinOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclSkinOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclSkinOperatorClass()
{
    hkClass_ctor(hclSkinOperatorClass_f, "hclSkinOperator", hclOperatorClass, 120, 0, 0, hclSkinOperatorEnums, 1, hclSkinOperatorClass_Members, 16, 0, 0, 0, 4);
}
}   // namespace f4m_142b0e880

// @f4 0x142b0e8e0
// `dynamic initializer for 'hclSkinOperatorTypeInfo''   hclskinoperatorreflection.cpp:179
namespace f4m_142b0e8f0 {
extern const void* hclSkinOperatorTypeInfo_f;
extern const void* DAT_1465732f8;
extern void (*DAT_146573300)();
extern void (*DAT_146573308)();
extern void* DAT_146573310;
extern unsigned __int64 DAT_146573318;
extern char DAT_142ddfe60[];
extern char DAT_142e8ca60[];
void* getVtablehclSkinOperator();
void finishLoadedObjecthclSkinOperator();
void cleanupLoadedObjecthclSkinOperator_f();

void init_hclSkinOperatorTypeInfo()
{
	void* pResult = getVtablehclSkinOperator();
	hclSkinOperatorTypeInfo_f = DAT_142ddfe60;
	DAT_1465732f8 = DAT_142e8ca60;
	DAT_146573300 = finishLoadedObjecthclSkinOperator;
	DAT_146573308 = cleanupLoadedObjecthclSkinOperator_f;
	DAT_146573310 = pResult;
	DAT_146573318 = 0x78;
}
}   // namespace f4m_142b0e8f0
