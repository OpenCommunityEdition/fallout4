#include "bsmenu/components/bsgfxobject.h"
#include "scaleform/gfx/gfx_player.h"

void BSGFxObject::SetElement(unsigned int idx, const Scaleform::GFx::Value &val) {
    pObjectInterface->SetElement(const_cast<char *>(mValue.pString), idx, val);
}
