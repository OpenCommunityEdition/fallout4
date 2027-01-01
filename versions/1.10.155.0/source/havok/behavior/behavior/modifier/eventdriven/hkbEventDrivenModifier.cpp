#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141ed36d0
// hkbEventDrivenModifier::hkbEventDrivenModifier   hkbeventdrivenmodifier.cpp:21
namespace f4m_141ed36e0 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x28];
    __int64 m30;
    uint8_t pad38[0x28];
    __int64 m60;
    uint8_t m68;
    uint8_t pad69;
};

extern unsigned char DAT_142e9e858[];
void hkbModifierWrapper_ctor(void*, int);

void* hkbEventDrivenModifier_ctor(Object* apArg1)
{
    hkbModifierWrapper_ctor(apArg1, 0x4b);
    apArg1->m60 = -1;
    apArg1->m0 = DAT_142e9e858;
    (&apArg1->m68)[0] = 0x0;
    apArg1->pad69 = 0x0;
    apArg1->m30 |= 1;
    return apArg1;
}
}   // namespace f4m_141ed36e0

// @f4 0x141ed3710
// hkbEventDrivenModifier::hkbEventDrivenModifier   hkbeventdrivenmodifier.cpp:33
namespace f4m_141ed3720 {
extern uint8_t DAT_142e9e858[];
extern void hkbModifierWrapper_ctor_2(void);

uint64_t * hkbEventDrivenModifier_ctor_2(uint64_t *argument1,int64_t argument2)
{
  hkbModifierWrapper_ctor_2();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e9e858);
  *(uint32_t *)(argument1 + 0xc) = *(uint32_t *)(argument2 + 0x60);
  *(uint32_t *)((int64_t)argument1 + 100) = *(uint32_t *)(argument2 + 100);
  *(uint8_t *)(argument1 + 0xd) = *(uint8_t *)(argument2 + 0x68);
  *(uint8_t *)((int64_t)argument1 + 0x69) = 0;
  argument1[6] = argument1[6] | 1;
  return argument1;
}
}   // namespace f4m_141ed3720

// @f4 0x141ed3760
// hkbEventDrivenModifier::activate   hkbeventdrivenmodifier.cpp:53
namespace f4m_141ed3770 {
struct Object;

struct Object
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
    unsigned char m69; // +0x69
};


int hkbEventDrivenModifier_activate(Object* apArg1)
{
    apArg1->m69 = apArg1->m68;
    return apArg1->m68;
}
}   // namespace f4m_141ed3770

// @f4 0x141ed3770
// hkbEventDrivenModifier::getChildren   hkbeventdrivenmodifier.cpp:58
namespace f4m_141ed3780 {
struct hkResult
{
    hkResult() {}
    int m_enum;
};

class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int capacity, int elemSize);
};

class hkbNode;

struct hkbNodeChildInfo
{
    hkbNodeChildInfo() throw() : m_node(0), m_nodeInfo(0), m_word(0), m_flag(0), m_pad(0) {}
    hkbNode* m_node;
    void* m_nodeInfo;
    uint16_t m_word;
    uint8_t m_flag;
    uint8_t m_pad;
};

template <class T>
struct hkArray
{
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbNode
{
public:
    struct ChildrenInfo
    {
        hkArray<hkbNodeChildInfo>& m_childInfos;
    };
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void getChildren(int, ChildrenInfo& arChildrenInfo);
};

class hkbEventDrivenModifier : public hkbNode
{
public:
    virtual void getChildren(int flags, ChildrenInfo& childrenInfo);

    char pad08[0x50 - 0x08];
    bool m_enable;                  // 0x50
    char pad51[0x58 - 0x51];
    hkbNode* m_modifier;            // 0x58
    char pad60[0x69 - 0x60];
    bool m_isActive;                // 0x69
};

// src: PC_PDB_2019 0x141ed3780
void hkbEventDrivenModifier::getChildren(int flags, ChildrenInfo& childrenInfo)
{
    if (!(flags & 4))
    {
        if ((flags & 1) && (!m_isActive || !m_enable))
            return;
        if (m_modifier)
        {
            hkArray<hkbNodeChildInfo>& infos = childrenInfo.m_childInfos;
            if (infos.getCapacity() < 1)
            {
                int cap2 = infos.getCapacity() * 2;
                hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, &infos, cap2 > 1 ? cap2 : 1, sizeof(hkbNodeChildInfo));
            }
            int oldSize = infos.m_size;
            int numNew = 1 - oldSize;
            hkbNodeChildInfo* p = infos.m_data + oldSize;
            for (int i = 0; i < numNew; ++i)
                new (p + i) hkbNodeChildInfo();
            infos.m_size = 1;
            childrenInfo.m_childInfos.m_data[0].m_node = m_modifier;
        }
    }
}
}   // namespace f4m_141ed3780

// @f4 0x141ed3860
// hkbEventDrivenModifier::handleEvent   hkbeventdrivenmodifier.cpp:102
namespace f4m_141ed3870 {
extern uint8_t hkbContextConstants_cEventChangedNodeStateFlagC;
extern void hkbBehaviorGraph_requestUpdateActiveNodes(uint64_t, uint64_t, uint64_t, uint8_t);

void hkbEventDrivenModifier_handleEvent(int64_t argument1,int64_t *argument2,int *argument3)
{
  int64_t value1;

  if ((*(char *)(argument1 + 0x69) == '\0') || (*(int64_t *)(argument1 + 0x58) == 0)) {
    if (*(int *)(argument1 + 0x60) == -1) {
      return;
    }
    if (*(int *)(argument1 + 0x60) != *argument3) {
      return;
    }
    *(uint8_t *)(argument1 + 0x69) = 1;
  }
  else {
    if (*(int *)(argument1 + 100) == -1) {
      return;
    }
    if (*(int *)(argument1 + 100) != *argument3) {
      return;
    }
    *(uint8_t *)(argument1 + 0x69) = 0;
  }
  value1 = argument2[1];
  if (value1 == 0) {
    value1 = *(int64_t *)(*argument2 + 0x80);
  }
  hkbBehaviorGraph_requestUpdateActiveNodes((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(argument1), (uint8_t)(1));
  *(uint8_t *)(argument2 + 8) = *(uint8_t *)(argument2 + 8) | hkbContextConstants_cEventChangedNodeStateFlagC;
  return;
}
}   // namespace f4m_141ed3870

// @f4 0x141ed38e0
// hkbEventDrivenModifier::cloneNode   hkbeventdrivenmodifier.cpp:132
namespace f4m_141ed38f0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbEventDrivenModifier_ctor_2(uint64_t, uint64_t);

void hkbEventDrivenModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x70));
  if (value1 == 0) {
    return;
  }
  hkbEventDrivenModifier_ctor_2((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ed38f0

// @f4 0x141ed3930
// hkbEventDrivenModifier::getActiveEvents   hkbeventdrivenmodifier.cpp:137
namespace f4m_141ed3940 {
struct Object;

struct Object
{
    uint8_t pad0[0x60];
    int m60; // +0x60
    int m64; // +0x64
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert(void*, void*, __int64, int);

void hkbEventDrivenModifier_getActiveEvents(Object* apArg1, void* apArg2)
{
    if (apArg1->m60 >= 0)
    {
        hkMapBase_insert(apArg2, hkContainerHeapAllocator_s_alloc, (__int64)apArg1->m60, 1);
    }
    if (apArg1->m64 >= 0)
    {
        hkMapBase_insert(apArg2, hkContainerHeapAllocator_s_alloc, (__int64)apArg1->m64, 1);
    }
}
}   // namespace f4m_141ed3940

// @f4 0x141ed39a0
// hkbEventDrivenModifier::modify   hkbeventdrivenmodifier.cpp:79
namespace f4m_141ed39b0 {
// src: PC_PDB_2019 0x141ed39b0

class hkbContext;
class hkbModifier;
class hkbGeneratorOutput;

struct hkbModifierUtils
{
    static void modify(const hkbContext& context, hkbModifier& modifier, hkbGeneratorOutput& output,
                       float timeOffset);
};

class hkbEventDrivenModifier
{
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& output);

    unsigned char m_reserved00[0x50];
    hkbModifier*  m_pModifier;                        // +0x58
    unsigned char m_reserved60[0x69 - 0x60];
    bool          m_bEnabled;                         // +0x69
};

void hkbEventDrivenModifier::modify(const hkbContext& context, hkbGeneratorOutput& output)
{
    if (m_bEnabled)
        hkbModifierUtils::modify(context, *m_pModifier, output, 0.0f);
}
}   // namespace f4m_141ed39b0

// @f4 0x141ed39c0
// hkbEventDrivenModifier::predictiveModify   hkbeventdrivenmodifier.cpp:71
namespace f4m_141ed39d0 {
extern void hkbModifierUtils_modify(uint64_t, uint64_t);

void hkbEventDrivenModifier_predictiveModify(int64_t argument1,uint64_t argument2)
{
  if (*(char *)(argument1 + 0x69) == '\0') {
    return;
  }
  hkbModifierUtils_modify((uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument1 + 0x58)));
  return;
}
}   // namespace f4m_141ed39d0

// @f4 0x141ed3aa0
// hkbEventDrivenModifier::hkbEventDrivenModifier   hkbeventdrivenmodifier.cpp:41
namespace f4m_141ed3ab0 {
// addr: 0x141ed3ab0
// src: RTTI (hkbEventDrivenModifier constructor)

struct hkFinishLoadedObjectFlag_141ed3ab0
{
    int flag;
};

extern "C" {
    void hkbNode_ctor(void* self, hkFinishLoadedObjectFlag_141ed3ab0 flag);
    extern const void* const DAT_142e9e858[];
}

struct EventDrivenModifier_141ed3ab0
{
    const void* vtable;
    char unk08[0x28];
    uint64_t unk30;
    char unk38[0x0b];
    uint8_t flags43;
};

EventDrivenModifier_141ed3ab0* hkbEventDrivenModifier_ctor_3(EventDrivenModifier_141ed3ab0* self, hkFinishLoadedObjectFlag_141ed3ab0 flag)
{
    hkbNode_ctor(self, flag);
    self->vtable = DAT_142e9e858;
    if (flag.flag != 0)
        self->flags43 = 0x4b;
    self->unk30 |= 1;
    return self;
}
}   // namespace f4m_141ed3ab0

// @f4 0x141ed3af0
// hkbEventDrivenModifier::operator new   hkbeventdrivenmodifier.h:22
namespace f4m_141ed3b00 {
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

void hkbEventDrivenModifier_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ed3b00

// @f4 0x141ed3b20
// hkbEventDrivenModifier::operator delete   hkbeventdrivenmodifier.h:22
namespace f4m_141ed3b30 {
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

void hkbEventDrivenModifier_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ed3b30

// @f4 0x141ed3b70
// hkbEventDrivenModifier::`scalar deleting destructor'
namespace f4m_141ed3b80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbModifierWrapper_dtor(void* self);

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

hkObj* target_141ed3b80(hkObj* self, uint32_t flags) {
    hkbModifierWrapper_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ed3b80
