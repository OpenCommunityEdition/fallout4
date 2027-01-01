#include "bsmain/bspointerhandle.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/bgspackagedataref.h"
#include "shared/ai/bgsprocedureacquire.h"
#include "shared/ai/bgsprocedureactivate.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/packagetarget.h"
#include "shared/sharedenums.h"

unsigned int BGSProcedureAcquire::GetNumParamsExpected() const {
    return 5;
}

void BGSProcedureAcquireExecState::InitLoadGame(BGSLoadFormBuffer *apLoadFormBuffer) {
    PackageTarget *pData = TargetWrapper.QData();
    pData->SetTargType(PTT_REFERENCE);
    pData->SetTargReference(hAcquireRef);
    if (pActivateExecState)
        pActivateExecState->SetExternalTarget(&TargetWrapper);
}

BGSProcedureAcquireExecState::~BGSProcedureAcquireExecState() {
    BGSProcedureAcquireExecState::RecycleChildren();
}
