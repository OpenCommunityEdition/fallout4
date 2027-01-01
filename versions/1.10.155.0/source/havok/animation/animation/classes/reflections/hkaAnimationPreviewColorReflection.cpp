#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141e12700
// finishLoadedObjecthkaAnimationPreviewColorContainer   hkaanimationpreviewcolorreflection.cpp:66
namespace f4m_141e12710 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e98300;

void finishLoadedObjecthkaAnimationPreviewColorContainer_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e98300;
    }
}
}   // namespace f4m_141e12710

// @f4 0x141e12720
// cleanupLoadedObjecthkaAnimationPreviewColorContainer   hkaanimationpreviewcolorreflection.cpp:72
namespace f4m_141e12730 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaAnimationPreviewColorContainer_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e12730

// @f4 0x141e12730
// getVtablehkaAnimationPreviewColorContainer   hkaanimationpreviewcolorreflection.cpp:76
namespace f4m_141e12740 {
extern unsigned char DAT_142e98300[];

void* getVtablehkaAnimationPreviewColorContainer_f()
{
    return DAT_142e98300;
}
}   // namespace f4m_141e12740

// @f4 0x141e12740
// hkaAnimationPreviewColorContainer::hkaAnimationPreviewColorContainer   hkaanimationpreviewcolor.h:42
namespace f4m_141e12750 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e98300[];

Object* hkaAnimationPreviewColorContainer_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e98300;
    return apArg1;
}
}   // namespace f4m_141e12750

// @f4 0x141e12750
// hkaAnimationPreviewColorContainer::operator new   hkaanimationpreviewcolor.h:26
namespace f4m_141e12760 {
// src: PC_PDB_2019 0x141e12760
class hkaAnimationPreviewColorContainer {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkaAnimationPreviewColorContainer::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e12760

// @f4 0x141e12760
// hkaAnimationPreviewColorContainer::operator delete   hkaanimationpreviewcolor.h:26
namespace f4m_141e12770 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkaAnimationPreviewColorContainer_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e12770

// @f4 0x141e127b0
// hkaAnimationPreviewColorContainer::`scalar deleting destructor'
namespace f4m_141e127c0 {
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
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

extern void hkaAnimationPreviewColorContainer_dtor(hkReferencedObject* self);

void* hkaAnimationPreviewColorContainer_scalar_deleting_destructor(hkReferencedObject* self, unsigned int flags)
{
    hkaAnimationPreviewColorContainer_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141e127c0

// @f4 0x142b13d00
// `dynamic initializer for 'hkaAnimationPreviewColorContainerClass''   hkaanimationpreviewcolorreflection.cpp:56
namespace f4m_142b13d10 {
// Havok reflection class object; hkClass_ctor is its constructor (hkClass::hkClass), called here by the
// static initializer of the class object (a defined global cannot be bound by f4check, so it is declared extern).
struct hkClass_142b13d10
{
    void hkClass_ctor(const char* name, const hkClass_142b13d10* parent, int objectSize,
                       const void* interfaces, int numInterfaces, const void* enums, int numEnums,
                       const void* members, int numMembers, const void* defaults,
                       const void* attributes, uint32_t flags, int version);
};

extern hkClass_142b13d10 hkaAnimationPreviewColorContainerClass_f;     // hkaAnimationPreviewColorContainerClass
extern hkClass_142b13d10 hkReferencedObjectClass_f;     // hkReferencedObjectClass
extern char hkaAnimationPreviewColorContainerClass_Members;                  // its member table

// Static initializer of hkaAnimationPreviewColorContainerClass.
void init_hkaAnimationPreviewColorContainerClass()
{
    hkaAnimationPreviewColorContainerClass_f.hkClass_ctor("hkaAnimationPreviewColorContainer", &hkReferencedObjectClass_f, 0x20,
                                0, 0, 0, 0, &hkaAnimationPreviewColorContainerClass_Members, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142b13d10

// @f4 0x142b13d70
// `dynamic initializer for 'hkaAnimationPreviewColorContainerTypeInfo''   hkaanimationpreviewcolorreflection.cpp:98
namespace f4m_142b13d80 {
extern const char* hkaAnimationPreviewColorContainerTypeInfo_f;
extern const char* DAT_146576c58;
extern void* DAT_146576c60;
extern void* DAT_146576c68;
extern void* DAT_146576c70;
extern unsigned __int64 DAT_146576c78;
void* getVtablehkaAnimationPreviewColorContainer_f();
void finishLoadedObjecthkaAnimationPreviewColorContainer_f(void* apObject);
void cleanupLoadedObjecthkaAnimationPreviewColorContainer_f(void* apObject);

void init_hkaAnimationPreviewColorContainerTypeInfo()
{
	void* pType = getVtablehkaAnimationPreviewColorContainer_f();
	hkaAnimationPreviewColorContainerTypeInfo_f = "hkaAnimationPreviewColorContainer";
	DAT_146576c58 = "!hkaAnimationPreviewColorContainer";
	DAT_146576c60 = finishLoadedObjecthkaAnimationPreviewColorContainer_f;
	DAT_146576c68 = cleanupLoadedObjecthkaAnimationPreviewColorContainer_f;
	DAT_146576c70 = pType;
	DAT_146576c78 = 0x20;
}
}   // namespace f4m_142b13d80
