#include "bscore/bsstring.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/idebugtext.h"
#include "bsmenu/idebugtextdefs.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/debug/debugtextpages/debugtextfacegen.h"
#include "game/debug/debugtextpages/debugtextfacegen.local.h"
#include "shared/facegen/bsfacegenanimationdata.h"
#include "shared/facegen/bsfacegendef.h"
#include "shared/facegen/bsfacegenninode.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace BSFaceGenUtils { const BSFixedString &GetFaceGenMorphText(unsigned int auiWhich); }
namespace LIP_SYNC { const char *GetFaceGenModifierText(SEX aeSex, BS_FACEGEN_MODIFIER aeWhich); }
namespace LIP_SYNC { const char *GetFaceGenPhonemeText(SEX aeSex, OC3Ent::Face::FxPhoneme aeWhich); }

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextFaceGen, "FaceGen")

DebugTextFaceGen::DebugTextFaceGen(TESObjectREFR *apSelectedReference) : pSelectedReference(apSelectedReference) {
}

void DebugTextFaceGen::RenderPage(IDebugText *apDebugText, int aiSubPage) {
    BSString text;
    PrepareToRender(apDebugText, aiSubPage);

    switch (aiSubPage) {
    case SUB_PAGE_FACEGEN_MAIN:
        RenderFaceGenMorphInfo(apDebugText, DTL_LEFT, DTJ_LEFT);
        break;
    case SUB_PAGE_FACEGEN_MODIFIER:
        RenderFaceGenModifierInfo(apDebugText, DTL_LEFT, DTJ_LEFT);
        break;
    }
}

void DebugTextFaceGen::RenderFaceGenModifierInfo(IDebugText *apDebugText, DEBUGTEXT_LOCATION aeLocation, DEBUGTEXT_JUSTIFY aeJustify) {
    if (pSelectedReference && pSelectedReference->IsActor()) {
        BSFaceGenNiNode *pfacenode = pSelectedReference->GetFaceNodeSkinned();
        if (pfacenode) {
            apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "Disable Morph Updates: %s", pfacenode->GetDisableMorphUpdates() ? "yes" : "no");
            apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "Force Morph Updates: %s", pfacenode->GetForceMorphUpdates() ? "yes" : "no");
            apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "Force Base Morph: %s", pfacenode->GetForceBaseMorphs() ? "yes" : "no");
        }

        Actor *pactor = pSelectedReference->IsActor();
        if (pactor && pactor->GetCurrentAIProcess()) {
            BSFaceGenAnimationData *panimdata = pactor->GetCurrentAIProcess()->GetFaceAnimationData(*pactor);
            if (panimdata) {
                apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "BS_FACEGEN_MODIFIER");
                apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "");
                for (unsigned int im = 0; im < 17; im++) {
                    apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "%s: %.3f", LIP_SYNC::GetFaceGenModifierText(pactor->GetSex(), static_cast<BS_FACEGEN_MODIFIER>(im)),
                                           panimdata->GetModifierValue(static_cast<BS_FACEGEN_MODIFIER>(im)));
                }

                apDebugText->PrintLine(DTL_CENTER, DTJ_LEFT, "FACEFX NUM_PHONEMES");
                apDebugText->PrintLine(DTL_CENTER, DTJ_LEFT, "");
                apDebugText->PrintLine(DTL_RIGHT, DTJ_RIGHT, "");
                apDebugText->PrintLine(DTL_RIGHT, DTJ_RIGHT, "");
                for (unsigned int im = 0; im < 43; im++) {
                    apDebugText->PrintLine(im % 2 ? DTL_RIGHT : DTL_CENTER, im % 2 ? DTJ_RIGHT : DTJ_LEFT, "%s: %.3f",
                                           LIP_SYNC::GetFaceGenPhonemeText(pactor->GetSex(), static_cast<OC3Ent::Face::FxPhoneme>(im)),
                                           panimdata->GetPhonemeValue(static_cast<OC3Ent::Face::FxPhoneme>(im)));
                }
            }
        }
    }
}
