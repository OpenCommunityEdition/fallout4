#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141e0a480
// finishLoadedObjecthknpWorldCinfo   hknpworldcinforeflection.cpp:203
namespace f4m_141e0a490 {
void hknpWorldCinfo_ctor(void* object);

void finishLoadedObjecthknpWorldCinfo_f(void* object)
{
    if (object != 0)
        hknpWorldCinfo_ctor(object);
}
}   // namespace f4m_141e0a490

// @f4 0x141e0a4a0
// cleanupLoadedObjecthknpWorldCinfo   hknpworldcinforeflection.cpp:209
namespace f4m_141e0a4b0 {
void hknpWorldCinfo_dtor();

void cleanupLoadedObjecthknpWorldCinfo_f(void)
{
    hknpWorldCinfo_dtor();
    return;
}
}   // namespace f4m_141e0a4b0

// @f4 0x141e0a4b0
// hknpWorldCinfo::operator delete   hknpworldcinfo.h:88
namespace f4m_141e0a4c0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* imp_TlsGetValue;

struct TaskContext_141e0a4c0
{
    uint8_t unk00[0x58];
    void* dispatcher;              
};

struct TaskDispatcher_141e0a4c0
{
    virtual void unk00();
    virtual void unk08();
    virtual void submit(void* task, uint32_t flags) = 0;
};

void hknpWorldCinfo_op_delete(void* task)
{
    if (task == 0)
        return;

    void* tls = ((void* (*)(uint32_t))imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
    TaskContext_141e0a4c0* context = (TaskContext_141e0a4c0*)tls;
    TaskDispatcher_141e0a4c0* dispatcher = (TaskDispatcher_141e0a4c0*)context->dispatcher;
    dispatcher->submit(task, 0x100);
}
}   // namespace f4m_141e0a4c0

// @f4 0x141e0a4f0
// hknpWorldCinfo::`scalar deleting destructor'
namespace f4m_141e0a500 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpWorldCinfo_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141e0a500(void* self, uint32_t flags) {
    hknpWorldCinfo_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x100);
    }
    return self;
}
}   // namespace f4m_141e0a500

// @f4 0x142b13340
// `dynamic initializer for 'hknpWorldCinfoClass''   hknpworldcinforeflection.cpp:193
namespace f4m_142b13350 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;
struct WorldDefaults;

extern hkClass hknpWorldCinfoClass_f;
extern const hkClassEnum hknpWorldCinfoEnums;
extern const hkClassMember hknpWorldCinfoClass_Members_f;
extern const WorldDefaults hknpWorldCinfo_Default;

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hknpWorldCinfoClass()
{
    hkClass_ctor(&hknpWorldCinfoClass_f, "hknpWorldCinfo", 0, 0x100,
        0, 0, &hknpWorldCinfoEnums, 3, &hknpWorldCinfoClass_Members_f, 37, &hknpWorldCinfo_Default, 0, 0, 5);
}
}   // namespace f4m_142b13350

// @f4 0x142b133c0
// `dynamic initializer for 'hknpWorldCinfoClass_Members''   hknpworldcinforeflection.cpp:108
namespace f4m_142b133d0 {
extern uint64_t hknpWorldCinfoSimulationTypeEnum;
extern uint64_t DAT_143862dc0;
extern uint64_t hknpWorldCinfoLeavingBroadPhaseBehaviorEnum;
extern uint64_t DAT_143862e88;

// src: REASONED; Copies two static values in order.
void init_hknpWorldCinfoClass_Members() {
    DAT_143862dc0 = hknpWorldCinfoSimulationTypeEnum;
    DAT_143862e88 = hknpWorldCinfoLeavingBroadPhaseBehaviorEnum;
}
}   // namespace f4m_142b133d0
