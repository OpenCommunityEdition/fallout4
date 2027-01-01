#pragma once
#include "game/debug/debugtextpages/idebugtextpage.h"

class IDebugText;
class TESObjectREFR;

class DebugTextPerformanceTiming : public IDebugTextPage {
public:
    DECLARE_DEBUG_TEXT_PAGE()

    DebugTextPerformanceTiming(TESObjectREFR *);
    virtual int GetNumSubPages();
    virtual void RenderPage(IDebugText *apDebugText, int aiSubPage);
};
