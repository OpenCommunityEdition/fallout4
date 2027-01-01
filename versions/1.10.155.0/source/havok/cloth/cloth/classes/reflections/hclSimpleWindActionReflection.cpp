#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141e01100
// finishLoadedObjecthclSimpleWindAction   hclsimplewindactionreflection.cpp:73
namespace f4m_141e01110 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e8c3a8;

void finishLoadedObjecthclSimpleWindAction_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e8c3a8;
    }
}
}   // namespace f4m_141e01110

// @f4 0x141e01120
// cleanupLoadedObjecthclSimpleWindAction   hclsimplewindactionreflection.cpp:79
namespace f4m_141e01130 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclSimpleWindAction_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e01130

// @f4 0x141e01130
// getVtablehclSimpleWindAction   hclsimplewindactionreflection.cpp:83
namespace f4m_141e01140 {
// src: reasoned name

extern unsigned char DAT_142e8c3a8[];

void* getVtablehclSimpleWindAction_f()
{
    return DAT_142e8c3a8;
}
}   // namespace f4m_141e01140

// @f4 0x141e01140
// hclAction::hclAction   hclaction.h:61
namespace f4m_141e01150 {
struct DispatchObject141e01150 { const void* dispatch; };
extern const char DAT_142e8c368[];

DispatchObject141e01150* hclAction_ctor(DispatchObject141e01150* self)
{
    self->dispatch = DAT_142e8c368;
    return self;
}
}   // namespace f4m_141e01150

// @f4 0x141e01150
// hclSimpleWindAction::hclSimpleWindAction   hclsimplewindaction.h:85
namespace f4m_141e01160 {
struct DispatchObject141e01160 { const void* dispatch; };
extern const char DAT_142e8c3a8[];

DispatchObject141e01160* hclSimpleWindAction_ctor(DispatchObject141e01160* self)
{
    self->dispatch = DAT_142e8c3a8;
    return self;
}
}   // namespace f4m_141e01160

// @f4 0x141e01160
// hclSimpleWindAction::operator new   hclsimplewindaction.h:24
namespace f4m_141e01170 {
void* hclSimpleWindAction_op_new(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141e01170

// @f4 0x141e01170
// hclAction::operator delete   hclaction.h:39
namespace f4m_141e01180 {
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
void hclAction_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e01180

// @f4 0x141e011c0
// hclAction::`scalar deleting destructor'
namespace f4m_141e011d0 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclAction; REASONED destroys the object and conditionally releases its storage.
void* DeletehclAction(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 16 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141e011d0

// @f4 0x141e01220
// hclSimpleWindAction::`scalar deleting destructor'
namespace f4m_141e01230 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclSimpleWindAction; REASONED destroys the object and conditionally releases its storage.
void* DeletehclSimpleWindAction(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 80 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141e01230

// @f4 0x142b0e4e0
// `dynamic initializer for 'hclSimpleWindActionClass''   hclsimplewindactionreflection.cpp:63
namespace f4m_142b0e4f0 {
extern unsigned char hclSimpleWindAction_Members[];
extern unsigned char hclActionClass[];
extern unsigned char hclSimpleWindActionClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclSimpleWindActionClass()
{
    hkClass_ctor(hclSimpleWindActionClass_f, "hclSimpleWindAction", hclActionClass, 80, 0, 0, 0, 0, hclSimpleWindAction_Members, 7, 0, 0, 0, 0);
}
}   // namespace f4m_142b0e4f0

// @f4 0x142b0e550
// `dynamic initializer for 'hclSimpleWindActionTypeInfo''   hclsimplewindactionreflection.cpp:105
namespace f4m_142b0e560 {
extern const void* hclSimpleWindActionTypeInfo_f;
extern const void* DAT_146573068;
extern void (*DAT_146573070)();
extern void (*DAT_146573078)();
extern void* DAT_146573080;
extern unsigned __int64 DAT_146573088;
extern char DAT_142e8c3e8[];
extern char DAT_142e8c400[];
void* getVtablehclSimpleWindAction_f();
void finishLoadedObjecthclSimpleWindAction_f();
void cleanupLoadedObjecthclSimpleWindAction_f();

void init_hclSimpleWindActionTypeInfo()
{
	void* pResult = getVtablehclSimpleWindAction_f();
	hclSimpleWindActionTypeInfo_f = DAT_142e8c3e8;
	DAT_146573068 = DAT_142e8c400;
	DAT_146573070 = finishLoadedObjecthclSimpleWindAction_f;
	DAT_146573078 = cleanupLoadedObjecthclSimpleWindAction_f;
	DAT_146573080 = pResult;
	DAT_146573088 = 0x50;
}
}   // namespace f4m_142b0e560
