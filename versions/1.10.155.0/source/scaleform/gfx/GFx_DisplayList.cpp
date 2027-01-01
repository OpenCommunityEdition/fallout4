#include "scaleform/gfx/gfx_displaylist.h"
#include "scaleform/kernel/sf_array.h"

namespace Scaleform { namespace GFx {

DisplayList::DisplayList() : DepthToIndexMap(0), pCachedChar(0), ModId(0), Flags(0) {}

__int64 DisplayList::FindDisplayIndex(const DisplayObjectBase *apDisplayObjectBase) const {
    for (unsigned __int64 i = 0; i < DisplayObjectArray.GetSize(); ++i) {
        if (DisplayObjectArray[i].GetDisplayObject() == apDisplayObjectBase)
            return i;
    }
    return -1;
}

void DisplayList::RemoveEntryAtIndex(DisplayObjectBase *apDisplayObjectBase, unsigned __int64 aiValue) {
    RemoveFromRenderTree(apDisplayObjectBase, aiValue);
    DisplayObjectArray.RemoveAt(aiValue);
    ++ModId;
    pCachedChar = 0;
    if ((Flags & Flags_DeadOnArrival) != 0)
        Flags |= Flags_ReplaceIfDepthIsOccupied;
}

}}  // namespace Scaleform::GFx
