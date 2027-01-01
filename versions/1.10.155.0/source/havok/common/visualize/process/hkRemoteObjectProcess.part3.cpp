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
