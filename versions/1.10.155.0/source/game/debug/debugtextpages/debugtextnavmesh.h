#pragma once
#include "bsmain/bspointerhandle.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/idebugtextdefs.h"
#include "bspathfinding/bsnavmesh.h"
#include "bssystem/bstsmartpointer.h"
#include "game/debug/debugtextpages/idebugtextpage.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class IDebugText;

class DebugTextNavmesh : public IDebugTextPage {
public:
    DECLARE_DEBUG_TEXT_PAGE()

    DebugTextNavmesh(TESObjectREFR *apSelectedReference);
    virtual int GetNumSubPages();
    virtual void RenderPage(IDebugText *apDebugText, int aiSubPage);
private:
    void RenderNavmeshInfo(IDebugText *apDebugText) const;
    void RenderAllNavmeshInfo(IDebugText *apDebugText) const;
    void RenderNavmeshErrors(IDebugText *apDebugText, const BSTSmartPointer<BSNavmesh> &arspNavmesh, DEBUGTEXT_LOCATION aeLocation,
                             DEBUGTEXT_JUSTIFY aeJustify) const;
    BSPointerHandle<TESObjectREFR> hSelectedRefHandle;
};
