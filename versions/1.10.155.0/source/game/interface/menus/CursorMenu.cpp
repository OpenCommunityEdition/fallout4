#include "bsdevices/controlmap.h"
#include "bsdevices/usereventdefines.h"
#include "bsmenu/bsscaleformmanager.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/imenu.h"
#include "bsmenu/menucursor.h"
#include "bsmenu/uimessage.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/menus/cursormenu.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"

namespace InterfaceStrings { const BSFixedString &QCursorMenu(); }

CursorMenu::CursorMenu(const UIMessage &) {
    const char *name = InterfaceStrings::QCursorMenu().QString();
    const char *path = "root1.Cursor_mc";
    BSScaleformManager::QInstance().LoadMovie(*this, pUIMovie, name, path, Scaleform::GFx::Movie::SM_ShowAll, 0.0f);
    pUIMovie->SetMouseCursorCount(1);
    MenuCursor::QInstance().RegisterCursor();
    SetFlag(0x2800800);
    ucDepthPriority = 20;
    RefreshInputContext();
    BSGFxObject::make_unique_ptr(pCursor_mc, MenuObj);
}

void CursorMenu::RefreshInputContext() {
    do {
    } while (ControlMap::QInstance().PopInputContext(UserEvents::ICI_CURSOR));
    if (!ControlMap::QInstance().IsEventDefined(UserEvents::QCursor()))
        ControlMap::QInstance().PushInputContext(UserEvents::ICI_CURSOR);
}
