#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141e07ee0
// finishLoadedObjecthknpVehicleDefaultAnalogDriverInput   hknpvehicledefaultanalogdriverinputreflection.cpp:70
namespace f4m_141e07ef0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e93238;

void finishLoadedObjecthknpVehicleDefaultAnalogDriverInput_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e93238;
    }
}
}   // namespace f4m_141e07ef0

// @f4 0x141e07f00
// cleanupLoadedObjecthknpVehicleDefaultAnalogDriverInput   hknpvehicledefaultanalogdriverinputreflection.cpp:76
namespace f4m_141e07f10 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpVehicleDefaultAnalogDriverInput_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e07f10

// @f4 0x141e07f10
// getVtablehknpVehicleDefaultAnalogDriverInput   hknpvehicledefaultanalogdriverinputreflection.cpp:80
namespace f4m_141e07f20 {
extern unsigned char DAT_142e93238[];

void* getVtablehknpVehicleDefaultAnalogDriverInput_f()
{
    return DAT_142e93238;
}
}   // namespace f4m_141e07f20

// @f4 0x141e07f20
// finishLoadedObjecthknpVehicleDriverInputAnalogStatus   hknpvehicledefaultanalogdriverinputreflection.cpp:142
namespace f4m_141e07f30 {
extern uint8_t DAT_142e93200;

void finishLoadedObjecthknpVehicleDriverInputAnalogStatus_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e93200;
    }
}
}   // namespace f4m_141e07f30

// @f4 0x141e07f40
// cleanupLoadedObjecthknpVehicleDriverInputAnalogStatus   hknpvehicledefaultanalogdriverinputreflection.cpp:148
namespace f4m_141e07f50 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpVehicleDriverInputAnalogStatus_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e07f50

// @f4 0x141e07f50
// getVtablehknpVehicleDriverInputAnalogStatus   hknpvehicledefaultanalogdriverinputreflection.cpp:152
namespace f4m_141e07f60 {
extern unsigned char DAT_142e93200[];

void* getVtablehknpVehicleDriverInputAnalogStatus_f()
{
    return DAT_142e93200;
}
}   // namespace f4m_141e07f60

// @f4 0x141e07f60
// hknpVehicleDefaultAnalogDriverInput::hknpVehicleDefaultAnalogDriverInput   hknpvehicledefaultanalogdriverinput.h:78
namespace f4m_141e07f70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e93238[];

Object* hknpVehicleDefaultAnalogDriverInput_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e93238;
    return apArg1;
}
}   // namespace f4m_141e07f70

// @f4 0x141e07f70
// hknpVehicleDriverInput::hknpVehicleDriverInput   hknpvehicledriverinput.h:85
namespace f4m_141e07f80 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e931d0[];

Object* hknpVehicleDriverInput_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e931d0;
    return apArg1;
}
}   // namespace f4m_141e07f80

// @f4 0x141e07f80
// hknpVehicleDriverInputAnalogStatus::hknpVehicleDriverInputAnalogStatus   hknpvehicledefaultanalogdriverinput.h:42
namespace f4m_141e07f90 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e93200[];

Object* hknpVehicleDriverInputAnalogStatus_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e93200;
    return apArg1;
}
}   // namespace f4m_141e07f90

// @f4 0x141e07f90
// hknpVehicleDriverInputStatus::hknpVehicleDriverInputStatus   hknpvehicledriverinput.h:29
namespace f4m_141e07fa0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e931a0[];

Object* hknpVehicleDriverInputStatus_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e931a0;
    return apArg1;
}
}   // namespace f4m_141e07fa0

// @f4 0x141e07fa0
// hknpVehicleDefaultAnalogDriverInput::~hknpVehicleDefaultAnalogDriverInput
namespace f4m_141e07fb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hknpVehicleDefaultAnalogDriverInput_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e07fb0

// @f4 0x141e07fb0
// hknpVehicleDriverInput::~hknpVehicleDriverInput
namespace f4m_141e07fc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hknpVehicleDriverInput_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e07fc0

// @f4 0x141e07fc0
// hknpVehicleDriverInputAnalogStatus::~hknpVehicleDriverInputAnalogStatus   hknpvehicledefaultanalogdriverinput.h:45
namespace f4m_141e07fd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hknpVehicleDriverInputAnalogStatus_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e07fd0

// @f4 0x141e07fd0
// hknpVehicleDriverInputStatus::~hknpVehicleDriverInputStatus   hknpvehicledriverinput.h:31
namespace f4m_141e07fe0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hknpVehicleDriverInputStatus_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e07fe0

// @f4 0x141e07fe0
// hknpVehicleDefaultAnalogDriverInput::operator new   hknpvehicledefaultanalogdriverinput.h:71
namespace f4m_141e07ff0 {
// src: PC_PDB_2019 0x141e07ff0
class hknpVehicleDriverInputAnalogStatus {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpVehicleDriverInputAnalogStatus::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e07ff0

// @f4 0x141e07ff0
// hknpVehicleDriverInputAnalogStatus::operator new   hknpvehicledefaultanalogdriverinput.h:37
namespace f4m_141e08000 {
void* hknpVehicleDriverInputAnalogStatus_op_new(__int64, void* p)
{
    return p;
}
}   // namespace f4m_141e08000

// @f4 0x141e08000
// hknpVehicleDefaultAnalogDriverInput::operator delete   hknpvehicledefaultanalogdriverinput.h:71
namespace f4m_141e08010 {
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

void hknpVehicleDefaultAnalogDriverInput_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e08010

// @f4 0x141e08050
// hknpVehicleDriverInput::operator delete   hknpvehicledriverinput.h:80
namespace f4m_141e08060 {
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

void hknpVehicleDriverInput_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e08060

// @f4 0x141e080a0
// hknpVehicleDriverInputAnalogStatus::operator delete   hknpvehicledefaultanalogdriverinput.h:37
namespace f4m_141e080b0 {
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

void hknpVehicleDriverInputAnalogStatus_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e080b0

// @f4 0x141e080f0
// hknpVehicleDriverInputStatus::operator delete   hknpvehicledriverinput.h:24
namespace f4m_141e08100 {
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

void hknpVehicleDriverInputStatus_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e08100

// @f4 0x141e08140
// hknpVehicleDefaultAnalogDriverInput::`scalar deleting destructor'
namespace f4m_141e08150 {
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

hkObj* target_141e08150(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e08150

// @f4 0x141e081a0
// hknpVehicleDriverInput::`scalar deleting destructor'
namespace f4m_141e081b0 {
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

hkObj* target_141e081b0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e081b0

// @f4 0x141e08200
// hknpVehicleDriverInputAnalogStatus::`scalar deleting destructor'
namespace f4m_141e08210 {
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

hkObj* target_141e08210(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e08210

// @f4 0x141e08260
// hknpVehicleDriverInputStatus::`scalar deleting destructor'
namespace f4m_141e08270 {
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

hkObj* target_141e08270(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e08270

// @f4 0x142b11f50
// `dynamic initializer for 'hknpVehicleDefaultAnalogDriverInputClass''   hknpvehicledefaultanalogdriverinputreflection.cpp:60
namespace f4m_142b11f60 {
extern unsigned char hknpVehicleDefaultAnalogDriverInputClass_Members[];
extern unsigned char hknpVehicleDriverInputClass[];
extern unsigned char hknpVehicleDefaultAnalogDriverInputClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultAnalogDriverInputClass()
{
    hkClass_ctor(hknpVehicleDefaultAnalogDriverInputClass_f, "hknpVehicleDefaultAnalogDriverInput", hknpVehicleDriverInputClass, 32, 0, 0, 0, 0, hknpVehicleDefaultAnalogDriverInputClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b11f60

// @f4 0x142b11fc0
// `dynamic initializer for 'hknpVehicleDefaultAnalogDriverInputTypeInfo''   hknpvehicledefaultanalogdriverinputreflection.cpp:102
namespace f4m_142b11fd0 {
extern const char* hknpVehicleDefaultAnalogDriverInputTypeInfo_f;
extern const char* DAT_1465757b8;
extern void* DAT_1465757c0;
extern void* DAT_1465757c8;
extern void* DAT_1465757d0;
extern unsigned __int64 DAT_1465757d8;
void* getVtablehknpVehicleDefaultAnalogDriverInput_f();
void finishLoadedObjecthknpVehicleDefaultAnalogDriverInput_f(void* apObject);
void cleanupLoadedObjecthknpVehicleDefaultAnalogDriverInput_f(void* apObject);

void init_hknpVehicleDefaultAnalogDriverInputTypeInfo()
{
	void* pType = getVtablehknpVehicleDefaultAnalogDriverInput_f();
	hknpVehicleDefaultAnalogDriverInputTypeInfo_f = "hknpVehicleDefaultAnalogDriverInput";
	DAT_1465757b8 = "!hknpVehicleDefaultAnalogDriverInput";
	DAT_1465757c0 = finishLoadedObjecthknpVehicleDefaultAnalogDriverInput_f;
	DAT_1465757c8 = cleanupLoadedObjecthknpVehicleDefaultAnalogDriverInput_f;
	DAT_1465757d0 = pType;
	DAT_1465757d8 = 0x20;
}
}   // namespace f4m_142b11fd0

// @f4 0x142b12020
// `dynamic initializer for 'hknpVehicleDriverInputAnalogStatusClass''   hknpvehicledefaultanalogdriverinputreflection.cpp:132
namespace f4m_142b12030 {
extern unsigned char hknpVehicleDriverInputAnalogStatusClass_Members[];
extern unsigned char hknpVehicleDriverInputStatusClass[];
extern unsigned char hknpVehicleDriverInputAnalogStatusClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDriverInputAnalogStatusClass()
{
    hkClass_ctor(hknpVehicleDriverInputAnalogStatusClass_f, "hknpVehicleDriverInputAnalogStatus", hknpVehicleDriverInputStatusClass, 32, 0, 0, 0, 0, hknpVehicleDriverInputAnalogStatusClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b12030

// @f4 0x142b12090
// `dynamic initializer for 'hknpVehicleDriverInputAnalogStatusTypeInfo''   hknpvehicledefaultanalogdriverinputreflection.cpp:174
namespace f4m_142b120a0 {
extern const char* hknpVehicleDriverInputAnalogStatusTypeInfo_f;
extern const char* DAT_146575838;
extern void* DAT_146575840;
extern void* DAT_146575848;
extern void* DAT_146575850;
extern unsigned __int64 DAT_146575858;
void* getVtablehknpVehicleDriverInputAnalogStatus_f();
void finishLoadedObjecthknpVehicleDriverInputAnalogStatus_f(void* apObject);
void cleanupLoadedObjecthknpVehicleDriverInputAnalogStatus_f(void* apObject);

void init_hknpVehicleDriverInputAnalogStatusTypeInfo()
{
	void* pType = getVtablehknpVehicleDriverInputAnalogStatus_f();
	hknpVehicleDriverInputAnalogStatusTypeInfo_f = "hknpVehicleDriverInputAnalogStatus";
	DAT_146575838 = "!hknpVehicleDriverInputAnalogStatus";
	DAT_146575840 = finishLoadedObjecthknpVehicleDriverInputAnalogStatus_f;
	DAT_146575848 = cleanupLoadedObjecthknpVehicleDriverInputAnalogStatus_f;
	DAT_146575850 = pType;
	DAT_146575858 = 0x20;
}
}   // namespace f4m_142b120a0
