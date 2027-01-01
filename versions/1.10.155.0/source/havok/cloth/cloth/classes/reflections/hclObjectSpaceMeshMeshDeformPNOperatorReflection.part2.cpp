#include "f4_common.h"
#include <limits.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141dfce90
// finishLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator   hclobjectspacemeshmeshdeformpnoperatorreflection.cpp:72
namespace f4m_141dfcea0 {
extern const void* DAT_142e858f8[];
extern const void* DAT_142e89308[];

struct OperatorName
{
    void* value;
};

void hkStringPtr_ctor(OperatorName* name) throw();

struct ClothOperator
{
    const void* dispatch;
    int32_t references;
    uint32_t memoryFlags;
    OperatorName name;
    uint32_t deformFlags;

    ClothOperator() throw()
    {
        dispatch = DAT_142e858f8;
        hkStringPtr_ctor(&name);
        dispatch = DAT_142e89308;
        deformFlags = 0x1f;
    }
};

void finishLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator_f(void* storage)
{
    if (storage)
        new (storage) ClothOperator;
}
}   // namespace f4m_141dfcea0

// @f4 0x141dfced0
// cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator   hclobjectspacemeshmeshdeformpnoperatorreflection.cpp:78
namespace f4m_141dfcee0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfcee0

// @f4 0x141dfcee0
// getVtablehclObjectSpaceMeshMeshDeformPNOperator   hclobjectspacemeshmeshdeformpnoperatorreflection.cpp:82
namespace f4m_141dfcef0 {
// Havok class reflection: builds a throw-away instance in finish-loading mode on the stack and returns the
// vtable pointer it was given, so the registry can bind loaded objects to the class.

struct hkFinishLoadedObjectFlag
{
	hkFinishLoadedObjectFlag() :
		finishing(0)
	{
	}

	int32_t finishing;  // 00
};

struct hkStringPtr
{
	const char* stringAndFlag;  // 00
};

void hkStringPtr_ctor(hkStringPtr* a_string, hkFinishLoadedObjectFlag a_flag);

class hclOperator
{
public:
	hclOperator(hkFinishLoadedObjectFlag a_flag)
	{
		hkStringPtr_ctor(&name, a_flag);
	}

	virtual void getClassType();

	uint32_t memSizeAndFlags;  // 08
	hkStringPtr name;          // 10
	uint32_t operatorID;       // 18
	uint32_t type;             // 1C
};

class hclObjectSpaceMeshMeshDeformPNOperator : public hclOperator
{
public:
	hclObjectSpaceMeshMeshDeformPNOperator(hkFinishLoadedObjectFlag a_flag) :
		hclOperator(a_flag)
	{
	}

	virtual void getClassType();

	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	uint64_t unk90;  // 90
	uint64_t unk98;  // 98
	uint64_t unkA0;  // A0
	uint64_t unkA8;  // A8
	uint64_t unkB0;  // B0
	uint64_t unkB8;  // B8
	uint64_t unkC0;  // C0
	uint64_t unkC8;  // C8
};

// src: Havok class reflection boilerplate (getVtable<class>), class from RTTI
const void* getVtablehclObjectSpaceMeshMeshDeformPNOperator()
{
	hkFinishLoadedObjectFlag flag;
	hclObjectSpaceMeshMeshDeformPNOperator instance(flag);
	return *reinterpret_cast<void**>(&instance);
}
}   // namespace f4m_141dfcef0

// @f4 0x141dfd050
// hclObjectSpaceMeshMeshDeformOperator::hclObjectSpaceMeshMeshDeformOperator   hclobjectspacemeshmeshdeformoperator.h:105
namespace f4m_141dfd060 {
// The default constructor of hclObjectSpaceMeshMeshDeformOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (0).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfd060 {
    NameString_141dfd060() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfd060   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceMeshMeshDeformOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformOperator();
    virtual ~hclObjectSpaceMeshMeshDeformOperator();
};

hclObjectSpaceMeshMeshDeformOperator::hclObjectSpaceMeshMeshDeformOperator()
{
    type = 0;
}
}   // namespace f4m_141dfd060

// @f4 0x141dfd090
// hclObjectSpaceMeshMeshDeformPNOperator::hclObjectSpaceMeshMeshDeformPNOperator   hclobjectspacemeshmeshdeformpnoperator.h:65
namespace f4m_141dfd0a0 {
// The default constructor of hclObjectSpaceMeshMeshDeformPNOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (31).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfd0a0 {
    NameString_141dfd0a0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfd0a0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceMeshMeshDeformPNOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPNOperator();
    virtual ~hclObjectSpaceMeshMeshDeformPNOperator();
};

hclObjectSpaceMeshMeshDeformPNOperator::hclObjectSpaceMeshMeshDeformPNOperator()
{
    type = 31;
}
}   // namespace f4m_141dfd0a0

// @f4 0x141dfd390
// hclObjectSpaceDeformer::~hclObjectSpaceDeformer
namespace f4m_141dfd3a0 {
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap hkContainerHeapAllocator_s_alloc;extern void* DAT_142c4a7c0[];struct Array{void* data;int count,capacity;void Clear(int stride){count=0;if(capacity>=0)hkContainerHeapAllocator_s_alloc.Free(data,(capacity&0x3fffffff)*stride);data=0;capacity=0x80000000u;}};struct Part{void* data;void hkStringPtr_dtor();};struct Object{Array a,b,c,d,e;void hclObjectSpaceDeformer_dtor();};void Object::hclObjectSpaceDeformer_dtor(){e.Clear(1);d.Clear(64);c.Clear(128);b.Clear(176);a.Clear(224);}
}   // namespace f4m_141dfd3a0

// @f4 0x141dfd4d0
// hclObjectSpaceMeshMeshDeformOperator::operator delete   hclobjectspacemeshmeshdeformoperator.h:21
namespace f4m_141dfd4e0 {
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
void hclObjectSpaceMeshMeshDeformOperator_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfd4e0

// @f4 0x141dfd520
// hclObjectSpaceMeshMeshDeformPNOperator::operator delete   hclobjectspacemeshmeshdeformpnoperator.h:21
namespace f4m_141dfd530 {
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
void hclObjectSpaceMeshMeshDeformPNOperator_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfd530

// @f4 0x141dfd570
// hclObjectSpaceMeshMeshDeformOperator::`scalar deleting destructor'
namespace f4m_141dfd580 {
struct HavokAllocator;

struct HavokAllocatorDispatch
{
    void* (*allocateBlock)(HavokAllocator* allocator, int32_t size);
    void* (*allocateBuffer)(HavokAllocator* allocator, int32_t& size);
    void (*freeBlock)(HavokAllocator* allocator, void* block, int32_t size);
};

struct HavokAllocator
{
    const HavokAllocatorDispatch* dispatch;
};

struct HavokMemoryRouter
{
    HavokAllocator* allocatorSlots[11];
    HavokAllocator* heap;
};

struct MeshDeformOperator
{
    void* dispatch;
    uint16_t referenceCount;
    uint16_t allocationSize;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

void hclObjectSpaceMeshMeshDeformOperator_dtor(MeshDeformOperator* object);

MeshDeformOperator* hclObjectSpaceMeshMeshDeformOperator_scalar_deleting_destructor(MeshDeformOperator* object, uint32_t flags)
{
    hclObjectSpaceMeshMeshDeformOperator_dtor(object);
    if (flags & 1)
    {
        const uint16_t storedSize = object->allocationSize;
        int32_t size = 0xa8;
        if (storedSize != uint16_t(-1))
        {
            size = storedSize;
        }
        HavokMemoryRouter* router = static_cast<HavokMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        HavokAllocator* allocator = router->heap;
        allocator->dispatch->freeBlock(allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dfd580

// @f4 0x141dfd5d0
// hclObjectSpaceMeshMeshDeformPNOperator::`scalar deleting destructor'
namespace f4m_141dfd5e0 {
void hclObjectSpaceMeshMeshDeformPNOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclObjectSpaceMeshMeshDeformPNOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclObjectSpaceMeshMeshDeformPNOperator(void* object, uint32_t flags) {
    hclObjectSpaceMeshMeshDeformPNOperator_dtor(object);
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
}   // namespace f4m_141dfd5e0

// @f4 0x142b0cdf0
// `dynamic initializer for 'hclObjectSpaceMeshMeshDeformPNOperatorClass''   hclobjectspacemeshmeshdeformpnoperatorreflection.cpp:62
namespace f4m_142b0ce00 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hclObjectSpaceMeshMeshDeformPNOperatorClass_Members[];
extern unsigned char hclObjectSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclObjectSpaceMeshMeshDeformPNOperatorClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hclObjectSpaceMeshMeshDeformPNOperatorClass()
{
    hkClass_ctor(hclObjectSpaceMeshMeshDeformPNOperatorClass_f, "hclObjectSpaceMeshMeshDeformPNOperator", hclObjectSpaceMeshMeshDeformOperatorClass, 0xc8,
                  0, 0, 0, 0, hclObjectSpaceMeshMeshDeformPNOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0ce00

// @f4 0x142b0ce60
// `dynamic initializer for 'hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo''   hclobjectspacemeshmeshdeformpnoperatorreflection.cpp:104
namespace f4m_142b0ce70 {
uint64_t getVtablehclObjectSpaceMeshMeshDeformPNOperator_f(uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char DAT_142e89370[];
extern uint64_t DAT_146572148;
extern uint64_t hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo_f;
extern unsigned char DAT_142e89398[];
extern uint64_t DAT_146572140;
extern uint64_t DAT_146572128;
extern unsigned char finishLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator_2[];
extern uint64_t DAT_146572130;
extern unsigned char cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator_2[];
extern uint64_t DAT_146572138;

uint64_t init_hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = getVtablehclObjectSpaceMeshMeshDeformPNOperator_f(arg1, arg2, arg3, arg4);
    DAT_146572148 = 0xc8;
    hclObjectSpaceMeshMeshDeformPNOperatorTypeInfo_f = reinterpret_cast<uintptr_t>(DAT_142e89370);
    DAT_146572140 = value1;
    DAT_146572128 = reinterpret_cast<uintptr_t>(DAT_142e89398);
    DAT_146572130 = reinterpret_cast<uintptr_t>(finishLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator_2);
    DAT_146572138 = reinterpret_cast<uintptr_t>(cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNOperator_2);
    return value1;
}
}   // namespace f4m_142b0ce70
