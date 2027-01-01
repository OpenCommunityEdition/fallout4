#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de92e0
// finishLoadedObjecthkcdPlanarCsgOperandGeomSource   hkcdplanarcsgoperandreflection.cpp:73
namespace f4m_141de92f0 {
void hkcdPlanarCsgOperand_GeomSource_ctor(void* object);

void finishLoadedObjecthkcdPlanarCsgOperandGeomSource_f(void* object)
{
    if (object != 0)
        hkcdPlanarCsgOperand_GeomSource_ctor(object);
}
}   // namespace f4m_141de92f0

// @f4 0x141de9300
// cleanupLoadedObjecthkcdPlanarCsgOperandGeomSource   hkcdplanarcsgoperandreflection.cpp:79
namespace f4m_141de9310 {
void hkcdPlanarCsgOperand_GeomSource_dtor();

void cleanupLoadedObjecthkcdPlanarCsgOperandGeomSource_f(void)
{
    hkcdPlanarCsgOperand_GeomSource_dtor();
    return;
}
}   // namespace f4m_141de9310

// @f4 0x141de9310
// finishLoadedObjecthkcdPlanarCsgOperand   hkcdplanarcsgoperandreflection.cpp:131
namespace f4m_141de9320 {
void hkcdPlanarCsgOperand_ctor(void* object);

void finishLoadedObjecthkcdPlanarCsgOperand_f(void* object)
{
    if (object != 0)
        hkcdPlanarCsgOperand_ctor(object);
}
}   // namespace f4m_141de9320

// @f4 0x141de9330
// cleanupLoadedObjecthkcdPlanarCsgOperand   hkcdplanarcsgoperandreflection.cpp:137
namespace f4m_141de9340 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkcdPlanarCsgOperand_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de9340

// @f4 0x141de9340
// getVtablehkcdPlanarCsgOperand   hkcdplanarcsgoperandreflection.cpp:141
namespace f4m_141de9350 {
// addr: 0x141de9030
// src: reasoned from disassembly of hkMemoryResourceContainer construction

struct hkFinishLoadedObjectFlag_141de9030
{
    int m_finishing;
};

struct hkMemoryResourceContainer_141de9030
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
    long long m_field4;
    long long m_field5;
};

extern "C" {
void hkcdPlanarCsgOperand_ctor(hkMemoryResourceContainer_141de9030* self, hkFinishLoadedObjectFlag_141de9030 flag);
}

void* getVtablehkcdPlanarCsgOperand_f()
{
    hkFinishLoadedObjectFlag_141de9030 flag = {0};
    hkMemoryResourceContainer_141de9030 obj;
    hkcdPlanarCsgOperand_ctor(&obj, flag);
    return obj.vtable;
}
}   // namespace f4m_141de9350

// @f4 0x141de9380
// hkcdPlanarCsgOperand::GeomSource::operator delete   hkcdplanarcsgoperand.h:35
namespace f4m_141de9390 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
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
    uint32_t m_refObjLocalStore;
};

void hkcdPlanarCsgOperand_GeomSource_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141de9390

// @f4 0x141de93c0
// hkcdPlanarCsgOperand::GeomSource::`scalar deleting destructor'
namespace f4m_141de93d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdPlanarCsgOperand_GeomSource_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141de93d0(void* self, uint32_t flags) {
    hkcdPlanarCsgOperand_GeomSource_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141de93d0

// @f4 0x142b013a0
// `dynamic initializer for 'hkcdPlanarCsgOperandClass''   hkcdplanarcsgoperandreflection.cpp:121
namespace f4m_142b013b0 {
extern unsigned char hkcdPlanarCsgOperand_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkcdPlanarCsgOperandClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdPlanarCsgOperandClass()
{
    hkClass_ctor(hkcdPlanarCsgOperandClass_f, "hkcdPlanarCsgOperand", hkReferencedObjectClass_f, 64, 0, 0, 0, 0, hkcdPlanarCsgOperand_Members, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b013b0

// @f4 0x142b01410
// `dynamic initializer for 'hkcdPlanarCsgOperandGeomSourceClass''   hkcdplanarcsgoperandreflection.cpp:63
namespace f4m_142b01420 {
extern unsigned char hkcdPlanarCsgOperand_GeomSourceClass_Members[];
extern unsigned char hkcdPlanarCsgOperandGeomSourceClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdPlanarCsgOperandGeomSourceClass()
{
    hkClass_ctor(hkcdPlanarCsgOperandGeomSourceClass_f, "hkcdPlanarCsgOperandGeomSource", 0, 24, 0, 0, 0, 0, hkcdPlanarCsgOperand_GeomSourceClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b01420

// @f4 0x142b01470
// `dynamic initializer for 'hkcdPlanarCsgOperandTypeInfo''   hkcdplanarcsgoperandreflection.cpp:163
namespace f4m_142b01480 {
extern const char* hkcdPlanarCsgOperandTypeInfo_f;
extern const char* DAT_14656a8a8;
extern void* DAT_14656a8b0;
extern void* DAT_14656a8b8;
extern void* DAT_14656a8c0;
extern unsigned __int64 DAT_14656a8c8;
void* getVtablehkcdPlanarCsgOperand_f();
void finishLoadedObjecthkcdPlanarCsgOperand_f(void* apObject);
void cleanupLoadedObjecthkcdPlanarCsgOperand_f(void* apObject);

void init_hkcdPlanarCsgOperandTypeInfo()
{
	void* pType = getVtablehkcdPlanarCsgOperand_f();
	hkcdPlanarCsgOperandTypeInfo_f = "hkcdPlanarCsgOperand";
	DAT_14656a8a8 = "!hkcdPlanarCsgOperand";
	DAT_14656a8b0 = finishLoadedObjecthkcdPlanarCsgOperand_f;
	DAT_14656a8b8 = cleanupLoadedObjecthkcdPlanarCsgOperand_f;
	DAT_14656a8c0 = pType;
	DAT_14656a8c8 = 0x40;
}
}   // namespace f4m_142b01480
