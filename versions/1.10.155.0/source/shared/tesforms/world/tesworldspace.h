#pragma once
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitmap.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/testexture.h"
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
    unsigned int iUsableWidth;  // 0x0
    unsigned int iUsableHeight;  // 0x4
    short sNWCellX;  // 0x8
    short sNWCellY;  // 0xa
    short sSECellX;  // 0xc
    short sSECellY;  // 0xe
};

struct WORLD_MAP_OFFSET_DATA {
    float fMapScale;  // 0x0
    float fMapOffsetX;  // 0x4
    float fMapOffsetY;  // 0x8
    float fMapOffsetZ;  // 0xc
};

struct DEFAULT_CELL_DATA {
    float fLandHeight;  // 0x0
    float fWaterHeight;  // 0x4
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
        CellDims();
        bool IsDefault() const;
        short sMinCellX;  // 0x0
        short sMinCellY;  // 0x2
        short sMaxCellX;  // 0x4
        short sMaxCellY;  // 0x6
    };
    struct ShortPoint {
        ShortPoint();
        short sX;  // 0x0
        short sY;  // 0x2
    };
    struct OFFSET_DATA {
        OFFSET_DATA();
        ~OFFSET_DATA();
        unsigned int * pCellFileOffsets;  // 0x0
        unsigned int * pCellFileSizes;  // 0x8
        NiPoint2 OffsetMinCoords;  // 0x10
        NiPoint2 OffsetMaxCoords;  // 0x18
        unsigned int iFileOffset;  // 0x20
    };
    TESWorldSpace();
    virtual ~TESWorldSpace();
    virtual void InitializeData();
    virtual void ClearData();
    virtual const char * GetFormEditorID() const;
    virtual bool SetFormEditorID(const char *);
    virtual TESForm * CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm *, TESForm *, BSTDefaultScatterTable> * apCopyMap);
    virtual bool Load(TESFile * apFile);
    virtual bool LoadPartial(TESFile * apFile);
    virtual void InitItemImpl();
    bool FindCellInFile(TESFile * apFile, int aiX, int aiY);
    void PrefetchCellData(int aiX, int aiY, unsigned int aPriority);
    int GetIndexForCellCoord(TESFile * apFile, int aiX, int aiY);
    void AdjustCellOffsets(TESFile * apFile, int aiDelta);
    virtual bool FindInFileFast(TESFile * apFile);
    TESObjectCELL * LoadCell(int aiInX, int aiInY);
    void UnLoadCell(TESObjectCELL * apCell);
    bool GetExtCellDataFromFileByEditorID(const char * apCellID, int & aiOutX, int & aiOutY);
    void FreeLoadedWorldData();
    bool FindLandDataInFile(int aiX, int aiY, TESFile *& apOutFile, unsigned int & aiOutOffset);
    void GetMinimumCellCoord(int & arOutCellX, int & arOutCellY);
    void GetMaximumCellCoord(int & arOutCellX, int & arOutCellY);
    float GetMinimumXCoord();
    float GetMinimumYCoord();
    float GetMaximumXCoord();
    float GetMaximumYCoord();
    short QFixedCenterX() const;
    short QFixedCenterY() const;
    bool GetFixedWorld() const;
    void SetFixedWorld(bool);
    bool IsCoordValidForFixedWorld(const NiPoint3 & arCoord) const;
    TESClimate * GetClimate() const;
    void SetClimate(TESClimate * apClimate);
    BGSTerrainManager * GetTerrainManager(bool abAllowCreate);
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
    TESRegion * GetBorderRegion(bool abForceCheck) const;
    bool GetNoLODWater() const;
    void SetNoLODWater(bool abVal);
    bool GetNoLand() const;
    void SetNoLand(bool abVal);
    bool GetNoSky() const;
    void SetNoSky(bool abVal);
    bool GetNoGrass() const;
    void SetNoGrass(bool abVal);
    BGSLightingTemplate * QLightingTemplate();
    float GetDefaultLandHeight();
    void SetDefaultLandHeight(float afVal);
    float GetDefaultWaterHeight();
    void SetDefaultWaterHeight(float afVal);
    BGSEncounterZone * GetEncounterZone() const;
    void SetEncounterZone(BGSEncounterZone * apZone);
    const char * GetCanopyShadowTextureName();
    const BSFixedString & GetWaterEnvMapName() const;
    bool GetWaterHeight(const NiPoint3 & arPos, float & afHeight);
    void SetParentUseFlag(TESWorldSpace::PARENT_USE_FLAG aeFlag, bool abVal);
    bool GetParentUseFlag(TESWorldSpace::PARENT_USE_FLAG aeFlag) const;
    TESWorldSpace * GetParentWorld(TESWorldSpace::PARENT_USE_FLAG aeFlags) const;
    TESWorldSpace * GetParentWorldSimple() const;
    void SetParentWorld(TESWorldSpace * apWorld);
    WORLD_MAP_DATA * GetWorldMapData();
    bool GetHideMapMarkers();
    const char * GetWorldMapTextureName();
    float GetWorldMapScale();
    void SetWorldMapScale(float);
    float GetWorldMapOffsetX();
    void SetWorldMapOffsetX(float);
    float GetWorldMapOffsetY();
    void SetWorldMapOffsetY(float);
    float GetWorldMapOffsetZ();
    void SetWorldMapOffsetZ(float);
    void AdjustMapMarkerCoord(NiPoint3 & aMapCoord, bool abInverse);
    void ClearSharableData();
    BGSLocation * GetLocation() const;
    TESWaterForm * GetWaterType() const;
    void SetWaterType(TESWaterForm * apWater);
    TESWaterForm * GetLODWaterType() const;
    void SetLODWaterType(TESWaterForm * apWater);
    float GetLODWaterHeight();
    void SetLODWaterHeight(float afHeight);
    float QDistantLODMult() const;
    void SetDistantLODMult(float);
    BGSMusicType * GetMusicType();
    void SetMusicType(BGSMusicType * apType);
    const BGSLocalizedString & GetMapNameForLocation(const NiPoint3 & arWorldLoc) const;
    static int GetKeyForCellCoord(int asX, int asY);
    static void GetCellCoordForKey(unsigned int aiKey, int & arOutX, int & arOutY);
    static int GetKeyForWorldCoord(const NiPoint3 & aCoord);
    TESObjectCELL * GetCellFromWorldCoord(const NiPoint3 & aCoord) const;
    TESObjectCELL * GetCellFromCellCoord(int aiX, int aiY) const;
    TESObjectCELL * GetCellFromKey(unsigned int auiKey) const;
    TESObjectCELL * GetCellByIndex(unsigned int aiIndex) const;
    unsigned int GetCellCount() const;
    bool AddCell(TESObjectCELL * apCell);
    void ReleaseCell(TESObjectCELL * apCell);
    void ClearCellMap();
    BGSLargeRefData & QLargeRefData();
    void UpdateLargeRefData();
    BSSimpleList<TESObjectREFR *> * GetOverlappedMultiBoundRefs(TESObjectCELL * apCell);
    void AddMultiBoundRef(TESObjectREFR * apRef);
    void ClearMultiBoundRefs();
    BSPortalGraph * GetPortalGraph();
    BSPortalGraph * CreatePortalGraph();
    void ClearPortalGraph();
    void AttachPortalGraph();
    void DetachPortalGraph();
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, NiPointer<BSMultiBoundNode>, BSTDefaultScatterTable> * QMultiboundRefMap();
    BSTHashMap<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTDefaultScatterTable> * QRefMultiboundMap();
    void AttachMultiBoundNodes();
    static bool IsFixedRef(TESObjectREFR * apRef);
    void AddToPersistentRefData(TESObjectREFR * apRef);
    void RemoveFromPersistentRefData(TESObjectREFR * apRef);
    void ClearPersistentRefData();
    TESObjectREFR * FindClosestLandingZone(const NiPoint3 & arLocation, bool abLand, bool abCrash);
    void FindClosestLandingZones(const NiPoint3 & arLocation, TESObjectREFR *& arpClosestLandMarker, TESObjectREFR *& arpClosestCrashMarker);
    TESObjectREFR * FindClosestPerch(const NiPoint3 & arLocation);
    void AddPersistentRef(TESObjectREFR * apRef);
    void RemovePersistentRef(TESObjectREFR * apRef);
    TESObjectCELL * GetPersistentCell() const;
    TESObjectCELL * CreatePersistentCell();
    void AssignPersistentRefsToCells();
    void AssignPersistentRefsToCell(TESObjectCELL * apCell);
    void BuildTeleportDoorList(BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> & arOutArray) const;
    unsigned int FindTeleportDoorsForLocation(const NiPoint3 & arLocation, float aRadius, BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> & arRetDoors) const;
    void BuildMapMarkerList(BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > & arOutArray, bool abLocalOnly);
    void BuildMapMarkerList(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> & arOutArray, bool abLocalOnly);
    void AddMapMarkersToList(BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > & arOutArray);
    void AddMapMarkersToList(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> & arOutArray);
    BGSLocation * GetLocationForWorldCoord(const NiPoint3 & aCoord) const;
    void SetLocationForCellKey(unsigned int auiKey, BGSLocation * apLoc);
    void AddToSky(TESObjectREFR * apRef);
    void RemoveFromSky(TESObjectREFR * apRef);
    TESObjectCELL * GetSkyCell();
    static void PutAllFullLODRefsInSky();
    static void SaveAllSkyCellIDs(BGSSaveGameBuffer * apSaveGameBuffer);
    static void LoadAllSkyCellIDs(BGSLoadGameBuffer * apLoadGameBuffer);
    void CalcCurrentVisitableDims(short & auiOutMinX, short & auiOutMinY, short & auiOutMaxX, short & auiOutMaxY, bool abReachableOnly, int aiCellsBeyondBorder) const;
    static int QMinLowResMaxHeight();
    void LoadLowResMaxHeightData();
    void ReleaseLowResMaxHeightData();
    bool QHasMaxHeightData() const;
    bool GetMaxHeightAtPoint(const NiPoint3 & aPoint, float & afOutMaxHeight) const;
    bool GetFlightMaxHeightAtPoint(const NiPoint3 & aPoint, float afRadius, float & afOutMaxHeight) const;
    void FindQualifyingFlightMaxHeightLocationsFromPoint(const NiPoint3 & arPointC, const float afEntityRadiusC, const float afRadiusMinC, const float afRadiusMaxC, const float afHeightMaxC, BSScrapArray<NiPoint3> & arLocationsA) const;
    int RemoveDuplicateReferences();
    void EnumReferencesCloseToPoint(const NiPoint3 & aPoint1, float afRadius1, const NiPoint3 & aPoint2, float afRadius2, bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData);
    virtual bool IsParentForm();
    virtual bool IsFormTypeChild(unsigned char aeType);
    static bool IsFormTypeWorldChild(unsigned char aeType);
    bool IsPointInBorderRegion(const NiPoint3 & arPoint);
    void SetNorthRotation(float afRotation);
    float GetNorthRotation() const;
    unsigned int GetDefaultLevelForCell(int aX, int aY) const;
    bool QHasDefaultLeveledData() const;
protected:
    TESWorldSpace::OFFSET_DATA * GetOffsetData(TESFile * apFile);
    TESWorldSpace::OFFSET_DATA * CreateOffsetData(TESFile * apFile);
    void FreeOffsetData();
    const TESWorldSpace::CellDims * GetMaxHeightCellDims() const;
    const unsigned int * GetMaxHeightData() const;
public:
    static const unsigned int uiTypeID;
protected:
    static BSSpinLock PersistentDataLock;
    static int iMinLowResMaxHeight;
    BSTHashMap<int, TESObjectCELL *, BSTDefaultScatterTable> CellMap;  // 0x40
    TESObjectCELL * pPersistentCell;  // 0x70
    BGSTerrainManager * pTerrainManager;  // 0x78
    TESClimate * pClimate;  // 0x80
    unsigned char cFlags;  // 0x88
    unsigned short sParentUseFlags;  // 0x8a
    unsigned char cWorldFlags;  // 0x8c
    TESWorldSpace::ShortPoint FixedCenter;  // 0x8e
    BSTHashMap<unsigned int, BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> FixedPersistentRefMap;  // 0x98
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> MobilePersistentRefs;  // 0xc8
    BSTHashMap<unsigned int, BSSimpleList<TESObjectREFR *> *, BSTDefaultScatterTable> OverlappedMultiboundMap;  // 0xe0
    TESObjectCELL * pSkyCell;  // 0x110
    BSTHashMap<unsigned int, BGSLocation *, BSTDefaultScatterTable> LocationMap;  // 0x118
    BSTArray<TESObjectREFR *, BSTArrayHeapAllocator> TeleportDoorCache;  // 0x148
    NiPointer<BSPortalGraph> spPortalGraph;  // 0x160
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, NiPointer<BSMultiBoundNode>, BSTDefaultScatterTable> * pMultiboundRefMap;  // 0x168
    BSTHashMap<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTDefaultScatterTable> * pRefMultiboundMap;  // 0x170
    NiPointer<NiNode> spMultiboundNode;  // 0x178
    NiPointer<NiNode> spPortalSharedNode;  // 0x180
    TESWorldSpace * pParentWorld;  // 0x188
    BGSLightingTemplate * pLightingTemplate;  // 0x190
    TESWaterForm * pWorldWater;  // 0x198
    TESWaterForm * pLODWater;  // 0x1a0
    float fLODWaterHeight;  // 0x1a8
    WORLD_MAP_DATA WorldMapData;  // 0x1ac
    WORLD_MAP_OFFSET_DATA WorldMapOffsetData;  // 0x1bc
    BGSMusicType * pMusicType;  // 0x1d0
    NiPoint2 MinimumCoords;  // 0x1d8
    NiPoint2 MaximumCoords;  // 0x1e0
    NiTMap<TESFile *, TESWorldSpace::OFFSET_DATA *> OffsetDataMap;  // 0x1e8
    BSStringT<char, -1, DynamicMemoryManagementPol> cEditorID;  // 0x208
    float fDefaultLandHeight;  // 0x218
    float fDefaultWaterHeight;  // 0x21c
    float fDistantLODMult;  // 0x220
    BGSEncounterZone * pEncounterZone;  // 0x228
    BGSLocation * pLocation;  // 0x230
    TESTexture CanopyShadowTexture;  // 0x238
    TESTexture WaterEnvMap;  // 0x248
    BGSLargeRefData LargeRefData;  // 0x258
    float fNorthRotation;  // 0x2b8
    char LvlDataCellStartX;  // 0x2bc
    char LvlDataCellStartY;  // 0x2bd
    unsigned char LvlDataCellWidthX;  // 0x2be
    unsigned char LvlDataCellWidthY;  // 0x2bf
    unsigned char * pLvlDataCellA;  // 0x2c0
    unsigned char * pMaxHeightData;  // 0x2c8
};
