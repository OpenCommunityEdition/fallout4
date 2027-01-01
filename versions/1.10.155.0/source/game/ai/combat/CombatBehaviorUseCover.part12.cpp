#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x142bed690
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bed6a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada368;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type() { BSFixedString_dtor(&DAT_145ada368); }
}   // namespace f4m_142bed6a0
