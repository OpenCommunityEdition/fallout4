#include "f4_common.h"
#include <type_traits>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141dfef80
// cleanupLoadedObjecthclObjectSpaceSkinPNTOperator   hclobjectspaceskinpntoperatorreflection.cpp:78
namespace f4m_141dfef90 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclObjectSpaceSkinPNTOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfef90

// @f4 0x141dfefc0
// hclObjectSpaceSkinPNTOperator::hclObjectSpaceSkinPNTOperator   hclobjectspaceskinpntoperator.h:73
namespace f4m_141dfefd0 {
// The default constructor of hclObjectSpaceSkinPNTOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (24).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfefd0 {
    NameString_141dfefd0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfefd0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPNTOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNTOperator();
    virtual ~hclObjectSpaceSkinPNTOperator();
};

hclObjectSpaceSkinPNTOperator::hclObjectSpaceSkinPNTOperator()
{
    type = 24;
}
}   // namespace f4m_141dfefd0

// @f4 0x141dff010
// hclObjectSpaceSkinPNTOperator::operator delete   hclobjectspaceskinpntoperator.h:28
namespace f4m_141dff020 {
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
void hclObjectSpaceSkinPNTOperator_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dff020

// @f4 0x141dff060
// hclObjectSpaceSkinPNTOperator::`scalar deleting destructor'
namespace f4m_141dff070 {
void hclObjectSpaceSkinPNTOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclObjectSpaceSkinPNTOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclObjectSpaceSkinPNTOperator(void* object, uint32_t flags) {
    hclObjectSpaceSkinPNTOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 192 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dff070

// @f4 0x142b0d4c0
// `dynamic initializer for 'hclObjectSpaceSkinPNTOperatorClass''   hclobjectspaceskinpntoperatorreflection.cpp:62
namespace f4m_142b0d4d0 {
extern unsigned char hclObjectSpaceSkinPNTOperatorClass_Members[];
extern unsigned char hclObjectSpaceSkinOperatorClass[];
extern unsigned char hclObjectSpaceSkinPNTOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclObjectSpaceSkinPNTOperatorClass()
{
    hkClass_ctor(hclObjectSpaceSkinPNTOperatorClass_f, "hclObjectSpaceSkinPNTOperator", hclObjectSpaceSkinOperatorClass, 192, 0, 0, 0, 0, hclObjectSpaceSkinPNTOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0d4d0

// @f4 0x142b0d530
// `dynamic initializer for 'hclObjectSpaceSkinPNTOperatorTypeInfo''   hclobjectspaceskinpntoperatorreflection.cpp:104
namespace f4m_142b0d540 {
extern const void* hclObjectSpaceSkinPNTOperatorTypeInfo_f;
extern const void* DAT_146572598;
extern void (*DAT_1465725a0)();
extern void (*DAT_1465725a8)();
extern void* DAT_1465725b0;
extern unsigned __int64 DAT_1465725b8;
extern char DAT_142e8a220[];
extern char DAT_142e8a240[];
void* getVtablehclObjectSpaceSkinPNTOperator();
void finishLoadedObjecthclObjectSpaceSkinPNTOperator();
void cleanupLoadedObjecthclObjectSpaceSkinPNTOperator_f();

void init_hclObjectSpaceSkinPNTOperatorTypeInfo()
{
	void* pResult = getVtablehclObjectSpaceSkinPNTOperator();
	hclObjectSpaceSkinPNTOperatorTypeInfo_f = DAT_142e8a220;
	DAT_146572598 = DAT_142e8a240;
	DAT_1465725a0 = finishLoadedObjecthclObjectSpaceSkinPNTOperator;
	DAT_1465725a8 = cleanupLoadedObjecthclObjectSpaceSkinPNTOperator_f;
	DAT_1465725b0 = pResult;
	DAT_1465725b8 = 0xc0;
}
}   // namespace f4m_142b0d540
