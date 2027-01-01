#include <float.h>
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/processlists.h"
#include "game/magic/referenceeffect.h"
#include "game/magic/referenceeffectcontrollers.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/handlemanager.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tesforms/world/tesobjectrefr.h"

const NiRTTI ReferenceEffect::ms_RTTI("ReferenceEffect", &BSTempEffect::ms_RTTI);

namespace {

ConcreteTempEffectFactory<ReferenceEffect, 8> sDefaultMagicEffectFactory;

}  // namespace

void ReferenceEffect::ClearController() {
    if (pController) {
        pController->RemoveHitEffect(this);
        if (bOwnController && pController)
            delete pController;
    }
    pController = 0;
}

ReferenceEffect::ReferenceEffect() : BSTempEffect(0, 0.0f), pController(0), bFinished(false), bOwnController(false) {
    fLifetime = FLT_MAX;
}

ReferenceEffect::~ReferenceEffect() {
    hTarget = BSUntypedPointerHandle<21, 5>::hNull;
    hAimAtTarget = BSUntypedPointerHandle<21, 5>::hNull;
    if (pController) {
        pController->RemoveHitEffect(this);
        if (bOwnController && pController)
            delete pController;
    }
    pController = 0;
}

void ReferenceEffect::DetachImpl() {}

void ReferenceEffect::Suspend() {}

void ReferenceEffect::Resume() {}

void ReferenceEffect::Update3D() {}

bool ReferenceEffect::CheckAge() const {
    return bFinished || (fLifetime >= 0.0f && fLifetime < fAge);
}

void ReferenceEffect::ClearTarget() {
    hTarget = BSUntypedPointerHandle<21, 5>::hNull;
}

Actor *ReferenceEffect::GetTargetActor() {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarget(hTarget);
    TESObjectREFR *target = sptarget;
    return static_cast<Actor *>(target ? target->GetFormTypeAsChar() == ACHR_ID ? target : 0 : 0);
}

bool ReferenceEffect::GetAttached() const {
    return true;
}

void ReferenceEffect::InitializeTransientHitEffect(ReferenceEffect *apEffect, float afTime, bool abInterfaceEffect) {
    apEffect->fLifetime = afTime;
    apEffect->bOwnController = true;
    apEffect->SetInterfaceEffect(abInterfaceEffect);
    if (apEffect->Init())
        ProcessLists::QInstance().AddTempEffect(apEffect);
    else
        delete apEffect;
}

bool ReferenceEffect::InitializeBipedAnimHitEffect(ReferenceEffect *apEffect) {
    apEffect->fLifetime = -1.0f;
    apEffect->bOwnController = true;
    if (apEffect->Init()) {
        ProcessLists::QInstance().AddTempEffect(apEffect);
        return true;
    }
    return false;
}

void ReferenceEffect::HandleDeferredDeleteImpl() {
    if (pController)
        pController->RemoveHitEffect(this);
}
