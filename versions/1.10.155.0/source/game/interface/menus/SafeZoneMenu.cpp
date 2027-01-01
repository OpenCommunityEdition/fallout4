#include "bsmenu/bsscaleformmanager.h"
#include "bsmenu/imenu.h"
#include "bsmenu/uimessage.h"
#include "game/interface/menus/gamemenubase.h"
#include "game/interface/menus/safezonemenu.h"
#include "scaleform/gfx/gfx_player.h"

SafeZoneMenu::SafeZoneMenu(const UIMessage &arUIMessage) {
    BSScaleformManager::QInstance().LoadMovie(*this, pUIMovie, "SafeZone", "", Scaleform::GFx::Movie::SM_ShowAll, 0.0f);
    ucDepthPriority = 18;
}
