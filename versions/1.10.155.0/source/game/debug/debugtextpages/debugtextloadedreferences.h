#pragma once
#include "game/debug/debugtextpages/idebugtextpage.h"

class IDebugText;
class LoadedReferenceMap;
class TESObjectREFR;

class DebugTextLoadedReferences : public IDebugTextPage {
public:
    DECLARE_DEBUG_TEXT_PAGE()

    DebugTextLoadedReferences(TESObjectREFR *);
    virtual int GetNumSubPages();
    virtual void RenderPage(IDebugText *apDebugText, int aiSubPage);
private:
    void RenderLoadedReferenceMap(IDebugText &arDebugText, const LoadedReferenceMap &arReferenceMap);
};
