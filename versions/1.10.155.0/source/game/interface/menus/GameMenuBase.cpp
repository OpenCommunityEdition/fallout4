#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bstoptional.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/imenu.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/interface3drenderer.h"
#include "game/interface/menus/gamemenubase.h"
#include "gamebryo/corelibs/nimain/nirect.h"
#include "scaleform/gfx/gfx_player.h"

namespace SendHUDMessage { void PushHudMode(const HUDModeType &); }
namespace SendHUDMessage { void PopHudMode(const HUDModeType &); }

SettingT<INISettingCollection> bShowShaderQuads("bShowShaderQuads:Interface", false);

void GameMenuBase::TransferCachedShaderFXQuadsForRenderer(const BSFixedString &arFixedString) {
    Interface3D::Renderer *pByName = Interface3D::Renderer::GetByName(Get3DRendererName());
    if (pByName) {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> autoLock(CachedQuadsLock);
        pByName->TransferCachedShaderFXQuadsForRenderer(CachedColorFXInfosA, CachedBackgroundFXInfosA);
    }
}

bool GameMenuBase::CacheShaderFXQuadsForRenderer_Impl() {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> quadLock(CachedQuadsLock);
    CachedColorFXInfosA.Clear();
    CachedBackgroundFXInfosA.Clear();
    AppendShaderFXInfos(CachedColorFXInfosA, CachedBackgroundFXInfosA);
    return CachedColorFXInfosA.QSize() || CachedBackgroundFXInfosA.QSize();
}

void GameMenuBase::SetViewportRect(const NiRect<float> &arViewportRect) {
    if (pUIMovie && (QMenuFlags() & 0x8000) > 0) {
        Interface3D::Renderer *pByName = Interface3D::Renderer::GetByName(Get3DRendererName());
        if (pByName)
            pByName->SetViewport(*pUIMovie, arViewportRect);
    }
}

void GameMenuBase::OnAddedToMenuStack() {
    IMenu::OnAddedToMenuStack();
    if (MenuHUDMode.QHasValue())
        SendHUDMessage::PushHudMode(MenuHUDMode.QValue());
}

void GameMenuBase::OnRemovedFromMenuStack() {
    IMenu::OnRemovedFromMenuStack();
    if (MenuHUDMode.QHasValue())
        SendHUDMessage::PopHudMode(MenuHUDMode.QValue());
}
