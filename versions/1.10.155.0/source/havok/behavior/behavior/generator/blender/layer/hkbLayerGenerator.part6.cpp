#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include "hkbContext.h"
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <windows.h>

// @f4 0x141eea340
// hkbLayerGenerator::collectBindables   hkblayergenerator.cpp:76
namespace f4m_141eea350 {
struct Visitor_141eea350 {
    virtual void unk00(void* arg);
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* arg);
};

struct Visitable_141eea350 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* arg);
};

struct Container_141eea350 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    Visitable_141eea350** items;
    int count;
};

void hkbLayerGenerator_collectBindables(Container_141eea350* container, Visitor_141eea350* visitor)
{
    visitor->unk00(container);

    int count = container->count;
    for (int i = 0; i < count; ++i) {
        Visitable_141eea350* item = container->items[i];
        item->unk20(visitor);
    }
}
}   // namespace f4m_141eea350

// @f4 0x141eeaa30
// hkbLayerGenerator::getMaxNumChildren   hkblayergenerator.cpp:213
namespace f4m_141eeaa40 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    int m90; // +0x90
    uint8_t pad94[0x8];
    int m9c; // +0x9c
};


int hkbLayerGenerator_getMaxNumChildren(Object* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        return apArg1->m9c;
    }
    return apArg1->m90;
}
}   // namespace f4m_141eeaa40

// @f4 0x141eeaa50
// hkbLayerGenerator::getChildren   hkblayergenerator.cpp:225
namespace f4m_141eeaa60 {
class hkbNode;
struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
  hkbNodeChildInfo()
      : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false),
        m_stopped(false) {}
};
class hkbNode : public hkReferencedObject {
public:
  struct ChildrenInfo {
    hkArray<hkbNodeChildInfo> &m_childInfos;
  };
};
class hkbGenerator : public hkbNode {
  char m_generatorState[120];
};
class hkbLayer {
public:
  char m_layerPad[0x30];
  hkbGenerator *m_generator;
};
struct LayerInternalState {
  float m_weight;
  float m_timeElapsed;
  float m_onFraction;
  char m_fadingState;
  hkBool m_useMotion;
  hkBool m_syncNextFrame;
  hkBool m_isActive;
};
class hkbLayerGenerator : public hkbGenerator {
public:
  hkArray<hkbLayer *> m_layers;
  short m_indexOfSyncMasterChild;
  char m_flags;
  int m_numActiveLayers;
  hkArray<LayerInternalState> m_layerInternalStates;
  virtual void getChildren(int flags, ChildrenInfo &childrenInfo);
};

// src: PC_PDB_2019 0x141eeaa60
void hkbLayerGenerator::getChildren(int flags, ChildrenInfo &childrenInfo) {
  unsigned int activeOnly = flags & 1;
  if (activeOnly && m_layerInternalStates.getSize() != m_layers.getSize())
    return;
  int count = 0;
  long long i = 0;
  const long long n = m_layers.getSize();
  for (; i < n; ++i) {
    if (activeOnly && !m_layerInternalStates.begin()[i].m_isActive)
      continue;
    childrenInfo.m_childInfos.setSize(count + 1);
    childrenInfo.m_childInfos[count++].m_node = m_layers.begin()[i]->m_generator;
  }
}
}   // namespace f4m_141eeaa60

// @f4 0x141eeae60
// hkbLayerGenerator::cloneNode   hkblayergenerator.cpp:408
namespace f4m_141eeae70 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbLayerGenerator_ctor(uint64_t, uint64_t);

void hkbLayerGenerator_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xb8));
  if (value1 == 0) {
    return;
  }
  hkbLayerGenerator_ctor((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141eeae70

// @f4 0x141eeaeb0
// hkbLayerGenerator::getActiveEvents   hkblayergenerator.cpp:413
namespace f4m_141eeaec0 {
class Object_141ee8730;

extern Object_141ee8730 hkContainerHeapAllocator_s_alloc;

void hkMapBase_insert(void* stream, const char* name, uint64_t value, int flag);

struct Object_141eeaec0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    int32_t field50;
    int32_t field54;
};

struct Container_141eeaec0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    Object_141eeaec0** entries;
    int32_t count;
};

void hkbLayerGenerator_getActiveEvents(Container_141eeaec0* container, void* stream)
{
    int count = container->count;
    for (int i = 0; i < count; ++i) {
        Object_141eeaec0* entry = container->entries[i];
        if (entry->field50 >= 0)
            hkMapBase_insert(stream, reinterpret_cast<char*>(&hkContainerHeapAllocator_s_alloc), entry->field50, 1);
        if (entry->field54 >= 0)
            hkMapBase_insert(stream, reinterpret_cast<char*>(&hkContainerHeapAllocator_s_alloc), entry->field54, 1);
    }
}
}   // namespace f4m_141eeaec0

// @f4 0x141eeaf60
// hkbLayerGenerator::generate   hkblayergenerator.cpp:550
namespace f4m_141eeaf70 {
class hkaSkeleton;
class hkQsTransformf;
class hkbGeneratorOutput;
struct hkbPoseData {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    int16_t m_poseOffset;   // 14
    const hkQsTransformf* getPose() const { return reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<const char*>(this) + m_poseOffset); }
};
struct hkbPoseHolder { const hkbPoseData* m_data; };
struct hkbCharacterSetup {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    const hkaSkeleton* m_animationSkeleton;   // 20
};
class hkbCharacter {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    const hkbPoseHolder* m_poseHolder;   // 30
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    const hkbCharacterSetup* m_setup;    // 78
};
class hkbContext { public: hkbCharacter* m_character; };
class hkbGenerator {
public:
    virtual ~hkbGenerator();
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output, float timeOffset) const;
};
class hkbLayerGenerator : public hkbGenerator {
public:
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output, float timeOffset) const;
};
class hkbLayerGeneratorUtils {
public:
    static void generateInternal(const hkbLayerGenerator& gen, const hkaSkeleton& skeleton, const hkQsTransformf& referencePose, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output);
};

// src: PC_PDB_2019 0x141eeaf70
void hkbLayerGenerator::generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output, float) const {
    const hkbCharacter* character = context.m_character;
    hkbLayerGeneratorUtils::generateInternal(*this, *character->m_setup->m_animationSkeleton, *character->m_poseHolder->m_data->getPose(), activeChildrenOutput, output);
}
}   // namespace f4m_141eeaf70

// @f4 0x141eeaf90
// hkbLayerGenerator::canRecycleOutput   hkblayergenerator.cpp:426
namespace f4m_141eeafa0 {
struct Object;

struct Object
{
    uint8_t pad0[0x9c];
    int m9c; // +0x9c
};


bool hkbLayerGenerator_canRecycleOutput(Object* apArg1)
{
    return (apArg1->m9c == 1);
}
}   // namespace f4m_141eeafa0

// @f4 0x141eeba60
// hkbLayerGenerator::setLocalTime   hkblayergenerator.cpp:535
namespace f4m_141eeba70 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
};


void hkbLayerGenerator_setLocalTime(Object* apArg1)
{
    apArg1->vf25();
}
}   // namespace f4m_141eeba70

// @f4 0x141eeba70
// hkbLayerGenerator::startEcho   hkblayergenerator.cpp:540
namespace f4m_141eeba80 {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    unsigned char mb0; // +0xb0
};


void hkbLayerGenerator_startEcho(Object* apArg1)
{
    apArg1->mb0 = 1;
}
}   // namespace f4m_141eeba80

// @f4 0x141eec050
// hkbLayer::operator new   hkblayer.h:23
namespace f4m_141eec060 {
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

void hkbLayer_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141eec060

// @f4 0x141eec080
// hkbLayerGenerator::operator new   hkblayergenerator.h:21
namespace f4m_141eec090 {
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

void hkbLayerGenerator_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141eec090

// @f4 0x141eec0b0
// hkbLayerGenerator::operator delete   hkblayergenerator.h:21
namespace f4m_141eec0c0 {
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

void hkbLayerGenerator_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141eec0c0

// @f4 0x141eec120
// hkbLayerGenerator::`scalar deleting destructor'
namespace f4m_141eec130 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbLayerGenerator_dtor(void* self);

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

hkObj* target_141eec130(hkObj* self, uint32_t flags) {
    hkbLayerGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141eec130
