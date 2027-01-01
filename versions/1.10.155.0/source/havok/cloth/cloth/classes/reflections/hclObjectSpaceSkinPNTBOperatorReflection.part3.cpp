#include "f4_common.h"


// @f4 0x141dfedf0
// cleanupLoadedObjecthclObjectSpaceSkinPNTBOperator   hclobjectspaceskinpntboperatorreflection.cpp:78
namespace f4m_141dfee00 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclObjectSpaceSkinPNTBOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfee00

// @f4 0x141dfee30
// hclObjectSpaceSkinPNTBOperator::hclObjectSpaceSkinPNTBOperator   hclobjectspaceskinpntboperator.h:73
namespace f4m_141dfee40 {
// The default constructor of hclObjectSpaceSkinPNTBOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (25).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfee40 {
    NameString_141dfee40() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141dfee40   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPNTBOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNTBOperator();
    virtual ~hclObjectSpaceSkinPNTBOperator();
};

hclObjectSpaceSkinPNTBOperator::hclObjectSpaceSkinPNTBOperator()
{
    type = 25;
}
}   // namespace f4m_141dfee40

// @f4 0x141dfee80
// hclObjectSpaceSkinPNTBOperator::operator delete   hclobjectspaceskinpntboperator.h:28
namespace f4m_141dfee90 {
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
void hclObjectSpaceSkinPNTBOperator_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfee90

// @f4 0x141dfeed0
// hclObjectSpaceSkinPNTBOperator::`scalar deleting destructor'
namespace f4m_141dfeee0 {
void hclObjectSpaceSkinPNTBOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclObjectSpaceSkinPNTBOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclObjectSpaceSkinPNTBOperator(void* object, uint32_t flags) {
    hclObjectSpaceSkinPNTBOperator_dtor(object);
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
}   // namespace f4m_141dfeee0

// @f4 0x142b0d3f0
// `dynamic initializer for 'hclObjectSpaceSkinPNTBOperatorClass''   hclobjectspaceskinpntboperatorreflection.cpp:62
namespace f4m_142b0d400 {
extern unsigned char hclObjectSpaceSkinPNTBOperatorClass_Members[];
extern unsigned char hclObjectSpaceSkinOperatorClass[];
extern unsigned char hclObjectSpaceSkinPNTBOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclObjectSpaceSkinPNTBOperatorClass()
{
    hkClass_ctor(hclObjectSpaceSkinPNTBOperatorClass_f, "hclObjectSpaceSkinPNTBOperator", hclObjectSpaceSkinOperatorClass, 192, 0, 0, 0, 0, hclObjectSpaceSkinPNTBOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0d400

// @f4 0x142b0d460
// `dynamic initializer for 'hclObjectSpaceSkinPNTBOperatorTypeInfo''   hclobjectspaceskinpntboperatorreflection.cpp:104
namespace f4m_142b0d470 {
extern const void* hclObjectSpaceSkinPNTBOperatorTypeInfo_f;
extern const void* DAT_146572518;
extern void (*DAT_146572520)();
extern void (*DAT_146572528)();
extern void* DAT_146572530;
extern unsigned __int64 DAT_146572538;
extern char DAT_142e8a120[];
extern char DAT_142e8a140[];
void* getVtablehclObjectSpaceSkinPNTBOperator();
void finishLoadedObjecthclObjectSpaceSkinPNTBOperator();
void cleanupLoadedObjecthclObjectSpaceSkinPNTBOperator_f();

void init_hclObjectSpaceSkinPNTBOperatorTypeInfo()
{
	void* pResult = getVtablehclObjectSpaceSkinPNTBOperator();
	hclObjectSpaceSkinPNTBOperatorTypeInfo_f = DAT_142e8a120;
	DAT_146572518 = DAT_142e8a140;
	DAT_146572520 = finishLoadedObjecthclObjectSpaceSkinPNTBOperator;
	DAT_146572528 = cleanupLoadedObjecthclObjectSpaceSkinPNTBOperator_f;
	DAT_146572530 = pResult;
	DAT_146572538 = 0xc0;
}
}   // namespace f4m_142b0d470
