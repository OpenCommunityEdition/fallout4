#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141df3ee0
// cleanupLoadedObjecthclAntiPinchConstraintSetPerParticle   hclantipinchconstraintsetreflection.cpp:70
namespace f4m_141df3ef0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclAntiPinchConstraintSetPerParticle_f()
{
}
}   // namespace f4m_141df3ef0

// @f4 0x141df3f30
// cleanupLoadedObjecthclAntiPinchConstraintSet   hclantipinchconstraintsetreflection.cpp:127
namespace f4m_141df3f40 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclAntiPinchConstraintSet_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df3f40

// @f4 0x141df3f40
// getVtablehclAntiPinchConstraintSet   hclantipinchconstraintsetreflection.cpp:131
namespace f4m_141df3f50 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e842b8[];
extern const void* const DAT_142e84318[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141df3f50 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclAntiPinchConstraintSet_f()
{
    ConstraintSet141df3f50 object;
    object.vftable = DAT_142e842b8;
    hkStringPtr_ctor(object.name, 0);
    return DAT_142e84318;
}
}   // namespace f4m_141df3f50

// @f4 0x141df3fb0
// hclAntiPinchConstraintSet::hclAntiPinchConstraintSet   hclantipinchconstraintset.h:159
namespace f4m_141df3fc0 {
// The default constructor of hclAntiPinchConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (19).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df3fc0 {
    NameString_141df3fc0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141df3fc0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclAntiPinchConstraintSet : public hclConstraintSet {
public:
    hclAntiPinchConstraintSet();
    virtual ~hclAntiPinchConstraintSet();
};

hclAntiPinchConstraintSet::hclAntiPinchConstraintSet()
{
    type = 19;
}
}   // namespace f4m_141df3fc0

// @f4 0x141df3ff0
// hclConstraintSet::hclConstraintSet   hclconstraintset.h:133
namespace f4m_141df4000 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
	unsigned int u18;
};
extern void* DAT_142e842b8[];
void hkStringPtr_ctor(void* apThis);

Object* hclConstraintSet_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142e842b8;
	hkStringPtr_ctor(&apThis->k10);
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_141df4000

// @f4 0x141df4020
// hkArray<hclAntiPinchConstraintSet::PerParticle,hkContainerHeapAllocator>::~hkArray<hclAntiPinchConstraintSet::PerParticle,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141df4030 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkArray_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141df4030

// @f4 0x141df40a0
// hclAntiPinchConstraintSet::operator delete   hclantipinchconstraintset.h:75
namespace f4m_141df40b0 {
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
void hclAntiPinchConstraintSet_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df40b0

// @f4 0x141df40f0
// hclConstraintSet::operator delete   hclconstraintset.h:39
namespace f4m_141df4100 {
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
void hclConstraintSet_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df4100

// @f4 0x141df4150
// hclAntiPinchConstraintSet::`scalar deleting destructor'
namespace f4m_141df4160 {
void hclAntiPinchConstraintSet_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclAntiPinchConstraintSet; REASONED destroys the object and conditionally releases its storage.
void* DeletehclAntiPinchConstraintSet(void* object, uint32_t flags) {
    hclAntiPinchConstraintSet_dtor(object);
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
}   // namespace f4m_141df4160

// @f4 0x141df41b0
// hclConstraintSet::`scalar deleting destructor'
namespace f4m_141df41c0 {
void hclConstraintSet_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclConstraintSet; REASONED destroys the object and conditionally releases its storage.
void* DeletehclConstraintSet(void* object, uint32_t flags) {
    hclConstraintSet_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 32 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141df41c0

// @f4 0x141df4210
// hkArrayBase<hclAntiPinchConstraintSet::PerParticle>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141df4220 {
// Havok memory allocator interface as the game links it (Havok 2014.1.0-r1).
// Only the members this array code needs; bufFree is the 4th dispatch slot.
class hkMemoryAllocator { // src: reasoned
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

// One entry of the anti-pinch per-particle constraint data (4 bytes).
struct hclAntiPinchConstraintSet_Particle { // src: PDB 1.10.155
	unsigned int particleIndex;
};

// hkArrayBase<T> storage block as laid out in the executable.
struct hkArrayBaseParticleArray { // src: PDB 1.10.155
	hclAntiPinchConstraintSet_Particle* m_data;      // +0x00
	int m_size;                                      // +0x08
	int m_capacityAndFlags;                          // +0x0C
};

// hkArrayBase<hclAntiPinchConstraintSet::PerParticle>::_clearAndDeallocate // src: PDB 1.10.155
void hkArrayBase_clearAndDeallocate(hkArrayBaseParticleArray* array, hkMemoryAllocator* alloc)
{
	int capacityAndFlags = array->m_capacityAndFlags;
	array->m_size = 0;
	if (capacityAndFlags >= 0) {
		int numBytes = (capacityAndFlags & 0x3FFFFFFF) * 4;
		alloc->bufFree(array->m_data, numBytes);
		array->m_data = nullptr;
		array->m_capacityAndFlags = 0x80000000;
	} else {
		array->m_data = nullptr;
		array->m_capacityAndFlags = 0x80000000;
	}
}
}   // namespace f4m_141df4220

// @f4 0x141df4280
// hkArray<hclAntiPinchConstraintSet::PerParticle,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141df4290 {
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
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141df4290

// @f4 0x142b0a9d0
// `dynamic initializer for 'hclAntiPinchConstraintSetClass''   hclantipinchconstraintsetreflection.cpp:111
namespace f4m_142b0a9e0 {
extern unsigned char hclAntiPinchConstraintSetClass_Members[];
extern unsigned char hclConstraintSetClass[];
extern unsigned char hclAntiPinchConstraintSetClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclAntiPinchConstraintSetClass()
{
    hkClass_ctor(hclAntiPinchConstraintSetClass_f, "hclAntiPinchConstraintSet", hclConstraintSetClass, 64, 0, 0, 0, 0, hclAntiPinchConstraintSetClass_Members, 5, 0, 0, 0, 1);
}
}   // namespace f4m_142b0a9e0

// @f4 0x142b0aa40
// `dynamic initializer for 'hclAntiPinchConstraintSetPerParticleClass''   hclantipinchconstraintsetreflection.cpp:60
namespace f4m_142b0aa50 {
extern unsigned char hclAntiPinchConstraintSet_PerParticleClass_Members[];
extern unsigned char hclAntiPinchConstraintSetPerParticleClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclAntiPinchConstraintSetPerParticleClass()
{
    hkClass_ctor(hclAntiPinchConstraintSetPerParticleClass_f, "hclAntiPinchConstraintSetPerParticle", 0, 4, 0, 0, 0, 0, hclAntiPinchConstraintSet_PerParticleClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0aa50

// @f4 0x142b0aab0
// `dynamic initializer for 'hclAntiPinchConstraintSetTypeInfo''   hclantipinchconstraintsetreflection.cpp:153
namespace f4m_142b0aac0 {
extern const char* hclAntiPinchConstraintSetTypeInfo_f;
extern const char* DAT_1465709e8;
extern void* DAT_1465709f0;
extern void* DAT_1465709f8;
extern void* DAT_146570a00;
extern unsigned __int64 DAT_146570a08;
void* getVtablehclAntiPinchConstraintSet_f();
void finishLoadedObjecthclAntiPinchConstraintSet(void* apObject);
void cleanupLoadedObjecthclAntiPinchConstraintSet_f(void* apObject);

void init_hclAntiPinchConstraintSetTypeInfo()
{
	void* pType = getVtablehclAntiPinchConstraintSet_f();
	hclAntiPinchConstraintSetTypeInfo_f = "hclAntiPinchConstraintSet";
	DAT_1465709e8 = "!hclAntiPinchConstraintSet";
	DAT_1465709f0 = finishLoadedObjecthclAntiPinchConstraintSet;
	DAT_1465709f8 = cleanupLoadedObjecthclAntiPinchConstraintSet_f;
	DAT_146570a00 = pType;
	DAT_146570a08 = 0x40;
}
}   // namespace f4m_142b0aac0
