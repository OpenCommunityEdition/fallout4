#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <cstdint>
#include <windows.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <type_traits>

// @f4 0x141962500
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::operator new   hkcddynamictree.h:87
namespace f4m_141962510 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkcdDynamicTree_Tree_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x28));
  return;
}
}   // namespace f4m_141962510
