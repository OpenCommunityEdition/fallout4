#pragma once
#include "game/debug/debugtextpages/idebugtextpage.h"

class IDebugText;
class TESObjectREFR;

class DebugTextBackgroundLoad : public IDebugTextPage {
public:
    DECLARE_DEBUG_TEXT_PAGE()

    DebugTextBackgroundLoad(TESObjectREFR *);
    virtual int GetNumSubPages();
    virtual void RenderPage(IDebugText *apDebugText, int aiSubPage);
private:
    void ShowPriorityCounts(IDebugText *apDebugText);
    void ShowCellLoading(IDebugText *apDebugText);
};
