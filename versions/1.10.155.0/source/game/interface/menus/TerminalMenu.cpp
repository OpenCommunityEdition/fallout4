#include "bscore/bstimer.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/menus/terminalmenu.h"
#include "game/interface/menus/terminalmenu.local.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

namespace HackingGame { extern unsigned char ucFlags; }
extern BSTimer appTimer;
namespace TerminalMenuUtils { extern Scaleform::Ptr<Scaleform::GFx::Movie> pHolotapeMovie; }
namespace InterfaceStrings { const BSFixedString &QTerminalMenu(); }

HolotapeMenuItemHandler::~HolotapeMenuItemHandler() {}

TerminalRunResultsCallback::TerminalRunResultsCallback() : uiMode(0xFFFFFFFF), uiTimeout(0) {}

void TerminalRunResultsCallback::Activate(TerminalMenu::Mode aeMode) {
    uiMode = aeMode;
    uiTimeout = appTimer.QTimeMS() + 5000;
}

void TerminalRunResultsCallback::Deactivate() {
    uiMode = 0xFFFFFFFF;
    uiTimeout = 0;
}

namespace TerminalMenuUtils {

void StopHolotapeMovie(Scaleform::GFx::Movie &arMovie) {
    if (pHolotapeMovie == &arMovie)
        UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QTerminalMenu(), UIMT_SHOW);
}

}  // namespace TerminalMenuUtils

namespace HackingGame {

void WordBucket::AddWord(const BSFixedStringCS &arWord) {
    DataA.Add(arWord);
}

bool WordBucket::operator==(unsigned __int64 auiCompVal) const {
    return uiID == auiCompVal;
}

bool GetStarted() {
    return (ucFlags & 1) != 0;
}

void SetStarted(bool abSetting) {
    if (abSetting)
        ucFlags |= 1;
    else
        ucFlags &= ~0x1;
}

void SetPositionDirty(bool abSetting) {
    if (abSetting)
        ucFlags |= 2;
    else
        ucFlags &= ~0x2;
}

void SetLockedOut(bool abSetting) {
    if (abSetting)
        ucFlags |= 4;
    else
        ucFlags &= ~0x4;
}

void SetReplenishUsed(bool abSetting) {
    if (abSetting)
        ucFlags |= 8;
    else
        ucFlags &= ~0x8;
}

unsigned int GetBoardWidth() {
    return 39;
}

unsigned int GetNumCharsPerColumn() {
    return 192;
}

unsigned int GetNumSelectableChars() {
    return 384;
}

unsigned int GetColNum(unsigned int auiIndex) {
    if (auiIndex < 384)
        return static_cast<unsigned int>(static_cast<__int64>(static_cast<float>(auiIndex) * 0.0026041667f * 2.0f));
    return 0xFFFFFFFF;
}

}  // namespace HackingGame

bool TerminalMenu::HackingIsActive() const {
    return eMode == TMM_HACK && (HackingGame::ucFlags & 1) != 0 && (HackingGame::ucFlags & 4) == 0;
}
