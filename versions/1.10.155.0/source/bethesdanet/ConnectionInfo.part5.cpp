#include "f4_common.h"
#include <stddef.h>
#include <vector>
#include <algorithm>

// @f4 0x142644550
// ??4?$NetString@$0IA@$00$00@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_142644560 {
void detail_FixedString_op_assign(void* apThis);

void* bnet_NetString_op_assign(void* apThis)
{
	detail_FixedString_op_assign(apThis);
	return apThis;
}
}   // namespace f4m_142644560
