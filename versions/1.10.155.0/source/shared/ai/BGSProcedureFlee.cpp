#include "bsmain/bshandlerefobject.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "shared/ai/bgsprocedureflee.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"

unsigned int BGSProcedureFlee::GetNumParamsExpected() const {
    return 11;
}

void BGSProcedureFleeExecState::SetRefFleeTo(TESObjectREFR *apRef) {
    BGSProcedureFleeExecState *pProcedureFleeExecState = this;
    if (apRef && !apRef->QRefCount()) {
        pProcedureFleeExecState->hRefFleeTo = BSUntypedPointerHandle<21, 5>::hNull;
    } else {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > kPointerHandle = BSPointerHandleManagerInterface<TESObjectREFR,
            HandleManager>::CreateHandle(apRef);
        pProcedureFleeExecState->hRefFleeTo = kPointerHandle;
    }
}

void BGSProcedureFleeExecState::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    if (pLocation)
        const_cast<IAIWorldLocation *>(pLocation)->InitLoadGame(apLoadGameBuffer);
}
