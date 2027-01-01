#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsttuple.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/bspointerhandle.h"
#include "game/interface/menus/consolelog.h"
#include "game/misc/calendar.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/extradata/extradatalist.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsdynamicpersistencemanager.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/world/bgsencounterzone.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/bgslocation.local.h"
#include "shared/tesforms/world/bgslocationreftype.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace LocationCleared { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace LocationLinked { namespace { BSTEventSource<Event> &QEventSource(); } }
#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\World\\BGSLocation.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;
extern BGSDefaultObject BossLocRefTypeList;
extern BGSSaveLoadGame *pSaveLoadGame;
namespace  {
extern BSReadWriteLock MetaMapLock;
}

namespace LocationCleared {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

void Notify() {
    BSTEventSource<Event> &kEventSource = QEventSource();
    Event kEvent;
    kEventSource.Notify(kEvent);
}

}  // namespace LocationCleared

namespace LocationLinked {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace LocationLinked

void BGSLocation::InitializeData() {
    pParentLoc = 0;
    pMusicType = 0;
    pZone = 0;
    pUnreportedCrimeFaction = 0;
    hWorldLocMarker = BSUntypedPointerHandle<21, 5>::hNull;
    hHorseLocMarker = BSUntypedPointerHandle<21, 5>::hNull;
    fWorldLocRadius = 0.0f;
    fActorFadeMult = 1.0f;
    bCleared = false;
    bEverCleared = false;
    uiLastChecked = 0;
}

bool BGSLocation::LoadPartial(TESFile *apFile) {
    unsigned int uiFormFlags = GetFormFlags();
    bool bLoad = Load(apFile);
    SetFormFlagsExact(uiFormFlags);
    return bLoad;
}

void QueuedPromoteLocationReferencesTask::Run() {
    AutoMemContext tempMemContext(MC_GAME_REF, true, BS_FILE, 1034);

    pLocation->LoadPersistentRefChunk(RefDataArray);
    QueuedPromoteReferencesTask::Run();

    pLocation->ForEachNewUnloadedRefID([this](unsigned int auiRefID) -> BSContainer::ForEachResult {
        TESForm *pform = TESForm::GetFormByNumericID(auiRefID);
        if (!pform) {
            pSaveLoadGame->LoadCreatedReference(auiRefID);
            pform = TESForm::GetFormByNumericID(auiRefID);
        }
        if (pform && pform->IsReference())
            BGSDynamicPersistenceManager::QInstance().PromoteReference(static_cast<TESObjectREFR *>(pform), pLocation);
        return BSContainer::Continue;
    });
}

void QueuedPromoteLocationReferencesTask::Finish() {
    QueuedPromoteReferencesTask::Finish();
    pLocation->FinishLoadingLocation();
}

void BGSLocation::LoadLocation() {
    AutoMemContext memContext(MC_GAME_WORLD, true, BS_FILE, 1085);
    BSAutoLock<BSSpinLock> autoLock(LocLoadedLock);
    ++iLoadedCount;
    if (iLoadedCount == 1)
        HandleLocationLoad();
    if (pParentLoc)
        pParentLoc->LoadLocation();
}

bool BGSLocation::HasRefType(BGSLocationRefType *apType, unsigned int *apOutCount) const {
    bool bfound = false;
    if (apOutCount)
        *apOutCount = 0;

    ForEachSpecialRef([&](const SpecialRefData &arData) -> BSContainer::ForEachResult {
        if (arData.pType == apType) {
            if (!TESQuest::IsFormReserved(arData.RefData.iRefID) && !IsRefDisabled(arData.RefData.iRefID) &&
                !IsRefDead(arData.RefData.iRefID))
                bfound = true;
            if (apOutCount)
                ++*apOutCount;
        }
        return bfound && !apOutCount ? BSContainer::Stop : BSContainer::Continue;
    });
    return bfound;
}

bool BGSLocation::IsRefAtLocation(const TESObjectREFR *apRef, bool abEditorLoc) const {
    bool bfound = false;
    if (apRef) {
        BGSLocation *ploc = abEditorLoc ? const_cast<TESObjectREFR *>(apRef)->GetEditorLocation() : const_cast<TESObjectREFR *>(apRef)->GetCurrentLocation();
        while (ploc && !bfound) {
            if (ploc == this)
                bfound = true;
            else
                ploc = ploc->QParentLoc();
        }
    }
    return bfound;
}

RefTypeFlagCheckCounter::RefTypeFlagCheckCounter(BGSLocation *apLoc, BGSListForm *apTypeList, BGSLocationRefType *apType,
                                                 SpecialRefMetaData::FLAG aeFlag, bool abValue, bool abIgnoreDisabled) : pOwnerLoc(apLoc),
                                                 pSearchList(apTypeList), pSearchType(apType), eSearchFlag(aeFlag), bSearchValue(abValue),
                                                 bIgnoreDisabled(abIgnoreDisabled), uiFoundCount(0), uiTotalCount(0) {}

unsigned int RefTypeFlagCheckCounter::QFoundCount() {
    return uiFoundCount;
}

unsigned int RefTypeFlagCheckCounter::QTotalCount() {
    return uiTotalCount;
}

void BGSLocation::OutputSpecialRefData() const {
    ForEachSpecialRef([](const SpecialRefData &arData) -> BSContainer::ForEachResult {
        BSString status(" ");
        if (IsRefDisabled(arData.RefData.iRefID))
            status += "Disabled  ";

        SpecialRefMetaData metadata;
        if (GetRefMetaData(arData.RefData.iRefID, metadata)) {
            if (metadata.GetFlag(SpecialRefMetaData::DEAD)) {
                status += "Dead";
                if (metadata.uiLastSeenTime == 0xFFFFFFFF)
                    status += "[NR]  ";
                else if (TESObjectCELL::CheckShouldReset(Calendar::QInstance().GetHoursPassed(), metadata.uiLastSeenTime, true))
                    status += "[R]  ";
                else
                    status += "  ";
            }
            if (metadata.GetFlag(SpecialRefMetaData::DESTROYED))
                status += "Destroyed  ";
        }

        BGSListForm *pbossList = BossLocRefTypeList.QFormT<BGSListForm>();
        const char *pboss = pbossList && pbossList->GetItemIndex(arData.pType) >= 0 ? "[B]" : "";
        ConsoleLog::QInstance().PrintLine("%s%s:  (%08X) %s", arData.pType->GetFormEditorID(), pboss, arData.RefData.iRefID,
                                          status.QString());
        return BSContainer::Continue;
    });
}

void BGSLocation::Reset() {
    TESDataHandler::QInstance().ForEachFormOfType(ECZN_ID, [this](TESForm *apForm) -> BSContainer::ForEachResult {
        BGSEncounterZone *pzone = static_cast<BGSEncounterZone *>(apForm);
        if (pzone->QLocation() == this)
            pzone->SetDetachTime(0xFFFFFFFF);
        return BSContainer::Continue;
    });

    TESDataHandler::QInstance().ForEachInteriorCell([this](TESObjectCELL *apCell) -> BSContainer::ForEachResult {
        if (apCell->GetLocation() == this)
            apCell->SetDetachTime(0xFFFFFFFF, false);
        return BSContainer::Continue;
    }, nullptr);
}

KeywordDataFinder::KeywordDataFinder(BGSKeyword *apKeyword) : pKeyword(apKeyword), pFoundData(0) {}

BSContainer::ForEachResult KeywordDataFinder::operator()(const BGSLocation::KEYWORD_DATA &aData) {
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    if (aData.pKeyword == pKeyword) {
        pFoundData = const_cast<BGSLocation::KEYWORD_DATA *>(&aData);
        eresult = BSContainer::Stop;
    }
    return eresult;
}

BGSLocation::KEYWORD_DATA *KeywordDataFinder::QFoundData() {
    return pFoundData;
}

void BGSLocation::ClearCreatedRef(TESObjectREFR &arRef) {
    if (arRef.IsCreated()) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(MetaMapLock);
        MetaDataMap.Remove(arRef.GetFormID());

        BGSLocation *plocation = arRef.QExtra().GetLocation();
        if (plocation) {
            plocation->NewSpecialRefsA.ConditionalRemove([&arRef](const BSTTuple<BGSLocationRefType *, unsigned int> &rdata, bool &abRemove) -> BSContainer::ForEachResult {
                abRemove = rdata.Second == arRef.GetFormID();
                return BSContainer::Continue;
            }, true);
        }
    }
}

TESFaction *BGSLocation::GetUnreportedCrimeFactionForRef(TESObjectREFR *apRef) {
    TESFaction *pretfac = 0;
    if (apRef) {
        BGSLocation *ploc = apRef->GetCurrentLocation();
        while (ploc && !pretfac) {
            pretfac = ploc->pUnreportedCrimeFaction;
            ploc = ploc->QParentLoc();
        }
    }
    return pretfac;
}

namespace {

void MakeLocPair(const BGSLocation &arLoc1, const BGSLocation &arLoc2, BSTTuple<unsigned int, unsigned int> &arPair) {
    if (arLoc1.GetFormID() > arLoc2.GetFormID()) {
        arPair.First = arLoc1.GetFormID();
        arPair.Second = arLoc2.GetFormID();
    } else {
        arPair.First = arLoc2.GetFormID();
        arPair.Second = arLoc1.GetFormID();
    }
}

}  // namespace

void BGSLocation::SaveGameStaticData(BGSSaveGameBuffer *apSaveGameBuffer) {
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(MetaMapLock);
        apSaveGameBuffer->SaveVariableSizedValue(MetaDataMap.QSize());
        MetaDataMap.ForEach([&](const unsigned int &uirefID, const SpecialRefMetaData &metadata) -> BSContainer::ForEachResult { apSaveGameBuffer->SaveFormID(uirefID, 0); apSaveGameBuffer->SaveDataEndian(&metadata, sizeof(metadata), 1, 0); return BSContainer::Continue; });
    }

    apSaveGameBuffer->SaveVariableSizedValue(LocLinkMap.QSize());
    for (BSTHashMap<unsigned int, BSTArray<BSTTuple<unsigned int, unsigned int> > *>::ConstIterator it = LocLinkMap.Begin(); it != LocLinkMap.End(); ++it) {
        unsigned int uilocID;
        BSTArray<BSTTuple<unsigned int, unsigned int> > *pcurrdata = nullptr;
        LocLinkMap.GetAt(it, uilocID, pcurrdata);
        if (pcurrdata && !pcurrdata->QEmpty()) {
            apSaveGameBuffer->SaveFormID(uilocID, 0);
            unsigned int saveGameArrayCount = pcurrdata->QSize();
            apSaveGameBuffer->SaveVariableSizedValue(saveGameArrayCount);
            for (unsigned int arrayLoop = 0; arrayLoop < saveGameArrayCount; ++arrayLoop) {
                const BSTTuple<unsigned int, unsigned int> &rlink = (*pcurrdata)[arrayLoop];
                apSaveGameBuffer->SaveFormID(rlink.First, 0);
                apSaveGameBuffer->SaveFormID(rlink.Second, 0);
            }
        }
    }
}

void BGSLocation::RevertStaticData(BGSLoadGameBuffer *apLoadGameBuffer) {
    KillSDM();
}

void BGSLocation::AddNewSpecialRef(TESObjectREFR *apRef, BGSLocationRefType *apLRT) {
    if (apRef && apRef->IsCreated()) {
        BGSLocation *poldLoc = apRef->QExtra().GetLocation();
        if (poldLoc && apRef->GetFirstLocationRefType()) {
            bool bremoved = false;
            poldLoc->NewSpecialRefsA.ConditionalRemove([apRef, &bremoved](const BSTTuple<BGSLocationRefType *, unsigned int> &rdata, bool &abRemove) -> BSContainer::ForEachResult {
                if (rdata.Second == apRef->GetFormID()) {
                    bremoved = true;
                    abRemove = true;
                    return BSContainer::Stop;
                }
                return BSContainer::Continue;
            }, true);
            if (bremoved && (poldLoc != this || !apLRT))
                poldLoc->AddChange(CHANGE_LOCATION_SPECREFS);
        }

        if (apLRT) {
            BSTTuple<BGSLocationRefType *, unsigned int> newdata(apLRT, apRef->GetFormID());
            AddUnique(NewSpecialRefsA, newdata);
            AddChange(CHANGE_LOCATION_SPECREFS);
            apRef->QExtra().AddLocationRefType(apLRT);
            apRef->QExtra().SetLocation(this);
            apRef->AddChange(CHANGE_REFR_EXTRA_CREATED_ONLY);
        }
    }
}

void BGSLocation::RemoveNewRefFromInvalidLocations(TESObjectREFR &arRef) {
    if (arRef.IsCreated()) {
        BGSLocation *pvalidloc = arRef.QExtra().GetLocation();
        TESDataHandler::QInstance().ForEachFormOfTypeT<BGSLocation>([&](BGSLocation *apLoc) -> BSContainer::ForEachResult {
            if (apLoc != pvalidloc) {
                apLoc->NewSpecialRefsA.ConditionalRemove([&](const BSTTuple<BGSLocationRefType *, unsigned int> &rdata, bool &abRemove) -> BSContainer::ForEachResult {
                    if (rdata.Second == arRef.GetFormID())
                        abRemove = true;
                    return BSContainer::Continue;
                });

                unsigned int uiindex = Find(apLoc->NewUnloadedRefsA, arRef.GetFormID());
                if (uiindex != 0xFFFFFFFF) {
                    apLoc->NewUnloadedRefsA.Remove(uiindex, 1);
                    if (apLoc->QLoaded())
                        BGSDynamicPersistenceManager::QInstance().DemoteReference(&arRef, apLoc, false);
                }
            }
            return BSContainer::Continue;
        });
    }
}
