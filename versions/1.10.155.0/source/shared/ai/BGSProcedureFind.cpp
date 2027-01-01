#include "bscore/bscoretypes.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/actor.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgspackagedataobjectlist.h"
#include "shared/ai/bgsprocedurefind.h"
#include "shared/ai/bgsprocedurefind.local.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/ai/packagetarget.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace {

FindEvalContext::FindEvalContext(Actor &arActor, PackageTarget &arPackageTarget, BGSPackageDataObjectList &arObjectList,
                                 bool abSearchContainer, bool aUseOwnedOnly, const IAIWorldLocation &arLocation) : rActor(arActor),
                                 rPackageTarget(arPackageTarget), rObjectList(arObjectList), bSearchContainer(abSearchContainer),
                                 UseOwnedOnly(aUseOwnedOnly), rLocation(arLocation) {}

}  // namespace

unsigned int BGSProcedureFind::GetNumParamsExpected() const {
    return 6;
}

ValidateAndAddToObjectListFunctor::ValidateAndAddToObjectListFunctor(const FindEvalContext &arContext) : rActor(arContext.rActor),
                                                                     pCandidateRef(&arContext.rActor),
                                                                     rPackTarget(arContext.rPackageTarget),
                                                                     rObjectList(arContext.rObjectList), bStopAfterFirstFind(false) {}

ValidateAndAddToObjectListFunctor::ValidateAndAddToObjectListFunctor(const Actor &arActor, TESObjectREFR *apCandidateRef,
                                                                     PackageTarget &arPackTarget, BGSPackageDataObjectList &arObjectList) :
                                                                     rActor(arActor), pCandidateRef(apCandidateRef),
                                                                     rPackTarget(arPackTarget), rObjectList(arObjectList),
                                                                     bStopAfterFirstFind(false) {}

BSContainer::ForEachResult ValidateAndAddToObjectListFunctor::operator()(const BGSInventoryItem &arItem) {
    TESBoundObject *rbx = arItem.QObject();
    bool al = arItem.IsEquipped(0);
    if (ValidateAndAddToObjectList(rbx, al)) {
        if (bStopAfterFirstFind)
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

void ValidateAndAddToObjectListFunctor::SetStopAfterFirstFind(bool abSetting) {
    bStopAfterFirstFind = abSetting;
}

void BGSProcedureFindExecState::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    if (pLocation)
        const_cast<IAIWorldLocation *>(pLocation)->InitLoadGame(apLoadGameBuffer);
}

BGSProcedureFindExecState::~BGSProcedureFindExecState() {
    BGSProcedureFindExecState::RecycleChildren();
}

void BGSProcedureFindExecState::RecycleChildren() {
    const IAIWorldLocation *pLocation2 = pLocation;
    if (pLocation2) {
        const BSFixedString &kType = pLocation2->QType();
        const IBSTCreator<IAIWorldLocation> *pFactory = BSTSingletonImplicit<BSTFactoryManager<BSFixedString,
            IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> >::QInstance().GetFactory(kType);
        if (pFactory)
            pFactory->Destroy(pLocation2);
    }
    pLocation = 0;
}
