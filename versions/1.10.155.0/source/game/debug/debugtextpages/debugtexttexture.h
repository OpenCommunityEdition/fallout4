#pragma once
#include "game/debug/debugtextpages/idebugtextpage.h"

class IDebugText;
class NiTexture;
class TESObjectREFR;

class DebugTextTexture : public IDebugTextPage {
public:
    DECLARE_DEBUG_TEXT_PAGE()

    DebugTextTexture(TESObjectREFR *);
    virtual void RenderPage(IDebugText *apDebugText, int aiSubPage);
    virtual int GetNumSubPages();
private:
    bool HideThisTexture(NiTexture *apTexture);
public:
    static const int DEBUG_NUM_LARGEST_TEX;
    static const int DEBUG_NUM_LARGEST_TEX_SCREEN;
};
