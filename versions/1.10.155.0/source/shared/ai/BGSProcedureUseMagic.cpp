#include "shared/ai/bgsprocedureusemagic.h"

namespace TESObjectREFR_Events { void UnregisterForSpellCast(BSTEventSink<TESSpellCastEvent> *apSink); }

unsigned int BGSProcedureUseMagic::GetNumParamsExpected() const {
    return 11;
}

BGSProcedureUseMagicExecState::~BGSProcedureUseMagicExecState() {
    BGSProcedureUseMagicExecState::RecycleChildren();
    TESObjectREFR_Events::UnregisterForSpellCast(this);
}
