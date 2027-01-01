#include "f4_common.h"
#include <cstdint>
#include <new>
#include "hkPlanarPrelude.h"
#include <windows.h>

// @f4 0x141761260
// hkAllocateChunk<char>   hkmemoryrouter.h:320
namespace f4m_141761270 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkAllocateChunk_f(uint32_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141761270
