#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bsisounddescriptor.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsutilities.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "shared/misc/bgsanimaudiostatemanager.local.h"
#include "shared/misc/handletypes.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace BGSAudio { BGSSoundDescriptorForm *GetSoundDescriptor(unsigned int auiFormID); }
namespace { void PlayAnimSound(TESObjectREFR &arRef, const BSFixedString &arSoundKey, const BSFixedString &arNodeName, NiAVObject &arToFollow, BGSSoundDescriptorForm &arDescriptor, bool aIsPlayer); }
extern BSFixedString PlayTagC;
extern BSFixedString PlayAtTagC;
extern BSFixedString StopTagC;
extern BSFixedString ReleaseTagC;
extern BSFixedString ReleaseAllTagC;
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > TESObjectREFRPtr;
namespace { extern BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTSmartPointer<RefAnimSounds, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> AnimSoundMap; }
namespace { void UpdateAnimSounds(); }
namespace { extern BSSpinLock AnimSoundLock; }
namespace { void StopAllAnimSounds(); }

namespace {

AnimSoundEntry::AnimSoundEntry(const BGSSoundDescriptorForm *apSound, float aMaxDistSq, const BSFixedString &arNodeName, bool aActive,
                               bool aIsLoop) : NodeName(arNodeName), pSound(apSound), MaxDistSq(aMaxDistSq), Active(aActive),
                               IsLoop(aIsLoop) {}

void UpdateAnimSounds() {
    AnimSoundMap.ConditionalRemove([](BSPointerHandle<TESObjectREFR> ahRef, const BSTSmartPointer<RefAnimSounds> &arspSounds,
                                      bool &arRemoveRef) -> BSContainer::ForEachResult {
        TESObjectREFRPtr spref(ahRef);
        if (spref) {
            arspSounds->ConditionalRemove([&](const BSFixedString &, const BSTSmartPointer<AnimSoundEntry> &arspEntry,
                                              bool &arRemoveEntry) -> BSContainer::ForEachResult {
                if (arspEntry->IsLoop) {
                    bool hasFollowNode = arspEntry->NodeName.QLength() != 0;
                    NiAVObject *pref3D = spref->Get3D();
                    NiAVObject *pnode3D = hasFollowNode ? BSUtilities::GetObjectByName(pref3D, arspEntry->NodeName, true, true) : nullptr;
                    float newDistSq = 0.0f;
                    if (!spref->QIsPlayer())
                        newDistSq = BSAudioManager::QInstance().GetListenerDistanceSq(pnode3D ? pnode3D->GetWorldTranslate() : spref->GetLocationOnReference());

                    if (arspEntry->Active && newDistSq > arspEntry->MaxDistSq) {
                        arspEntry->hSound.Stop();
                        arspEntry->Active = false;
                    } else if (!arspEntry->Active && newDistSq <= arspEntry->MaxDistSq) {
                        NiAVObject *ptoFollow = hasFollowNode ? pnode3D : pref3D;
                        if (ptoFollow) {
                            BSAudioManager::QInstance().GetSoundHandle(arspEntry->hSound, *static_cast<const BSISoundDescriptor *>(arspEntry->pSound), sqrtf(newDistSq), 16, nullptr);
                            arspEntry->hSound.SetObjectToFollow(ptoFollow);
                            arspEntry->hSound.Play();
                        }
                        arspEntry->Active = true;
                    }
                } else if (!arspEntry->hSound.IsValid()) {
                    arRemoveEntry = true;
                }
                return BSContainer::Continue;
            });
        } else {
            arspSounds->StopAllSounds();
            arRemoveRef = true;
        }
        return BSContainer::Continue;
    });
}

void StopAllAnimSounds() {
    BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> lock(AnimSoundLock);
    AnimSoundMap.ClearEach([](BSPointerHandle<TESObjectREFR>, const BSTSmartPointer<RefAnimSounds> &arspSounds) -> BSContainer::ForEachResult {
        arspSounds->StopAllSounds();
        return BSContainer::Continue;
    }, false);
}

}  // namespace

namespace BGSAnimSoundStateManager {

void StartSavedSound(TESObjectREFR &arSourceRef, const BSFixedString &arSoundKey, const BSFixedString &arNodeName,
    unsigned int aDescriptorID) {
    BGSSoundDescriptorForm *psound = BGSAudio::GetSoundDescriptor(aDescriptorID);
    NiAVObject *ptoFollow = arSourceRef.Get3D();
    if (arNodeName.QLength() && ptoFollow)
        ptoFollow = BSUtilities::GetObjectByName(ptoFollow, arNodeName);
    if (psound && ptoFollow)
        PlayAnimSound(arSourceRef, arSoundKey, arNodeName, *ptoFollow, *psound, arSourceRef.QIsPlayer());
}

const BSFixedString &QPlayTag() {
    return PlayTagC;
}

const BSFixedString &QPlayAtTag() {
    return PlayAtTagC;
}

const BSFixedString &QStopTag() {
    return StopTagC;
}

const BSFixedString &QReleaseTag() {
    return ReleaseTagC;
}

const BSFixedString &QReleaseAllTag() {
    return ReleaseAllTagC;
}

}  // namespace BGSAnimSoundStateManager
