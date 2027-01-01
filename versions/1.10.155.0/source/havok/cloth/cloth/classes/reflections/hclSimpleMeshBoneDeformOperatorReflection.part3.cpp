#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141e00d20
// cleanupLoadedObjecthclSimpleMeshBoneDeformOperatorTriangleBonePair   hclsimplemeshbonedeformoperatorreflection.cpp:69
namespace f4m_141e00d30 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclSimpleMeshBoneDeformOperatorTriangleBonePair_f()
{
}
}   // namespace f4m_141e00d30

// @f4 0x141e00d70
// cleanupLoadedObjecthclSimpleMeshBoneDeformOperator   hclsimplemeshbonedeformoperatorreflection.cpp:126
namespace f4m_141e00d80 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclSimpleMeshBoneDeformOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e00d80

// @f4 0x141e00de0
// hclSimpleMeshBoneDeformOperator::hclSimpleMeshBoneDeformOperator   hclsimplemeshbonedeformoperator.h:101
namespace f4m_141e00df0 {
// The default constructor of hclSimpleMeshBoneDeformOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (17).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e00df0 {
    NameString_141e00df0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141e00df0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclSimpleMeshBoneDeformOperator : public hclOperator {
public:
    hclSimpleMeshBoneDeformOperator();
    virtual ~hclSimpleMeshBoneDeformOperator();
};

hclSimpleMeshBoneDeformOperator::hclSimpleMeshBoneDeformOperator()
{
    type = 17;
}
}   // namespace f4m_141e00df0

// @f4 0x141e00f50
// hclSimpleMeshBoneDeformOperator::operator delete   hclsimplemeshbonedeformoperator.h:28
namespace f4m_141e00f60 {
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
void hclSimpleMeshBoneDeformOperator_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e00f60

// @f4 0x141e00fa0
// hclSimpleMeshBoneDeformOperator::`scalar deleting destructor'
namespace f4m_141e00fb0 {
void hclSimpleMeshBoneDeformOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclSimpleMeshBoneDeformOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclSimpleMeshBoneDeformOperator(void* object, uint32_t flags) {
    hclSimpleMeshBoneDeformOperator_dtor(object);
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
}   // namespace f4m_141e00fb0

// @f4 0x142b0e330
// `dynamic initializer for 'hclSimpleMeshBoneDeformOperatorClass''   hclsimplemeshbonedeformoperatorreflection.cpp:110
namespace f4m_142b0e340 {
extern unsigned char hclSimpleMeshBoneDeformOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclSimpleMeshBoneDeformOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclSimpleMeshBoneDeformOperatorClass()
{
    hkClass_ctor(hclSimpleMeshBoneDeformOperatorClass_f, "hclSimpleMeshBoneDeformOperator", hclOperatorClass, 72, 0, 0, 0, 0, hclSimpleMeshBoneDeformOperatorClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b0e340

// @f4 0x142b0e3a0
// `dynamic initializer for 'hclSimpleMeshBoneDeformOperatorTriangleBonePairClass''   hclsimplemeshbonedeformoperatorreflection.cpp:59
namespace f4m_142b0e3b0 {
extern unsigned char hclSimpleMeshBoneDeformOperator_TriangleBonePairClass_Members[];
extern unsigned char hclSimpleMeshBoneDeformOperatorTriangleBonePairClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclSimpleMeshBoneDeformOperatorTriangleBonePairClass()
{
    hkClass_ctor(hclSimpleMeshBoneDeformOperatorTriangleBonePairClass_f, "hclSimpleMeshBoneDeformOperatorTriangleBonePair", 0, 4, 0, 0, 0, 0, hclSimpleMeshBoneDeformOperator_TriangleBonePairClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0e3b0

// @f4 0x142b0e400
// `dynamic initializer for 'hclSimpleMeshBoneDeformOperatorTypeInfo''   hclsimplemeshbonedeformoperatorreflection.cpp:152
namespace f4m_142b0e410 {
extern const void* hclSimpleMeshBoneDeformOperatorTypeInfo_f;
extern const void* DAT_146572f98;
extern void (*DAT_146572fa0)();
extern void (*DAT_146572fa8)();
extern void* DAT_146572fb0;
extern unsigned __int64 DAT_146572fb8;
extern char DAT_142e8c0c8[];
extern char DAT_142e8c0e8[];
void* getVtablehclSimpleMeshBoneDeformOperator();
void finishLoadedObjecthclSimpleMeshBoneDeformOperator();
void cleanupLoadedObjecthclSimpleMeshBoneDeformOperator_f();

void init_hclSimpleMeshBoneDeformOperatorTypeInfo()
{
	void* pResult = getVtablehclSimpleMeshBoneDeformOperator();
	hclSimpleMeshBoneDeformOperatorTypeInfo_f = DAT_142e8c0c8;
	DAT_146572f98 = DAT_142e8c0e8;
	DAT_146572fa0 = finishLoadedObjecthclSimpleMeshBoneDeformOperator;
	DAT_146572fa8 = cleanupLoadedObjecthclSimpleMeshBoneDeformOperator_f;
	DAT_146572fb0 = pResult;
	DAT_146572fb8 = 0x48;
}
}   // namespace f4m_142b0e410
