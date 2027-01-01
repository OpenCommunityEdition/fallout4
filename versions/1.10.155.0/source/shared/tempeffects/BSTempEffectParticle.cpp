#include "bsmain/bsmodeldb.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsshader/visibility/bsprecomputedvisibility.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tempeffects/bstempeffectparticle.h"
#include "shared/tempeffects/bstempeffectparticle.local.h"
#include "shared/tesforms/gameplay/bgsimpactdata.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace { void CloneFromModelHandle(NiPointer<NiAVObject> &, const BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > &, unsigned int); }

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
