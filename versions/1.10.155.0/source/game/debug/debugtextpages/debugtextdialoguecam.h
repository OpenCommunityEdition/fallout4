#pragma once
#include "game/debug/debugtextpages/idebugtextpage.h"

class IDebugText;
class TESObjectREFR;

class DebugTextDialogueCam : public IDebugTextPage {
public:
    DECLARE_DEBUG_TEXT_PAGE()

    DebugTextDialogueCam(TESObjectREFR *apSelectedReference);
    virtual void RenderPage(IDebugText *apDebugText, int aiSubPage);
private:
    TESObjectREFR *pSelectedReference;
};
