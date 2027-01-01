#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141ececc0
// hkbDelayedModifier::hkbDelayedModifier   hkbdelayedmodifier.cpp:21
namespace f4m_141ececd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    void* m60; // +0x60
    int m68; // +0x68
    unsigned char m6c; // +0x6c
};

extern unsigned char DAT_142e9e1c8[];
void hkbModifierWrapper_ctor(void*, int);

void* hkbDelayedModifier_ctor(Object* apArg1)
{
    hkbModifierWrapper_ctor(apArg1, 0x48);
    apArg1->m0 = DAT_142e9e1c8;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m6c = 0;
    return apArg1;
}
}   // namespace f4m_141ececd0

// @f4 0x141eced00
// hkbDelayedModifier::hkbDelayedModifier   hkbdelayedmodifier.cpp:30
namespace f4m_141eced10 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    unsigned char m6c; // +0x6c
};

struct Object2
{
    uint8_t pad0[0x60];
    int m60; // +0x60
    int m64; // +0x64
};

extern unsigned char DAT_142e9e1c8[];
void hkbModifierWrapper_ctor_2(void*, void*);

void* hkbDelayedModifier_ctor_2(Object* apArg1, Object2* apArg2)
{
    hkbModifierWrapper_ctor_2(apArg1, apArg2);
    apArg1->m0 = DAT_142e9e1c8;
    apArg1->m60 = apArg2->m60;
    apArg1->m64 = apArg2->m64;
    apArg1->m68 = 0;
    apArg1->m6c = 0;
    return apArg1;
}
}   // namespace f4m_141eced10

// @f4 0x141eced50
// hkbDelayedModifier::activate   hkbdelayedmodifier.cpp:43
namespace f4m_141eced60 {
struct Object;

struct Object
{
    uint8_t pad0[0x68];
    int m68; // +0x68
    unsigned char m6c; // +0x6c
};

unsigned char hkbDelayedModifier_isChildActive(Object*);

void hkbDelayedModifier_activate(Object* apArg1)
{
    apArg1->m68 = 0;
    apArg1->m6c = hkbDelayedModifier_isChildActive(apArg1);
}
}   // namespace f4m_141eced60

// @f4 0x141eced80
// hkbDelayedModifier::update   hkbdelayedmodifier.cpp:52
namespace f4m_141eced90 {
class hkBool
{
public:
	hkBool() {}
	hkBool(bool b) : m_bool(static_cast<char>(b)) {}
	operator bool() const { return m_bool != 0; }

	char m_bool;
};

typedef float hkReal;

class hkbNode;
class hkbBehaviorGraph;

class hkbCharacter
{
public:
	unsigned char pad00[0x80];
	hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext
{
public:
	hkbBehaviorGraph* getRootBehavior() const { return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph; }

	hkbCharacter* m_character;
	hkbBehaviorGraph* m_rootBehavior;
	hkbBehaviorGraph* m_behavior;
};

class hkbBehaviorGraph
{
public:
	void requestUpdateActiveNodes(const hkbContext& context, hkbNode* node, bool forceUpdate);
};

class __declspec(novtable) hkbNode
{
public:
	virtual ~hkbNode();
	virtual void update(const hkbContext& context, hkReal timestep);

	unsigned char pad08[0x50 - 8];
};

class __declspec(novtable) hkbModifier : public hkbNode
{
public:
	hkBool m_enable;
	unsigned char pad51[0x58 - 0x51];
};

class __declspec(novtable) hkbModifierWrapper : public hkbModifier
{
public:
	hkbModifier* m_modifier;
};

class hkbDelayedModifier : public hkbModifierWrapper
{
public:
	virtual void update(const hkbContext& context, hkReal timestep);

protected:
	bool isChildActive() const;

public:
	hkReal m_delaySeconds;
	hkReal m_durationSeconds;
	hkReal m_secondsElapsed;
	hkBool m_isActive;
};

// src: PC_PDB_2019 0x141eced90
void hkbDelayedModifier::update(const hkbContext& context, hkReal timestep)
{
	m_secondsElapsed += timestep;
	const bool wasActive = m_isActive;
	m_isActive = isChildActive();
	context.getRootBehavior()->requestUpdateActiveNodes(context, this, wasActive != m_isActive);
}
}   // namespace f4m_141eced90

// @f4 0x141ecee00
// hkbDelayedModifier::getChildren   hkbdelayedmodifier.cpp:63
namespace f4m_141ecee10 {
extern "C" {
extern void* hkContainerHeapAllocator_s_alloc;
void __fastcall hkArrayUtil_reserve(void* result, void* alloc, void* arr, int reqCap, int elemSize);
}

struct ChildInfo_141ecee10 {
    void* m_node;
    void* m_propertyBag;
    uint16_t m_flags;
    uint8_t m_syncToParent;
    uint8_t m_ignoreEvents;
    uint32_t pad14;
    ChildInfo_141ecee10() : m_node(0), m_propertyBag(0), m_flags(0), m_syncToParent(0), m_ignoreEvents(0) {}
};

__forceinline void construct_141ecee10(ChildInfo_141ecee10* p, int n) {
    for (int i = 0; i < n; ++i) {
        new (&p[i]) ChildInfo_141ecee10();
    }
}

struct ChildInfoArray_141ecee10 {
    ChildInfo_141ecee10* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap + cap;
            int newCap = (cap2 > n) ? cap2 : n;
            int res;
            hkArrayUtil_reserve(&res, &hkContainerHeapAllocator_s_alloc, this, newCap, (int)sizeof(ChildInfo_141ecee10));
        }
        construct_141ecee10(m_data + m_size, n - m_size);
        m_size = n;
    }
};

struct ChildrenInfo_141ecee10 {
    ChildInfoArray_141ecee10* m_childInfos;
};

struct Node_141ecee10 {
    uint8_t pad00[0x50];
    uint8_t m_enable;
    uint8_t pad51[7];
    void* m_modifier;
    uint8_t pad60[0xc];
    uint8_t m_isActive;

    void getChildren(int flags, ChildrenInfo_141ecee10& childrenInfo);
};

// Populates the child info list with the delayed modifier's wrapped modifier when active.
// src: PC_PDB_2019 0x141ecee10
void Node_141ecee10::getChildren(int flags, ChildrenInfo_141ecee10& childrenInfo) {
    if ((flags & 4) == 0) {
        if ((flags & 1) != 0) {
            if (m_isActive == 0 || m_enable == 0) {
                return;
            }
        }
        if (m_modifier != 0) {
            childrenInfo.m_childInfos->setSize(1);
            childrenInfo.m_childInfos->m_data[0].m_node = m_modifier;
        }
    }
}
}   // namespace f4m_141ecee10

// @f4 0x141eceef0
// hkbDelayedModifier::cloneNode   hkbdelayedmodifier.cpp:76
namespace f4m_141ecef00 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbDelayedModifier_ctor_2(uint64_t, uint64_t);

void hkbDelayedModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x70));
  if (value1 == 0) {
    return;
  }
  hkbDelayedModifier_ctor_2((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ecef00

// @f4 0x141ecef40
// hkbDelayedModifier::modify   hkbdelayedmodifier.cpp:89
namespace f4m_141ecef50 {
// src: PC_PDB_2019 0x141ecef50

class hkbContext;
class hkbModifier;
class hkbGeneratorOutput;

struct hkbModifierUtils
{
    static void modify(const hkbContext& context, hkbModifier& modifier, hkbGeneratorOutput& output,
                       float timeOffset);
};

class hkbDelayedModifier
{
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& output);

    unsigned char m_reserved00[0x50];
    hkbModifier*  m_pModifier;                        // +0x58
    unsigned char m_reserved60[0x6c - 0x60];
    bool          m_bEnabled;                         // +0x6c
};

void hkbDelayedModifier::modify(const hkbContext& context, hkbGeneratorOutput& output)
{
    if (m_bEnabled)
        hkbModifierUtils::modify(context, *m_pModifier, output, 0.0f);
}
}   // namespace f4m_141ecef50

// @f4 0x141ecef60
// hkbDelayedModifier::predictiveModify   hkbdelayedmodifier.cpp:81
namespace f4m_141ecef70 {
extern void hkbModifierUtils_modify(uint64_t, uint64_t);

void hkbDelayedModifier_predictiveModify(int64_t argument1,uint64_t argument2)
{
  if (*(char *)(argument1 + 0x6c) == '\0') {
    return;
  }
  hkbModifierUtils_modify((uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument1 + 0x58)));
  return;
}
}   // namespace f4m_141ecef70

// @f4 0x141ecef80
// hkbDelayedModifier::modifySyncInfo   hkbdelayedmodifier.cpp:97
namespace f4m_141ecef90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    bool pad0[0x58];
    Object2* m58;
    uint8_t pad60[0xc];
    unsigned char m6c;
};

struct Object2
{
    bool pad0[0x50];
    unsigned char m50;
};

struct Object3
{
    Object4* m0;
    Object5* m8;
};

struct Object4
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object5
{
    bool pad0[0x1ae];
    unsigned char m1ae;
};

struct Object6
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
    virtual void vf10();
    virtual void vf9();
    virtual void vf11();
    virtual void vf12();
    virtual unsigned char vf13(void*, void*);
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf18();
    virtual void vf17();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf23();
    virtual void vf22();
    virtual void vf24();
    virtual void* vf25(void*, void*);
};

void* hkStringPtr_ctor(void*);
void* hkStringPtr_dtor(void*);
Object6* hkbBehaviorGraph_getNodeClone(void*, void*, void*);

void hkbDelayedModifier_modifySyncInfo(Object* apArg1, Object3* __restrict apArg2, void* apArg3)
{
    __int64 tmp;
    void* result2;
    Object6* result;
    Object5* value4;
    unsigned char result3;
    void* __restrict result4;
    void* result5;
    if (apArg1->m6c != 0 && apArg1->m58->m50 != 0)
    {
        auto t2 = apArg1->m58;
        result = (Object6*)(hkbBehaviorGraph_getNodeClone(0 != apArg2->m8 ? (apArg2->m8) : (apArg2->m0->m80), t2, apArg3));
        result2 = hkStringPtr_ctor(&tmp);
        auto t3 = (Object5*)apArg2->m0->m80;
        value4 = apArg2->m8 != 0 ? apArg2->m8 : t3;
        if (value4->m1ae != 0)
        {
            auto t1 = apArg2->m0;
            result3 = result->vf13(t1, &tmp);
            if (result3 == 0)
            {
                result5 = hkStringPtr_dtor(&tmp);
                return;
            }
        }
        result4 = result->vf25(apArg2, apArg3);
        result5 = hkStringPtr_dtor(&tmp);
    }
}
}   // namespace f4m_141ecef90

// @f4 0x141ecf080
// hkbDelayedModifier::hkbDelayedModifier   hkbdelayedmodifier.cpp:35
namespace f4m_141ecf090 {
// src: PC_PDB_2019 0x141ecf090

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

class hkbDelayedModifier : public hkbNode
{
public:
    hkbDelayedModifier(hkFinishLoadedObjectFlag flag);
    virtual void nodeUpdate();

private:
    char m_body[0x2C];
};

hkbDelayedModifier::hkbDelayedModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag)
{
    if (flag.m_finishing)
    {
        m_nodeType = 0x48;
    }
}
}   // namespace f4m_141ecf090

// @f4 0x141ecf0c0
// hkbDelayedModifier::operator new   hkbdelayedmodifier.h:22
namespace f4m_141ecf0d0 {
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

void hkbDelayedModifier_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ecf0d0

// @f4 0x141ecf0f0
// hkbDelayedModifier::operator delete   hkbdelayedmodifier.h:22
namespace f4m_141ecf100 {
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

void hkbDelayedModifier_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ecf100

// @f4 0x141ecf150
// hkbDelayedModifier::`scalar deleting destructor'
namespace f4m_141ecf160 {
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

hkObj* target_141ecf160(hkObj* self, uint32_t flags) {
    hkbModifierWrapper_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ecf160
