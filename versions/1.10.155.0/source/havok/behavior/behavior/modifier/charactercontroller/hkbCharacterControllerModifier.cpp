#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x141ecda50
// hkbCharacterControllerModifier::hkbCharacterControllerModifier   hkbcharactercontrollermodifier.cpp:30
namespace f4m_141ecda60 {
// src: PC_PDB_2019 0x141ecda60 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

enum hkbNodeType {};

extern char DAT_142e9dc68[];

extern __m128 DAT_143828470;
void* hkbNode_ctor(void* self, hkbNodeType);

class hkbCharacterControllerModifier
{
public:
    hkbCharacterControllerModifier();

    uint8_t base00[0x50];   // hkbNode (constructor 0x1418bb520)
    uint8_t unk50;   // 50
    uint8_t pad51[0x7];
    struct { uint32_t unk00; uint32_t unk04; uint32_t unk08; uint32_t unk0C; uint8_t pad10[0x8]; } m_controlData;   // 58 hkbCharacterControllerModifierControlData
    struct { __m128 unk00; } m_initialVelocity;   // 70 hkVector4f
    struct { uint8_t unk00; } m_initialVelocityCoordinates;   // 80 hkEnum<enum hkbCharacterControllerModifier::InitialVelocityCoordinates,signed char>
    struct { uint8_t unk00; } m_motionMode;   // 81 hkEnum<enum hkbCharacterControllerModifier::MotionMode,signed char>
    struct { uint8_t unk00; } m_forceDownwardMomentum;   // 82 hkBool
    struct { uint8_t unk00; } m_applyGravity;   // 83 hkBool
    struct { uint8_t unk00; } m_setInitialVelocity;   // 84 hkBool
    struct { uint8_t unk00; uint8_t pad01[0xa]; } m_isTouchingGround;   // 85 hkBool
    struct { __m128 unk00; } m_gravity;   // 90 hkVector4f
    struct { uint8_t unk00; uint8_t pad01[0xf]; } m_isInitialVelocityAdded;   // A0 hkBool
};

hkbCharacterControllerModifier::hkbCharacterControllerModifier()
{
    hkbNode_ctor(this, (hkbNodeType)0x42);
    unk50 = (uint8_t)0x1;
    ((void**)this)[0] = (void*)DAT_142e9dc68;
    m_controlData.unk00 = (uint32_t)0x3f800000;
    (&m_controlData.unk04)[0] = (uint32_t)0x3f800000;
    m_controlData.unk08 = 0;
    m_controlData.unk0C = 0;
    (&m_initialVelocity.unk00)[0] = DAT_143828470;
    m_initialVelocityCoordinates.unk00 = 0;
    m_motionMode.unk00 = 0;
    m_forceDownwardMomentum.unk00 = (uint8_t)0x1;
    m_applyGravity.unk00 = (uint8_t)0x1;
    m_setInitialVelocity.unk00 = 0;
    m_isTouchingGround.unk00 = (uint8_t)0x1;
    (&m_gravity.unk00)[0] = DAT_143828470;
    m_isInitialVelocityAdded.unk00 = 0;
}
}   // namespace f4m_141ecda60

// @f4 0x141ecdad0
// hkbCharacterControllerModifier::hkbCharacterControllerModifier   hkbcharactercontrollermodifier.cpp:37
namespace f4m_141ecdae0 {
class hkbNode_FUN_1418bb5a0
{
public:
    hkbNode_FUN_1418bb5a0(const hkbNode_FUN_1418bb5a0& other) throw();
    virtual ~hkbNode_FUN_1418bb5a0();

    char pad08[0x50 - 0x08];
};

class hkbModifier : public hkbNode_FUN_1418bb5a0
{
public:
    hkbModifier(const hkbModifier& other) : hkbNode_FUN_1418bb5a0(other), enable(other.enable) {}
    virtual ~hkbModifier();

    uint8_t enable;                 // 0x50
};

void hkString_memCpy(void* dst, const void* src, int n) throw();
extern __m128 DAT_143828470;

struct hkbCharacterControllerModifierControlData
{
    hkbCharacterControllerModifierControlData() throw()
    {
        m_a = 1.0f;
        m_b = 1.0f;
        m_c = 0.0f;
        m_d = 0.0f;
    }
    float m_a;
    float m_b;
    float m_c;
    float m_d;
    char pad[8];
};

class hkbCharacterControllerModifier : public hkbModifier
{
public:
    hkbCharacterControllerModifier(const hkbCharacterControllerModifier& mod);
    virtual ~hkbCharacterControllerModifier();

    hkbCharacterControllerModifierControlData m_controlData;    // 0x58
    char data70[0x86 - 0x70];
    char pad86[0x90 - 0x86];
    __m128 m_gravity;                                           // 0x90
    uint8_t m_isInitialVelocityAdded;                           // 0xa0
    char pada1[0xb0 - 0xa1];
};

// src: PC_PDB_2019 0x141ecdae0
hkbCharacterControllerModifier::hkbCharacterControllerModifier(const hkbCharacterControllerModifier& mod)
    : hkbModifier(mod)
{
    m_gravity = DAT_143828470;
    m_isInitialVelocityAdded = 0;
    hkString_memCpy(&m_controlData, &mod.m_controlData, 0x2e);
}
}   // namespace f4m_141ecdae0

// @f4 0x141ecdb50
// hkbCharacterControllerModifier::activate   hkbcharactercontrollermodifier.cpp:57
namespace f4m_141ecdb60 {
typedef void (*Callback1V)(uint64_t);
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint64_t hkbContext_getPhysicsInterface(uint64_t);

void hkbCharacterControllerModifier_activate(int64_t argument1,uint64_t argument2)
{
  int64_t *value1;

  value1 = (int64_t *)hkbContext_getPhysicsInterface((uint64_t)(argument2));
  if (value1 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(value1[2] + 0x20)))((uint64_t)(value1 + 2));
    ((Callback2V)(*(uint64_t *)(*value1 + 0x48)))((uint64_t)(value1), (uint64_t)(argument1 + 0x90));
    ((Callback1V)(*(uint64_t *)(value1[2] + 0x28)))((uint64_t)(value1 + 2));
  }
  *(uint8_t *)(argument1 + 0xa0) = 0;
  return;
}
}   // namespace f4m_141ecdb60

// @f4 0x141ecdbc0
// hkbCharacterControllerModifier::update   hkbcharactercontrollermodifier.cpp:75
namespace f4m_141ecdbd0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

struct Object3
{
    uint8_t pad0[0x85];
    unsigned char m85; // +0x85
};

unsigned char hkbCharacterControllerDriver_isSupported(void*, Object*);

void hkbCharacterControllerModifier_update(Object3* apArg1, Object* apArg2)
{
    if (apArg2->m0->m50 != 0)
    {
        apArg1->m85 = hkbCharacterControllerDriver_isSupported(apArg2->m0->m50, apArg2);
    }
}
}   // namespace f4m_141ecdbd0

// @f4 0x141ecdbf0
// hkbCharacterControllerModifier::cloneNode   hkbcharactercontrollermodifier.cpp:52
namespace f4m_141ecdc00 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbCharacterControllerModifier_ctor(uint64_t, uint64_t);

void hkbCharacterControllerModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xb0));
  if (value1 == 0) {
    return;
  }
  hkbCharacterControllerModifier_ctor((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ecdc00

// @f4 0x141ecdc40
// hkbCharacterControllerModifier::modify   hkbcharactercontrollermodifier.cpp:87
namespace f4m_141ecdc50 {
// src: PC_PDB_2019 0x141ecdc50
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned int hkMonitorStream_m_instance;  // TLS slot of the thread's monitor stream
extern const char DAT_142c630d0[];  // "Et" (end timer)

struct hkMonitorStream_141ecdc50
{
    struct TimerCommand
    {
        void setTime() { ticks = (unsigned int)__rdtsc(); }
        const char* command;
        unsigned int ticks;
        unsigned int pad0c;
    };
    void* unk00;
    char* current; // +0x08
    void* unk10;
    char* end;     // +0x18

    void Marker(const char* name)
    {
        if (current < end)
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(current);
            h->command = name;
            h->setTime();
            current = reinterpret_cast<char*>(h + 1);
        }
    }
    static hkMonitorStream_141ecdc50& getInstance() { return *(hkMonitorStream_141ecdc50*)TlsGetValue(hkMonitorStream_m_instance); }
};

class hkbContext;
class hkbGeneratorOutput;
class hkbCharacterControllerModifier;

class hkbCharacterControllerModifierUtils
{
public:
    static void characterControllersModifierModify(hkbCharacterControllerModifier& modifier, hkbGeneratorOutput& inOut);
};

class hkbModifier
{
public:
    virtual ~hkbModifier();
};

class hkbCharacterControllerModifier : public hkbModifier
{
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);
};

void hkbCharacterControllerModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
    hkMonitorStream_141ecdc50::getInstance().Marker("TtCharacterControllerModifier");
    hkbCharacterControllerModifierUtils::characterControllersModifierModify(*this, inOut);
    hkMonitorStream_141ecdc50::getInstance().Marker(DAT_142c630d0);
}
}   // namespace f4m_141ecdc50

// @f4 0x141ecdce0
// hkbCharacterControllerModifier::hkbCharacterControllerModifier   hkbcharactercontrollermodifier.cpp:44
namespace f4m_141ecdcf0 {
// hkbCharacterControllerModifier's finish-loading constructor.
// src: symbol map (??0hkbCharacterControllerModifier@@QEAA@VhkFinishLoadedObjectFlag@@@Z)

class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    uint8_t unk08[0x43 - 0x08];
    uint8_t m_type;
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}
};

class hkbCharacterControllerModifier : public hkbModifier
{
public:
    hkbCharacterControllerModifier(hkFinishLoadedObjectFlag flag);
    virtual ~hkbCharacterControllerModifier();
};

hkbCharacterControllerModifier::hkbCharacterControllerModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag)
{
    if (flag.m_finishing)
        m_type = 0x42;
}
}   // namespace f4m_141ecdcf0

// @f4 0x141ecdd80
// hkbCharacterControllerModifier::operator new   hkbcharactercontrollermodifier.h:67
namespace f4m_141ecdd90 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbCharacterControllerModifier_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ecdd90

// @f4 0x141ecddb0
// hkbCharacterControllerModifier::operator delete   hkbcharactercontrollermodifier.h:67
namespace f4m_141ecddc0 {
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

void hkbCharacterControllerModifier_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ecddc0

// @f4 0x141ecde00
// hkbCharacterControllerModifier::`scalar deleting destructor'
namespace f4m_141ecde10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbNode_dtor(void* self);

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

hkObj* target_141ecde10(hkObj* self, uint32_t flags) {
    hkbNode_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ecde10
