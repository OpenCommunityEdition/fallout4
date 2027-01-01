#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsprocedureusemagic.h"
#include "shared/ai/iaiworldlocation.h"

namespace TESObjectREFR_Events { void UnregisterForSpellCast(BSTEventSink<TESSpellCastEvent> *apSink); }

unsigned int BGSProcedureUseMagic::GetNumParamsExpected() const {
    return 11;
}

BGSProcedureUseMagicExecState::~BGSProcedureUseMagicExecState() {
    BGSProcedureUseMagicExecState::RecycleChildren();
    TESObjectREFR_Events::UnregisterForSpellCast(this);
}

void BGSProcedureUseMagicExecState::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    const IAIWorldLocation *pIAIWorldLocation = pLocation;
    if (pIAIWorldLocation)
        const_cast<IAIWorldLocation *>(pIAIWorldLocation)->InitLoadGame(apLoadGameBuffer);
    const IAIWorldLocation *pIAIWorldLocation2 = pTargetLocation;
    if (pIAIWorldLocation2)
        const_cast<IAIWorldLocation *>(pIAIWorldLocation2)->InitLoadGame(apLoadGameBuffer);
}
