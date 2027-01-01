#include "bscore/bstsingleton.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/bgspackagedataref.h"
#include "shared/ai/bgsprocedureacquire.h"
#include "shared/ai/bgsprocedureactivate.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/iproceduretreeitem.h"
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

void BGSProcedureAcquireExecState::RecycleChildren() {
    BGSProcedureActivateExecState *pActivateExecState2 = pActivateExecState;
    pAcquireObject = 0;
    if (pActivateExecState2) {
        const BSFixedString &kType = pActivateExecState2->QType();
        const IBSTCreator<IProcedureTreeExecState> *pFactory =
            BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256,
            BSTSingletonImplicit> >::QInstance().GetFactory(kType);
        if (pFactory)
            pFactory->Destroy(pActivateExecState2);
    }
    pActivateExecState = 0;
}
