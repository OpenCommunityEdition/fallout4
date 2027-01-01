#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoremath.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsthashmap.h"
#include "bscore/memorymanager.h"
#include "bsmain/bsmasterparticlesystem.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsparticlesystemmanager.h"
#include "bsmain/bsvaluenode.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/bgsaddonnode.h"
#include "shared/tesforms/objects/bgsaddonnode.local.h"

namespace BSModelDB { BSResource::ErrorCode Request(const char *apNameText, BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > &arResult, const BSModelDB::DBTraits::ArgsType &arArgs, unsigned int auiPriority); }
namespace { void KillAddonLoopingSound(BGSAddonNodeSoundHandleExtra &); }
namespace { void InitAddonLoopingSound(BGSAddonNodeSoundHandleExtra &, NiAVObject &, const BGSSoundDescriptorForm &); }
namespace  {
extern BSSpinLock AddonLoopLock;
}
namespace  {
extern BSTHashMap<BGSAddonNodeSoundHandleExtra *, BSTSmartPointer<AddonLoopingSoundEntry> > AddonLoopingSoundMap;
}
namespace  {
void PlayAddonLoopingSound(BSSoundHandle &arOutHandle, const BGSSoundDescriptorForm &arSound, float aCurrDist, NiAVObject &arRoot);
}

BGSAddonNode::~BGSAddonNode() {
    if (&TESDataHandler::QInstance())
        TESDataHandler::QInstance().RemoveAddonNode(this);
}

void BGSAddonNode::InitializeData() {
    pSound = 0;
    pLight = 0;
    Data = ADDON_DATA();
}

void BGSAddonNode::AddMasterParticleSystemToManager(BSValueNode *apValueNode) {
    BSAutoLock<BSNonReentrantSpinLock> lock(MasterParticleLock);
    BSMasterParticleSystem *pretMPS = BSParticleSystemManager::GetMasterParticleSystemManager()->GetMasterParticleSystem(iIndex);
    if (pretMPS) {
        if (apValueNode)
            apValueNode->ReserveAssociatedObject(pretMPS);
    } else {
        BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits,
            BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > handle(0);
        BSModelDB::DBTraits::ArgsType kArgsType;
        BSModelDB::Request(GetModel(), handle, kArgsType, 1);
        BSParticleSystemManager::GetMasterParticleSystemManager()->QueueMPS(handle, (Data.cFlags & 2) != 0, iIndex,
            Data.usMasterParticleCap, apValueNode);
    }
}

namespace {

MPSNodeFindFunc::MPSNodeFindFunc(unsigned int auiSearchIndex) : pFound(0), uiSearchIndex(auiSearchIndex) {}

BSContainer::ForEachResult MPSNodeFindFunc::operator()(TESForm *apForm) {
    if (apForm) {
        BGSAddonNode *paddonNode = static_cast<BGSAddonNode *>(apForm);
        if (paddonNode->GetIndex() == uiSearchIndex) {
            pFound = paddonNode;
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}

BGSAddonNode *MPSNodeFindFunc::QFound() const {
    return pFound;
}

}  // namespace

BGSAddonNode *BGSAddonNode::GetAddOnNodeByMPSIndex(unsigned int auiMPSIndex) {
    MPSNodeFindFunc finder(auiMPSIndex);
    TESDataHandler::QInstance().ForEachFormOfType(ADDN_ID, finder);
    return finder.QFound();
}

namespace {

AddonLoopingSoundEntry::AddonLoopingSoundEntry(BGSAddonNodeSoundHandleExtra &arOwningExtra, NiAVObject &arRoot,
                                               const BGSSoundDescriptorForm *apSound, float aMaxDistSq, bool aActive) : spRoot(&arRoot),
                                               pOwningExtra(&arOwningExtra), pSound(apSound), MaxDistSq(aMaxDistSq), Active(aActive) {}

BSSpinLock AddonLoopLock;

void PlayAddonLoopingSound(BSSoundHandle &arOutHandle, const BGSSoundDescriptorForm &arSound, float aCurrDist, NiAVObject &arRoot) {
    BSAudioManager::QInstance().GetSoundHandle(arOutHandle, arSound, aCurrDist, 16, 0);
    arOutHandle.SetObjectToFollow(&arRoot);
    arOutHandle.Play();
}

void InitAddonLoopingSound(BGSAddonNodeSoundHandleExtra &arNodeExtra, NiAVObject &arRoot, const BGSSoundDescriptorForm &arSound) {
    const float maxDist = arSound.GetMaxAudibleDistance() * 1.1f;
    const float maxDistSq = maxDist * maxDist;
    BSAutoLock<BSSpinLock> lock(AddonLoopLock);
    if (!AddonLoopingSoundMap.QContainsKey(&arNodeExtra) && maxDist > 0.0f) {
        const float refDistSq = BSAudioManager::QInstance().GetListenerDistanceSq(arRoot.GetWorldTranslate());
        const bool inRange = refDistSq <= maxDistSq;
        if (arSound.GetIsLoop()) {
            BSTSmartPointer<AddonLoopingSoundEntry> newEntry(
                new AddonLoopingSoundEntry(arNodeExtra, arRoot, &arSound, maxDistSq, inRange));
            AddonLoopingSoundMap.SetAt(&arNodeExtra, newEntry);
        }
        if (inRange)
            PlayAddonLoopingSound(arNodeExtra.SoundHandle, arSound, BSSqrt(refDistSq), arRoot);
    }
}

}  // namespace

void BGSAddonNodeSoundHandleExtra::RevertLoopingSounds() {
    BSAutoLock<BSSpinLock> lock(AddonLoopLock);
    AddonLoopingSoundMap.ForEach(
        [](BGSAddonNodeSoundHandleExtra *, const BSTSmartPointer<AddonLoopingSoundEntry> &arEntry) -> BSContainer::ForEachResult {
            arEntry->Active = false;
            return BSContainer::Continue;
        });
}

BGSAddonNodeSoundHandleExtra::BGSAddonNodeSoundHandleExtra(NiAVObject &arRoot, const BGSSoundDescriptorForm &arSound) : NiExtraData(*pTag) {
    InitAddonLoopingSound(*this, arRoot, arSound);
}

BGSAddonNodeSoundHandleExtra::~BGSAddonNodeSoundHandleExtra() {
    KillAddonLoopingSound(*this);
}

void BGSAddonNodeSoundHandleExtra::KillSDM() {
    BSFixedString *pTag2 = pTag;
    delete pTag2;
    pTag = 0;
}
