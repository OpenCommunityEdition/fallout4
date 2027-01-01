#pragma once
#include "bsmain/bspointerhandle.h"
#include "game/debug/debugtextpages/idebugtextpage.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class BSFadeNode;
class IDebugText;

class DebugTextMeshLOD : public IDebugTextPage {
public:
    DECLARE_DEBUG_TEXT_PAGE()

    DebugTextMeshLOD(TESObjectREFR *apSelectedReference);
    virtual void RenderPage(IDebugText *apDebugText, int aiSubPage);
private:
    unsigned int PrintMeshLODGeom(IDebugText *apDebugText, BSFadeNode *apFadeNode) const;
    BSPointerHandle<TESObjectREFR> hSelectedRefHandle;
};
