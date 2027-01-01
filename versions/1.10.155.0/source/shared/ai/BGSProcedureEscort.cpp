#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsprocedureescort.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"

extern BSPointerHandle<Actor> hPlayer;

BGSDefaultObject ActionEscortWaitDO_SC("ActionEscortWait_DO", AACT_ID,
                                       "Action for an escorting actor who is waiting for its follower(s) to catch up.");

unsigned int BGSProcedureEscort::GetNumParamsExpected() const {
    return 17;
}

void BGSProcedureEscortExecState::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    if (!apLoadGameBuffer->GetLoadingPackageFromExtraData()) {
        Actor *pactor = apLoadGameBuffer->GetActor();
        if (pactor && pactor->GetCurrentAIProcess()) {
            unsigned int found = 0xFFFFFFFF;
            for (unsigned int i = 0; i < EscortedActorsA.QSize() && found == 0xFFFFFFFF; ++i) {
                if (EscortedActorsA[i] == hPlayer)
                    found = i;
            }
            pactor->GetCurrentAIProcess()->SetEscortingPlayer(found != 0xFFFFFFFF);
        }
    }
    if (pDestination)
        const_cast<IAIWorldLocation *>(pDestination)->InitLoadGame(apLoadGameBuffer);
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
