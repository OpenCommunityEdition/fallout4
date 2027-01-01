#pragma once
#include "game/debug/debugtextpages/idebugtextpage.h"

class IDebugText;
class TESObjectREFR;

class DebugTextImagespace : public IDebugTextPage {
public:
    DECLARE_DEBUG_TEXT_PAGE()

    DebugTextImagespace(TESObjectREFR *);
    virtual void RenderPage(IDebugText *apDebugText, int aiSubPage);
};
