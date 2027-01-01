#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141de2870
// finishLoadedObjecthkpSpringDamperConstraintMotor   hkpspringdamperconstraintmotorreflection.cpp:68
namespace f4m_141de2880 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e50518;

void finishLoadedObjecthkpSpringDamperConstraintMotor_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e50518;
    }
}
}   // namespace f4m_141de2880

// @f4 0x141de2890
// cleanupLoadedObjecthkpSpringDamperConstraintMotor   hkpspringdamperconstraintmotorreflection.cpp:74
namespace f4m_141de28a0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpSpringDamperConstraintMotor_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de28a0

// @f4 0x141de28a0
// getVtablehkpSpringDamperConstraintMotor   hkpspringdamperconstraintmotorreflection.cpp:78
namespace f4m_141de28b0 {
extern unsigned char DAT_142e50518[];

void* getVtablehkpSpringDamperConstraintMotor_f()
{
    return DAT_142e50518;
}
}   // namespace f4m_141de28b0

// @f4 0x141de28b0
// hkpSpringDamperConstraintMotor::hkpSpringDamperConstraintMotor   hkpspringdamperconstraintmotor.h:36
namespace f4m_141de28c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e50518[];

Object* hkpSpringDamperConstraintMotor_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e50518;
    return apArg1;
}
}   // namespace f4m_141de28c0

// @f4 0x141de28c0
// hkpSpringDamperConstraintMotor::~hkpSpringDamperConstraintMotor
namespace f4m_141de28d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkpSpringDamperConstraintMotor_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de28d0

// @f4 0x141de28d0
// hkpSpringDamperConstraintMotor::operator new   hkpspringdamperconstraintmotor.h:26
namespace f4m_141de28e0 {
class hkpSpringDamperConstraintMotor {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkpSpringDamperConstraintMotor::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de28e0

// @f4 0x141de28e0
// hkpSpringDamperConstraintMotor::operator delete   hkpspringdamperconstraintmotor.h:26
namespace f4m_141de28f0 {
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

void hkpSpringDamperConstraintMotor_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de28f0

// @f4 0x141de2930
// hkpSpringDamperConstraintMotor::`scalar deleting destructor'
namespace f4m_141de2940 {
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

hkObj* target_141de2940(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de2940

// @f4 0x142afbc60
// `dynamic initializer for 'hkpSpringDamperConstraintMotorClass''   hkpspringdamperconstraintmotorreflection.cpp:58
namespace f4m_142afbc70 {
extern unsigned char hkpSpringDamperConstraintMotorClass_Members[];
extern unsigned char hkpLimitedForceConstraintMotorClass[];
extern unsigned char hkpSpringDamperConstraintMotorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpSpringDamperConstraintMotorClass()
{
    hkClass_ctor(hkpSpringDamperConstraintMotorClass_f, "hkpSpringDamperConstraintMotor", hkpLimitedForceConstraintMotorClass, 40, 0, 0, 0, 0, hkpSpringDamperConstraintMotorClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142afbc70

// @f4 0x142afbcd0
// `dynamic initializer for 'hkpSpringDamperConstraintMotorTypeInfo''   hkpspringdamperconstraintmotorreflection.cpp:100
namespace f4m_142afbce0 {
extern uint64_t DAT_146566f18;
extern const char* hkpSpringDamperConstraintMotorTypeInfo_f;
extern void* DAT_146566f10;
extern const char* DAT_146566ef8;
extern void (*DAT_146566f00)();
extern void (*DAT_146566f08)();

void* getVtablehkpSpringDamperConstraintMotor_f();
void finishLoadedObjecthkpSpringDamperConstraintMotor_2();
void cleanupLoadedObjecthkpSpringDamperConstraintMotor_2();

// Fills a global class descriptor record.
void init_hkpSpringDamperConstraintMotorTypeInfo()
{
    void* parent = getVtablehkpSpringDamperConstraintMotor_f();
    DAT_146566f18 = 0x28;
    hkpSpringDamperConstraintMotorTypeInfo_f = "hkpSpringDamperConstraintMotor";
    DAT_146566ef8 = "!hkpSpringDamperConstraintMotor";
    DAT_146566f00 = finishLoadedObjecthkpSpringDamperConstraintMotor_2;
    DAT_146566f08 = cleanupLoadedObjecthkpSpringDamperConstraintMotor_2;
    DAT_146566f10 = parent;
}
}   // namespace f4m_142afbce0
