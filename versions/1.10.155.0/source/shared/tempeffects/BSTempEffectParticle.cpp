#include <intrin.h>
#include "bsmain/bsmodeldb.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsshader/visibility/bsprecomputedvisibility.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tempeffects/bstempeffectparticle.h"
#include "shared/tempeffects/bstempeffectparticle.local.h"
#include "shared/tesforms/gameplay/bgsimpactdata.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace { void CloneFromModelHandle(NiPointer<NiAVObject> &, const BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > &, unsigned int); }

const NiRTTI BSTempEffectParticle::ms_RTTI("BSTempEffectParticle", &BSTempEffect::ms_RTTI);

BGSParticleObjectCloneTask::~BGSParticleObjectCloneTask() {}

bool BGSParticleObjectCloneTask::Process() {
    CloneFromModelHandle(spClone, ModelHandle, uiFlags);
    return false;
}

void BGSParticleObjectCloneTask::Run() {}

void BGSParticleObjectCloneTask::Finish() {}

const NiPointer<NiAVObject> &BGSParticleObjectCloneTask::QClone() const {
    return spClone;
}

bool BGSParticleObjectCloneTask::QAddedToBackgroundProcess() const {
    return uiAdded != 0;
}

void BGSParticleObjectCloneTask::MarkAsAddedToBackgroundProcess() {
    uiAdded = 1;
}

void BSTempEffectParticle::Detach() {
    if (spParticleObject) {
        BSPrecomputedVisibility::MultiCellVisibilityData::QInstance().UnregisterDynamicObject(spParticleObject);
        if (spParticleObject->GetParent())
            spParticleObject->GetParent()->DetachChild(spParticleObject);
        NiNode *pNode = spParticleObject->IsNode();
        if (pNode)
            TESObjectREFR::RemoveMasterParticleAddonNodes(pNode);
    }
}

BSTempEffectParticle::~BSTempEffectParticle() {
    StopSounds();
    if (spParticleObject) {
        BSPrecomputedVisibility::MultiCellVisibilityData::QInstance().UnregisterDynamicObject(spParticleObject);
        NiAVObject *ptmp = spParticleObject;
        NiNode *parent = ptmp->GetParent();
        if (parent)
            parent->DetachChild(ptmp);
        NiNode *node = spParticleObject->IsNode();
        if (node)
            TESObjectREFR::RemoveMasterParticleAddonNodes(node);
    }
    NiAVObject *old = spParticleObject;
    if (old)
        spParticleObject = 0;
}

float BSTempEffectParticle::GetControllerLifetime(NiAVObject *apAVObject) {
    float freturn = -1.0f;
    for (NiTimeController *ptimecontroller = apAVObject->GetControllers(); ptimecontroller; ptimecontroller = ptimecontroller->GetNext()) {
        float fControllerLifetime = ptimecontroller->GetEndKeyTime() - ptimecontroller->GetBeginKeyTime();
        if (freturn <= fControllerLifetime)
            freturn = fControllerLifetime;
    }
    NiNode *apnode = apAVObject->IsNode();
    if (apnode) {
        unsigned int uichild = apnode->GetArrayCount();
        for (unsigned int i = 0; i < uichild; ++i) {
            NiAVObject *pchild = apnode->GetAt(i);
            if (pchild) {
                float fChildLifetime = GetControllerLifetime(pchild);
                if (freturn <= fChildLifetime)
                    freturn = fChildLifetime;
            }
        }
    }
    return freturn;
}

void BSTempEffectParticle::StopSounds() {
    if (Sound1.IsValid()) {
        Sound1.Stop();
        if (Sound1.IsValid())
            Sound1.Release(true);
    }
    if (Sound2.IsValid()) {
        Sound2.Stop();
        if (Sound2.IsValid())
            Sound2.Release(true);
    }
}

void BSTempEffectParticle::SetDecalImpactData(BGSImpactData *apObject) {
    pDecalImpactData = apObject;
    StartSounds();
}
