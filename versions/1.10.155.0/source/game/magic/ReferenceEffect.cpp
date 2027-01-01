#include <float.h>
#include "bsmain/bspointerhandle.h"
#include "game/ai/processlists.h"
#include "game/magic/referenceeffect.h"
#include "game/magic/referenceeffectcontrollers.h"
#include "shared/tempeffects/bstempeffect.h"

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
