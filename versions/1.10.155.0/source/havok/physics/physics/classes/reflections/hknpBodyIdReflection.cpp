#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141e039c0
// hknpBodyReference::staticClass   hknpbodyidreflection.cpp:63
namespace f4m_141e039d0 {
extern char hknpBodyReferenceClass_f;

class BGSProcedureRangeExecState
{
public:
    const void* hknpBodyReference_staticClass() const;
};

const void* BGSProcedureRangeExecState::hknpBodyReference_staticClass() const
{
    return &hknpBodyReferenceClass_f;
}
}   // namespace f4m_141e039d0

// @f4 0x141e039d0
// finishLoadedObjecthknpBodyReference   hknpbodyidreflection.cpp:70
namespace f4m_141e039e0 {
extern void* DAT_142e8ea30[]; // ??_7hknpBodyReference@@6B@

// src: RTTI (hknpBodyReference, finished in place after loading: only the vtable is set)
struct hknpBodyReference_141e039e0
{
    void** vtable;
};

void finishLoadedObjecthknpBodyReference_f(hknpBodyReference_141e039e0* object)
{
    if (object)
        object->vtable = DAT_142e8ea30;
}
}   // namespace f4m_141e039e0

// @f4 0x141e039f0
// cleanupLoadedObjecthknpBodyReference   hknpbodyidreflection.cpp:76
namespace f4m_141e03a00 {
struct Object_141e03a00
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthknpBodyReference_f();
};

// Calls virtual function 0 with 0.
void Object_141e03a00::cleanupLoadedObjecthknpBodyReference_f()
{
    Call(0);
}
}   // namespace f4m_141e03a00

// @f4 0x141e03a00
// getVtablehknpBodyReference   hknpbodyidreflection.cpp:80
namespace f4m_141e03a10 {
// src: reasoned name

extern unsigned char DAT_142e8ea30[];

void* getVtablehknpBodyReference_f()
{
    return DAT_142e8ea30;
}
}   // namespace f4m_141e03a10

// @f4 0x141e03a10
// hknpBodyId::hknpBodyId   hknpbodyid.h:31
namespace f4m_141e03a20 {
void* hknpBodyId_ctor(void* value)
{
    return value;
}
}   // namespace f4m_141e03a20

// @f4 0x141e03a20
// hknpBodyReference::hknpBodyReference   hknpbodyid.h:60
namespace f4m_141e03a30 {
struct DispatchObject141e03a30 { const void* dispatch; };
extern const char DAT_142e8ea30[];

DispatchObject141e03a30* hknpBodyReference_ctor(DispatchObject141e03a30* self)
{
    self->dispatch = DAT_142e8ea30;
    return self;
}
}   // namespace f4m_141e03a30

// @f4 0x141e03a30
// hknpBodyReference::~hknpBodyReference
namespace f4m_141e03a40 {
extern char DAT_142c4a7c0;

void hknpBodyReference_dtor(void *object) {
  *reinterpret_cast<char **>(object) = &DAT_142c4a7c0;
}
}   // namespace f4m_141e03a40

// @f4 0x141e03a40
// hknpBodyReference::operator new   hknpbodyid.h:51
namespace f4m_141e03a50 {
void* hknpBodyReference_op_new(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141e03a50

// @f4 0x141e03a50
// hknpBodyReference::operator delete   hknpbodyid.h:51
namespace f4m_141e03a60 {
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
void hknpBodyReference_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141e03a60

// @f4 0x141e03aa0
// hknpBodyReference::`scalar deleting destructor'
namespace f4m_141e03ab0 {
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

hkObj* target_141e03ab0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e03ab0

// @f4 0x142b0f750
// `dynamic initializer for 'hknpBodyReferenceClass''   hknpbodyidreflection.cpp:60
namespace f4m_142b0f760 {
struct hkClassMember;

class hkClass
{
public:
    void hkClass_ctor(const char* name, const hkClass* parent, int objectSize, const hkClass** interfaces,
                       int interfaceCount, const void* enums, int enumCount, const hkClassMember* members,
                       int memberCount, const void* defaults, const void* attributes, uint32_t flags,
                       uint32_t version);
};

extern hkClass hknpBodyReferenceClass_f;
extern hkClass hkReferencedObjectClass_f;
extern hkClassMember hknpBodyReferenceClass_Members;

// Static initializer of the hknpBodyReference reflection class (one declared member, 0x18 bytes).
void init_hknpBodyReferenceClass()
{
    hknpBodyReferenceClass_f.hkClass_ctor("hknpBodyReference", &hkReferencedObjectClass_f, 0x18, 0, 0, 0, 0, &hknpBodyReferenceClass_Members, 1, 0, 0, 0,
                                0);
}
}   // namespace f4m_142b0f760

// @f4 0x142b0f7c0
// `dynamic initializer for 'hknpBodyReferenceTypeInfo''   hknpbodyidreflection.cpp:102
namespace f4m_142b0f7d0 {
extern const char* hknpBodyReferenceTypeInfo_f;
extern const char* DAT_146573d08;
extern void* DAT_146573d10;
extern void* DAT_146573d18;
extern void* DAT_146573d20;
extern unsigned __int64 DAT_146573d28;
void* getVtablehknpBodyReference_f();
void finishLoadedObjecthknpBodyReference_f(void* apObject);
void cleanupLoadedObjecthknpBodyReference_f(void* apObject);

void init_hknpBodyReferenceTypeInfo()
{
	void* pType = getVtablehknpBodyReference_f();
	hknpBodyReferenceTypeInfo_f = "hknpBodyReference";
	DAT_146573d08 = "!hknpBodyReference";
	DAT_146573d10 = finishLoadedObjecthknpBodyReference_f;
	DAT_146573d18 = cleanupLoadedObjecthknpBodyReference_f;
	DAT_146573d20 = pType;
	DAT_146573d28 = 0x18;
}
}   // namespace f4m_142b0f7d0
