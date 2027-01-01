#pragma once
#include "bsmain/bspointerhandle.h"
#include "bsmenu/idebugtextdefs.h"
#include "game/debug/debugtextpages/idebugtextpage.h"
#include "shared/misc/enums.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class Actor;
class IDebugText;

class DebugTextCombat : public IDebugTextPage {
public:
    DECLARE_DEBUG_TEXT_PAGE()

    DebugTextCombat(TESObjectREFR *apSelectedReference);
    virtual int GetNumSubPages();
    virtual void RenderPage(IDebugText *apDebugText, int aiSubPage);
private:
    void RenderPlayerCombatInfo(IDebugText *);
    void RenderMobListTargetingPlayer(IDebugText *, char *, PROCESS_TYPE);
    void RenderActorCombatInfo(IDebugText *, Actor *);
    void RenderActorAndOpponentInfo(IDebugText *, Actor *, Actor *, DEBUGTEXT_LOCATION);
    static unsigned int iLastColumnHeights[3];
    BSPointerHandle<TESObjectREFR> hSelectedRefHandle;
};
