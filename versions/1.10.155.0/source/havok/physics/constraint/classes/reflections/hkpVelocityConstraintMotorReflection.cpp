#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8dd0
// hkpVelocityConstraintMotor::staticClass   hkpvelocityconstraintmotorreflection.cpp:62
namespace f4m_141de8de0 {
extern unsigned char hkpVelocityConstraintMotorClass_f[];

void* hkpVelocityConstraintMotor_staticClass()
{
    return hkpVelocityConstraintMotorClass_f;
}
}   // namespace f4m_141de8de0

// @f4 0x141de8de0
// finishLoadedObjecthkpVelocityConstraintMotor   hkpvelocityconstraintmotorreflection.cpp:69
namespace f4m_141de8df0 {
extern uint8_t DAT_142e60b40;

void finishLoadedObjecthkpVelocityConstraintMotor_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e60b40;
    }
}
}   // namespace f4m_141de8df0

// @f4 0x141de8e00
// cleanupLoadedObjecthkpVelocityConstraintMotor   hkpvelocityconstraintmotorreflection.cpp:75
namespace f4m_141de8e10 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkpVelocityConstraintMotor_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de8e10

// @f4 0x141de8e10
// getVtablehkpVelocityConstraintMotor   hkpvelocityconstraintmotorreflection.cpp:79
namespace f4m_141de8e20 {
extern unsigned char DAT_142e60b40[];

void* getVtablehkpVelocityConstraintMotor_f()
{
    return DAT_142e60b40;
}
}   // namespace f4m_141de8e20

// @f4 0x141de8e20
// hkpVelocityConstraintMotor::hkpVelocityConstraintMotor   hkpvelocityconstraintmotor.h:32
namespace f4m_141de8e30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e60b40[];

Object* hkpVelocityConstraintMotor_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e60b40;
    return apArg1;
}
}   // namespace f4m_141de8e30

// @f4 0x141de8e30
// hkpVelocityConstraintMotor::~hkpVelocityConstraintMotor
namespace f4m_141de8e40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkpVelocityConstraintMotor_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de8e40

// @f4 0x141de8e40
// hkpVelocityConstraintMotor::operator new   hkpvelocityconstraintmotor.h:22
namespace f4m_141de8e50 {
class hkpVelocityConstraintMotor {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkpVelocityConstraintMotor::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de8e50

// @f4 0x141de8e50
// hkpVelocityConstraintMotor::operator delete   hkpvelocityconstraintmotor.h:22
namespace f4m_141de8e60 {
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

void hkpVelocityConstraintMotor_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de8e60

// @f4 0x141de8ea0
// hkpVelocityConstraintMotor::`scalar deleting destructor'
namespace f4m_141de8eb0 {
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

hkObj* target_141de8eb0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de8eb0

// @f4 0x142b00d70
// `dynamic initializer for 'hkpVelocityConstraintMotorClass''   hkpvelocityconstraintmotorreflection.cpp:59
namespace f4m_142b00d80 {
extern unsigned char hkpVelocityConstraintMotorClass_Members[];
extern unsigned char hkpLimitedForceConstraintMotorClass[];
extern unsigned char hkpVelocityConstraintMotorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpVelocityConstraintMotorClass()
{
    hkClass_ctor(hkpVelocityConstraintMotorClass_f, "hkpVelocityConstraintMotor", hkpLimitedForceConstraintMotorClass, 48, 0, 0, 0, 0, hkpVelocityConstraintMotorClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b00d80

// @f4 0x142b00de0
// `dynamic initializer for 'hkpVelocityConstraintMotorTypeInfo''   hkpvelocityconstraintmotorreflection.cpp:101
namespace f4m_142b00df0 {
extern const char* hkpVelocityConstraintMotorTypeInfo_f;
extern const char* DAT_14656a428;
extern void* DAT_14656a430;
extern void* DAT_14656a438;
extern void* DAT_14656a440;
extern unsigned __int64 DAT_14656a448;
void* getVtablehkpVelocityConstraintMotor_f();
void finishLoadedObjecthkpVelocityConstraintMotor_f(void* apObject);
void cleanupLoadedObjecthkpVelocityConstraintMotor_f(void* apObject);

void init_hkpVelocityConstraintMotorTypeInfo()
{
	void* pType = getVtablehkpVelocityConstraintMotor_f();
	hkpVelocityConstraintMotorTypeInfo_f = "hkpVelocityConstraintMotor";
	DAT_14656a428 = "!hkpVelocityConstraintMotor";
	DAT_14656a430 = finishLoadedObjecthkpVelocityConstraintMotor_f;
	DAT_14656a438 = cleanupLoadedObjecthkpVelocityConstraintMotor_f;
	DAT_14656a440 = pType;
	DAT_14656a448 = 0x30;
}
}   // namespace f4m_142b00df0
