#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>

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
