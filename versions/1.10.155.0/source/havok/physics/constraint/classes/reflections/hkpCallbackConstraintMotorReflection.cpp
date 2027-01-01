#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1a60
// finishLoadedObjecthkpCallbackConstraintMotor   hkpcallbackconstraintmotorreflection.cpp:110
namespace f4m_141df1a70 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e7aeb8;

void finishLoadedObjecthkpCallbackConstraintMotor_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e7aeb8;
    }
}
}   // namespace f4m_141df1a70

// @f4 0x141df1a80
// cleanupLoadedObjecthkpCallbackConstraintMotor   hkpcallbackconstraintmotorreflection.cpp:116
namespace f4m_141df1a90 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpCallbackConstraintMotor_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1a90

// @f4 0x141df1a90
// getVtablehkpCallbackConstraintMotor   hkpcallbackconstraintmotorreflection.cpp:120
namespace f4m_141df1aa0 {
// src: reasoned name

extern unsigned char DAT_142e7aeb8[];

void* getVtablehkpCallbackConstraintMotor_f()
{
    return DAT_142e7aeb8;
}
}   // namespace f4m_141df1aa0

// @f4 0x141df1aa0
// hkEnum<enum hkpCallbackConstraintMotor::CallbackType,unsigned int>::hkEnum<enum hkpCallbackConstraintMotor::CallbackType,unsigned int>   hkbasetypes.h:749
namespace f4m_141df1ab0 {
void* hkEnum_ctor(void* value)
{
    return value;
}
}   // namespace f4m_141df1ab0

// @f4 0x141df1ab0
// hkpCallbackConstraintMotor::hkpCallbackConstraintMotor   hkpcallbackconstraintmotor.h:43
namespace f4m_141df1ac0 {
struct DispatchObject141df1ac0 { const void* dispatch; };
extern const char DAT_142e7aeb8[];

DispatchObject141df1ac0* hkpCallbackConstraintMotor_ctor(DispatchObject141df1ac0* self)
{
    self->dispatch = DAT_142e7aeb8;
    return self;
}
}   // namespace f4m_141df1ac0

// @f4 0x141df1ac0
// hkpCallbackConstraintMotor::~hkpCallbackConstraintMotor
namespace f4m_141df1ad0 {
// The destructor of hkBaseObject: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

hkBaseObject::~hkBaseObject()
{
}
}   // namespace f4m_141df1ad0

// @f4 0x141df1ad0
// hkpCallbackConstraintMotor::operator new   hkpcallbackconstraintmotor.h:36
namespace f4m_141df1ae0 {
// Returns its second argument unchanged.
void* hkpCallbackConstraintMotor_op_new(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df1ae0

// @f4 0x141df1ae0
// hkpCallbackConstraintMotor::operator delete   hkpcallbackconstraintmotor.h:36
namespace f4m_141df1af0 {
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
void hkpCallbackConstraintMotor_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df1af0

// @f4 0x141df1b30
// hkpCallbackConstraintMotor::`scalar deleting destructor'
namespace f4m_141df1b40 {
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

hkObj* target_141df1b40(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141df1b40

// @f4 0x142b07d00
// `dynamic initializer for 'hkpCallbackConstraintMotorClass''   hkpcallbackconstraintmotorreflection.cpp:100
namespace f4m_142b07d10 {
extern unsigned char hkpCallbackConstraintMotorEnums[];
extern unsigned char hkpCallbackConstraintMotor_Default[];
extern unsigned char hkpCallbackConstraintMotorClass_Members_f[];
extern unsigned char hkpCallbackConstraintMotorClass_f[];
extern unsigned char hkpLimitedForceConstraintMotorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkpCallbackConstraintMotorClass()
{
    hkClass_ctor(hkpCallbackConstraintMotorClass_f, "hkpCallbackConstraintMotor", hkpLimitedForceConstraintMotorClass, 72, 0, 0, hkpCallbackConstraintMotorEnums, 1, hkpCallbackConstraintMotorClass_Members_f, 5, hkpCallbackConstraintMotor_Default, 0, 0, 0);
}
}   // namespace f4m_142b07d10

// @f4 0x142b07d80
// `dynamic initializer for 'hkpCallbackConstraintMotorClass_Members''   hkpcallbackconstraintmotorreflection.cpp:60
namespace f4m_142b07d90 {
extern uint64_t hkpCallbackConstraintMotorCallbackTypeEnum;
extern uint64_t DAT_14385e2c8;

// src: REASONED; Copies the static scalar value.
void init_hkpCallbackConstraintMotorClass_Members() {
    DAT_14385e2c8 = hkpCallbackConstraintMotorCallbackTypeEnum;
}
}   // namespace f4m_142b07d90

// @f4 0x142b07d90
// `dynamic initializer for 'hkpCallbackConstraintMotorTypeInfo''   hkpcallbackconstraintmotorreflection.cpp:142
namespace f4m_142b07da0 {
extern const void* hkpCallbackConstraintMotorTypeInfo_f;
extern const void* DAT_14656eb68;
extern void (*DAT_14656eb70)();
extern void (*DAT_14656eb78)();
extern void* DAT_14656eb80;
extern unsigned __int64 DAT_14656eb88;
extern char DAT_142e7af10[];
extern char DAT_142e7af30[];
void* getVtablehkpCallbackConstraintMotor_f();
void finishLoadedObjecthkpCallbackConstraintMotor_f();
void cleanupLoadedObjecthkpCallbackConstraintMotor_f();

void init_hkpCallbackConstraintMotorTypeInfo()
{
	void* pResult = getVtablehkpCallbackConstraintMotor_f();
	hkpCallbackConstraintMotorTypeInfo_f = DAT_142e7af10;
	DAT_14656eb68 = DAT_142e7af30;
	DAT_14656eb70 = finishLoadedObjecthkpCallbackConstraintMotor_f;
	DAT_14656eb78 = cleanupLoadedObjecthkpCallbackConstraintMotor_f;
	DAT_14656eb80 = pResult;
	DAT_14656eb88 = 0x48;
}
}   // namespace f4m_142b07da0
