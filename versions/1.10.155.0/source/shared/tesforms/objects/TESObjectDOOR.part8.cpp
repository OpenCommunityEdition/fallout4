#include "f4_common.h"
#include <stdint.h>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "IKeywordFormBase.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <type_traits>
#include <xmmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"

// @f4 0x140342db0
// ProcessLists::GetUpdateInPlayerCell   processlists.h:150
namespace f4m_140342dc0 {
// movzx eax, byte ptr [rcx + 0x217]. // src: reasoned name

unsigned char ProcessLists_GetUpdateInPlayerCell(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x217);
}
}   // namespace f4m_140342dc0
