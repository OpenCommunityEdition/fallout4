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
