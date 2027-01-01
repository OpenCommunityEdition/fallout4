#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x1422040e0
// Scaleform::GFx::InteractiveObject::ClearMarkToRemoveFromOptimizedPlayListFlag   gfx_interactiveobject.h:183
namespace f4m_1422040f0 {
// src: REASONED 0x1422040f0
//
// The function sits in the interactive-object unit and only clears one bit of a
// 32-bit flag word that the object keeps at +0xb8; the object's own layout is not
// modelled here, so the word is reached by its offset.

void GFx_InteractiveObject_ClearMarkToRemoveFromOptimizedPlayListFlag(void* apObject)
{
	unsigned int* pFlags = (unsigned int*)((char*)apObject + 0xb8);
	*pFlags &= ~0x400000u;
}
}   // namespace f4m_1422040f0

// @f4 0x142204c90
// Scaleform::GFx::DisplayObjectBase::SetInteractiveObjectFlag   gfx_displayobject.h:226
namespace f4m_142204ca0 {
namespace Scaleform {
namespace GFx {

// src: PDB 1.10.155 - DisplayObjectBase layout through the Flags field
class DisplayObjectBase {
protected:
    char beforeFlags[106];      // src: PDB 1.10.155 - fields preceding Flags
    unsigned short Flags;       // src: PDB 1.10.155 - offset 0x6a

    void SetInteractiveObjectFlag(); // src: PC_PDB_2019 0x142204ca0
};

void DisplayObjectBase::SetInteractiveObjectFlag() // src: PC_PDB_2019 0x142204ca0
{
    Flags |= 0x80u;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142204ca0
