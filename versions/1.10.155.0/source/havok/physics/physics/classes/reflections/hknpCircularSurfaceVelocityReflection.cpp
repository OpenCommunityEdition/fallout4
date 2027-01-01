#include "f4_common.h"


// @f4 0x141e043f0
// finishLoadedObjecthknpCircularSurfaceVelocity   hknpcircularsurfacevelocityreflection.cpp:69
namespace f4m_141e04400 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e8f380;

void finishLoadedObjecthknpCircularSurfaceVelocity_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e8f380;
    }
}
}   // namespace f4m_141e04400

// @f4 0x141e04410
// cleanupLoadedObjecthknpCircularSurfaceVelocity   hknpcircularsurfacevelocityreflection.cpp:75
namespace f4m_141e04420 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpCircularSurfaceVelocity_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e04420

// @f4 0x141e04420
// getVtablehknpCircularSurfaceVelocity   hknpcircularsurfacevelocityreflection.cpp:79
namespace f4m_141e04430 {
// src: reasoned name

extern unsigned char DAT_142e8f380[];

void* getVtablehknpCircularSurfaceVelocity_f()
{
    return DAT_142e8f380;
}
}   // namespace f4m_141e04430

// @f4 0x141e04430
// hknpCircularSurfaceVelocity::hknpCircularSurfaceVelocity   hknpcircularsurfacevelocity.h:29
namespace f4m_141e04440 {
struct DispatchObject141e04440 { const void* dispatch; };
extern const char DAT_142e8f380[];

DispatchObject141e04440* hknpCircularSurfaceVelocity_ctor(DispatchObject141e04440* self)
{
    self->dispatch = DAT_142e8f380;
    return self;
}
}   // namespace f4m_141e04440

// @f4 0x141e04440
// hknpSurfaceVelocity::hknpSurfaceVelocity   hknpsurfacevelocity.h:44
namespace f4m_141e04450 {
struct DispatchObject141e04450 { const void* dispatch; };
extern const char DAT_142dba648[];

DispatchObject141e04450* hknpSurfaceVelocity_ctor(DispatchObject141e04450* self)
{
    self->dispatch = DAT_142dba648;
    return self;
}
}   // namespace f4m_141e04450

// @f4 0x141e04450
// hknpCircularSurfaceVelocity::~hknpCircularSurfaceVelocity
namespace f4m_141e04460 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142c4a7c0[];
}

void hknpCircularSurfaceVelocity_dtor(void* self)
{
    *(void**)self = DAT_142c4a7c0;
}
}   // namespace f4m_141e04460

// @f4 0x141e04460
// hknpCircularSurfaceVelocity::operator new   hknpcircularsurfacevelocity.h:20
namespace f4m_141e04470 {
// Returns its second argument unchanged.
void* hknpCircularSurfaceVelocity_op_new(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141e04470

// @f4 0x141e04470
// hknpCircularSurfaceVelocity::operator delete   hknpcircularsurfacevelocity.h:20
namespace f4m_141e04480 {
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
void hknpCircularSurfaceVelocity_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e04480

// @f4 0x141e044c0
// hknpCircularSurfaceVelocity::`scalar deleting destructor'
namespace f4m_141e044d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141e044d0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e044d0

// @f4 0x142b0fca0
// `dynamic initializer for 'hknpCircularSurfaceVelocityClass''   hknpcircularsurfacevelocityreflection.cpp:59
namespace f4m_142b0fcb0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hknpCircularSurfaceVelocityClass_Members[];
extern unsigned char hknpSurfaceVelocityClass[];
extern unsigned char hknpCircularSurfaceVelocityClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hknpCircularSurfaceVelocityClass()
{
    hkClass_ctor(hknpCircularSurfaceVelocityClass_f, "hknpCircularSurfaceVelocity", hknpSurfaceVelocityClass, 0x40,
                  0, 0, 0, 0, hknpCircularSurfaceVelocityClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b0fcb0

// @f4 0x142b0fd10
// `dynamic initializer for 'hknpCircularSurfaceVelocityTypeInfo''   hknpcircularsurfacevelocityreflection.cpp:101
namespace f4m_142b0fd20 {
extern const char* hknpCircularSurfaceVelocityTypeInfo_f;
extern const char* DAT_146574058;
extern void* DAT_146574060;
extern void* DAT_146574068;
extern void* DAT_146574070;
extern unsigned __int64 DAT_146574078;
void* getVtablehknpCircularSurfaceVelocity_f();
void finishLoadedObjecthknpCircularSurfaceVelocity_f(void* apObject);
void cleanupLoadedObjecthknpCircularSurfaceVelocity_f(void* apObject);

void init_hknpCircularSurfaceVelocityTypeInfo()
{
	void* pType = getVtablehknpCircularSurfaceVelocity_f();
	hknpCircularSurfaceVelocityTypeInfo_f = "hknpCircularSurfaceVelocity";
	DAT_146574058 = "!hknpCircularSurfaceVelocity";
	DAT_146574060 = finishLoadedObjecthknpCircularSurfaceVelocity_f;
	DAT_146574068 = cleanupLoadedObjecthknpCircularSurfaceVelocity_f;
	DAT_146574070 = pType;
	DAT_146574078 = 0x40;
}
}   // namespace f4m_142b0fd20
