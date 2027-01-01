#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include <new>

// @f4 0x141dee5f0
// finishLoadedObjecthkbHoldFromBlendingTransitionEffect   hkbholdfromblendingtransitioneffectreflection.cpp:92
namespace f4m_141dee600 {
extern uint8_t DAT_142e6e688[];
extern void hkbBlendingTransitionEffect_ctor(void);

void finishLoadedObjecthkbHoldFromBlendingTransitionEffect_f(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    hkbBlendingTransitionEffect_ctor();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e6e688);
  }
  return;
}
}   // namespace f4m_141dee600

// @f4 0x141dee620
// cleanupLoadedObjecthkbHoldFromBlendingTransitionEffect   hkbholdfromblendingtransitioneffectreflection.cpp:98
namespace f4m_141dee630 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbHoldFromBlendingTransitionEffect_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dee630

// @f4 0x141dee630
// getVtablehkbHoldFromBlendingTransitionEffect   hkbholdfromblendingtransitioneffectreflection.cpp:102
namespace f4m_141dee640 {
// src: PC_PDB_2019 0x141dee640

// The flag a Havok object is built with when it is created from loaded data.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

// The constraint data base; its constructor is external.
class hkbBlendingTransitionEffect
{
public:
    hkbBlendingTransitionEffect(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A wheel constraint's data block, 0xd8 bytes.
class hkbHoldFromBlendingTransitionEffect : public hkbBlendingTransitionEffect
{
public:
    hkbHoldFromBlendingTransitionEffect(hkFinishLoadedObjectFlag flag) : hkbBlendingTransitionEffect(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0x180];
};

// src: PC_PDB_2019 0x141dee640
const void* getVtablehkbHoldFromBlendingTransitionEffect_f()
{
    hkbHoldFromBlendingTransitionEffect u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141dee640

// @f4 0x141dee660
// hkbHoldFromBlendingTransitionEffect::hkbHoldFromBlendingTransitionEffect   hkbholdfromblendingtransitioneffect.h:73
namespace f4m_141dee670 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e6e688[];
void hkbBlendingTransitionEffect_ctor(void*);

void* hkbHoldFromBlendingTransitionEffect_ctor(Object* apArg1)
{
    hkbBlendingTransitionEffect_ctor(apArg1);
    apArg1->m0 = DAT_142e6e688;
    return apArg1;
}
}   // namespace f4m_141dee670

// @f4 0x141dee6b0
// hkbHoldFromBlendingTransitionEffect::operator delete   hkbholdfromblendingtransitioneffect.h:24
namespace f4m_141dee6c0 {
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

void hkbHoldFromBlendingTransitionEffect_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141dee6c0

// @f4 0x141dee700
// hkbHoldFromBlendingTransitionEffect::`scalar deleting destructor'
namespace f4m_141dee710 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbBlendingTransitionEffect_dtor(void* self);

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

hkObj* target_141dee710(hkObj* self, uint32_t flags) {
    hkbBlendingTransitionEffect_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x190 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141dee710

// @f4 0x142b04b40
// `dynamic initializer for 'hkbHoldFromBlendingTransitionEffectClass''   hkbholdfromblendingtransitioneffectreflection.cpp:82
namespace f4m_142b04b50 {
extern unsigned char hkbHoldFromBlendingTransitionEffect_Members[];
extern unsigned char hkbHoldFromBlendingTransitionEffect_Default[];
extern unsigned char hkbBlendingTransitionEffectClass[];
extern unsigned char hkbHoldFromBlendingTransitionEffectClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbHoldFromBlendingTransitionEffectClass()
{
    hkClass_ctor(hkbHoldFromBlendingTransitionEffectClass_f, "hkbHoldFromBlendingTransitionEffect", hkbBlendingTransitionEffectClass, 400, 0, 0, 0, 0, hkbHoldFromBlendingTransitionEffect_Members, 4, hkbHoldFromBlendingTransitionEffect_Default, 0, 0, 0);
}
}   // namespace f4m_142b04b50

// @f4 0x142b04bb0
// `dynamic initializer for 'hkbHoldFromBlendingTransitionEffectTypeInfo''   hkbholdfromblendingtransitioneffectreflection.cpp:124
namespace f4m_142b04bc0 {
extern const void* hkbHoldFromBlendingTransitionEffectTypeInfo_f;
extern const void* DAT_14656cb98;
extern void (*DAT_14656cba0)();
extern void (*DAT_14656cba8)();
extern void* DAT_14656cbb0;
extern unsigned __int64 DAT_14656cbb8;
extern char DAT_142ddb530[];
extern char DAT_142e6e7c8[];
void* getVtablehkbHoldFromBlendingTransitionEffect_f();
void finishLoadedObjecthkbHoldFromBlendingTransitionEffect_f();
void cleanupLoadedObjecthkbHoldFromBlendingTransitionEffect_f();

void init_hkbHoldFromBlendingTransitionEffectTypeInfo()
{
	void* pResult = getVtablehkbHoldFromBlendingTransitionEffect_f();
	hkbHoldFromBlendingTransitionEffectTypeInfo_f = DAT_142ddb530;
	DAT_14656cb98 = DAT_142e6e7c8;
	DAT_14656cba0 = finishLoadedObjecthkbHoldFromBlendingTransitionEffect_f;
	DAT_14656cba8 = cleanupLoadedObjecthkbHoldFromBlendingTransitionEffect_f;
	DAT_14656cbb0 = pResult;
	DAT_14656cbb8 = 0x190;
}
}   // namespace f4m_142b04bc0
