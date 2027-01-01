#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_playerimpl.h"

namespace Scaleform { namespace GFx {

bool ASUserData::GetLastObjectValue(Value *apValue) const {
    if (pLastObjectInterface && pLastData && apValue)
        return pLastObjectInterface->CreateObjectValue(apValue, pLastData, IsLastDispObj);
    return false;
}

void MovieImpl::StopAllDrags() {
    CurrentDragStates[0].MouseIndex = 0xFFFFFFFF;
    CurrentDragStates[0].pCharacter = 0;
    CurrentDragStates[0].pTopmostEntity = 0;
}

void MovieImpl::ReleaseUnloadList() {}

}}  // namespace Scaleform::GFx
