#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>

// @f4 0x141a8efe0
// hkRemoteObjectClientSideListener::sendObject   hkremoteobjectprocess.cpp:18
namespace f4m_141a8eff0 {
struct CallbackHolder_141a8eff0
{
    uint64_t unk00;
    void (*callback)(void* arg);
};

void hkRemoteObjectClientSideListener_sendObject(CallbackHolder_141a8eff0* holder, void* arg)
{
    if (holder->callback != 0)
        holder->callback(arg);
}
}   // namespace f4m_141a8eff0

// @f4 0x141a8f000
// hkRemoteObjectProcess::hkRemoteObjectProcess   hkremoteobjectprocess.cpp:27
namespace f4m_141a8f010 {
extern "C" {
extern uint8_t DAT_142e028f8[];
extern uint8_t DAT_142e02928[];
}

struct hkReferencedObject
{
    void* volatile m_referencedObjectVftable;
    uint32_t volatile m_memSizeAndFlags;
};

struct hkProcess
{
    void* volatile m_processVftable;
    uint8_t volatile m_deleteOnRemove;
};

struct hkArray
{
    void* volatile m_data;
    uint32_t volatile m_size;
    uint32_t volatile m_capacity;
};

struct hkRemoteObjectProcess : hkReferencedObject, hkProcess
{
    __declspec(align(64)) hkArray m_listeners;

    hkRemoteObjectProcess* hkRemoteObjectProcess_ctor();
};

hkRemoteObjectProcess* hkRemoteObjectProcess::hkRemoteObjectProcess_ctor()
{
    m_memSizeAndFlags = 0xffff0001u;
    m_deleteOnRemove = (uint8_t)1;
    m_referencedObjectVftable = DAT_142e028f8;
    m_processVftable = DAT_142e02928;
    m_listeners.m_capacity = 0x80000000u;
    m_listeners.m_data = 0;
    m_listeners.m_size = 0;
    return this;
}
}   // namespace f4m_141a8f010

// @f4 0x141a8f040
// hkRemoteObjectProcess::~hkRemoteObjectProcess   hkremoteobjectprocess.cpp:31
namespace f4m_141a8f050 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x28];
    void* m40; // +0x40
    int m48; // +0x48
    int m4c; // +0x4c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dd4048[];
extern unsigned char DAT_142e028f8[];
extern unsigned char DAT_142e02928[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hkRemoteObjectProcess_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142e028f8;
    apArg1->m10 = DAT_142e02928;
    int value = (&apArg1->m4c)[0];
    apArg1->m48 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m40, (value & 0x3fffffff) * 8);
    }
    apArg1->m40 = 0;
    apArg1->m4c = 0x80000000;
    apArg1->m10 = DAT_142dd4048;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141a8f050

// @f4 0x141a8f0c0
// hkRemoteObjectProcess::addListener   hkremoteobjectprocess.cpp:39
namespace f4m_141a8f0d0 {
// src: PC_PDB_2019 0x141a8f0d0

extern char hkContainerHeapAllocator_s_alloc;
extern void hkArrayUtil_reserveMore(void*, void*, int);

// A Havok array of pointers: data, size, and the capacity with its flag bits.
struct Array_141a8f0d0
{
    void* m_data;
    int m_size;
    int m_capacity;
};

// The listener owner: its listener array at +0x40.
struct Owner_141a8f0d0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    Array_141a8f0d0 m_listeners;  // 40
};

// Appends a listener pointer to the owner's array, growing it by one step first when it is full.
void hkRemoteObjectProcess_addListener(Owner_141a8f0d0* self, void* listener)
{
    Array_141a8f0d0& a = self->m_listeners;
    int n = a.m_capacity & 0x3fffffff;
    if (a.m_size == n)
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, &a, 8);
    ((void**)a.m_data)[a.m_size] = listener;
    ++a.m_size;
}
}   // namespace f4m_141a8f0d0

// @f4 0x141a8f180
// hkRemoteObjectProcess::sendObject   hkremoteobjectprocess.cpp:53
namespace f4m_141a8f190 {
// src: PC_PDB_2019 0x141a8f190
class hkDisplaySerializeOStream;
class hkReferencedObject;
class hkStructureLayout {
public:
  struct LayoutRules { int a; };
  hkStructureLayout(const LayoutRules& r);
  int m_rules;
};
class hkPlatformObjectWriter { public: class Cache; };
class hkObjectCopier { public: enum ObjectCopierFlagBits { FLAG_NONE = 0 }; };
template<typename T, typename S> class hkFlags { public: S m_storage; hkFlags(S s) : m_storage(s) {} };
class hkObjectSerialize {
public:
  static void writeObject(hkDisplaySerializeOStream* s, hkReferencedObject* o, bool a, bool b,
    hkStructureLayout layout, hkPlatformObjectWriter::Cache* c, hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int> f);
};
extern const hkStructureLayout::LayoutRules hkStructureLayout_MsvcWin32LayoutRules;
class hkRemoteObjectProcess {
public:
  enum SendObjectType { SEND_OBJECT_NEW };
  static void sendObject(hkDisplaySerializeOStream* stream, hkReferencedObject* object, SendObjectType objType);
};
void hkRemoteObjectProcess::sendObject(hkDisplaySerializeOStream* stream, hkReferencedObject* object, SendObjectType objType)
{
  if (stream && object) {
    hkObjectSerialize::writeObject(stream, object, true, objType == 0, hkStructureLayout(hkStructureLayout_MsvcWin32LayoutRules), 0,
      hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int>(2));
  }
}
}   // namespace f4m_141a8f190

// @f4 0x141a8f200
// hkRemoteObjectProcess::init   hkremoteobjectprocess.cpp:35
namespace f4m_141a8f210 {
struct Obj_141a8f210
{
    void hkRemoteObjectProcess_init();
};

void Obj_141a8f210::hkRemoteObjectProcess_init()
{
}
}   // namespace f4m_141a8f210

// @f4 0x141a8f210
// hkRemoteObjectProcess::getConsumableCommands   hkremoteobjectprocess.cpp:64
namespace f4m_141a8f220 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

extern unsigned char remoteObject_cmds[];

void* hkRemoteObjectProcess_getConsumableCommands(void* apArg1, Object* apArg2, Object2* apArg3)
{
    apArg2->m0 = remoteObject_cmds;
    apArg3->m0 = 1;
    return remoteObject_cmds;
}
}   // namespace f4m_141a8f220

// @f4 0x141a8f3f0
// hkRemoteObjectProcess::create   hkremoteobjectprocess.cpp:105
namespace f4m_141a8f400 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t hkRemoteObjectProcess_ctor(uint64_t);

int64_t hkRemoteObjectProcess_create(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x50));
  if (value1 != 0) {
    value1 = hkRemoteObjectProcess_ctor((uint64_t)(value1));
    if (value1 != 0) {
      return value1 + 0x10;
    }
  }
  return 0;
}
}   // namespace f4m_141a8f400

// @f4 0x141a8f440
// hkRemoteObjectProcess::registerProcess   hkremoteobjectprocess.cpp:110
namespace f4m_141a8f450 {
extern int hkRemoteObjectProcess_m_tag;
extern void* hkSingleton_s_instance;
int hkProcessFactory_registerProcess(void*, const char*, void (*)());
void hkRemoteObjectProcess_create();

void hkRemoteObjectProcess_registerProcess()
{
    hkRemoteObjectProcess_m_tag = hkProcessFactory_registerProcess(hkSingleton_s_instance, "RemoteObject", hkRemoteObjectProcess_create);
}
}   // namespace f4m_141a8f450

// @f4 0x141a8f610
// hkRemoteObjectProcess::`scalar deleting destructor'
namespace f4m_141a8f620 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkRemoteObjectProcess_dtor(void* self);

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

hkObj* target_141a8f620(hkObj* self, uint32_t flags) {
    hkRemoteObjectProcess_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a8f620
