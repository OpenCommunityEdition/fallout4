#include "scaleform/gfx/gfx_displaylist.h"
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/gfx/gfx_input.h"
#include "scaleform/gfx/gfx_interactiveobject.h"
#include "scaleform/kernel/sf_allocator.h"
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

}}  // namespace Scaleform::GFx

unsigned __int64 Scaleform::GFx::DisplayList::GetDisplayIndex(int key) const {
    unsigned __int64 index = const_cast<DisplayList *>(this)->FindDisplayIndex(key);
    if (index < DisplayObjectArray.GetSize()) {
        DisplayObjectBase *entry = DisplayObjectArray.GetDataPtr()[index].GetDisplayObject();
        if (DisplayObjectArray.GetDataPtr()[index].GetDepth() == key)
            return index;
    }
    return 0xffffffffffffffff;
}

Scaleform::GFx::DisplayObjectBase *Scaleform::GFx::DisplayList::GetDisplayObjectAtDepthAndUnmark(Scaleform::GFx::DisplayObjectBase *owner, int depth) {
    unsigned __int64 index = GetDisplayIndex(depth);
    if (index != 0xffffffffffffffff) {
        DisplayObjectBase *ch = DisplayObjectArray.GetDataPtr()[index].GetDisplayObject();
        if (ch->GetDepth() == depth) {
            if (ch->IsMarkedForRemove()) {
                InsertIntoRenderTree(owner, index);
                DisplayObjectArray.GetDataPtr()[index].GetDisplayObject()->ClearMarkForRemove();
            }
            return ch;
        }
    }
    return 0;
}

namespace Scaleform { namespace GFx {

void DisplayList::RemoveEntryAtIndex(DisplayObjectBase *apDisplayObjectBase, unsigned __int64 aiValue) {
    RemoveFromRenderTree(apDisplayObjectBase, aiValue);
    DisplayObjectArray.RemoveAt(aiValue);
    ++ModId;
    pCachedChar = 0;
    if ((Flags & Flags_DeadOnArrival) != 0)
        Flags |= Flags_ReplaceIfDepthIsOccupied;
}

}}  // namespace Scaleform::GFx

void Scaleform::GFx::DisplayList::PropagateMouseEvent(const Scaleform::GFx::EventId &id) {
    for (unsigned __int64 i = DisplayObjectArray.GetSize() - 1; static_cast<__int64>(i) >= 0; --i) {
        DisplayObjectBase *ch = DisplayObjectArray.GetDataPtr()[i].GetDisplayObject();
        if (ch->GetVisible()) {
            DisplayObjectBase *pch = ch;
            if (pch->IsInteractiveObject())
                static_cast<InteractiveObject *>(pch)->PropagateMouseEvent(id);
            if (static_cast<__int64>(i) >= static_cast<__int64>(DisplayObjectArray.GetSize()))
                i = DisplayObjectArray.GetSize();
        }
    }
}
