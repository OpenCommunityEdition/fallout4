#include <intrin.h>
#include "bsanimation/bsanimationgraphevent.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bscore/bstevent.h"
#include "bsmain/bsattachtechniques.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/magic/modelreferenceeffect.h"
#include "game/magic/referenceeffect.h"
#include "game/magic/referenceeffectcontrollers.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/misc/bgsattachtechniques.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tesforms/objects/bgsartobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace FixedStrings { extern BSFixedString strEndAnim; }

namespace {

ConcreteTempEffectFactory<ModelReferenceEffect, 9> sDefaultMagicModelEffectFactory;

}  // namespace

const NiRTTI ModelReferenceEffect::ms_RTTI("ModelReferenceEffect", &ReferenceEffect::ms_RTTI);

ModelReferenceEffect::~ModelReferenceEffect() {
    ReferenceEffect::Detach();
}

void ModelReferenceEffect::UpdateParentCell(NiAVObject *apRoot) {
    if ((uiFlags & ATTACHED) == 0)
        ReferenceEffect::UpdateParentCell(apRoot);
}

void ModelReferenceEffect::SwitchFirstThirdPerson() {
    if (IsFlagSet(ATTACHED) && QController()) {
        Actor *ptargetActor = GetTargetActor();
        if (ptargetActor && ptargetActor->QIsPlayer()) {
            NiNode *pfromNode = HitEffectArtData.QRoot();
            DetachHitEffectArt();
            NiNode *ptoNode = ptargetActor->GetCurrent3D()->IsNode();
            HitEffectArtData.SetRoot(ptoNode);
            AttachHitEffectArt();
            QController()->SwitchAttachedRoot(pfromNode, ptoNode);
        }
    }
}

NiAVObject *ModelReferenceEffect::GetAttachRoot() {
    if (!HitEffectArtData.QAttaching())
        return ReferenceEffect::GetAttachRoot();
    return HitEffectArtData.QAttaching();
}

void ModelReferenceEffect::DetachHitEffectArt() {
    BGSAttachTechniques::DetachItem(HitEffectArtData);
    HitEffectArtData.Clear();
    Actor *pTargetActor = GetTargetActor();
    if (pTargetActor)
        pTargetActor->CollectPickNodes();
}

void ModelReferenceEffect::PostChangeAnimationManager(const BSTSmartPointer<BSAnimationGraphManager> &arspNewAnimGraphMgr,
    const BSTSmartPointer<BSAnimationGraphManager> &arspOldAnimGraphMgr) {
    BSTSmartPointer<BSAnimationGraphManager> spactorGraphManager;
    Actor *ptargetActor = GetTargetActor();
    if (ptargetActor && ptargetActor->GetAnimationGraphManager(spactorGraphManager)) {
        if (arspNewAnimGraphMgr.GetPtr())
            spactorGraphManager->AddDependentManager(arspNewAnimGraphMgr, true);
        if (arspOldAnimGraphMgr.GetPtr())
            spactorGraphManager->RemoveDependentManager(arspOldAnimGraphMgr);
    }
}

BSEventNotifyControl ModelReferenceEffect::ProcessEvent(const BSAnimationGraphEvent &arAnimationGraphEvent,
                                                        BSTEventSource<BSAnimationGraphEvent> *apTEventSource) {
    if (pController)
        pController->HandleEvent(arAnimationGraphEvent.TagC);
    if (arAnimationGraphEvent.TagC == FixedStrings::strEndAnim)
        uiFlags |= DONE;
    return Continue;
}

bool ModelReferenceEffect::GetAttached() const {
    return (uiFlags & ATTACHED) != 0;
}

void ModelReferenceEffect::FinishArtReady() {
    if (AttachHitEffectArt())
        uiFlags |= ATTACHED;
    else
        uiFlags &= ~ATTACHED;
    if ((uiFlags & ATTACHED) == 0)
        UpdatePosition();
    RestoreLoadedAnimationData();
    ClearAnimationLoadingTask();
    uiFlags |= ART_READY;
}

NiAVObject *ModelReferenceEffect::Get3D() const {
    return spArtObject3D;
}
