#pragma once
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
    Event();
};

}  // namespace LocationCleared

namespace LocationLinked {

struct Event {
    Event(const BGSLocation * apLocationA, const BGSLocation * apLocationB, const BGSKeyword * apKeyword, bool aLinked);
    const BGSLocation * pLocationA;  // 0x0
    const BGSLocation * pLocationB;  // 0x8
    const BGSKeyword * pKeyword;  // 0x10
    bool Linked;  // 0x18
};

}  // namespace LocationLinked

struct UnloadedRefData {
    UnloadedRefData();
    static unsigned int GetSaveSize();
    const UnloadedRefData & operator=(const UnloadedRefData & aC);
    unsigned int iRefID;  // 0x0
    unsigned int iParentSpaceID;  // 0x4
    unsigned int uiCellKey;  // 0x8
};

struct UniqueNPCData {
    UniqueNPCData();
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    static unsigned int GetSaveSize();
    const UniqueNPCData & operator=(const UniqueNPCData &);
    TESNPC * pNPC;  // 0x0
    unsigned int iRefID;  // 0x8
    BGSLocation * pEditorLoc;  // 0x10
};

struct SpecialRefData {
    SpecialRefData();
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    static unsigned int GetSaveSize();
    const SpecialRefData & operator=(const SpecialRefData &);
    BGSLocationRefType * pType;  // 0x0
    UnloadedRefData RefData;  // 0x8
};

struct SpecialRefMetaData {
    enum FLAG {
        DEAD,
        DISABLED,
        DESTROYED,
    };
    bool GetFlag(SpecialRefMetaData::FLAG aeVal) const;
    void SetFlag(SpecialRefMetaData::FLAG aeVal, bool abVal);
    SpecialRefMetaData();
    const SpecialRefMetaData & operator=(const SpecialRefMetaData & aC);
    unsigned int uiFlags;  // 0x0
    unsigned int uiLastSeenTime;  // 0x4
};

class BGSLocation : public TESForm, public TESFullName, public BGSKeywordForm {
public:
    struct KEYWORD_DATA {
        KEYWORD_DATA();
        const BGSLocation::KEYWORD_DATA & operator=(const BGSLocation::KEYWORD_DATA &);
        BGSKeyword * pKeyword;  // 0x0
        float fData;  // 0x8
    };
    struct FileEnableParentData {
        FileEnableParentData();
        unsigned int uiRefID;  // 0x0
        unsigned int uiParentID;  // 0x4
        bool bInverse;  // 0x8
    };
    struct EnableParentData {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hParent;  // 0x0
        bool bInverse;  // 0x4
    };
    BGSLocation();
    virtual ~BGSLocation();
    virtual void InitializeData();
    virtual bool Load(TESFile * apFile);
    virtual bool LoadPartial(TESFile * apFile);
    virtual void InitItemImpl();
    virtual bool FindInFileFast(TESFile * apFile);
    BGSLocation * QParentLoc() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QWorldLocaMarkerRef() const;
    float QWorldLocaMarkerRadius() const;
    float QActorFadeMult() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QHorseLocaMarkerRef() const;
    BGSEncounterZone * GetEncounterZone(bool abCheckParents) const;
    void SetEncounterZone(BGSEncounterZone * apZone);
    BGSLocation * FindLocationWithKeyword(const BGSKeyword * apKeyword);
    bool QLocationCleared() const;
    void SetLocationCleared(bool abVal);
    bool QLocationEverCleared() const;
    void Reset();
    static bool IsBoss(const TESObjectREFR & arRef);
    unsigned int GetBossCount() const;
    BGSMusicType * GetMusicType() const;
    void SetMusicType(BGSMusicType *);
    bool LoadPersistentRefChunk(BSTArray<UnloadedRefData, BSTArrayHeapAllocator> & aOutArray);
    void LoadLocation();
    void HandleLocationLoad();
    void UnloadLocation();
    bool QLoaded() const;
    void FinishLoadingLocation();
    static void FillUnloadedRefDataForRef(TESObjectREFR * apRef, UnloadedRefData & aOutData);
    bool HasRefType(BGSLocationRefType * apType, unsigned int * apOutCount) const;
    bool IsRefAtLocation(const TESObjectREFR * apRef, bool abEditorLoc) const;
    float GetKeywordData(BGSKeyword * apKeyword) const;
    void SetKeywordData(BGSKeyword * apKeyword, float afVal);
    unsigned int GetRefTypeFlagValueCount(BGSLocationRefType * apType, SpecialRefMetaData::FLAG aeFlag, bool abVal, unsigned int * apOutTypeCount, bool abIgnoreDisabled);
    bool CheckLocationCleared(unsigned int auiCurrentTime, bool abForceCheck);
    void OutputSpecialRefData() const;
    void AddSpecialRef(TESObjectREFR * apRef);
    void AddNewUnloadedRef(TESObjectREFR * apRef);
    void AddNewSpecialRef(TESObjectREFR * apRef, BGSLocationRefType * apLRT);
    static void RemoveNewRefFromInvalidLocations(TESObjectREFR & arRef);
    static bool IsRefDisabled(unsigned int auiRefID);
    static bool IsRefDead(unsigned int auiRefID);
    static bool IsRefDestroyed(unsigned int auiRefID);
    static bool GetRefMetaData(unsigned int auiRefID, SpecialRefMetaData & arOutData);
    static void ClearCreatedRef(TESObjectREFR & arRef);
    static void SetRefMetaData(unsigned int auiRefID, const SpecialRefMetaData & arData);
    static void SetRefMetaDataFlag(unsigned int auiRefID, SpecialRefMetaData::FLAG aeFlag, bool abVal);
    static void SetRefMetaDataSeenTime(unsigned int auiRefID, unsigned int auiVal);
    static TESFaction * GetUnreportedCrimeFactionForRef(TESObjectREFR * apRef);
    static void SetPluginLocData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, unsigned int auiLocID);
    static unsigned int GetPluginLocData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    static void AddLocationLink(const BGSLocation & arLoc1, const BGSLocation & arLoc2, const BGSKeyword & arKey);
    static void RemoveLocationLink(const BGSLocation & arLoc1, const BGSLocation & arLoc2, const BGSKeyword & arKey);
    static bool AreLocationsLinked(const BGSLocation & arLoc1, const BGSLocation & arLoc2, const BGSKeyword & arKey);
    static void CollectLinkedLocations(const BGSLocation & arLoc, const BGSKeyword & arKey, BSScrapArray<BGSLocation *> & arOutArray);
    static void GetLinkedLocations(const BGSKeyword & arKey, BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> & arOutArray);
    static void SaveGameStaticData(BGSSaveGameBuffer * apSaveGameBuffer);
    static void LoadGameStaticData(BGSLoadGameBuffer * apLoadGameBuffer);
    static void RevertStaticData(BGSLoadGameBuffer *);
    static void KillSDM();
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    static void CollectDisableDataForRef(TESObjectREFR *, BSTArray<unsigned int, BSTArrayHeapAllocator> &, BSTArray<BGSLocation::FileEnableParentData, BSTArrayHeapAllocator> &);
public:
    static const unsigned int uiTypeID;
protected:
    static BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int, BSTDefaultScatterTable> PluginLocData;
    static BSTHashMap<unsigned int, BGSLocation::EnableParentData, BSTDefaultScatterTable> EnableParentMap;
    static BSTHashMap<unsigned int, BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> LocLinkMap;
    static BSTHashMap<unsigned int, bool, BSTDefaultScatterTable> InitDisableMap;
    static BSTHashMap<unsigned int, SpecialRefMetaData, BSTDefaultScatterTable> MetaDataMap;
    BGSLocation * pParentLoc;  // 0x50
    TESFaction * pUnreportedCrimeFaction;  // 0x58
    BGSMusicType * pMusicType;  // 0x60
    BGSEncounterZone * pZone;  // 0x68
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hWorldLocMarker;  // 0x70
    float fWorldLocRadius;  // 0x74
    float fActorFadeMult;  // 0x78
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hHorseLocMarker;  // 0x7c
    BSTArray<SpecialRefData, BSTArrayHeapAllocator> SpecialRefsA;  // 0x80
    BSTArray<UniqueNPCData, BSTArrayHeapAllocator> UniqueNPCsA;  // 0x98
    OverrideData * pOverrideData;  // 0xb0
    BSTArray<unsigned int, BSTArrayHeapAllocator> NewUnloadedRefsA;  // 0xb8
    BSTArray<BSTTuple<BGSLocationRefType *, unsigned int>, BSTArrayHeapAllocator> NewSpecialRefsA;  // 0xd0
    NiPointer<QueuedPromoteLocationReferencesTask> spPromoteRefsTask;  // 0xe8
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> PromotedRefsArray;  // 0xf0
    volatile int iLoadedCount;  // 0x108
    unsigned int uiFileOffset;  // 0x10c
    BSTArray<BGSLocation::KEYWORD_DATA, BSTArrayHeapAllocator> KeywordDataA;  // 0x110
    BSSpinLock LocLoadedLock;  // 0x128
    unsigned int uiLastChecked;  // 0x130
    bool bCleared;  // 0x134
    bool bEverCleared;  // 0x135
    BSReadWriteLock kLocker;  // 0x138
};
