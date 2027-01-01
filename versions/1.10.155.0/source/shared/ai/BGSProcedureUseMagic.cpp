#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsprocedureusemagic.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

namespace TESObjectREFR_Events { void UnregisterForSpellCast(BSTEventSink<TESSpellCastEvent> *apSink); }
namespace TESObjectREFR_Events { void RegisterForSpellCast(BSTEventSink<TESSpellCastEvent> *); }

unsigned int BGSProcedureUseMagic::GetNumParamsExpected() const {
    return 11;
}

BGSProcedureUseMagicExecState::BGSProcedureUseMagicExecState() : eMovementState(MOVEMENT_READY), eCastingState(CASTING_READY),
                                                             eCastFailureInfo(NOCAST_OK), pLocation(0), pTargetLocation(0),
                                                             pTravelExecState(0), pMagic(0), uiSpellType(0),
                                                             hCaster(BSUntypedPointerHandle<21, 5>::hNull),
                                                             hTarget(BSUntypedPointerHandle<21, 5>::hNull),
                                                             eCastingSource(MagicSystem::RIGHT_HAND), sSpellsToCast(0), fTimer(0.0f),
                                                             fMaxRange(0.0f) {
    TESObjectREFR_Events::RegisterForSpellCast(this);
}

BGSProcedureUseMagicExecState::~BGSProcedureUseMagicExecState() {
    BGSProcedureUseMagicExecState::RecycleChildren();
    TESObjectREFR_Events::UnregisterForSpellCast(this);
}

BSEventNotifyControl BGSProcedureUseMagicExecState::ProcessEvent(const TESSpellCastEvent &arEvt, BSTEventSource<TESSpellCastEvent> *) {
    NiPointer<TESObjectREFR> target;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hCaster, target);
    if (target) {
        if (pMagic && target == arEvt.hCaster && arEvt.uiSpellFormID == pMagic->GetFormID() && eCastingState == WAIT_FOR_CAST_SUCCESS) {
            --sSpellsToCast;
            eCastingState = BEGIN_COOLDOWN;
        }
    }
    return Continue;
}
