#pragma once
#include "bscore/bsautolock.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitmap.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/testexture.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/tesforms/world/bgslargerefdata.h"

class BGSEncounterZone;
class BGSLightingTemplate;
class BGSLoadGameBuffer;
class BGSLocalizedString;
class BGSLocation;
class BGSMusicType;
class BGSSaveGameBuffer;
class BGSTerrainManager;
class BSFixedString;
class BSMultiBoundNode;
class BSPortalGraph;
class BSSpinLock;
class BSTArrayHeapAllocator;
class NiNode;
class NiPoint3;
class TESClimate;
class TESFile;
class TESObjectCELL;
class TESObjectREFR;
class TESRegion;
class TESWaterForm;
class TESWorldSpace;
struct BSTObjectArenaScrapAlloc;
struct WORLD_MAP_DATA;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U> class BSPointerHandle;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> class BSScrapArray;
template <class T> class BSSimpleList;
template <int T, int U> class BSUntypedPointerHandle;

struct WORLD_MAP_DATA {
    unsigned int iUsableWidth;
    unsigned int iUsableHeight;
    short sNWCellX;
    short sNWCellY;
    short sSECellX;
    short sSECellY;
};

struct WORLD_MAP_OFFSET_DATA {
    float fMapScale;
    float fMapOffsetX;
    float fMapOffsetY;
    float fMapOffsetZ;
};

struct DEFAULT_CELL_DATA {
    float fLandHeight;
    float fWaterHeight;
};

class TESWorldSpace : public TESForm, public TESFullName, public TESTexture {
public:
    enum PARENT_USE_FLAG {
        PU_LAND,
        PU_LOD,
        PU_MAP,
        PU_WATER,
        PU_CLIMATE,
        PU_UNUSED,
        PU_SKYCELL,
        PU_COUNT,
    };
    struct CellDims {
        CellDims() : sMinCellX(0), sMinCellY(0), sMaxCellX(0), sMaxCellY(0) {}
        bool IsDefault() const;
        short sMinCellX;
        short sMinCellY;
        short sMaxCellX;
        short sMaxCellY;
    };
    struct ShortPoint {
        ShortPoint() : sX(0), sY(0) {}
        short sX;
        short sY;
    };
    struct OFFSET_DATA {
        OFFSET_DATA()
            : pCellFileOffsets(0), pCellFileSizes(0), OffsetMinCoords(FLT_MAX, FLT_MAX), OffsetMaxCoords(-FLT_MAX, -FLT_MAX), iFileOffset(0) {}
        ~OFFSET_DATA() {
            delete[] pCellFileOffsets;
            delete[] pCellFileSizes;
        }
        unsigned int *pCellFileOffsets;
        unsigned int *pCellFileSizes;
        NiPoint2 OffsetMinCoords;
        NiPoint2 OffsetMaxCoords;
        unsigned int iFileOffset;
    };
    TESWorldSpace();
    virtual ~TESWorldSpace();
    virtual void InitializeData();
    virtual void ClearData();
#ifndef BETAVERSION
    virtual const char *GetFormEditorID() const;
    virtual bool SetFormEditorID(const char *apEditorID);
#endif
    virtual TESForm *CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm *, TESForm *, BSTDefaultScatterTable> *apCopyMap);
    virtual bool Load(TESFile *apFile);
    virtual bool LoadPartial(TESFile *apFile);
    virtual void InitItemImpl();
    bool FindCellInFile(TESFile *apFile, int aiX, int aiY);
    void PrefetchCellData(int aiX, int aiY, unsigned int aPriority);
    int GetIndexForCellCoord(TESFile *apFile, int aiX, int aiY);
    void AdjustCellOffsets(TESFile *apFile, int aiDelta);
    virtual bool FindInFileFast(TESFile *apFile);
    TESObjectCELL *LoadCell(int aiInX, int aiInY);
    void UnLoadCell(TESObjectCELL *apCell);
    bool GetExtCellDataFromFileByEditorID(const char *apCellID, int &aiOutX, int &aiOutY);
    void FreeLoadedWorldData();
    bool FindLandDataInFile(int aiX, int aiY, TESFile *&apOutFile, unsigned int &aiOutOffset);
    void GetMinimumCellCoord(int &arOutCellX, int &arOutCellY);
    void GetMaximumCellCoord(int &arOutCellX, int &arOutCellY);
    float GetMinimumXCoord() { return MinimumCoords.x; }
    float GetMinimumYCoord() { return MinimumCoords.y; }
    float GetMaximumXCoord() { return MaximumCoords.x; }
    float GetMaximumYCoord() { return MaximumCoords.y; }
    short QFixedCenterX() const { return FixedCenter.sX; }
    short QFixedCenterY() const { return FixedCenter.sY; }
    bool GetFixedWorld() const { return (cFlags >> 6) & 1; }
    void SetFixedWorld(bool);
    bool IsCoordValidForFixedWorld(const NiPoint3 &arCoord) const;
    TESClimate *GetClimate() const;
    void SetClimate(TESClimate *apClimate);
    BGSTerrainManager *GetTerrainManager(bool abAllowCreate);
    bool GetSmallWorld() const;
    void SetSmallWorld(bool abVal);
    bool CantTravelFrom() const;
    void SetCantTravelFrom(bool abVal);
    bool GetCantWaitHere() const;
    void SetCantWaitHere(bool abVal);
    bool PlayerFollowersCantWarpHere() const;
    void SetPlayerFollowersCantWarpHere(bool abVal);
    bool GetHasBorderRegion() const;
    void SetHasBorderRegion(bool abVal);
    TESRegion *GetBorderRegion(bool abForceCheck) const;
    bool GetNoLODWater() const;
    void SetNoLODWater(bool abVal);
    bool GetNoLand() const;
    void SetNoLand(bool abVal);
    bool GetNoSky() const;
    void SetNoSky(bool abVal);
    bool GetNoGrass() const;
    void SetNoGrass(bool abVal);
    BGSLightingTemplate *QLightingTemplate() { return pLightingTemplate; }
    float GetDefaultLandHeight();
    void SetDefaultLandHeight(float afVal);
    float GetDefaultWaterHeight();
    void SetDefaultWaterHeight(float afVal);
    BGSEncounterZone *GetEncounterZone() const;
    void SetEncounterZone(BGSEncounterZone *apZone) { pEncounterZone = apZone; }
    const char *GetCanopyShadowTextureName();
    const BSFixedString &GetWaterEnvMapName() const { return WaterEnvMap.GetTextureNameFS(); }
    bool GetWaterHeight(const NiPoint3 &arPos, float &afHeight);
    void SetParentUseFlag(TESWorldSpace::PARENT_USE_FLAG aeFlag, bool abVal);
    bool GetParentUseFlag(TESWorldSpace::PARENT_USE_FLAG aeFlag) const;
    TESWorldSpace *GetParentWorld(TESWorldSpace::PARENT_USE_FLAG aeFlags) const;
    TESWorldSpace *GetParentWorldSimple() const;
    void SetParentWorld(TESWorldSpace *apWorld);
    WORLD_MAP_DATA *GetWorldMapData();
    bool GetHideMapMarkers();
    const char *GetWorldMapTextureName();
    float GetWorldMapScale() { return WorldMapOffsetData.fMapScale; }
    void SetWorldMapScale(float);
    float GetWorldMapOffsetX() { return WorldMapOffsetData.fMapOffsetX; }
    void SetWorldMapOffsetX(float);
    float GetWorldMapOffsetY() { return WorldMapOffsetData.fMapOffsetY; }
    void SetWorldMapOffsetY(float);
    float GetWorldMapOffsetZ() { return WorldMapOffsetData.fMapOffsetZ; }
    void SetWorldMapOffsetZ(float);
    void AdjustMapMarkerCoord(NiPoint3 &aMapCoord, bool abInverse);
    void ClearSharableData();
    BGSLocation *GetLocation() const;
    TESWaterForm *GetWaterType() const;
    void SetWaterType(TESWaterForm *apWater);
    TESWaterForm *GetLODWaterType() const;
    void SetLODWaterType(TESWaterForm *apWater);
    float GetLODWaterHeight() { return fLODWaterHeight; }
    void SetLODWaterHeight(float afHeight) { fLODWaterHeight = afHeight; }
    float QDistantLODMult() const { return fDistantLODMult; }
    void SetDistantLODMult(float);
    BGSMusicType *GetMusicType();
    void SetMusicType(BGSMusicType *apType);
    const BGSLocalizedString &GetMapNameForLocation(const NiPoint3 &arWorldLoc) const;
    static int GetKeyForCellCoord(int asX, int asY) { return (asX << 16) | static_cast<unsigned short>(asY); }
    static void GetCellCoordForKey(unsigned int aiKey, int &arOutX, int &arOutY) {
        arOutX = static_cast<short>(aiKey >> 16);
        arOutY = static_cast<short>(aiKey);
    }
    static int GetKeyForWorldCoord(const NiPoint3 &aCoord);
    TESObjectCELL *GetCellFromWorldCoord(const NiPoint3 &aCoord) const;
    TESObjectCELL *GetCellFromCellCoord(int aiX, int aiY) const {
        int uikey = GetKeyForCellCoord(aiX, aiY);
        return GetCellFromKey(uikey);
    }
    TESObjectCELL *GetCellFromKey(unsigned int auiKey) const {
        TESObjectCELL *pcell = 0;
        CellMap.GetAt(auiKey, pcell);
        if (pcell && !pcell->GetInitialized() && !TESDataHandler::QInstance().GetSaveLoad())
            pcell = 0;
        return pcell;
    }
    TESObjectCELL *GetCellByIndex(unsigned int aiIndex) const;
    unsigned int GetCellCount() const;
    bool AddCell(TESObjectCELL *apCell);
    void ReleaseCell(TESObjectCELL *apCell);
    void ClearCellMap();
    BGSLargeRefData &QLargeRefData() { return LargeRefData; }
    void UpdateLargeRefData();
    BSSimpleList<TESObjectREFR *> *GetOverlappedMultiBoundRefs(TESObjectCELL *apCell);
    void AddMultiBoundRef(TESObjectREFR *apRef);
    void ClearMultiBoundRefs();
    BSPortalGraph *GetPortalGraph();
    BSPortalGraph *CreatePortalGraph();
    void ClearPortalGraph();
    void AttachPortalGraph();
    void DetachPortalGraph();
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, NiPointer<BSMultiBoundNode>, BSTDefaultScatterTable> *QMultiboundRefMap() {
        return pMultiboundRefMap;
    }
    BSTHashMap<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTDefaultScatterTable> *QRefMultiboundMap() {
        return pRefMultiboundMap;
    }
    void AttachMultiBoundNodes();
    static bool IsFixedRef(TESObjectREFR *apRef);
    void AddToPersistentRefData(TESObjectREFR *apRef);
    void RemoveFromPersistentRefData(TESObjectREFR *apRef);
    void ClearPersistentRefData();
    TESObjectREFR *FindClosestLandingZone(const NiPoint3 &arLocation, bool abLand, bool abCrash);
    void FindClosestLandingZones(const NiPoint3 &arLocation, TESObjectREFR *&arpClosestLandMarker, TESObjectREFR *&arpClosestCrashMarker);
    TESObjectREFR *FindClosestPerch(const NiPoint3 &arLocation);
    void AddPersistentRef(TESObjectREFR *apRef);
    void RemovePersistentRef(TESObjectREFR *apRef);
    TESObjectCELL *GetPersistentCell() const;
    TESObjectCELL *CreatePersistentCell();
    void AssignPersistentRefsToCells();
    void AssignPersistentRefsToCell(TESObjectCELL *apCell);
    void BuildTeleportDoorList(BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> &arOutArray) const;
    unsigned int FindTeleportDoorsForLocation(const NiPoint3 &arLocation, float aRadius, BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> &arRetDoors) const;
    void BuildMapMarkerList(BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > &arOutArray, bool abLocalOnly);
    void BuildMapMarkerList(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> &arOutArray, bool abLocalOnly);
    void AddMapMarkersToList(BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > &arOutArray);
    void AddMapMarkersToList(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> &arOutArray);
    BGSLocation *GetLocationForWorldCoord(const NiPoint3 &aCoord) const;
    void SetLocationForCellKey(unsigned int auiKey, BGSLocation *apLoc);
    void AddToSky(TESObjectREFR *apRef);
    void RemoveFromSky(TESObjectREFR *apRef);
    TESObjectCELL *GetSkyCell();
    static void PutAllFullLODRefsInSky();
    static void SaveAllSkyCellIDs(BGSSaveGameBuffer *apSaveGameBuffer);
    static void LoadAllSkyCellIDs(BGSLoadGameBuffer *apLoadGameBuffer);
    void CalcCurrentVisitableDims(short &auiOutMinX, short &auiOutMinY, short &auiOutMaxX, short &auiOutMaxY, bool abReachableOnly, int aiCellsBeyondBorder) const;
    static int QMinLowResMaxHeight();
    void LoadLowResMaxHeightData();
    void ReleaseLowResMaxHeightData();
    bool QHasMaxHeightData() const;
    bool GetMaxHeightAtPoint(const NiPoint3 &aPoint, float &afOutMaxHeight) const;
    bool GetFlightMaxHeightAtPoint(const NiPoint3 &aPoint, float afRadius, float &afOutMaxHeight) const;
    void FindQualifyingFlightMaxHeightLocationsFromPoint(const NiPoint3 &arPointC, const float afEntityRadiusC, const float afRadiusMinC, const float afRadiusMaxC, const float afHeightMaxC, BSScrapArray<NiPoint3> &arLocationsA) const;
    int RemoveDuplicateReferences();
    void EnumReferencesCloseToPoint(const NiPoint3 &aPoint1, float afRadius1, const NiPoint3 &aPoint2, float afRadius2, bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData);
    virtual bool IsParentForm();
    virtual bool IsFormTypeChild(unsigned char aeType);
    static bool IsFormTypeWorldChild(unsigned char aeType);
    bool IsPointInBorderRegion(const NiPoint3 &arPoint);
    void SetNorthRotation(float afRotation) { fNorthRotation = afRotation; }
    float GetNorthRotation() const { return fNorthRotation; }
    unsigned int GetDefaultLevelForCell(int aX, int aY) const;
    bool QHasDefaultLeveledData() const { return pLvlDataCellA != 0; }
protected:
    TESWorldSpace::OFFSET_DATA *GetOffsetData(TESFile *apFile);
    TESWorldSpace::OFFSET_DATA *CreateOffsetData(TESFile *apFile);
    void FreeOffsetData();
    const TESWorldSpace::CellDims *GetMaxHeightCellDims() const { return reinterpret_cast<const CellDims *>(pMaxHeightData); }
    const unsigned int *GetMaxHeightData() const {
        return pMaxHeightData ? reinterpret_cast<const unsigned int *>(pMaxHeightData + sizeof(CellDims)) : 0;
    }
public:
    // Calls aFunc(cell) for the persistent cell and then for the others, from apStartCell on if there is one.
    template <class Functor>
    BSContainer::ForEachResult ForEachCell(Functor &aFunc, TESObjectCELL *apStartCell) {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        if (GetPersistentCell())
            eresult = aFunc(GetPersistentCell());
        BSTHashMap<int, TESObjectCELL *, BSTDefaultScatterTable>::Iterator end = CellMap.end();
        BSTHashMap<int, TESObjectCELL *, BSTDefaultScatterTable>::Iterator curr = CellMap.begin();
        if (apStartCell) {
            while (curr != end && eresult == BSContainer::Continue) {
                TESObjectCELL *pcell = 0;
                CellMap.GetValue(curr, pcell);
                ++curr;
                if (pcell == apStartCell) {
                    eresult = aFunc(pcell);
                    break;
                }
            }
        }
        while (curr != end && eresult == BSContainer::Continue) {
            TESObjectCELL *pcell = 0;
            CellMap.GetValue(curr, pcell);
            ++curr;
            eresult = aFunc(pcell);
        }
        return eresult;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachReference(Functor &arFunc) {
        ForEachReferenceFunc<Functor> func(arFunc);
        return ForEachCell(func, 0);
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachMobilePersistentRef(Functor &aFunc) {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autolock(PersistentDataLock);
        return MobilePersistentRefs.ForEach(aFunc);
    }

    // auiStartKey is the cell to begin with, or 0x7FFF7FFF for the first.
    template <class Functor>
    BSContainer::ForEachResult ForEachFixedPersistentRef(Functor &aFunc, unsigned int auiStartKey) {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autolock(PersistentDataLock);
        int ifirsty, istartx, iendx, iendy;
        GetMinimumCellCoord(istartx, ifirsty);
        GetMaximumCellCoord(iendx, iendy);
        int istarty = ifirsty;
        if (auiStartKey != 0x7FFF7FFF)
            GetCellCoordForKey(auiStartKey, istartx, istarty);
        BSContainer::ForEachResult eres = BSContainer::Continue;
        for (int ix = istartx; ix < iendx && eres == BSContainer::Continue; ++ix) {
            for (int iy = istarty; iy < iendy && eres == BSContainer::Continue; ++iy) {
                unsigned int uicellkey = GetKeyForCellCoord(ix, iy);
                BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> *prefarray;
                if (FixedPersistentRefMap.GetAt(uicellkey, prefarray) && prefarray)
                    eres = prefarray->ForEach(aFunc);
            }
            istarty = ifirsty;
        }
        return eres;
    }
public:
    static const unsigned int uiTypeID = WRLD_ID;
protected:
    static BSSpinLock PersistentDataLock;
    static int iMinLowResMaxHeight;
    BSTHashMap<int, TESObjectCELL *, BSTDefaultScatterTable> CellMap;
    TESObjectCELL *pPersistentCell;
    BGSTerrainManager *pTerrainManager;
    TESClimate *pClimate;
    unsigned char cFlags;
    unsigned short sParentUseFlags;
    unsigned char cWorldFlags;
    TESWorldSpace::ShortPoint FixedCenter;
    BSTHashMap<unsigned int, BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> FixedPersistentRefMap;
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> MobilePersistentRefs;
    BSTHashMap<unsigned int, BSSimpleList<TESObjectREFR *> *, BSTDefaultScatterTable> OverlappedMultiboundMap;
    TESObjectCELL *pSkyCell;
    BSTHashMap<unsigned int, BGSLocation *, BSTDefaultScatterTable> LocationMap;
    BSTArray<TESObjectREFR *, BSTArrayHeapAllocator> TeleportDoorCache;
    NiPointer<BSPortalGraph> spPortalGraph;
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, NiPointer<BSMultiBoundNode>, BSTDefaultScatterTable> *pMultiboundRefMap;
    BSTHashMap<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTDefaultScatterTable> *pRefMultiboundMap;
    NiPointer<NiNode> spMultiboundNode;
    NiPointer<NiNode> spPortalSharedNode;
    TESWorldSpace *pParentWorld;
    BGSLightingTemplate *pLightingTemplate;
    TESWaterForm *pWorldWater;
    TESWaterForm *pLODWater;
    float fLODWaterHeight;
    WORLD_MAP_DATA WorldMapData;
    WORLD_MAP_OFFSET_DATA WorldMapOffsetData;
    BGSMusicType *pMusicType;
    NiPoint2 MinimumCoords;
    NiPoint2 MaximumCoords;
    NiTMap<TESFile *, TESWorldSpace::OFFSET_DATA *> OffsetDataMap;
#ifndef BETAVERSION
    BSStringT<char, -1, DynamicMemoryManagementPol> cEditorID;
#endif
    float fDefaultLandHeight;
    float fDefaultWaterHeight;
    float fDistantLODMult;
    BGSEncounterZone *pEncounterZone;
    BGSLocation *pLocation;
    TESTexture CanopyShadowTexture;
    TESTexture WaterEnvMap;
    BGSLargeRefData LargeRefData;
    float fNorthRotation;
    char LvlDataCellStartX;
    char LvlDataCellStartY;
    unsigned char LvlDataCellWidthX;
    unsigned char LvlDataCellWidthY;
    unsigned char *pLvlDataCellA;
    unsigned char *pMaxHeightData;
};
