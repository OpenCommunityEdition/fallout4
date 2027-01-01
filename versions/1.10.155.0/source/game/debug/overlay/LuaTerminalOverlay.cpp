#include <functional>
#include "bscore/bstpoint2.h"
#include "bsdevices/bsinputevent.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsmain/setting.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bsvm/bsvm.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/luaterminaloverlay.local.h"
#include "game/debug/overlay/xdpagesetting.h"

namespace BSOverlayInput { const BSFixedString &Down(); }
namespace BSOverlayInput { const BSFixedString &Enter(); }
namespace BSOverlayInput { const BSFixedString &Left(); }
namespace BSOverlayInput { const BSFixedString &Right(); }
namespace BSOverlayInput { const BSFixedString &Up(); }
namespace BSVM { namespace Lua { BSVM::VMBase *GetVM(); } }
extern SettingT<DPageSettingCollection> iStartPosX;
extern SettingT<DPageSettingCollection> iStartPosY;
namespace BSOverlayInput { const BSFixedString &Down(); }
namespace BSOverlayInput { const BSFixedString &Enter(); }
namespace BSOverlayInput { const BSFixedString &Left(); }
namespace BSOverlayInput { const BSFixedString &Right(); }
namespace BSOverlayInput { const BSFixedString &Up(); }
namespace BSVM { namespace Lua { BSVM::VMBase *GetVM(); } }
static const float fLUATERMINAL_COLSCALE = 8.0f;
static const float fLUATERMINAL_ROWSCALE = 18.5f;

LuaTerminalOverlay::~LuaTerminalOverlay() {
}

void LuaTerminalOverlay::DoSetPosition() {
    iStartPosX.IntR() = QInfo().Position.x;
    iStartPosY.IntR() = QInfo().Position.y;
}

void LuaTerminalOverlay::ShowHide() {
    pTermText->SetVisible(!QMinimized());
}

void LuaTerminalOverlay::SetUserData(void *apData) {
    SetText(static_cast<const char *>(apData));
}

void LuaTerminalOverlay::SetText(const char *apText) {
    pTermText->SetText(apText, false);
}

const BSFixedString LuaTerminalOverlay::NameS("LuaTerminal");

SettingT<DPageSettingCollection> LuaTerminalOverlay::iStartPosX("iX:LuaTerminal", 30);

SettingT<DPageSettingCollection> LuaTerminalOverlay::iStartPosY("iY:LuaTerminal", 30);

BasicOverlay::CInfo LuaTerminalOverlay::CreateInfo(LuaTerminalOverlay::NameS, BSTPoint2<unsigned int>(0, 0), BSTPoint2<unsigned int>(100, 100));

AutoRegisterCreator<LuaTerminalOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> >
    registerLuaTerminalOverlay(LuaTerminalOverlay::NameS);

void LuaTerminalOverlay::Update() {
    BasicOverlay::Update();
    if (QShown()) {
        if (BSVM::Lua::GetVM()->HasTerminal()) {
            if (!bFirstShown) {
                bFirstShown = true;
                NewSize(CreateInfo.Dimensions);
            }

            if (BSVM::Lua::GetVM()->QDirty()) {
                std::function<void(const char *)> setText = [this](const char *apText) { SetText(apText); };
                BSVM::Lua::GetVM()->ComposeScreen(setText);
            }
        } else {
            Hide();
            bFirstShown = false;
        }
    }
}

void LuaTerminalOverlay::ProcessInput(const IDEvent &arEvent) {
}

// The keys that are not characters have codes of their own.
void LuaTerminalOverlay::ProcessInput(const BSFixedString &arEvent) {
    static const BSFixedString sDelete("Delete");
    static const BSFixedString sEscape("Escape");
    char c = 0;
    if (BSOverlayInput::Up() == arEvent) {
        c = 3;
    } else if (BSOverlayInput::Down() == arEvent) {
        c = 4;
    } else if (BSOverlayInput::Left() == arEvent) {
        c = 1;
    } else if (BSOverlayInput::Right() == arEvent) {
        c = 2;
    } else if (BSOverlayInput::Enter() == arEvent) {
        c = '\r';
    } else if (sDelete == arEvent) {
        c = 5;
    } else if (sEscape == arEvent) {
        c = 27;
    }

    if (c)
        BSVM::Lua::GetVM()->AddChar(c);
    else
        BasicOverlay::ProcessInput(arEvent);
}

void LuaTerminalOverlay::ProcessInput(char aChar) {
    BSVM::Lua::GetVM()->AddChar(aChar);
}

void SetLuaTerminalDims(const BSTPoint2<unsigned int> &arDims) {
    float fheight = arDims.y * fLUATERMINAL_ROWSCALE + BasicOverlay::uiBUTTONH;
    LuaTerminalOverlay::CreateInfo.Dimensions.x = static_cast<unsigned int>(arDims.x * fLUATERMINAL_COLSCALE);
    LuaTerminalOverlay::CreateInfo.Dimensions.y = static_cast<unsigned int>(fheight);
}

void GetLuaTerminalRowCols(const BSTPoint2<unsigned int> &arDims) {
    float fheight = arDims.y * fLUATERMINAL_ROWSCALE + BasicOverlay::uiBUTTONH;
    LuaTerminalOverlay::CreateInfo.Dimensions.x = static_cast<unsigned int>(arDims.x * fLUATERMINAL_COLSCALE);
    LuaTerminalOverlay::CreateInfo.Dimensions.y = static_cast<unsigned int>(fheight);
}
