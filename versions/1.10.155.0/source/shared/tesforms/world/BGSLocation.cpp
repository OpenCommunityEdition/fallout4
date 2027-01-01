#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bsttuple.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/bspointerhandle.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsdynamicpersistencemanager.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/bgslocation.local.h"
#include "shared/tesforms/world/bgslocationreftype.h"

namespace LocationCleared { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace LocationLinked { namespace { BSTEventSource<Event> &QEventSource(); } }
extern __declspec(thread) MEM_CONTEXT etMemContextS;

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

void QueuedPromoteLocationReferencesTask::Finish() {
    QueuedPromoteReferencesTask::Finish();
    pLocation->FinishLoadingLocation();
}

void BGSLocation::LoadLocation() {
    AutoMemContext memContext(MC_GAME_WORLD, true, __FILE__, __LINE__);
    BSAutoLock<BSSpinLock> autoLock(LocLoadedLock);
    ++iLoadedCount;
    if (iLoadedCount == 1)
        HandleLocationLoad();
    if (pParentLoc)
        pParentLoc->LoadLocation();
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

KeywordDataFinder::KeywordDataFinder(BGSKeyword *apKeyword) : pKeyword(apKeyword), pFoundData(0) {}

BGSLocation::KEYWORD_DATA *KeywordDataFinder::QFoundData() {
    return pFoundData;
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

void BGSLocation::RevertStaticData(BGSLoadGameBuffer *apLoadGameBuffer) {
    KillSDM();
}
