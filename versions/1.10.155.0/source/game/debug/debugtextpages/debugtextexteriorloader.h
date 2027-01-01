#pragma once
#include "game/debug/debugtextpages/idebugtextpage.h"

class IDebugText;
class TESObjectREFR;

class DebugTextExteriorLoader : public IDebugTextPage {
public:
    DECLARE_DEBUG_TEXT_PAGE()

    DebugTextExteriorLoader(TESObjectREFR *);
    virtual void RenderPage(IDebugText *apDebugText, int aiSubPage);
};
