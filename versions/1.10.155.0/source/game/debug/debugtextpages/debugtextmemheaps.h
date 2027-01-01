#pragma once
#include "game/debug/debugtextpages/idebugtextpage.h"

struct HeapStats;
class IDebugText;
class TESObjectREFR;

class DebugTextMemHeaps : public IDebugTextPage {
public:
    DECLARE_DEBUG_TEXT_PAGE()

    DebugTextMemHeaps(TESObjectREFR *);
    virtual int GetNumSubPages();
    virtual void RenderPage(IDebugText *apDebugText, int aiSubPage);
protected:
    void RenderHeapPage(IDebugText *apDebugText);
    void RenderHeapInfo(IDebugText *apDebugText, const HeapStats &arStats);
    void RenderContextPage(IDebugText *apDebugText);
    void RenderCategoryPage(IDebugText *apDebugText);
};
