#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141ddf570
// hkpPositionConstraintMotor::staticClass   hkppositionconstraintmotorreflection.cpp:63
namespace f4m_141ddf580 {
extern unsigned char hkpPositionConstraintMotorClass_f[];

void* hkpPositionConstraintMotor_staticClass()
{
    return hkpPositionConstraintMotorClass_f;
}
}   // namespace f4m_141ddf580

// @f4 0x141ddf580
// finishLoadedObjecthkpPositionConstraintMotor   hkppositionconstraintmotorreflection.cpp:70
namespace f4m_141ddf590 {
extern uint8_t DAT_142e478c8;

void finishLoadedObjecthkpPositionConstraintMotor_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e478c8;
    }
}
}   // namespace f4m_141ddf590

// @f4 0x141ddf5a0
// cleanupLoadedObjecthkpPositionConstraintMotor   hkppositionconstraintmotorreflection.cpp:76
namespace f4m_141ddf5b0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkpPositionConstraintMotor_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ddf5b0

// @f4 0x141ddf5b0
// getVtablehkpPositionConstraintMotor   hkppositionconstraintmotorreflection.cpp:80
namespace f4m_141ddf5c0 {
extern unsigned char DAT_142e478c8[];

void* getVtablehkpPositionConstraintMotor_f()
{
    return DAT_142e478c8;
}
}   // namespace f4m_141ddf5c0

// @f4 0x141ddf5c0
// hkEnum<enum hkpConstraintMotor::MotorType,signed char>::hkEnum<enum hkpConstraintMotor::MotorType,signed char>   hkbasetypes.h:749
namespace f4m_141ddf5d0 {
// src: PC_PDB_2019 0x141ddf5d0  hkEnum<hkpConstraintMotor::MotorType,signed char>::hkEnum<hkpConstraintMotor::MotorType,signed char>()
struct hkEnum_ctor
{
    hkEnum_ctor();
};

hkEnum_ctor::hkEnum_ctor()
{
}
}   // namespace f4m_141ddf5d0

// @f4 0x141ddf5d0
// hkpConstraintMotor::hkpConstraintMotor   hkpconstraintmotor.h:41
namespace f4m_141ddf5e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e47868[];

Object* hkpConstraintMotor_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e47868;
    return apArg1;
}
}   // namespace f4m_141ddf5e0

// @f4 0x141ddf5e0
// hkpLimitedForceConstraintMotor::hkpLimitedForceConstraintMotor   hkplimitedforceconstraintmotor.h:35
namespace f4m_141ddf5f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e47898[];

Object* hkpLimitedForceConstraintMotor_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e47898;
    return apArg1;
}
}   // namespace f4m_141ddf5f0

// @f4 0x141ddf5f0
// hkpPositionConstraintMotor::hkpPositionConstraintMotor   hkppositionconstraintmotor.h:35
namespace f4m_141ddf600 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e478c8[];

Object* hkpPositionConstraintMotor_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e478c8;
    return apArg1;
}
}   // namespace f4m_141ddf600

// @f4 0x141ddf600
// hkpConstraintMotor::~hkpConstraintMotor
namespace f4m_141ddf610 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkpConstraintMotor_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141ddf610

// @f4 0x141ddf610
// hkpLimitedForceConstraintMotor::~hkpLimitedForceConstraintMotor
namespace f4m_141ddf620 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkpLimitedForceConstraintMotor_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141ddf620

// @f4 0x141ddf620
// hkpPositionConstraintMotor::~hkpPositionConstraintMotor
namespace f4m_141ddf630 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkpPositionConstraintMotor_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141ddf630

// @f4 0x141ddf630
// hkpPositionConstraintMotor::operator new   hkppositionconstraintmotor.h:28
namespace f4m_141ddf640 {
// src: PC_PDB_2019 0x141ddf640  static void* hkpPositionConstraintMotor::operator new(unsigned __int64, void* p)
void* hkpPositionConstraintMotor_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141ddf640

// @f4 0x141ddf640
// hkpConstraintMotor::operator delete   hkpconstraintmotor.h:34
namespace f4m_141ddf650 {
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

void hkpConstraintMotor_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ddf650

// @f4 0x141ddf690
// hkpLimitedForceConstraintMotor::operator delete   hkplimitedforceconstraintmotor.h:24
namespace f4m_141ddf6a0 {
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

void hkpLimitedForceConstraintMotor_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ddf6a0

// @f4 0x141ddf6e0
// hkpPositionConstraintMotor::operator delete   hkppositionconstraintmotor.h:28
namespace f4m_141ddf6f0 {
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

void hkpPositionConstraintMotor_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ddf6f0

// @f4 0x141ddf730
// hkpConstraintMotor::`scalar deleting destructor'
namespace f4m_141ddf740 {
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

hkObj* target_141ddf740(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ddf740

// @f4 0x141ddf790
// hkpLimitedForceConstraintMotor::`scalar deleting destructor'
namespace f4m_141ddf7a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern void* DAT_142c4a7c0;

struct hkMemoryAllocator {
    virtual void pad0() = 0;
    virtual void pad1() = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct hkMemoryRouter {
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_unk08;
    uint16_t m_memSizeAndFlags;
    uint32_t m_unk0C;
};

class hkpConstraintMotor : public hkReferencedObject {
public:
    uint64_t m_unk10;
};

class hkpLimitedForceConstraintMotor : public hkpConstraintMotor {
public:
    float m_minForce;
    float m_maxForce;
};

// src: PC_PDB_2019 0x141ddf7a0
void* hkpLimitedForceConstraintMotor_scalar_deleting_destructor(hkpLimitedForceConstraintMotor* self, unsigned int flags) {
    *reinterpret_cast<void**>(self) = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t memSize = self->m_memSizeAndFlags;
        int size = (memSize == 0xFFFF) ? static_cast<int>(sizeof(hkpLimitedForceConstraintMotor)) : static_cast<int>(memSize);
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(self, size);
    }
    return self;
}
}   // namespace f4m_141ddf7a0

// @f4 0x141ddf7f0
// hkpPositionConstraintMotor::`scalar deleting destructor'
namespace f4m_141ddf800 {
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

hkObj* target_141ddf800(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ddf800

// @f4 0x142af95b0
// `dynamic initializer for 'hkpPositionConstraintMotorClass''   hkppositionconstraintmotorreflection.cpp:60
namespace f4m_142af95c0 {
extern unsigned char hkpPositionConstraintMotorClass_Members[];
extern unsigned char hkpLimitedForceConstraintMotorClass[];
extern unsigned char hkpPositionConstraintMotorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpPositionConstraintMotorClass()
{
    hkClass_ctor(hkpPositionConstraintMotorClass_f, "hkpPositionConstraintMotor", hkpLimitedForceConstraintMotorClass, 48, 0, 0, 0, 0, hkpPositionConstraintMotorClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142af95c0

// @f4 0x142af9620
// `dynamic initializer for 'hkpPositionConstraintMotorTypeInfo''   hkppositionconstraintmotorreflection.cpp:102
namespace f4m_142af9630 {
extern const char* hkpPositionConstraintMotorTypeInfo_f;
extern const char* DAT_146565758;
extern void* DAT_146565760;
extern void* DAT_146565768;
extern void* DAT_146565770;
extern unsigned __int64 DAT_146565778;
void* getVtablehkpPositionConstraintMotor_f();
void finishLoadedObjecthkpPositionConstraintMotor_f(void* apObject);
void cleanupLoadedObjecthkpPositionConstraintMotor_f(void* apObject);

void init_hkpPositionConstraintMotorTypeInfo()
{
	void* pType = getVtablehkpPositionConstraintMotor_f();
	hkpPositionConstraintMotorTypeInfo_f = "hkpPositionConstraintMotor";
	DAT_146565758 = "!hkpPositionConstraintMotor";
	DAT_146565760 = finishLoadedObjecthkpPositionConstraintMotor_f;
	DAT_146565768 = cleanupLoadedObjecthkpPositionConstraintMotor_f;
	DAT_146565770 = pType;
	DAT_146565778 = 0x30;
}
}   // namespace f4m_142af9630
