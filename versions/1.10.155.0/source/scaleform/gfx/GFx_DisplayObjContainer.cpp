#include "bscore/memoryheap.h"
#include "scaleform/gfx/gfx_asmovierootbase.h"
#include "scaleform/gfx/gfx_displayobjcontainer.h"
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/gfx/gfx_fontmanager.h"
#include "scaleform/gfx/gfx_interactiveobject.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/kernel/sf_list.h"

namespace Scaleform { namespace GFx {

MemoryHeap *DisplayObjContainer::GetMovieHeap() const {
    return pASRoot->GetMovieImpl()->pHeap;
}

void DisplayObjContainer::MoveDisplayObject(const CharPosInfo &arCharPosInfo) {
    mDisplayList.MoveDisplayObject(this, arCharPosInfo);
    SetDirtyFlag();
}

void DisplayObjContainer::RemoveDisplayObject(int aiValue, ResourceId aResourceId) {
    mDisplayList.RemoveDisplayObject(this, aiValue, aResourceId);
    SetDirtyFlag();
}

void DisplayObjContainer::RemoveDisplayObject(DisplayObjectBase *apDisplayObjectBase) {
    __int64 iDisplayIndex = mDisplayList.FindDisplayIndex(apDisplayObjectBase);
    if (iDisplayIndex >= 0)
        mDisplayList.RemoveEntryAtIndex(this, iDisplayIndex);
}

FontManager *DisplayObjContainer::GetFontManager() const {
    if (!pRootNode) {
        if (!pParent)
            return pASRoot->GetMovieImpl()->RootMovieDefNodes.GetFirst()->pFontManager;
        return pParent->GetFontManager();
    }
    return pRootNode->pFontManager;
}

void DisplayObjContainer::ForceShutdown() {
    mDisplayList.Clear(this);
}

}}  // namespace Scaleform::GFx
