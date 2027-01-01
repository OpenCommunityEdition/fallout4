#include "f4_common.h"
#include <stdint.h>

// @f4 0x141dfe070
// cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTOperator   hclobjectspacemeshmeshdeformpntoperatorreflection.cpp:78
namespace f4m_141dfe080 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfe080

// @f4 0x141dfe110
// hclObjectSpaceMeshMeshDeformPNTOperator::hclObjectSpaceMeshMeshDeformPNTOperator   hclobjectspacemeshmeshdeformpntoperator.h:65
namespace f4m_141dfe120 {
// The default constructor of hclObjectSpaceMeshMeshDeformPNTOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (32).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfe120 {
    NameString_141dfe120() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfe120   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceMeshMeshDeformPNTOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPNTOperator();
    virtual ~hclObjectSpaceMeshMeshDeformPNTOperator();
};

hclObjectSpaceMeshMeshDeformPNTOperator::hclObjectSpaceMeshMeshDeformPNTOperator()
{
    type = 32;
}
}   // namespace f4m_141dfe120

// @f4 0x141dfe240
// hclObjectSpaceMeshMeshDeformPNTOperator::operator delete   hclobjectspacemeshmeshdeformpntoperator.h:21
namespace f4m_141dfe250 {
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
void hclObjectSpaceMeshMeshDeformPNTOperator_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfe250

// @f4 0x141dfe290
// hclObjectSpaceMeshMeshDeformPNTOperator::`scalar deleting destructor'
namespace f4m_141dfe2a0 {
void hclObjectSpaceMeshMeshDeformPNTOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclObjectSpaceMeshMeshDeformPNTOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclObjectSpaceMeshMeshDeformPNTOperator(void* object, uint32_t flags) {
    hclObjectSpaceMeshMeshDeformPNTOperator_dtor(object);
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
}   // namespace f4m_141dfe2a0

// @f4 0x142b0cf90
// `dynamic initializer for 'hclObjectSpaceMeshMeshDeformPNTOperatorClass''   hclobjectspacemeshmeshdeformpntoperatorreflection.cpp:62
namespace f4m_142b0cfa0 {
extern const char hclObjectSpaceMeshMeshDeformPNTOperatorClass_Members[];
extern unsigned char hclObjectSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclObjectSpaceMeshMeshDeformPNTOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclObjectSpaceMeshMeshDeformPNTOperatorClass()
{
    hkClass_ctor(hclObjectSpaceMeshMeshDeformPNTOperatorClass_f, "hclObjectSpaceMeshMeshDeformPNTOperator", hclObjectSpaceMeshMeshDeformOperatorClass, 200, 0, 0, 0, 0, hclObjectSpaceMeshMeshDeformPNTOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0cfa0

// @f4 0x142b0d000
// `dynamic initializer for 'hclObjectSpaceMeshMeshDeformPNTOperatorTypeInfo''   hclobjectspacemeshmeshdeformpntoperatorreflection.cpp:104
namespace f4m_142b0d010 {
extern const void* hclObjectSpaceMeshMeshDeformPNTOperatorTypeInfo_f;
extern const void* DAT_146572228;
extern void (*DAT_146572230)();
extern void (*DAT_146572238)();
extern void* DAT_146572240;
extern unsigned __int64 DAT_146572248;
extern char DAT_142e895a0[];
extern char DAT_142e895c8[];
void* getVtablehclObjectSpaceMeshMeshDeformPNTOperator();
void finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTOperator();
void cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTOperator_f();

void init_hclObjectSpaceMeshMeshDeformPNTOperatorTypeInfo()
{
	void* pResult = getVtablehclObjectSpaceMeshMeshDeformPNTOperator();
	hclObjectSpaceMeshMeshDeformPNTOperatorTypeInfo_f = DAT_142e895a0;
	DAT_146572228 = DAT_142e895c8;
	DAT_146572230 = finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTOperator;
	DAT_146572238 = cleanupLoadedObjecthclObjectSpaceMeshMeshDeformPNTOperator_f;
	DAT_146572240 = pResult;
	DAT_146572248 = 0xc8;
}
}   // namespace f4m_142b0d010
