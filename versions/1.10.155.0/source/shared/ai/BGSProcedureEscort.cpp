#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/ai/bgsprocedureescort.h"
#include "shared/ai/iaiworldlocation.h"

unsigned int BGSProcedureEscort::GetNumParamsExpected() const {
    return 17;
}

void BGSProcedureEscortExecState::RecycleChildren() {
    const IAIWorldLocation *pDestination2 = pDestination;
    if (pDestination2) {
        const BSFixedString &kType = pDestination2->QType();
        const IBSTCreator<IAIWorldLocation> *pFactory = BSTSingletonImplicit<BSTFactoryManager<BSFixedString,
            IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> >::QInstance().GetFactory(kType);
        if (pFactory)
            pFactory->Destroy(pDestination2);
    }
    pDestination = 0;
}
