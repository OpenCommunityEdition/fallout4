#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>

// @f4 0x141761d60
// hkAlignedAllocate<hknpConstraint>   hkmemoryrouter.h:304
namespace f4m_141761d70 {
extern DWORD hkMemoryRouter_s_memoryRouter;

void hkMemoryRouter_alignedAlloc(void* threadData, int offset, int index);

void hkAlignedAllocate_f(int index, int tableIndex)
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* threadData = *(void**)((char*)tls + 0x58);
    int offset = tableIndex * 0x38;
    return hkMemoryRouter_alignedAlloc(threadData, offset, index);
}
}   // namespace f4m_141761d70

// @f4 0x141761da0
// hkAlignedDeallocate<hknpConstraint>   hkmemoryrouter.h:312
namespace f4m_141761db0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_alignedFree(uint64_t, uint64_t);

void hkAlignedDeallocate_f(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_alignedFree((uint64_t)(*(uint64_t *)(value1 + 0x58)), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141761db0
