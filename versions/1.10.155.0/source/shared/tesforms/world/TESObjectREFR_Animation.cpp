#include "bsanimation/bsanimationgraphevent.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bsanimationupdatedata.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/animation/animationstreamsaveloadgame.h"
#include "game/savegame/bgssaveloadgame.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/animation/animationsystemutils_visitor.h"
#include "shared/animation/bgsbehaviorrootdata.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_animation.local.h"

extern BGSSaveLoadGame *pSaveLoadGame;
namespace PowerUtils { bool ItemCanBePowered(const TESObjectREFR &arRefr); }
namespace PowerUtils { bool ItemGeneratesPower(const TESObjectREFR &arRefr); }
namespace PowerUtils { void SetInitialState(TESObjectREFR &arRefr); }
namespace PowerUtils { void SetInitialState(TESObjectREFR &arRefr, bool aPowered); }
namespace Workshop { bool IsOnPowerGrid(TESObjectREFR &arRefr); }
namespace Workshop { bool IsPowered(TESObjectREFR &arRefr); }
namespace Workshop { bool IsWorkshopItem(const TESObjectREFR &arRefr); }

SettingT<INISettingCollection> bFileControllerOnRoot("bFileControllerOnRoot:TestAllCells", true);

void TESObjectREFR::OnHeadInitialized() {}

namespace {

InactiveGraphCheckVisitor::InactiveGraphCheckVisitor(int anFlags) : BSAnimGraphVisit::BShkbVisitor(anFlags), bIsInactive(true) {}

}  // namespace

bool TESObjectREFR::IsAnimationGraphInactive() {
    bool bret = false;
    BSTSmartPointer<BSAnimationGraphManager> spmanager;
    if (GetAnimationGraphManager(spmanager)) {
        bool bisInactive = true;
        auto graphVisitFunc = [&](const BShkbAnimationGraph &arhkbAnimationGraph) -> BSContainer::ForEachResult {
            InactiveGraphCheckVisitor visitor(1);
            arhkbAnimationGraph.VisitGraph(visitor);
            bisInactive = bisInactive & visitor.bIsInactive;
            return bisInactive ? BSContainer::Continue : BSContainer::Stop;
        };
        AnimationSystemUtils::VisithkbGraphFunctor<decltype(graphVisitFunc)> hkbgraphVisitor(graphVisitFunc);
        spmanager->ForEachAnimationGraph(hkbgraphVisitor);
        bret = bisInactive;
    }
    return bret;
}

void TESObjectREFR::ModifyInitialAnimationStateImpl(bool abAllowWhileLoading) {
    if (pSaveLoadGame->GetSaveGameLoading())
        return;
    if (IsCreated() || !Workshop::IsWorkshopItem(*this))
        return;
    if (PowerUtils::ItemCanBePowered(*this) || PowerUtils::ItemGeneratesPower(*this)) {
        if (!PowerUtils::ItemGeneratesPower(*this) && Workshop::IsOnPowerGrid(*this)) {
            bool powered = Workshop::IsPowered(*this);
            if (powered)
                PowerUtils::SetInitialState(*this, powered);
        } else {
            PowerUtils::SetInitialState(*this);
        }
    }
}

bool TESObjectREFR::SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager,
                                                 BSTSmartPointerIntrusiveRefCount> &arspAnimGraphMgr) {
    if (!arspAnimGraphMgr) {
        spExtraList->RemoveExtra(16);
        return true;
    }
    return spExtraList->SetAnimationGraphManager(arspAnimGraphMgr) != 0;
}

bool TESObjectREFR::PopulateGraphNodesToTarget(BSScrapArray<NiAVObject *> &arNodesToAnimate) const {
    NiAVObject *pGet3D = TESObjectREFR::Get3D();
    if (pGet3D) {
        arNodesToAnimate.Add(pGet3D);
        return true;
    }
    return false;
}

BSEventNotifyControl TESObjectREFR::ProcessEvent(const BSActiveGraphIfInactiveEvent &arActiveGraphIfInactiveEvent,
                                                 BSTEventSource<BSActiveGraphIfInactiveEvent> *apTEventSource) {
    EventSuccessfullyProcessed();
    return Continue;
}

void TESObjectREFR::ModifyAnimationUpdateData(BSAnimationUpdateData &arAnimationUpdateData) {}

bool TESObjectREFR::ShouldPerformRevert() const {
    return true;
}

bool TESObjectREFR::GetBehaviorRootNameOverrides(BSScrapArray<BSFixedString> &arScrapArray) const {
    return false;
}

bool TESObjectREFR::GetBehaviorRootNameReplacement(BSFixedString &arFixedString) const {
    return false;
}

void TESObjectREFR::DoFailedToLoadGraph() const {}

const BSAnimationUpdateData &TESObjectREFR::SetupAnimationUpdateDataForReference(BSAnimationUpdateData &arUpdateData) {
    arUpdateData.bForceUpdate = GetHasMandatoryAnimUpdate();
    ModifyAnimationUpdateData(arUpdateData);
    return arUpdateData;
}

BGSBehaviorRootData::BGSBehaviorRootData() : bFirstPerson(false) {}

BGSBehaviorRootData::BGSBehaviorRootData(const BGSBehaviorRootData &arCopy) : IdleManagerRootToUse(arCopy.IdleManagerRootToUse),
                                         BehaviorRootFilename(arCopy.BehaviorRootFilename), Identifier(arCopy.Identifier),
                                         bFirstPerson(arCopy.bFirstPerson) {}

BGSBehaviorRootData::BGSBehaviorRootData(const BSFixedString &arIdleManagerRootToUse, const BSFixedString &arBehaviorRootFilename,
                                         const SubgraphIdentifier &arIdentifier, bool abFirstC) :
                                         IdleManagerRootToUse(arIdleManagerRootToUse), BehaviorRootFilename(arBehaviorRootFilename),
                                         Identifier(arIdentifier), bFirstPerson(abFirstC) {}

bool BGSBehaviorRootData::operator==(const BGSBehaviorRootData &arQueryEqual) const {
    return Identifier == arQueryEqual.Identifier;
}

SaveBipedObjectsFunctor::SaveBipedObjectsFunctor(AnimationStreamSaveGame &arSaveGameStream) : rSaveGameStream(arSaveGameStream) {}

namespace {

LoadBipedObjectsFunctor::LoadBipedObjectsFunctor(AnimationStreamLoadGame &arLoadGameStream) : rLoadGameStream(arLoadGameStream) {}

}  // namespace
