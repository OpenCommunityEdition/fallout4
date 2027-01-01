#pragma once
#include "game/debug/debugtextpages/idebugtextpage.h"

class IDebugText;
class TESObjectREFR;

class DebugTextObstacles : public IDebugTextPage {
public:
    DECLARE_DEBUG_TEXT_PAGE()

    DebugTextObstacles(TESObjectREFR *);
    virtual void RenderPage(IDebugText *apDebugText, int aiSubPage);
};
