#include "f4_common.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x141e086f0
// finishLoadedObjecthknpVehicleDefaultEngine   hknpvehicledefaultenginereflection.cpp:76
namespace f4m_141e08700 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e93800;

void finishLoadedObjecthknpVehicleDefaultEngine_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e93800;
    }
}
}   // namespace f4m_141e08700

// @f4 0x141e08710
// cleanupLoadedObjecthknpVehicleDefaultEngine   hknpvehicledefaultenginereflection.cpp:82
namespace f4m_141e08720 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpVehicleDefaultEngine_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e08720

// @f4 0x141e08720
// getVtablehknpVehicleDefaultEngine   hknpvehicledefaultenginereflection.cpp:86
namespace f4m_141e08730 {
extern unsigned char DAT_142e93800[];

void* getVtablehknpVehicleDefaultEngine_f()
{
    return DAT_142e93800;
}
}   // namespace f4m_141e08730

// @f4 0x141e08730
// hknpVehicleDefaultEngine::hknpVehicleDefaultEngine   hknpvehicledefaultengine.h:31
namespace f4m_141e08740 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e93800[];

Object* hknpVehicleDefaultEngine_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e93800;
    return apArg1;
}
}   // namespace f4m_141e08740

// @f4 0x141e08740
// hknpVehicleEngine::hknpVehicleEngine   hknpvehicleengine.h:44
namespace f4m_141e08750 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e937d0[];

Object* hknpVehicleEngine_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e937d0;
    return apArg1;
}
}   // namespace f4m_141e08750

// @f4 0x141e08750
// hknpVehicleDefaultEngine::~hknpVehicleDefaultEngine
namespace f4m_141e08760 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hknpVehicleDefaultEngine_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e08760

// @f4 0x141e08760
// hknpVehicleEngine::~hknpVehicleEngine
namespace f4m_141e08770 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hknpVehicleEngine_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e08770

// @f4 0x141e08770
// hknpVehicleDefaultEngine::operator new   hknpvehicledefaultengine.h:24
namespace f4m_141e08780 {
// src: PC_PDB_2019 0x141e08780
class hknpVehicleDefaultEngine {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpVehicleDefaultEngine::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e08780

// @f4 0x141e08780
// hknpVehicleDefaultEngine::operator delete   hknpvehicledefaultengine.h:24
namespace f4m_141e08790 {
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

void hknpVehicleDefaultEngine_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e08790

// @f4 0x141e087d0
// hknpVehicleEngine::operator delete   hknpvehicleengine.h:40
namespace f4m_141e087e0 {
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

void hknpVehicleEngine_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e087e0

// @f4 0x141e08820
// hknpVehicleDefaultEngine::`scalar deleting destructor'
namespace f4m_141e08830 {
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

hkObj* target_141e08830(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x38 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e08830

// @f4 0x141e08880
// hknpVehicleEngine::`scalar deleting destructor'
namespace f4m_141e08890 {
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

hkObj* target_141e08890(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e08890

// @f4 0x142b12220
// `dynamic initializer for 'hknpVehicleDefaultEngineClass''   hknpvehicledefaultenginereflection.cpp:66
namespace f4m_142b12230 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

void hkClass_ctor(hkClass* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                   int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                   uint32_t flags, uint32_t version);

extern hkClass hknpVehicleDefaultEngineClass_f;                // hknpVehicleDefaultEngineClass
extern hkClass hknpVehicleEngineClass;                // its parent class
extern const hkClassMember hknpVehicleDefaultEngineClass_Members[]; // its member table

// src: STRING "hknpVehicleDefaultEngine" (static construction of its reflection class)
void InitHknpVehicleDefaultEngineClass()
{
    hkClass_ctor(&hknpVehicleDefaultEngineClass_f, "hknpVehicleDefaultEngine", &hknpVehicleEngineClass, 0x38, 0, 0, 0, 0, hknpVehicleDefaultEngineClass_Members, 10, 0, 0,
                  0, 0);
}
}   // namespace f4m_142b12230

// @f4 0x142b12290
// `dynamic initializer for 'hknpVehicleDefaultEngineTypeInfo''   hknpvehicledefaultenginereflection.cpp:108
namespace f4m_142b122a0 {
extern const void* hknpVehicleDefaultEngineTypeInfo_f;
extern const void* DAT_146575988;
extern void (*DAT_146575990)();
extern void (*DAT_146575998)();
extern void* DAT_1465759a0;
extern unsigned __int64 DAT_1465759a8;
extern char DAT_142e93828[];
extern char DAT_142e93848[];
void* getVtablehknpVehicleDefaultEngine_f();
void finishLoadedObjecthknpVehicleDefaultEngine_f();
void cleanupLoadedObjecthknpVehicleDefaultEngine_f();

void init_hknpVehicleDefaultEngineTypeInfo()
{
	void* pResult = getVtablehknpVehicleDefaultEngine_f();
	hknpVehicleDefaultEngineTypeInfo_f = DAT_142e93828;
	DAT_146575988 = DAT_142e93848;
	DAT_146575990 = finishLoadedObjecthknpVehicleDefaultEngine_f;
	DAT_146575998 = cleanupLoadedObjecthknpVehicleDefaultEngine_f;
	DAT_1465759a0 = pResult;
	DAT_1465759a8 = 0x38;
}
}   // namespace f4m_142b122a0
