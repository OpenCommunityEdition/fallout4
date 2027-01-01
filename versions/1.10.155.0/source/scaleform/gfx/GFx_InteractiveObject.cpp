#include "scaleform/gfx/gfx_asmovierootbase.h"
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/gfx/gfx_interactiveobject.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/render/render_treenode.h"

namespace Scaleform { namespace GFx {

InteractiveObject::~InteractiveObject() {
    RemoveFromPlayList();
}

Render::TreeContainer *InteractiveObject::GetRenderContainer() {
    return static_cast<Render::TreeContainer *>(GetRenderNode());
}

MovieDefImpl *InteractiveObject::GetResourceMovieDef() const {
    return pDefImpl;
}

void InteractiveObject::OnEventLoad() {
    DisplayObject::OnEventLoad();
}

bool InteractiveObject::OnUnloading() {
    return DisplayObjectBase::OnUnloading();
}

}}  // namespace Scaleform::GFx

void Scaleform::GFx::InteractiveObject::InsertToPlayListAfter(Scaleform::GFx::InteractiveObject *pafterCh) {
    if (!IsUnloaded() && !IsUnloading() && GetDepth() >= -1) {
        pPlayPrev = pafterCh;
        pPlayNext = pafterCh->pPlayNext;
        pafterCh->pPlayNext = this;
        if (pPlayNext)
            pPlayNext->pPlayPrev = this;
    }
}

namespace Scaleform { namespace GFx {

bool InteractiveObject::IsFocusRectEnabled() const {
    if ((Flags & Mask_FocusRect) != 0)
        return (Flags & Mask_FocusRect) == 384;
    InteractiveObject *pTopParent = GetTopParent(true);
    if (pTopParent && pTopParent != this)
        return pTopParent->IsFocusRectEnabled();
    return true;
}

ASStringManager *InteractiveObject::GetStringManager() const {
    return pASRoot->GetMovieImpl()->pASMovieRoot->GetStringManager();
}

unsigned short InteractiveObject::GetFocusGroupMask() const {
    if (FocusGroupMask == 0) {
        InteractiveObject *pParent2 = pParent;
        if (pParent2->FocusGroupMask == FocusGroupMask && pParent2->pParent)
            pParent2->FocusGroupMask = pParent2->pParent->GetFocusGroupMask();
        return pParent2->FocusGroupMask;
    }
    return FocusGroupMask;
}

unsigned short InteractiveObject::GetFocusGroupMask() {
    if (FocusGroupMask == 0 && pParent)
        FocusGroupMask = pParent->GetFocusGroupMask();
    return FocusGroupMask;
}

}}  // namespace Scaleform::GFx

bool Scaleform::GFx::InteractiveObject::IsFocusAllowed(Scaleform::GFx::MovieImpl *base, unsigned int index) const {
    unsigned int bit = base->FocusGroupIndexes[index];
    const InteractiveObject *current = this;
    unsigned short mask = current->FocusGroupMask;
    if (!mask) {
        InteractiveObject *parent = current->pParent;
        current = parent;
        if (!parent->FocusGroupMask) {
            InteractiveObject *grandparent = parent->pParent;
            if (grandparent)
                parent->FocusGroupMask = grandparent->GetFocusGroupMask();
        }
        mask = current->FocusGroupMask;
    }
    return (mask & 1 << bit) != 0;
}

bool Scaleform::GFx::InteractiveObject::IsFocusAllowed(Scaleform::GFx::MovieImpl *proot, unsigned int controllerIdx) {
    unsigned int focusGroupIdx = proot->FocusGroupIndexes[controllerIdx];
    return (GetFocusGroupMask() & 1 << focusGroupIdx) != 0;
}
