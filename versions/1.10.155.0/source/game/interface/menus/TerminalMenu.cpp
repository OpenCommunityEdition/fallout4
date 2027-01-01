#include "bscore/bstimer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/menus/terminalmenu.h"
#include "game/interface/menus/terminalmenu.local.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

namespace HackingGame { extern unsigned char ucFlags; }
extern BSTimer appTimer;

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

namespace HackingGame {

void WordBucket::AddWord(const BSFixedStringCS &arWord) {
    DataA.Add(arWord);
}

bool WordBucket::operator==(unsigned __int64 auiCompVal) const {
    return uiID == auiCompVal;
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

}  // namespace HackingGame

bool TerminalMenu::HackingIsActive() const {
    return eMode == TMM_HACK && (HackingGame::ucFlags &1) != 0 && (HackingGame::ucFlags &4) == 0;
}
