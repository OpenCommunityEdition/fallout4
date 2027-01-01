#pragma once
#include "bscore/bstscattertable.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsttuple.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"

class BGSEncounterZone;
class BGSKeyword;
class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSLocation;
class BGSLocationRefType;
class BGSMusicType;
class BGSSaveFormBuffer;
class BGSSaveGameBuffer;
class BSTArrayHeapAllocator;
class QueuedPromoteLocationReferencesTask;
class TESFaction;
class TESFile;
class TESNPC;
class TESObjectREFR;
struct OverrideData;
struct SpecialRefData;
struct SpecialRefMetaData;
struct UniqueNPCData;
struct UnloadedRefData;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTTuple;
template <class T> class BSScrapArray;
template <int T, int U> class BSUntypedPointerHandle;
namespace BSStreamer { class ScrapStreamer; }

namespace LocationCleared {

struct Event {
    Event() {}
};

}  // namespace LocationCleared

namespace LocationLinked {

struct Event {
    Event(const BGSLocation *apLocationA, const BGSLocation *apLocationB, const BGSKeyword *apKeyword, bool aLinked)
        : pLocationA(apLocationA), pLocationB(apLocationB), pKeyword(apKeyword), Linked(aLinked) {}
    const BGSLocation *pLocationA;
    const BGSLocation *pLocationB;
    const BGSKeyword *pKeyword;
    bool Linked;
};

}  // namespace LocationLinked

struct UnloadedRefData {
    UnloadedRefData() : uiCellKey(0x7FFF7FFF), iRefID(0), iParentSpaceID(0) {}
    static unsigned int GetSaveSize();
    const UnloadedRefData &operator=(const UnloadedRefData &aC) {
        iRefID = aC.iRefID;
        iParentSpaceID = aC.iParentSpaceID;
        uiCellKey = aC.uiCellKey;
        return *this;
    }
    unsigned int iRefID;
    unsigned int iParentSpaceID;
    unsigned int uiCellKey;
};

struct UniqueNPCData {
    UniqueNPCData();
    void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
    static unsigned int GetSaveSize();
    const UniqueNPCData &operator=(const UniqueNPCData &);
    TESNPC *pNPC;
    unsigned int iRefID;
    BGSLocation *pEditorLoc;
};

struct SpecialRefData {
    SpecialRefData() : pType(0) {}
    void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
    static unsigned int GetSaveSize();
    const SpecialRefData &operator=(const SpecialRefData &);
    BGSLocationRefType *pType;
    UnloadedRefData RefData;
};

struct SpecialRefMetaData {
    enum FLAG {
        DEAD,
        DISABLED,
        DESTROYED,
    };
    bool GetFlag(SpecialRefMetaData::FLAG aeVal) const { return uiFlags & (1 << aeVal); }
    void SetFlag(SpecialRefMetaData::FLAG aeVal, bool abVal) {
        if (abVal)
            uiFlags |= 1 << aeVal;
        else
            uiFlags &= ~(1 << aeVal);
    }
    SpecialRefMetaData() : uiFlags(0), uiLastSeenTime(0) {}
    const SpecialRefMetaData &operator=(const SpecialRefMetaData &aC) {
        uiFlags = aC.uiFlags;
        uiLastSeenTime = aC.uiLastSeenTime;
        return *this;
    }
    unsigned int uiFlags;
    unsigned int uiLastSeenTime;
};

class BGSLocation : public TESForm, public TESFullName, public BGSKeywordForm {
public:
    struct KEYWORD_DATA {
        KEYWORD_DATA() : pKeyword(0), fData(0.0f) {}
        const BGSLocation::KEYWORD_DATA &operator=(const BGSLocation::KEYWORD_DATA &);
        BGSKeyword *pKeyword;
        float fData;
    };
    struct FileEnableParentData {
        FileEnableParentData();
        unsigned int uiRefID;
        unsigned int uiParentID;
        bool bInverse;
    };
    struct EnableParentData {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hParent;
        bool bInverse;
    };
    BGSLocation();
    virtual ~BGSLocation();
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    virtual bool LoadPartial(TESFile *apFile);
    virtual void InitItemImpl();
    virtual bool FindInFileFast(TESFile *apFile);
    BGSLocation *QParentLoc() const { return pParentLoc; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QWorldLocaMarkerRef() const { return hWorldLocMarker; }
    float QWorldLocaMarkerRadius() const { return fWorldLocRadius; }
    float QActorFadeMult() const { return fActorFadeMult; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QHorseLocaMarkerRef() const { return hHorseLocMarker; }
    BGSEncounterZone *GetEncounterZone(bool abCheckParents) const;
    void SetEncounterZone(BGSEncounterZone *apZone) { pZone = apZone; }
    BGSLocation *FindLocationWithKeyword(const BGSKeyword *apKeyword);
    bool QLocationCleared() const { return bCleared; }
    void SetLocationCleared(bool abVal);
    bool QLocationEverCleared() const { return bEverCleared; }
    void Reset();
    static bool IsBoss(const TESObjectREFR &arRef);
    unsigned int GetBossCount() const;
    BGSMusicType *GetMusicType() const;
    void SetMusicType(BGSMusicType *);
    bool LoadPersistentRefChunk(BSTArray<UnloadedRefData, BSTArrayHeapAllocator> &aOutArray);
    void LoadLocation();
    void HandleLocationLoad();
    void UnloadLocation();
    bool QLoaded() const { return iLoadedCount > 0; }
    void FinishLoadingLocation();
    static void FillUnloadedRefDataForRef(TESObjectREFR *apRef, UnloadedRefData &aOutData);
    bool HasRefType(BGSLocationRefType *apType, unsigned int *apOutCount) const;
    bool IsRefAtLocation(const TESObjectREFR *apRef, bool abEditorLoc) const;
    float GetKeywordData(BGSKeyword *apKeyword) const;
    void SetKeywordData(BGSKeyword *apKeyword, float afVal);
    unsigned int GetRefTypeFlagValueCount(BGSLocationRefType *apType, SpecialRefMetaData::FLAG aeFlag, bool abVal, unsigned int *apOutTypeCount, bool abIgnoreDisabled);
    bool CheckLocationCleared(unsigned int auiCurrentTime, bool abForceCheck);
    void OutputSpecialRefData() const;
    void AddSpecialRef(TESObjectREFR *apRef);
    void AddNewUnloadedRef(TESObjectREFR *apRef);
    void AddNewSpecialRef(TESObjectREFR *apRef, BGSLocationRefType *apLRT);
    static void RemoveNewRefFromInvalidLocations(TESObjectREFR &arRef);
    static bool IsRefDisabled(unsigned int auiRefID);
    static bool IsRefDead(unsigned int auiRefID);
    static bool IsRefDestroyed(unsigned int auiRefID);
    static bool GetRefMetaData(unsigned int auiRefID, SpecialRefMetaData &arOutData);
    static void ClearCreatedRef(TESObjectREFR &arRef);
    static void SetRefMetaData(unsigned int auiRefID, const SpecialRefMetaData &arData);
    static void SetRefMetaDataFlag(unsigned int auiRefID, SpecialRefMetaData::FLAG aeFlag, bool abVal);
    static void SetRefMetaDataSeenTime(unsigned int auiRefID, unsigned int auiVal);
    static TESFaction *GetUnreportedCrimeFactionForRef(TESObjectREFR *apRef);
    static void SetPluginLocData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, unsigned int auiLocID);
    static unsigned int GetPluginLocData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    static void AddLocationLink(const BGSLocation &arLoc1, const BGSLocation &arLoc2, const BGSKeyword &arKey);
    static void RemoveLocationLink(const BGSLocation &arLoc1, const BGSLocation &arLoc2, const BGSKeyword &arKey);
    static bool AreLocationsLinked(const BGSLocation &arLoc1, const BGSLocation &arLoc2, const BGSKeyword &arKey);
    static void CollectLinkedLocations(const BGSLocation &arLoc, const BGSKeyword &arKey, BSScrapArray<BGSLocation *> &arOutArray);
    static void GetLinkedLocations(const BGSKeyword &arKey, BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> &arOutArray);
    static void SaveGameStaticData(BGSSaveGameBuffer *apSaveGameBuffer);
    static void LoadGameStaticData(BGSLoadGameBuffer *apLoadGameBuffer);
    static void RevertStaticData(BGSLoadGameBuffer *);
    static void KillSDM();
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
protected:
    static void CollectDisableDataForRef(TESObjectREFR *, BSTArray<unsigned int, BSTArrayHeapAllocator> &, BSTArray<BGSLocation::FileEnableParentData, BSTArrayHeapAllocator> &);
public:
    static const unsigned int uiTypeID = LCTN_ID;
protected:
    static BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int, BSTDefaultScatterTable> PluginLocData;
    static BSTHashMap<unsigned int, BGSLocation::EnableParentData, BSTDefaultScatterTable> EnableParentMap;
    static BSTHashMap<unsigned int, BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> LocLinkMap;
    static BSTHashMap<unsigned int, bool, BSTDefaultScatterTable> InitDisableMap;
    static BSTHashMap<unsigned int, SpecialRefMetaData, BSTDefaultScatterTable> MetaDataMap;
    BGSLocation *pParentLoc;
#ifdef BETAVERSION
    unsigned int uiColor;
#endif
    TESFaction *pUnreportedCrimeFaction;
    BGSMusicType *pMusicType;
    BGSEncounterZone *pZone;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hWorldLocMarker;
    float fWorldLocRadius;
    float fActorFadeMult;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hHorseLocMarker;
public:
    template <class Functor>
    BSContainer::ForEachResult ForEachUniqueNPC(Functor &aVisitor) const {
        BSContainer::ForEachResult eres = BSContainer::Continue;
        unsigned int uicount = UniqueNPCsA.QSize();
        for (unsigned int i = 0; i < uicount && eres == BSContainer::Continue; ++i)
            eres = aVisitor(UniqueNPCsA[i]);
        return eres;
    }

    // Those of the file and then those that the game has added.
    template <class Functor>
    BSContainer::ForEachResult ForEachSpecialRef(Functor &aVisitor) const {
        BSContainer::ForEachResult eres = BSContainer::Continue;
        unsigned int uicount = SpecialRefsA.QSize();
        for (unsigned int i = 0; i < uicount && eres == BSContainer::Continue; ++i)
            eres = aVisitor(SpecialRefsA[i]);
        if (eres == BSContainer::Continue) {
            SpecialRefData tempdata;
            ForEachNewSpecialRef([&](const BSTTuple<BGSLocationRefType *, unsigned int> &arNewData) -> BSContainer::ForEachResult {
                tempdata.pType = arNewData.First;
                tempdata.RefData.iRefID = arNewData.Second;
                eres = aVisitor(tempdata);
                return eres;
            });
        }
        return eres;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachSpecialRef(const Functor &aVisitor) const {
        BSContainer::ForEachResult eres = BSContainer::Continue;
        unsigned int uicount = SpecialRefsA.QSize();
        for (unsigned int i = 0; i < uicount && eres == BSContainer::Continue; ++i)
            eres = aVisitor(SpecialRefsA[i]);
        if (eres == BSContainer::Continue) {
            SpecialRefData tempdata;
            ForEachNewSpecialRef([&](const BSTTuple<BGSLocationRefType *, unsigned int> &arNewData) -> BSContainer::ForEachResult {
                tempdata.pType = arNewData.First;
                tempdata.RefData.iRefID = arNewData.Second;
                eres = aVisitor(tempdata);
                return eres;
            });
        }
        return eres;
    }

    template <class Functor>
    void ForEachKeywordDataPair(Functor &aFunc) const { KeywordDataA.ForEach(aFunc); }
    template <class Functor>
    void ForEachNewUnloadedRefID(const Functor &arFunc) const { NewUnloadedRefsA.ForEach(arFunc); }
    template <class Functor>
    void ForEachNewSpecialRef(const Functor &arFunc) const { NewSpecialRefsA.ForEach(arFunc); }

private:
    BSTArray<SpecialRefData, BSTArrayHeapAllocator> SpecialRefsA;
    BSTArray<UniqueNPCData, BSTArrayHeapAllocator> UniqueNPCsA;
    OverrideData *pOverrideData;
    BSTArray<unsigned int, BSTArrayHeapAllocator> NewUnloadedRefsA;
    BSTArray<BSTTuple<BGSLocationRefType *, unsigned int>, BSTArrayHeapAllocator> NewSpecialRefsA;
    NiPointer<QueuedPromoteLocationReferencesTask> spPromoteRefsTask;
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> PromotedRefsArray;
    volatile int iLoadedCount;
    unsigned int uiFileOffset;
    BSTArray<BGSLocation::KEYWORD_DATA, BSTArrayHeapAllocator> KeywordDataA;
    BSSpinLock LocLoadedLock;
    unsigned int uiLastChecked;
    bool bCleared;
    bool bEverCleared;
    BSReadWriteLock kLocker;
};
