#include "bscore/bsscraparray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "bscore/bsttuple.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "shared/audio/bgsaudio.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/gameplay/bgssoundkeywordmapping.h"

extern SettingT<INISettingCollection> fDefaultVATSDescriptorThreshold;

SettingT<INISettingCollection> fDefaultVATSDescriptorThreshold("fDefaultVATSDescriptorThreshold:Audio", 0.3f);

BGSSoundKeywordMapping::~BGSSoundKeywordMapping() {}

void BGSSoundKeywordMapping::InitializeData() {
    pDescriptor = 0;
    pExteriorTail = 0;
    pVATSDescriptor = 0;
    fVATSDescThreshold = fDefaultVATSDescriptorThreshold.Float();
}

BGSSoundKeywordMapping::ReverbMapTESFileHelper::ReverbMapTESFileHelper(unsigned int auiReverbClass, BGSSoundDescriptorForm *apDescriptor) :
                                                                       uiReverbClass(auiReverbClass) {
    if (apDescriptor)
        uiDescriptorFormID = apDescriptor->GetFormID();
    else
        uiDescriptorFormID = 0;
}

void BGSSoundKeywordMapping::InitItemImpl() {
    if (!GetInitialized()) {
        unsigned int uitempID;
        if (!InitItemTT<BGSSoundDescriptorForm, BGSAudio::SoundResolver>(pDescriptor, uitempID, this))
            BSWARNING(WARN_MASTERFILE, "Unable to find primary sound (%08X) for Keyword Sound Mapping %s (%08X).", uitempID, GetFormEditorID(), GetFormID());
        if (!InitItemTT<BGSSoundDescriptorForm, BGSAudio::SoundResolver>(pExteriorTail, uitempID, this))
            BSWARNING(WARN_MASTERFILE, "Unable to find exterior tail sound (%08X) for Keyword Sound Mapping %s (%08X).", uitempID, GetFormEditorID(), GetFormID());
        if (!InitItemTT<BGSSoundDescriptorForm, BGSAudio::SoundResolver>(pVATSDescriptor, uitempID, this))
            BSWARNING(WARN_MASTERFILE, "Unable to find VATS sound (%08X) for Keyword Sound Mapping %s (%08X).", uitempID, GetFormEditorID(), GetFormID());

        // The set and the map hold form IDs until here.
        BSTSet<BGSKeyword *> initializedSet(KeywordSet.QSize());
        KeywordSet.ForEach([&](BGSKeyword *apKeyword) -> BSContainer::ForEachResult {
            unsigned int uitempID;
            if (InitItemT(apKeyword, uitempID, this))
                initializedSet.AddElement(apKeyword);
            return BSContainer::Continue;
        });
        initializedSet.Swap(KeywordSet);

        BSTHashMap<unsigned int, BGSSoundDescriptorForm *> initMap(ReverbDescMap.QSize());
        ReverbDescMap.ForEach([&](unsigned int auiKey, BGSSoundDescriptorForm *apDescriptor) -> BSContainer::ForEachResult {
            if (InitItemTT<BGSSoundDescriptorForm, BGSAudio::SoundResolver>(apDescriptor, uitempID, this))
                initMap.SetAt(auiKey, apDescriptor);
            return BSContainer::Continue;
        });
        initMap.Swap(ReverbDescMap);

        SetInitialized(true);
    }
}

void BGSSoundKeywordMapping::GetSortedKeywordArray(BSScrapArray<const BGSKeyword *> &arOutputArray) const {
    arOutputArray.Clear(true);
    arOutputArray.SetAllocSize(KeywordSet.QSize());

    BSScrapArray<BSTTuple<unsigned int, const BGSKeyword *> > rankedKeywordA(KeywordSet.QSize());
    KeywordSet.ForEach([&](const BGSKeyword *apKeyword) -> BSContainer::ForEachResult {
        unsigned int uipriority = BGSAudio::GetSoundKeywordPriority(*apKeyword);
        rankedKeywordA.Add(uipriority, apKeyword); return BSContainer::Continue;
    });

    QuickSort(rankedKeywordA, [](const BSTTuple<unsigned int, const BGSKeyword *> &arLHS, const BSTTuple<unsigned int, const BGSKeyword *> &arRHS) -> int {
        return arRHS.First - arLHS.First;
    });

    rankedKeywordA.ForEach([&](const BSTTuple<unsigned int, const BGSKeyword *> &arRankedKW) -> BSContainer::ForEachResult {
        arOutputArray.Add(arRankedKW.Second);
        return BSContainer::Continue;
    });
}
