#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df7ca0
// cleanupLoadedObjecthclBoneSpaceSkinPNTOperator   hclbonespaceskinpntoperatorreflection.cpp:78
namespace f4m_141df7cb0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBoneSpaceSkinPNTOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df7cb0

// @f4 0x141df7ce0
// hclBoneSpaceSkinPNTOperator::hclBoneSpaceSkinPNTOperator   hclbonespaceskinpntoperator.h:73
namespace f4m_141df7cf0 {
// The default constructor of hclBoneSpaceSkinPNTOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (20).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df7cf0 {
    NameString_141df7cf0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141df7cf0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceSkinPNTOperator : public hclOperator {
public:
    hclBoneSpaceSkinPNTOperator();
    virtual ~hclBoneSpaceSkinPNTOperator();
};

hclBoneSpaceSkinPNTOperator::hclBoneSpaceSkinPNTOperator()
{
    type = 20;
}
}   // namespace f4m_141df7cf0

// @f4 0x141df7d30
// hclBoneSpaceSkinPNTOperator::operator delete   hclbonespaceskinpntoperator.h:28
namespace f4m_141df7d40 {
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
void hclBoneSpaceSkinPNTOperator_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df7d40

// @f4 0x141df7d80
// hclBoneSpaceSkinPNTOperator::`scalar deleting destructor'
namespace f4m_141df7d90 {
void hclBoneSpaceSkinPNTOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceSkinPNTOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceSkinPNTOperator(void* object, uint32_t flags) {
    hclBoneSpaceSkinPNTOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 176 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141df7d90

// @f4 0x142b0b8b0
// `dynamic initializer for 'hclBoneSpaceSkinPNTOperatorClass''   hclbonespaceskinpntoperatorreflection.cpp:62
namespace f4m_142b0b8c0 {
extern const unsigned char hclBoneSpaceSkinPNTOperatorClass_Members[];
extern const char DAT_142e86440[];
extern unsigned char hclBoneSpaceSkinOperatorClass[];
extern unsigned char hclBoneSpaceSkinPNTOperatorClass_f[];

void* hkClass_ctor(unsigned char* thisPtr, const char* className,
                    const unsigned char* parentClass, int objectSize,
                    const void* interfaces, int numInterfaces,
                    const void* enums, int numEnums,
                    const unsigned char* members, int numMembers,
                    const void* defaults, const void* attributes,
                    unsigned int flags, unsigned int version);

// dynamic initializer for 'hclBoneSpaceSkinPNTOperatorClass'  // src: PDB 1.10.155
void* init_hclBoneSpaceSkinPNTOperatorClass()
{
    return hkClass_ctor(hclBoneSpaceSkinPNTOperatorClass_f, DAT_142e86440, hclBoneSpaceSkinOperatorClass, 176,
                         nullptr, 0, nullptr, 0, hclBoneSpaceSkinPNTOperatorClass_Members, 2,
                         nullptr, nullptr, 0, 1u);
}
}   // namespace f4m_142b0b8c0

// @f4 0x142b0b920
// `dynamic initializer for 'hclBoneSpaceSkinPNTOperatorTypeInfo''   hclbonespaceskinpntoperatorreflection.cpp:104
namespace f4m_142b0b930 {
extern const void* hclBoneSpaceSkinPNTOperatorTypeInfo_f;
extern const void* DAT_146571388;
extern void (*DAT_146571390)();
extern void (*DAT_146571398)();
extern void* DAT_1465713a0;
extern unsigned __int64 DAT_1465713a8;
extern char DAT_142e86440[];
extern char DAT_142e86460[];
void* getVtablehclBoneSpaceSkinPNTOperator();
void finishLoadedObjecthclBoneSpaceSkinPNTOperator();
void cleanupLoadedObjecthclBoneSpaceSkinPNTOperator_f();

void init_hclBoneSpaceSkinPNTOperatorTypeInfo()
{
	void* pResult = getVtablehclBoneSpaceSkinPNTOperator();
	hclBoneSpaceSkinPNTOperatorTypeInfo_f = DAT_142e86440;
	DAT_146571388 = DAT_142e86460;
	DAT_146571390 = finishLoadedObjecthclBoneSpaceSkinPNTOperator;
	DAT_146571398 = cleanupLoadedObjecthclBoneSpaceSkinPNTOperator_f;
	DAT_1465713a0 = pResult;
	DAT_1465713a8 = 0xb0;
}
}   // namespace f4m_142b0b930
