#include "f4_common.h"
#include <stddef.h>
#include <vector>
#include <algorithm>

// @f4 0x1426444a0
// ??4?$FixedWString@$0IA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@$$QEAV012@@Z
namespace f4m_1426444b0 {
void detail_FixedString_op_assign(void* apThis);

void* impl_FixedWString_op_assign(void* apThis)
{
	detail_FixedString_op_assign(apThis);
	return apThis;
}
}   // namespace f4m_1426444b0
