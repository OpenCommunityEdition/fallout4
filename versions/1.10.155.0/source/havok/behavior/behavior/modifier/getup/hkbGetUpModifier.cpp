#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141ede1f0
// hkbGetUpModifier::hkbGetUpModifier   hkbgetupmodifier.cpp:43
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141ede200 {
#define HK_DISABLE_MATH_CONSTRUCTORS
class hkbBindable:public hkReferencedObject {public:hkRefPtr<class hkbVariableBindingSet> m_variableBindingSet;hkArray<hkbBindable*> m_cachedBindables;hkBool m_areBindablesCached,m_hasEnableChanged;};
enum hkbNodeType {GET_UP=95};
class hkbNode:public hkbBindable {public:hkUint64 m_userData;hkStringPtr m_name;hkUint16 m_id;hkInt8 m_cloneState;hkUint8 m_type;class hkbNodeInfo* m_nodeInfo;hkbNode(hkbNodeType);virtual ~hkbNode();};
class hkbModifier:public hkbNode {public:hkBool m_enable;hkbModifier(hkbNodeType type):hkbNode(type),m_enable(true){}};
class hkbGetUpModifier:public hkbModifier {public:hkVector4f m_groundNormal;float m_duration,m_alignWithGroundDuration;short m_rootBoneIndex,m_otherBoneIndex,m_anotherBoneIndex;float m_timeSinceBegin,m_timeStep;hkBool m_initNextModify;hkbGetUpModifier();virtual ~hkbGetUpModifier();};
// src: PC_PDB_2019 0x141ede200
hkbGetUpModifier::hkbGetUpModifier():hkbModifier(GET_UP),m_groundNormal(0,0,0,0),m_duration(1),m_alignWithGroundDuration(0),m_rootBoneIndex(-1),m_otherBoneIndex(-1),m_anotherBoneIndex(-1),m_timeSinceBegin(0),m_timeStep(0),m_initNextModify(false){}
}   // namespace f4m_141ede200
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ede250
// hkbGetUpModifier::hkbGetUpModifier   hkbgetupmodifier.cpp:51
namespace f4m_141ede260 {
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

struct hkBool
{
    hkBool() {}
    hkBool(bool b) { m_bool = (char)b; }
    hkBool& operator=(bool b) { m_bool = (char)b; return *this; }
    char m_bool;
};

class hkbGetUpModifier : public hkbModifier
{
public:
    hkbGetUpModifier(const hkbGetUpModifier& mod);
    virtual ~hkbGetUpModifier();

    char pad58[0x60 - 0x58];
    char data60[0x7e - 0x60];
    char pad7e[0x80 - 0x7e];
    float m_timeSinceBegin;         // 0x80
    float m_timeStep;               // 0x84
    hkBool m_initNextModify;        // 0x88
    char pad89[0x90 - 0x89];
};

// src: PC_PDB_2019 0x141ede260
hkbGetUpModifier::hkbGetUpModifier(const hkbGetUpModifier& mod)
    : hkbModifier(mod)
{
    m_timeSinceBegin = 0.0f;
    m_timeStep = 0.0f;
    m_initNextModify = false;
    hkString_memCpy(data60, mod.data60, 0x1e);
}
}   // namespace f4m_141ede260

// @f4 0x141ede2c0
// hkbGetUpModifier::activate   hkbgetupmodifier.cpp:65
namespace f4m_141ede2d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkbContext;

class hkbGetUpModifier
{
public:
    virtual void activate(const hkbContext& context);

    uint8_t unknown008[0x78];
    float unknown080;
    float unknown084;
    uint8_t unknown088;
};

void hkbGetUpModifier_activate(hkbGetUpModifier* object, const hkbContext& context)
{
    object->unknown088 = 1;
    object->unknown080 = 0.0f;
    object->unknown084 = 0.0f;
}
}   // namespace f4m_141ede2d0

// @f4 0x141ede2e0
// hkbGetUpModifier::update   hkbgetupmodifier.cpp:205
namespace f4m_141ede2f0 {
// src: PC_PDB_2019 0x141ede2f0

class hkbContext;

class hkbGetUpModifier
{
public:
    virtual void update(const hkbContext& context, float deltaTime);

    unsigned char m_reserved00[0x78];
    float         m_startTime;     // +0x80
    float         m_elapsedTime;   // +0x84
};

void hkbGetUpModifier::update(const hkbContext& context, float deltaTime)
{
    m_startTime += deltaTime;
    m_elapsedTime += deltaTime;
}
}   // namespace f4m_141ede2f0

// @f4 0x141ede4d0
// hkbGetUpModifier::cloneNode   hkbgetupmodifier.cpp:267
namespace f4m_141ede4e0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbGetUpModifier_ctor(uint64_t, uint64_t);

void hkbGetUpModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x90));
  if (value1 == 0) {
    return;
  }
  hkbGetUpModifier_ctor((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ede4e0

// @f4 0x141eded40
// hkbGetUpModifier::hkbGetUpModifier   hkbgetupmodifier.cpp:57
namespace f4m_141eded50 {
// src: PC_PDB_2019 0x141eded50

class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual void nodeUpdate();

protected:
    char m_reserved[0x3B];
    unsigned char m_nodeType;   // +0x43
};

class hkbGetUpModifier : public hkbNode
{
public:
    hkbGetUpModifier(hkFinishLoadedObjectFlag flag);
    virtual void nodeUpdate();

private:
    char m_body[0x48];
};

hkbGetUpModifier::hkbGetUpModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag)
{
    if (flag.m_finishing)
    {
        m_nodeType = 0x5f;
    }
}
}   // namespace f4m_141eded50

// @f4 0x141eded80
// hkbGetUpModifier::operator new   hkbgetupmodifier.h:28
namespace f4m_141eded90 {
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

void hkbGetUpModifier_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141eded90

// @f4 0x141ededb0
// hkbGetUpModifier::operator delete   hkbgetupmodifier.h:28
namespace f4m_141ededc0 {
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

void hkbGetUpModifier_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ededc0

// @f4 0x141edee00
// hkbGetUpModifier::`scalar deleting destructor'
namespace f4m_141edee10 {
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

hkObj* target_141edee10(hkObj* self, uint32_t flags) {
    hkbNode_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141edee10
