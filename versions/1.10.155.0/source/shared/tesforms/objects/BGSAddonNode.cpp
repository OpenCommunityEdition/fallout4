#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/bgsaddonnode.h"
#include "shared/tesforms/objects/bgsaddonnode.local.h"

namespace { void KillAddonLoopingSound(BGSAddonNodeSoundHandleExtra &); }
namespace { void InitAddonLoopingSound(BGSAddonNodeSoundHandleExtra &, NiAVObject &, const BGSSoundDescriptorForm &); }

BGSAddonNode::~BGSAddonNode() {
    if (&TESDataHandler::QInstance())
        TESDataHandler::QInstance().RemoveAddonNode(this);
}

namespace {

MPSNodeFindFunc::MPSNodeFindFunc(unsigned int auiSearchIndex) : pFound(0), uiSearchIndex(auiSearchIndex) {}

BGSAddonNode *MPSNodeFindFunc::QFound() const {
    return pFound;
}

AddonLoopingSoundEntry::AddonLoopingSoundEntry(BGSAddonNodeSoundHandleExtra &arOwningExtra, NiAVObject &arRoot,
                                               const BGSSoundDescriptorForm *apSound, float aMaxDistSq, bool aActive) : spRoot(&arRoot),
                                               pOwningExtra(&arOwningExtra), pSound(apSound), MaxDistSq(aMaxDistSq), Active(aActive) {}

void PlayAddonLoopingSound(BSSoundHandle &arOutHandle, const BGSSoundDescriptorForm &arSound, float aCurrDist, NiAVObject &arRoot) {
    BSAudioManager::QInstance().GetSoundHandle(arOutHandle, arSound, aCurrDist, 16, 0);
    arOutHandle.SetObjectToFollow(&arRoot);
    arOutHandle.Play();
}

}  // namespace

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
