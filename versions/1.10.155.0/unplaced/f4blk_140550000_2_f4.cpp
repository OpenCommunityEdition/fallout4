#include "f4_common.h"


// 1.10.163: 0x140552ed0
namespace f4m_140552ed0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern void FUN_14053cef0(uint64_t, uint64_t);

struct ScopedValue {
  ScopedValue() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x12; }
  ~ScopedValue() { DAT_146a8c9c0 = saved; }
  uint32_t saved;
};

bool FUN_140552ed0(int64_t argument1, uint64_t argument2)
{
  ScopedValue guard;
  FUN_14053cef0(*(uint64_t *)(argument1 + 8), argument2);
  return 1;
}
}   // namespace f4m_140552ed0
