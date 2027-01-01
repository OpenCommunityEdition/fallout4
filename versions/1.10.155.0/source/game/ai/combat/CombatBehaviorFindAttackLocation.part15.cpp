#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142bec180
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bec190 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9218;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type() { BSFixedString_dtor(&DAT_145ad9218); }
}   // namespace f4m_142bec190
