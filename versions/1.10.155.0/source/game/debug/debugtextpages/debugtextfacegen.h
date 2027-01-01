#pragma once
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/idebugtextdefs.h"
#include "game/debug/debugtextpages/idebugtextpage.h"

class IDebugText;
class TESObjectREFR;

class DebugTextFaceGen : public IDebugTextPage {
public:
    DECLARE_DEBUG_TEXT_PAGE()

    DebugTextFaceGen(TESObjectREFR *apSelectedReference);
    virtual int GetNumSubPages() { return 2; }
    virtual void RenderPage(IDebugText *apDebugText, int aiSubPage);
protected:
    void RenderFaceGenMorphInfo(IDebugText *apDebugText, DEBUGTEXT_LOCATION aeLocation, DEBUGTEXT_JUSTIFY aeJustify);
    void RenderFaceGenModifierInfo(IDebugText *apDebugText, DEBUGTEXT_LOCATION aeLocation, DEBUGTEXT_JUSTIFY aeJustify);
private:
    TESObjectREFR *pSelectedReference;
};
