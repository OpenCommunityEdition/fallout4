#include "bsmain/bsmasterparticlesystem.h"
#include "bsmain/bsparticlesystemmanager.h"
#include "bsmain/bspsysdebugtextmanager.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/idebugtext.h"
#include "bsmenu/idebugtextdefs.h"
#include "game/debug/debugtextpages/debugtextparticlesystem.h"
#include "shared/tesforms/world/tesobjectrefr.h"

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextParticleSystem, "ParticleSystem")

DebugTextParticleSystem::DebugTextParticleSystem(TESObjectREFR *) {
}

int DebugTextParticleSystem::GetNumSubPages() {
    return 2;
}

void DebugTextParticleSystem::RenderPage(IDebugText *apDebugText, int aiSubPage) {
    PrepareToRender(apDebugText, aiSubPage);

    if (aiSubPage == 0) {
        apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "Master Particle Systems");

        DEBUGTEXT_LOCATION elocation = DTL_LEFT;
        BSParticleSystemManager *pmasterPSysManager = BSParticleSystemManager::GetMasterParticleSystemManager();
        unsigned int uicount = pmasterPSysManager->GetArrayCount();
        for (unsigned int uindex = 0; uindex < uicount; uindex++) {
            BSMasterParticleSystem *pmasterPSys = static_cast<BSMasterParticleSystem *>(pmasterPSysManager->GetAt(uindex));
            if (pmasterPSys) {
                if (uindex == 9) {
                    elocation = DTL_CENTER;
                    apDebugText->SkipLine(elocation, 1);
                }
                RenderMasterParticleSystemInfo(apDebugText, elocation, DTJ_LEFT, pmasterPSys);
            }
        }
    } else {
        apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "Regular Particle Systems");
        RenderParticleSystemInfo(apDebugText, DTL_LEFT, DTJ_LEFT);
    }
}

void DebugTextParticleSystem::RenderParticleSystemInfo(IDebugText *apDebugText, DEBUGTEXT_LOCATION aeLocation, DEBUGTEXT_JUSTIFY aeJustify) {
    char buffer[128] = {0};
    BSPSysDebugTextManager::DebugInfo info;
    BSPSysDebugTextManager::GetManager()->GetDebugInfo(info);

    BSsprintf(buffer, sizeof(buffer), "System Count: %u ", info.uiParticleSystemCount);
    apDebugText->PrintLine(aeLocation, aeJustify, buffer);
    BSsprintf(buffer, sizeof(buffer), "Modifier Count: %u", info.uiModifierCount);
    apDebugText->PrintLine(aeLocation, aeJustify, buffer);

    unsigned int uipctInUse = 0;
    if (info.uiMaxParticleCount)
        uipctInUse = info.uiActiveParticleCount * 100 / info.uiMaxParticleCount;
    BSsprintf(buffer, sizeof(buffer), "Particles: %u/%u (%u pct)", info.uiActiveParticleCount, info.uiMaxParticleCount, uipctInUse);
    apDebugText->PrintLine(aeLocation, aeJustify, buffer);
}

void DebugTextParticleSystem::RenderMasterParticleSystemInfo(IDebugText *apDebugText, DEBUGTEXT_LOCATION aeLocation, DEBUGTEXT_JUSTIFY aeJustify,
                                                             BSMasterParticleSystem *apMasterPSys) {
    char buffer[128] = {0};
    BSMasterParticleSystem::DebugInfo info;
    apMasterPSys->GetDebugInfo(info);

    BSsprintf(buffer, sizeof(buffer), "%s (Idx: %u)", apMasterPSys->GetName().QString() ? apMasterPSys->GetName().QString() : "No Name", apMasterPSys->GetIndex());
    apDebugText->PrintLine(aeLocation, aeJustify, buffer);
    BSsprintf(buffer, sizeof(buffer), "Systems: %u Emitters: %u", info.uiChildCount, info.uiEmitterCount);
    apDebugText->PrintLine(aeLocation, aeJustify, buffer);
    for (unsigned int i = 0; i < info.uiChildCount; i++) {
        BSsprintf(buffer, sizeof(buffer), "  %s: Max Emitters: %u Particles: %u/%u", info.pChildName[i], info.uiChildMaxEmitterCount[i],
                  info.uiChildParticleCount[i], info.uiChildMaxParticleCount[i]);
        apDebugText->PrintLine(aeLocation, aeJustify, buffer);
    }
    apDebugText->SkipLine(aeLocation, 1);
}
