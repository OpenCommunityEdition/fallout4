#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141dedca0
// finishLoadedObjecthkbCameraShakeEventPayload   hkbcamerashakeeventpayloadreflection.cpp:111
namespace f4m_141dedcb0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e67a48;

void finishLoadedObjecthkbCameraShakeEventPayload_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e67a48;
    }
}
}   // namespace f4m_141dedcb0

// @f4 0x141dedcc0
// cleanupLoadedObjecthkbCameraShakeEventPayload   hkbcamerashakeeventpayloadreflection.cpp:117
namespace f4m_141dedcd0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCameraShakeEventPayload_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dedcd0

// @f4 0x141dedcd0
// getVtablehkbCameraShakeEventPayload   hkbcamerashakeeventpayloadreflection.cpp:121
namespace f4m_141dedce0 {
extern unsigned char DAT_142e67a48[];

void* getVtablehkbCameraShakeEventPayload_f()
{
    return DAT_142e67a48;
}
}   // namespace f4m_141dedce0

// @f4 0x141dedce0
// hkbCameraShakeEventPayload::hkbCameraShakeEventPayload   hkbcamerashakeeventpayload.h:35
namespace f4m_141dedcf0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e67a48[];

Object* hkbCameraShakeEventPayload_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e67a48;
    return apArg1;
}
}   // namespace f4m_141dedcf0

// @f4 0x141dedcf0
// hkbCameraShakeEventPayload::~hkbCameraShakeEventPayload
namespace f4m_141dedd00 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkbCameraShakeEventPayload_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141dedd00

// @f4 0x141dedd00
// hkbCameraShakeEventPayload::operator new   hkbcamerashakeeventpayload.h:23
namespace f4m_141dedd10 {
// src: PC_PDB_2019 0x141dedd10
class hkbCameraShakeEventPayload {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbCameraShakeEventPayload::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141dedd10

// @f4 0x141dedd10
// hkbCameraShakeEventPayload::operator delete   hkbcamerashakeeventpayload.h:23
namespace f4m_141dedd20 {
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

void hkbCameraShakeEventPayload_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141dedd20

// @f4 0x141dedd60
// hkbCameraShakeEventPayload::`scalar deleting destructor'
namespace f4m_141dedd70 {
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

hkObj* target_141dedd70(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141dedd70

// @f4 0x142b03c60
// `dynamic initializer for 'hkbCameraShakeEventPayloadClass''   hkbcamerashakeeventpayloadreflection.cpp:101
namespace f4m_142b03c70 {
extern char hkbCameraShakeEventPayloadClass_f;
extern char hkbEventPayloadClass;
extern char hkbCameraShakeEventPayloadClass_Members;
extern char hkbCameraShakeEventPayload_Default;

extern void hkClass_ctor(char*, const char*, char*, int,
                           void*, int, void*, int, void*, int,
                           void*, void*, int, int);

void init_hkbCameraShakeEventPayloadClass()
{
    hkClass_ctor(&hkbCameraShakeEventPayloadClass_f, "hkbCameraShakeEventPayload", &hkbEventPayloadClass, 0x18,
                  0, 0, 0, 0,
                  &hkbCameraShakeEventPayloadClass_Members, 2,
                  &hkbCameraShakeEventPayload_Default, 0, 0, 0);
}
}   // namespace f4m_142b03c70

// @f4 0x142b03cd0
// `dynamic initializer for 'hkbCameraShakeEventPayloadTypeInfo''   hkbcamerashakeeventpayloadreflection.cpp:143
namespace f4m_142b03ce0 {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finish)(void* object, int finishing);
    void (*cleanup)(void* object);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo hkbCameraShakeEventPayloadTypeInfo_f;
void finishLoadedObjecthkbCameraShakeEventPayload_2(void* object, int finishing);
void cleanupLoadedObjecthkbCameraShakeEventPayload_2(void* object);
const void* getVtablehkbCameraShakeEventPayload_f();

void init_hkbCameraShakeEventPayloadTypeInfo()
{
    const void* payloadVtable = getVtablehkbCameraShakeEventPayload_f();
    hkbCameraShakeEventPayloadTypeInfo_f.name = "hkbCameraShakeEventPayload";
    hkbCameraShakeEventPayloadTypeInfo_f.scopedName = "!hkbCameraShakeEventPayload";
    hkbCameraShakeEventPayloadTypeInfo_f.finish = finishLoadedObjecthkbCameraShakeEventPayload_2;
    hkbCameraShakeEventPayloadTypeInfo_f.cleanup = cleanupLoadedObjecthkbCameraShakeEventPayload_2;
    hkbCameraShakeEventPayloadTypeInfo_f.vtable = payloadVtable;
    hkbCameraShakeEventPayloadTypeInfo_f.objectSize = 0x18;
}
}   // namespace f4m_142b03ce0
