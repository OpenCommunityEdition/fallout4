#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <cstdint>
#include <windows.h>

// @f4 0x141a8ed00
// hkMemorySnapshotProcess::create   hkmemorysnapshotprocess.cpp:26
namespace f4m_141a8ed10 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t hkMemorySnapshotProcess_ctor(uint64_t, uint64_t);

int64_t hkMemorySnapshotProcess_create(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x40));
  if (value1 != 0) {
    value1 = hkMemorySnapshotProcess_ctor((uint64_t)(value1), (uint64_t)(argument1));
    if (value1 != 0) {
      return value1 + 0x10;
    }
  }
  return 0;
}
}   // namespace f4m_141a8ed10

// @f4 0x141a8ed60
// hkMemorySnapshotProcess::registerProcess   hkmemorysnapshotprocess.cpp:21
namespace f4m_141a8ed70 {
extern int hkMemorySnapshotProcess_m_tag;
extern void* hkSingleton_s_instance;
int hkProcessFactory_registerProcess(void*, const char*, void (*)());
void hkMemorySnapshotProcess_create();

void hkMemorySnapshotProcess_registerProcess()
{
    hkMemorySnapshotProcess_m_tag = hkProcessFactory_registerProcess(hkSingleton_s_instance, "* Grab Memory Snapshot", hkMemorySnapshotProcess_create);
}
}   // namespace f4m_141a8ed70

// @f4 0x141a8ee70
// hkMemorySnapshotProcess::hkMemorySnapshotProcess   hkmemorysnapshotprocess.cpp:32
namespace f4m_141a8ee80 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142e02868[];
extern unsigned char DAT_142e02898[];

Object* hkMemorySnapshotProcess_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m18 = 1;
    apArg1->m0 = DAT_142e02868;
    apArg1->m10 = DAT_142e02898;
    return apArg1;
}
}   // namespace f4m_141a8ee80
