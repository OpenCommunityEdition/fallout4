#include "bsanimation/bsanimationgraphevent.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bsanimationupdatedata.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstevent.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/animation/animationstreamsaveloadgame.h"
#include "shared/animation/bgsbehaviorrootdata.h"
#include "shared/extradata/extradatalist.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_animation.local.h"

SettingT<INISettingCollection> bFileControllerOnRoot("bFileControllerOnRoot:TestAllCells", true);

void TESObjectREFR::OnHeadInitialized() {}

bool TESObjectREFR::SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager,
                                                 BSTSmartPointerIntrusiveRefCount> &arspAnimGraphMgr) {
    if (!arspAnimGraphMgr) {
        spExtraList->RemoveExtra(16);
        return true;
    }
    return spExtraList->SetAnimationGraphManager(arspAnimGraphMgr) != 0;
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
