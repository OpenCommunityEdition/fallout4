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
