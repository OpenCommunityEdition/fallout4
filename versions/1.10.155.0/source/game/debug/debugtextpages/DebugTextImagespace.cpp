#include "bscore/bssimplelist.h"
#include "game/debug/debugtextpages/debugtextimagespace.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/fileio/tes.h"
#include "shared/tesforms/world/imagespacemodifierinstance.h"

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextImagespace, "Imagespace")

DebugTextImagespace::DebugTextImagespace(TESObjectREFR *) {
}

void DebugTextImagespace::RenderPage(IDebugText *apDebugText, int aiSubPage) {
    char buffer[2048];
    PrepareToRender(apDebugText, aiSubPage);

    apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "Imagespace Modifiers");
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > *plistmodifiers = tes->GetActiveImageSpaceModifierList();
    while (plistmodifiers) {
        ImageSpaceModifierInstance *pimagespacemodinstance = plistmodifiers->GetItem();
        if (pimagespacemodinstance) {
            pimagespacemodinstance->PrintInfo(buffer);
            apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, buffer);
        }
        plistmodifiers = plistmodifiers->GetNext();
    }

    apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "");
    apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "");
    apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "");
    apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "");
    apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "");
}
