#include "bsanimation/bsanimationgraphevent.h"
#include "bscore/bstevent.h"
#include "bsmain/bsattachtechniques.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/magic/modelreferenceeffect.h"
#include "game/magic/referenceeffect.h"
#include "game/magic/referenceeffectcontrollers.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "shared/misc/bgsattachtechniques.h"
#include "shared/tesforms/objects/bgsartobject.h"

namespace FixedStrings { extern BSFixedString strEndAnim; }

ModelReferenceEffect::~ModelReferenceEffect() {
    ReferenceEffect::Detach();
}

void ModelReferenceEffect::UpdateParentCell(NiAVObject *apRoot) {
    if ((uiFlags & ATTACHED) == 0)
        ReferenceEffect::UpdateParentCell(apRoot);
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
