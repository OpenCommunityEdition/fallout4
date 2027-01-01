#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/debug/debugtextpages/debugtexttexture.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "scaleform/kernel/sf_string.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<INISettingCollection> sHideTexturePath;

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextTexture, "Texture")

DebugTextTexture::DebugTextTexture(TESObjectREFR *) {
}

int DebugTextTexture::GetNumSubPages() {
    return 10;
}
