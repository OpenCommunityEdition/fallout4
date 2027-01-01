#pragma once
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/idebugtextdefs.h"
#include "game/debug/debugtextpages/idebugtextpage.h"

class BSMasterParticleSystem;
class IDebugText;
class TESObjectREFR;

class DebugTextParticleSystem : public IDebugTextPage {
public:
    DECLARE_DEBUG_TEXT_PAGE()

    DebugTextParticleSystem(TESObjectREFR *);
    virtual int GetNumSubPages();
    virtual void RenderPage(IDebugText *apDebugText, int aiSubPage);
protected:
    void RenderParticleSystemInfo(IDebugText *apDebugText, DEBUGTEXT_LOCATION aeLocation, DEBUGTEXT_JUSTIFY aeJustify);
    void RenderMasterParticleSystemInfo(IDebugText *apDebugText, DEBUGTEXT_LOCATION aeLocation, DEBUGTEXT_JUSTIFY aeJustify,
                                        BSMasterParticleSystem *apMasterPSys);
};
