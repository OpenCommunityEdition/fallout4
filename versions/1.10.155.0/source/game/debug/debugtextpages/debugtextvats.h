#pragma once
#include "game/debug/debugtextpages/idebugtextpage.h"

class IDebugText;
class TESObjectREFR;

class DebugTextVATS : public IDebugTextPage {
public:
    DECLARE_DEBUG_TEXT_PAGE()

    DebugTextVATS(TESObjectREFR *apSelectedReference);
    virtual void RenderPage(IDebugText *apDebugText, int aiSubPage);
private:
    TESObjectREFR *pSelectedReference;
};
