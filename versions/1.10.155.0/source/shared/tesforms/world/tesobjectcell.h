#pragma once
#include "shared/extradata/extradatalist.h"
#include "shared/misc/xgamesetting.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "bscore/bsautolock.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsthashmap.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstset.h"
#include "bsmain/bspointerhandle.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/misc/bgsdirectionalambientlightingcolors.h"
#include "shared/sharedenums.h"

class Actor;
class AddCellGrassTask;
class BGSAcousticSpace;
class BGSEncounterZone;
class BGSGodRays;
class BGSLightingTemplate;
class BGSLoadFormBuffer;
class BGSLocation;
class BGSMusicType;
class BGSSaveFormBuffer;
class BGSTerrainVisibilityData;
class BSFile;
class BSFixedString;
class BSInstanceTriShape;
class BSMultiBoundNode;
class BSNonReentrantSpinLock;
class BSPortalGraph;
class BSTArrayHeapAllocator;
class CellHfCollision;
class DECAL_CREATION_DATA;
class ExtraDataList;
class GameSettingCollection;
class IntSeenData;
class NavMesh;
class NavMeshArray;
class NiAVObject;
class NiCamera;
class NiColor;
class NiColorA;
class NiNode;
class NiPoint3A;
class SeenData;
class TESActorBase;
class TESFile;
class TESGlobal;
class TESImageSpace;
class TESObject;
class TESObjectCELL;
class TESObjectLAND;
class TESObjectREFR;
class TESRegion;
class TESRegionList;
class TESRegionObjectBase;
class TESRegionPoint;
class TESWaterForm;
class TESWorldSpace;
class bhkPickData;
class bhkWorld;
struct BSTObjectArenaScrapAlloc;
struct CellAttachDetachEvent;
struct CellGrassData;
struct EXTERIOR_DATA;
struct FORM;
struct FORM_GROUP;
struct INTERIOR_DATA;
struct ImageSpaceBaseData;
struct ImageSpaceLUTData;
struct LOADED_CELL_DATA;
struct RunAnimationsParams;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> class BSPointerHandle;
template <class T, class U> class BSTScrapHashMap;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> class BSScrapArray;
template <class T> class BSScrapList;
template <class T> class BSSimpleList;
template <class T> class BSTScrapSet;
template <class T> class NiPointer;
template <class T> class SettingT;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace BGSWaterCollisionManager { class AutoWater; class BGSWaterUpdateI; }
namespace BSJobs { class JobList; }
namespace BSPrecomputedVisibility { class CellVisibilityData; }
namespace BSPrecomputedVisibility { namespace BSVisDB { struct DBTraits; }}
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }

struct RunAnimationsParams {
    RunAnimationsParams() : fDeltaTime(0.0f), fElapsedTime(0.0f), pAnimJobList(0), pPostRenderJobList(0) {}
    float fDeltaTime;
    float fElapsedTime;
    BSJobs::JobList *pAnimJobList;
    BSJobs::JobList *pPostRenderJobList;
};

namespace CELLJobs {

struct AnimatedRefJobData {
    AnimatedRefJobData(float afTime, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aHandle, NiAVObject *ap3D, bool abAllowTransformUpdates);
    NiPointer<NiAVObject> sp3D;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    float fTime;
    unsigned int uiFlags;
    bool bAllowTransformUpdates;
};

}  // namespace CELLJobs

struct EXTERIOR_DATA {
    EXTERIOR_DATA()
        : iCellX(0), iCellY(0), pMaxHeightData(0), pLODVisData(0), MaxHeight(0.0f), fWorldX(0.0f), fWorldY(0.0f), cLandHideFlags(0) {}
    ~EXTERIOR_DATA();
    int iCellX;
    int iCellY;
    unsigned char *pMaxHeightData;
    BGSTerrainVisibilityData *pLODVisData;
    float MaxHeight;
    float fWorldX;
    float fWorldY;
    char cLandHideFlags;
};

struct EXTERIOR_DATA_PERSIST {
    EXTERIOR_DATA_PERSIST(const EXTERIOR_DATA &arData)
        : iCellX(arData.iCellX), iCellY(arData.iCellY), cLandHideFlags(arData.cLandHideFlags) {}
    EXTERIOR_DATA_PERSIST() : iCellX(0), iCellY(0), cLandHideFlags(0) {}
    int iCellX;
    int iCellY;
    char cLandHideFlags;
};

struct INTERIOR_DATA {
    INTERIOR_DATA() {
        iAmbient = 0;
        iDirectional = 0;
        iFogColorNear = 0;
        fFogNear = 0.0f;
        fFogFar = 0.0f;
        iDirectionalXY = 0;
        iDirectionalZ = 0;
        fDirectionalFade = 1.0f;
        fClipDist = 0.0f;
        fFogPower = 1.0f;
        iFogColorFar = 0;
        fFogClamp = 1.0f;
        fLightFadeStart = 0.0f;
        fLightFadeEnd = 0.0f;
        uiLightingTemplateInheritanceFlags = 0x79F;
        fFogHeightMid = 0.0f;
        fFogHeightRange = 10000.0f;
        fFogHighFarColorScale = 1.0f;
        fFogFarHeightMid = 0.0f;
        fFogFarHeightRange = 0.0f;
        iInteriorOffset = 0;
        iFogColorHighNear = 0;
        iFogColorHighFar = 0;
        fFogHighDensityScale = 1.0f;
        fFogNearColorScale = 1.0f;
        fFogFarColorScale = 1.0f;
        fFogHighNearColorScale = 1.0f;
    }
    unsigned int iAmbient;
    unsigned int iDirectional;
    unsigned int iFogColorNear;
    float fFogNear;
    float fFogFar;
    unsigned int iDirectionalXY;
    unsigned int iDirectionalZ;
    float fDirectionalFade;
    float fClipDist;
    float fFogPower;
    BGSDirectionalAmbientLightingColors DirectionalAmbientLightingColors;
    unsigned int iFogColorFar;
    float fFogClamp;
    float fLightFadeStart;
    float fLightFadeEnd;
    unsigned int uiLightingTemplateInheritanceFlags;
    float fFogHeightMid;
    float fFogHeightRange;
    unsigned int iFogColorHighNear;
    unsigned int iFogColorHighFar;
    float fFogHighDensityScale;
    float fFogNearColorScale;
    float fFogFarColorScale;
    float fFogHighNearColorScale;
    float fFogHighFarColorScale;
    float fFogFarHeightMid;
    float fFogFarHeightRange;
    unsigned int iInteriorOffset;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    enum QUAD_HIDE_STATE {
        QUAD_NORMAL,
        QUAD_CULLED,
        QUAD_MISSING,
        QH_COUNT,
    };
    enum MARKERNODECHILD {
        MNC_LIGHT_MARKER,
        MNC_SOUND_MARKER,
    };
    enum CELL_CULL_NODE {
        CCN_ACTOR,
        CCN_MARKER,
        CCN_LAND,
        CCN_STATIC,
        CCN_DYNAMIC,
        CCN_OCCLUSION_PLANE,
        CCN_PORTAL,
        CCN_MULTIBOUND,
        CCN_COLLISION,
        CCN_LIGHT_MARKER,
        CCN_SOUND_MARKER,
        CCN_WATER,
        NUM_CCN,
    };
    struct IDecalRefFunctor {
        virtual ~IDecalRefFunctor();
        virtual BSContainer::ForEachResult operator()(TESObjectREFR *ahRef) const = 0;
        BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &ahRef) const;
    };
    struct RENDER_DATA {
        RENDER_DATA();
        unsigned int uiGeometryCount;
        unsigned int uiTriangleCount;
        unsigned int uiNewRenderPassCount;
        unsigned int uiActiveLights;
        unsigned __int64 uiTotalTime;
        unsigned int uiAccumulateTime;
    };
    struct RENDER_FAILURE_DATA {
        TESObjectCELL::RENDER_DATA RenderData;
        TESObjectCELL *pTestCell;
        NiPoint3 TestPos;
        NiMatrix3 TestRot;
    };
    struct RENDER_TEST_DATA {
        RENDER_TEST_DATA();
        TESObjectCELL::RENDER_DATA Thresholds;
        void (*pFailureCallbackFunc)(TESObjectCELL::RENDER_FAILURE_DATA *, void *);
        void *pFailureCallbackData;
    };
    enum CELLNODE {
        CN_ACTOR,
        CN_MARKER,
        CN_LAND,
        CN_STATIC,
        CN_DYNAMIC,
        CN_OCCLUSION_PLANE,
        CN_PORTAL,
        CN_MULTIBOUND,
        CN_COLLISION,
        CN_SMALL_OBJECTS,
        CN_LIGHT_MARKER,
        CN_SOUND_MARKER,
    };
    enum CELL_STATE {
        CS_NOTLOADED,
        CS_UNLOADING,
        CS_LOADINGDATA,
        CS_LOADING,
        CS_LOADED,
        CS_DETACHING,
        CS_ATTACHQUEUED,
        CS_ATTACHING,
        CS_ATTACHED,
    };
    typedef void (*RENDERTEST_CALLBACK)(TESObjectCELL::RENDER_FAILURE_DATA *, void *);
    typedef BSSimpleList<TESObjectCELL::RENDER_FAILURE_DATA *> RenderFailureList;
    typedef BSTObjectArena<NiPointer<TESObjectREFR>, BSTObjectArenaScrapAlloc, 32> DetachHelperRefrContainerType;
    TESObjectCELL();
    virtual ~TESObjectCELL();
    virtual void ClearData();
    virtual TESForm *CreateDuplicateForm(bool, BSTHashMap<TESForm *, TESForm *, BSTDefaultScatterTable> *);
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    void InitItem(BGSLoadFormBuffer &arBuffer);
    virtual bool BelongsInGroup(FORM *apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
    virtual void CreateGroupData(FORM *apOutGroupFORM, FORM_GROUP *apParentGroup);
    unsigned int GetGroupBlockKey();
    unsigned int GetGroupSubBlockKey();
    static unsigned int CalcExtGroupBlockKey(int aiX, int aiY);
    static unsigned int CalcExtGroupSubBlockKey(int aiX, int aiY);
    void UpdateManagedNodes(float afTime);
    static void UpdateExteriorWorld(float);
    void RunReferenceMovement(BSScrapArray<NiPointer<TESObjectREFR> > &arOutRefsToMoveToNewSpacesA);
    void RunAnimations(const RunAnimationsParams &arParams) const;
    virtual const char *GetFormEditorID() const;
#ifndef BETAVERSION
    virtual bool SetFormEditorID(const char *apEditorID);
#endif
    bool GetPersistentCell() const;
    void SetPersistentCell(bool abVal);
    BGSLocation *GetLocation();
    void SetLowestProcessToMiddleLow(bool abFlag);
    bool GetLowestProcessMiddleLow();
    bool IsActorCellOwner(TESObjectREFR *apActor);
    bool IsActorTrespassing(TESObjectREFR *apActor);
    bool IsActorBaseCellOwner(TESActorBase *apActorBase);
    static bool CheckOwnership(TESActorBase *apActorBase, TESForm *apOwner, int aiRank);
#ifdef BETAVERSION
    const char *GetCellName() const { return TESForm::GetFormEditorID(); }
#else
    const char *GetCellName() const { return ""; }
#endif
    virtual void GetFormDetailedString(char *apDest, unsigned int auiSize) const;
    static const char *GetDefaultCellName() { return sDefaultCellName.String(); }
    static void GetOverlappedCells(const NiPoint3 &arBoundsMin, const NiPoint3 &arBoundsMax, BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32> &arOUTOverlappingCellsA);
private:
    const EXTERIOR_DATA *GetExteriorData() const;
    EXTERIOR_DATA *GetExteriorData();
    const INTERIOR_DATA *GetInteriorData() const;
    INTERIOR_DATA *GetInteriorData();
public:
    void CreateCellData();
    unsigned int GetDataAmbient();
    void GetDataAmbientColor(NiColor &acolColor);
    void SetDataAmbient(unsigned int aiVal);
    unsigned int GetDataDirectional();
    void GetDataDirectionalColor(NiColor &acolColor);
    void SetDataDirectional(unsigned int aiVal);
    unsigned int GetDataDirectionalXY();
    void SetDataDirectionalXY(unsigned int aiVal);
    unsigned int GetDataDirectionalZ();
    void SetDataDirectionalZ(unsigned int aiVal);
    float GetDataDirectionalFade();
    void SetDataDirectionalFade(float afVal);
    unsigned int GetDataFogNear();
    unsigned int GetDataFogFar();
    void GetDataFogNearColor(NiColor &acolColor);
    void GetDataFogFarColor(NiColor &acolColor);
    void SetDataFogNear(unsigned int aiVal);
    void SetDataFogFar(unsigned int aiVal);
    unsigned int GetDataFogHighNear();
    unsigned int GetDataFogHighFar();
    void GetDataFogHighNearColor(NiColor &acolColor);
    void GetDataFogHighFarColor(NiColor &acolColor);
    void SetDataFogHighNear(unsigned int aiVal);
    void SetDataFogHighFar(unsigned int aiVal);
    float GetDataFogNearColorScale();
    float GetDataFogFarColorScale();
    float GetDataFogHighNearColorScale();
    float GetDataFogHighFarColorScale();
    void SetDataFogNearColorScale(float afValue);
    void SetDataFogFarColorScale(float afValue);
    void SetDataFogHighNearColorScale(float afValue);
    void SetDataFogHighFarColorScale(float afValue);
    float GetDataFogNearPlane();
    void SetDataFogNearPlane(float afVal);
    float GetDataFogFarPlane();
    void SetDataFogFarPlane(float afVal);
    float GetDataFogHeightMid();
    void SetDataFogHeightMid(float afVal);
    float GetDataFogHeightRange();
    void SetDataFogHeightRange(float afVal);
    float GetDataFogFarHeightMid();
    void SetDataFogFarHeightMid(float afVal);
    float GetDataFogFarHeightRange();
    void SetDataFogFarHeightRange(float afVal);
    float GetDataFogPower();
    void SetDataFogPower(float afVal);
    float GetDataFogClamp();
    void SetDataFogClamp(float afVal);
    float GetDataFogHighDensityScale();
    void SetDataFogHighDensityScale(float afVal);
    float GetDataClipDist();
    void SetDataClipDist(float afVal);
    float GetDataLightFadeStart();
    void SetDataLightFadeStart(float afVal);
    float GetDataLightFadeEnd();
    void SetDataLightFadeEnd(float afVal);
    int GetDataX() const;
    int GetDataY() const;
    void GetDataXandY(int &arX, int &arY) const;
    bool GetTransitionCell() const { return CheckFormFlags(0x10); }
    void SetTransitionCell(bool abVal) { SetFormFlags(0x10, abVal); }
    float GetWorldX() const;
    float GetWorldY() const;
    void GetWorldXandY(float &arX, float &arY) const;
    void SetDataCoord(int aiX, int aiY);
    unsigned int GetDataDirectionalAmbientColor(BGSDirectionalAmbientLightingColors::ColorIndex aeAxis) const;
    const BGSDirectionalAmbientLightingColors *GetDataDirectionalAmbientColors() const;
    void GetDataDirectionalAmbientColors(NiColor (*aDAColors)[2], NiColor &arAmbSpecTint, float &arFresnel) const;
    float GetDataAmbientFresnel() const;
    const char *GetWaterEnvMapName() { return QExtra().GetWaterEnvMapName(); }
    TESObjectLAND *GetLand();
    void SetLand(TESObjectLAND *apLand);
    void ReleaseLand();
    NavMeshArray *GetNavMeshArray();
    void SetNavMeshArray(NavMeshArray *apNavMeshArray);
    bool AddNavmesh(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> &arspNewMesh);
    bool ReplaceNavmeshByID(const unsigned int auiOldNavmeshID, const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> &arspNewMesh);
    bool RemoveNavmesh(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> &arspOldMesh);
    bool ReplaceNavmesh(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> &arspOldMesh, const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> &arspNewMesh);
    void AttachToWorld(NiNode *apRoot);
    void AttachToPortalGraph();
    NiNode *Load3D();
    NiNode *Get3D() const;
    void Clear3D();
    TESForm *GetOwner() const;
    TESGlobal *GetOwnershipGlobal() const;
    int GetOwnershipRank();
    unsigned int GetDetachTime();
    void SetDetachTime();
    void SetDetachTime(unsigned int aiTime, bool abForce);
    void SetCellOwnership(TESForm *pform);
    BGSEncounterZone *GetEncounterZone() const;
    BGSEncounterZone *CalculateEncounterZone() const;
    void SetEncounterZone(BGSEncounterZone *apZone);
    void SetLockList(TESForm *apList);
    static TESObjectREFR *IsCombinedObjectRef(unsigned int arRef);
    bool IsCombinedObjectRef(const TESObjectREFR &arRef) const;
    void ReAddCombinedObjectRefs();
    bool HasLoadedCombinedObjects() const;
    bool HasAttachedCombinedObjects() const;
    bool GetHasLockList() const;
    bool GetActorInLockList(Actor &arActor) const;
    bool IsLastLockListActorLeaving(Actor &arActor);
    void QueueCombinedObjectArt();
    void AttachCombinedObjectArt();
    void DetachCombinedObjectArt();
    NiNode *GetAttachedTransitionCell(const BSFixedString &arName) const;
    void AddAttachedTransitionCell(NiNode *apNode);
    void RegisterCombinedObjectVisibility();
    void UnregisterCombinedObjectVisibility();
    bhkWorld *GetbhkWorld() const;
    CellHfCollision *GetCellHfCollision() const { return QExtra().GetCellHfCollision(); }
    void SetupCellHfCollision();
    void FreeCellHfCollision();
    NiAVObject *Pick(bhkPickData &arResult);
    bool GetLandHeight(const NiPoint3 &arPos, float &arHeight);
    TESRegionList *GetRegionList(bool abCreateIfNotFound);
    void SetRegionList(TESRegionList *apList);
    float GetExteriorWaterHeight();
    bool GetWaterHeight(const NiPoint3 &arPos, float &arHeight, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > *aphOutWaterRef);
    void SetWaterHeight(float afWaterHeight);
    BGSMusicType *GetMusicType();
    void SetMusicType(BGSMusicType *apType);
    void SetAcousticSpace(BGSAcousticSpace *apSpace);
    BGSAcousticSpace *GetAcousticSpace();
    TESRegion *GetSkyRegion() const;
    TESImageSpace *GetImageSpace() const;
    void SetImageSpace(TESImageSpace *apImageSpace);
    const ImageSpaceBaseData &GetImageSpaceBaseData();
    const ImageSpaceLUTData *GetImageSpaceLUTData(ImageSpaceLUTData *apInteriorOut);
    BGSGodRays *GetGodRays() const;
    TESWaterForm *GetWaterType() const;
    void SetWaterType(TESWaterForm *apWater);
    bool IsSkyCell() const { return CheckFormFlags(0x2000); }
    void SetSkyCell(bool abVal) { SetFormFlags(0x2000, abVal); }
    void CheckSkyCellActorsProcessLevel();
    static float QSkyCellRefProcessDistanceMult() { return 1e+01f; }
    bool GetInterior() const { return (sCellFlags & 0x1) ? true : false; }
    void SetInterior(bool abVal);
    bool GetShowSky() const { return (sCellFlags & 0x80) ? true : false; }
    void SetShowSky(bool);
    bool GetUseSkyLighting() const { return (sCellFlags & 0x100) ? true : false; }
    void SetUseSkyLighting(bool);
    bool GetSkyLightShadows() const { return ((sCellFlags & 0x100) ? true : false) && ((sCellFlags & 0x800) ? true : false); }
    void SetSkyLightShadows(bool);
    bool GetSkyLightDistantLODOnly() const { return ((sCellFlags & 0x100) ? true : false) && ((sCellFlags & 0x1000) ? true : false); }
    void SetSkyLightDistantLODOnly(bool);
    bool GetPublic() { return (sCellFlags & 0x20) ? true : false; }
    void SetPublic(bool abVal);
    bool GetTempPublic() { return (sCellFlags & 0x40) ? true : false; }
    void SetTempPublic(bool abVal);
    bool GetPublicState();
    bool GetWarnToLeave() const { return (sCellFlags & 0x200) ? true : false; }
    void SetWarnToLeave(bool abVal);
    bool GetFullySeen() { return (sCellFlags & 0x1) ? true : false; }
    void SetFullySeen(bool abVal);
    bool GetHidden() const { return (sCellFlags &0x400) ? true : false; }
    void SetHidden(bool);
    bool GetOffLimits();
    void SetOffLimits(bool abVal);
    bool HasWater() { return (sCellFlags & 0x2) ? true : false; }
    void SetHasWater(bool abNewbool) {
        if (abNewbool)
            sCellFlags |= 0x2;
        else
            sCellFlags &= ~0x2;
    }
    bool GetAutoWaterLoaded() { return bAutoWaterLoaded; }
    void SetAutoWaterLoaded(bool abVal) { bAutoWaterLoaded = abVal; }
    bool GetCantWaitHere();
    void SetCantWaitHere(bool abVal);
    bool CantTravelFrom();
    void SetCantTravelFrom(bool abVal);
    bool PlayerFollowersCantWarpHere() const;
    void SetPlayerFollowersCantWarpHere(bool abVal);
    void SetHideLand(unsigned int aiQuad, TESObjectCELL::QUAD_HIDE_STATE aeState);
    TESObjectCELL::QUAD_HIDE_STATE GetHideLand(const NiPoint3A &aiQuad) const;
    TESObjectCELL::QUAD_HIDE_STATE GetHideLand(unsigned int aiQuad) const;
    static bool CheckRefWants3D(const TESObjectCELL *apCell, const TESObjectREFR *apRef);
    void QueueReferences(bool abHighPriorityOnly);
    void UpdateFadeNodes();
    const BSTSet<TESObjectREFR *, BSTScatterTableDefaultHashPolicy> *GetCombinedRefSet() const;
    void ForEachDecalRef(TESObjectCELL::IDecalRefFunctor &arFunctor) const;
    bool HasReferences() const { return ReferencesA.QSize() != 0; }
    bool HasUndeletedReferences() const;
    int GetReferenceCount() const { return ReferencesA.QSize(); }
    bool ContainsReference(const NiPointer<TESObjectREFR> &aspRef) const;
    void CollectRefCounts(bool abCountDeleted, unsigned int &aiOutAll, unsigned int *apOutCounts);
    void ClearRefList();
    void RemoveReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > apRef);
    void RemoveReference(TESObjectREFR *apRef);
    void AddReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > apRef, bool abOnTop);
    void AddReference(TESObjectREFR *apRef, bool abOnTop);
    void AttachReference3D(TESObjectREFR *apRef, bool abOnTop, bool abQueueAttach);
    bool QHasMaxHeightData() const;
    bool GetMaxHeightAtPoint(const NiPoint3 &aPoint, float &afOutMaxHeight) const;
    void FindQualifyingMaxHeightLocationsFromPoint(const NiPoint3 &arPointC, const float afRadiusMinC, const float afRadiusMaxC, const float afHeightMaxC, BSScrapArray<NiPoint3> &arLocationsA) const;
    bool GetMaxHeight(float &arHeightOut) const;
    void BuildCollectedObjectsForRefs();
    void FillNodeToPortalGraphRefMap(BSTScrapHashMap<NiNode *, TESObjectREFR *> &arNodeToPortalGraphRefMap);
    static unsigned int QNonOccluderCombinedObjectBit();
    unsigned int CalcCollectedObjectKeyForRef(const TESObjectREFR &arRef, const BSTScrapHashMap<NiNode *, TESObjectREFR *> &arNodeToPortalGraphRefMap);
    unsigned int GetCombinedObjectLevelsXY() const;
    unsigned int GetCombinedObjectLevelsZ() const;
    static void QueueAttachChild(TESObjectREFR *apRef, NiNode *apParent, bool aMultiboundTest);
    static void UnqueueAttachChild(TESObjectREFR *apRef);
    static void PerformQueuedChildAttaches();
    static bool DispatchQueuedChildAttachesToJobs(BSJobs::JobList &arJobList);
    static void QueueAnimatedRefOperation(TESObjectREFR *apRef, bool abAdd);
    static void PerformQueuedLoadedRefArrayOperations();
    static void QueueMovingRefOperation(TESObjectREFR *apRef, bool abAdd);
    void AddAnimatedRef(TESObjectREFR *apRef);
    void RemoveAnimatedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, TESObjectREFR &arRef, bool abCheckQueue);
    void KillRefVelocities(TESObjectREFR &arRef);
    void UpdateAnimatedRefs(float) const;
    void AddFlickeringLight(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    unsigned int GetNumAnimatedRefs() const;
    void AddEmittanceRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void RemoveEmittanceRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void AddSkyActorRef(Actor *apActor);
    void RemoveSkyActorRef(Actor *apActor);
    void AddActivatingRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void RemoveActivatingRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void RemoveFlightAvoidArea(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void AddWaterRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void RemoveWaterRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void RemoveAutoWaterFromWaterCollisionManager();
    bool AddDecalRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void RemoveDecalRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void UpdateAllDecals();
    void ApplyAllDecals();
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > *GetWaterRefList();
    BSMultiBoundNode *AddMultiBoundRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, bool abIsOverlapped);
    BSMultiBoundNode *GetMultiBoundNode(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    BSMultiBoundNode *FindParentMultiBoundNode(TESObjectREFR *apRef);
    void AttachMultiBoundNodes();
    void SetDecalsQueued(bool abQueued);
    void AddObstaclesAndDoors();
    void RemoveObstaclesAndDoors();
    void RegisterAllWaterRefs();
    void UnregisterAllWaterRefs();
    void ChangeProcessLevel(bool abChangeLevel, bool abForceLastSeenTime);
    void ProcessActorsAnimPose();
    static TESObjectREFR *PickRandomTeleportDoorInSpace(TESForm *apDoorSpace, TESForm *apTargetSpace, TESObjectREFR **appOutBackUp);
    void SaveGameTest();
    void ResetSounds();
    BSSimpleList<TESObjectREFR *> *GetDestructibleObjectList();
    NiAVObject *AddLocationMarker(const NiPoint3 &arLocation, const char *apName, const NiColorA *apColor);
    void ClearLocationMarkers();
    void AddWaterObject(BGSWaterCollisionManager::BGSWaterUpdateI &arWater);
    void RemoveWaterObject(BGSWaterCollisionManager::BGSWaterUpdateI &arWater);
    void SetAutoWater(BGSWaterCollisionManager::AutoWater *apWater);
    BGSWaterCollisionManager::AutoWater *QAutoWater() const;
    void SetWaterObjectsDisabled(bool abDisabled);
    void ClearWaterObjects();
    void ClearReference3D();
    void AddMapMarkersToList(BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > &arOutArray);
    void AddMapMarkersToList(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> &arOutArray);
    void AttachLights(bool abAttach);
    unsigned int GetLightCount();
    void UpdateReferences3DandProcess();
    void UpdateTrees();
    void AttachModels(bool abSetupMopp);
    void CalcRefCenterPoint(NiPoint3 &aOutCenter);
    void UpdateActivateParents();
    void AssignPersistentRefsToCellsInWorld(TESWorldSpace *apWorld);
    void AssignPersistentRefsToCell(TESObjectCELL *apCell);
    void AddFurnitureToList(BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > *);
    void AddReferenceSimple(TESObjectREFR *apRef);
    static bool EnumReferencesCloseToPointFromInterior(TESObjectCELL *apStartInt, const NiPoint3 &aPoint1, float afRadius1, const NiPoint3 &aPoint2, float afRadius2, bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData);
    bool EnumReferencesCloseToPoint(const NiPoint3 &aPoint1, float afRadius1, const NiPoint3 &aPoint2, float afRadius2, bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData);
    void BuildTeleportDoorList(BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> &arOutArray);
    unsigned int FindTeleportDoorsForLocation(const NiPoint3 &arLocation, float afRadius, BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> &arRetDoors);
    void BuildLocalMapDoorList(BSScrapList<NiPointer<TESObjectREFR> > &arDoors);
    TESObjectREFR *GetFirstRefr(TESObject *apObjectID, bool abSkipDeleted);
    TESObjectREFR *GetFirstRefr(char *apObjectID, bool abSkipDeleted);
    TESObjectREFR *GetFirstRefr();
    TESObjectREFR *GetFirstRefrType(unsigned char aType, bool abSkipDeleted);
    void GetCOCPlacementInfo(NiPoint3 &aOutPos, NiPoint3 &aOutRot, bool abAllowCellLoad);
    void DetermineCOCPlacement(NiPoint3 &aOutPos, NiPoint3 &aOutRot);
    void AddDecal(DECAL_CREATION_DATA &arDecalData, bool abForceAdd);
    TESWorldSpace *GetWorldSpace() const { return (sCellFlags & 0x1) ? 0 : pWorldSpace; }
    void SetWorldSpace(TESWorldSpace *apWorld);
    void ChangeWorldSpace(TESWorldSpace *apWorld);
    unsigned int GetTempDataOffset(TESFile *apFile);
    void SetTempDataOffset(TESFile *apFile, unsigned int auiOffset);
    unsigned int GetInteriorOffset(TESFile *apFile);
    void SetInteriorOffset(TESFile *apFile, unsigned int auiOffset);
    void HandleExpiredReferences();
    static unsigned int GetHoursToClearCorpses();
    static unsigned int GetHoursToRespawnCell();
    static unsigned int GetHoursToRespawnCellCleared();
    bool GetLocationCleared();
    static bool CheckShouldReset(unsigned int auiCurrentTime, unsigned int auiLastSeenTime, bool abCleared);
    void GetLocalMapTexturePath(BSStringT<char, -1, DynamicMemoryManagementPol> &aString);
    void GetExteriorLocalMapTextureName(BSStringT<char, -1, DynamicMemoryManagementPol> &aString);
    void GetInteriorLocalMapTextureName(BSStringT<char, -1, DynamicMemoryManagementPol> &aString);
    bool LineSegmentIntersectsCell(const NiPoint3 &aStartPt, const NiPoint3 &aEndPt);
    float GetDistanceFromPoint(const NiPoint3 &aPos);
    float GetScaleBasedOnLocation(TESRegionPoint *apTest, REGION_DATA_ID aID, TESRegionObjectBase *apObjectBase);
    bool IsDefault();
    int RemoveDuplicateReferences();
    int RemoveDuplicateReferences(TESObjectREFR *apRefr1);
    bool IsPointInCellExterior(const NiPoint3 &aPt);
    virtual bool IsParentForm();
    virtual bool IsFormTypeChild(unsigned char aeType);
    static bool IsFormTypeCellChild(unsigned char aeType);
    static bool IsFormCellChild(FORM *apFORM);
    virtual void SetAltered(bool abAltered);
    unsigned short QVisCalcDate() const { return usVisCalcDate; }
    unsigned short QPreCombineDate() const { return usPreCombineDate; }
    void ClearPreCalcedData();
    bool QNoPreVis() const { return CheckFormFlags(0x80); }
    static bool FindReferenceInFile(TESFile *apFile, unsigned int aiRefID);
    static bool FindLandDataInFile(TESFile *apFile);
    static void ClearOptimizationDataForCell(TESObjectCELL *apCell);
    TESObjectREFR *GetLootBag();
    TESObjectREFR *CreateLootBagAtRef(TESObjectREFR *apRef);
    void FillLootBag(TESObjectREFR *apBagRef);
    static bool CheckNeedLootBag();
    virtual bool FindInFileFast(TESFile *apFile);
    bool LoadAllTempData();
    bool LoadTempDataFromFile(TESFile *apFile);
    void UnLoadAllTempData();
    bool GetHasTempData();
    void SetHasTempData(bool abVal);
    void GetVisibilityFilename(char *apOutBuffer, unsigned int auiBufferSize) const;
    void QueueVisibilityData();
    void LoadAndAttachVisibilityData();
    void UnloadVisibilityData();
    void LoadedVisibleDistantRef(TESObjectREFR *apRef);
    bool QReadyToHideLOD();
    static void SkipVisibleDistantFadeForLoadedCells();
    static bool GetLoadingTempData();
    static void SetLoadingTempData(bool abVal);
    static void RenderTestCell(TESObjectCELL *apCell, TESObjectCELL::RENDER_TEST_DATA *apTestData, NiPoint3 *apTestCoord);
    static bool RenderTestPos(TESObjectCELL *apCell, const NiPoint3 &aTestPos, TESObjectCELL::RENDER_TEST_DATA *apTestData);
    static bool RenderTestPosRot(TESObjectCELL *apCell, const NiPoint3 &aTestPos, const NiMatrix3 &aTestRot, TESObjectCELL::RENDER_TEST_DATA *apTestData);
    static void DefaultRenderTestCallback(TESObjectCELL::RENDER_FAILURE_DATA *, void *);
    static void SaveRenderFailureData(TESObjectCELL::RENDER_FAILURE_DATA *apFailureData);
    static void LoadRenderFailureData(BSFile *apFile, BSSimpleList<TESObjectCELL::RENDER_FAILURE_DATA *> *apOutList);
    static void SaveBetaCommentData(TESObjectREFR *apRef, const NiPoint3 &arCameraPosition, const NiPoint3 &arCameraOrientation, BSStringT<char, -1, DynamicMemoryManagementPol> &aComment);
    NiNode *GetChildNode(TESObjectCELL::CELLNODE aeIndex) const {
        NiNode *pn = Get3D();
        return pn && aeIndex < pn->GetArrayCount() ? static_cast<NiNode *>(pn->GetAt(aeIndex)) : 0;
    }
    NiNode *ActorNode() const { return GetChildNode(CN_ACTOR); }
    NiNode *MarkerNode() const { return GetChildNode(CN_MARKER); }
    NiNode *StaticNode() const { return GetChildNode(CN_STATIC); }
    NiNode *DynamicNode() const { return GetChildNode(CN_DYNAMIC); }
    NiNode *GetLandNode(unsigned int aiQuad) const {
        NiNode *pland = GetChildNode(CN_LAND);
        return pland ? static_cast<NiNode *>(pland->GetAt(aiQuad)) : 0;
    }
    NiNode *OcclusionPlaneNode() const;
    NiNode *LightMarkerNode() const;
    NiNode *SoundMarkerNode() const;
    NiNode *CombinedObjectNode() const;
    static bool IsNodeCulled(TESObjectCELL::CELL_CULL_NODE aiNode) { return iNodeCullFlags & (1 << aiNode); }
    static void SetNodeCulled(TESObjectCELL::CELL_CULL_NODE aiNode, bool abVal) {
        if (abVal)
            iNodeCullFlags |= 1 << aiNode;
        else
            iNodeCullFlags &= ~(1 << aiNode);
    }
    void CullNonMarkerNodeMarkers(bool abCull);
    void CullNonCollectibleRefs(bool);
    void SetState(TESObjectCELL::CELL_STATE aeState) { cCellState = aeState; }
    TESObjectCELL::CELL_STATE GetState() const { return static_cast<TESObjectCELL::CELL_STATE>(cCellState); }
    bool GetNotLoaded() const { return cCellState == 0; }
    bool GetLoadingData() const { return cCellState == 2; }
    bool GetLoading() const { return cCellState == 3; }
    bool GetLoaded() const { return cCellState == 4; }
    bool GetAttaching() const { return cCellState == 7; }
    bool GetAttached() const { return cCellState == 8; }
    bool GetDetaching() const;
    bool GetUnloading() const { return cCellState == 1; }
    bool QSafeForEnumeration() const { return cCellState != 1 && cCellState != 2 && cCellState != 3; }
    bool GetCellDetached() { return bCellDetached; }
    void Detach(bool abDetachHavok, bool abDetachingDuringCellUnload);
    static BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > *GetAutoWaterReflectList();
    static BSNonReentrantSpinLock *GetAutoWaterListLock();
    void InitHavok();
    void UpdateHavokCamera(NiCamera *apCamera);
    float GetNorthRotation();
    virtual bool CheckSaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
    void ClearPersistentRef3D();
    void AdjustCoordForNorthRotation(const NiPoint3 &aStartCoord, NiPoint3 &aOutCoord, bool abClockwise);
    SeenData *GetSeenData() const;
    void ClearSeenData();
    static void UpdateSeenDataForPlayerLoc(const NiPoint3 &aWorldCoord, TESObjectCELL *apParentCell);
    void UpdateSeenData(const NiPoint3 &aCoord);
    IntSeenData *GetIntSeenSection(char acSectionX, char acSectionY, bool abCreate);
    static float GetSeenDataUpdateRadius() { return 1024.0f; }
    static int GetSeenValue(const NiPoint3 &aCoord);
    bool IsRefListLocked();
    void UpdateAllRefsLoaded();
    bool GetAllRefsLoaded() const;
    void SetAllRefsLoaded();
    int GetQueuedRefCount() const;
    void ClearQueuedRefCount();
    void IncQueuedRefCount();
    void DecQueuedRefCount();
    int GetCriticalQueuedRefCount() const;
    void ClearCriticalQueuedRefCount();
    void IncCriticalQueuedRefCount();
    void DecCriticalQueuedRefCount();
    int GetQueuedDistantRefCount() const;
    void ClearQueuedDistantRefCount();
    void IncQueuedDistantRefCount(TESObjectREFR *apRef);
    void DecQueuedDistantRefCount(TESObjectREFR *apRef);
    void AttachObjectToMultibounds(TESObjectREFR *ahRef, bool aForceRoomTest, bool aMultipleRoomTest);
    void AttachObjectToMultibounds(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, bool aForceRoomTest, bool aMultipleRoomTest);
    void CullChildrenOfMultibounds(bool abCull, TESObjectCELL::CELL_CULL_NODE aeAsProxyForNode);
    BSPortalGraph *GetPortalGraph() const;
    void SetPortalGraph(BSPortalGraph *apPortalGraph);
    BSPortalGraph *CreatePortalGraph();
    void ClearPortalGraph();
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, NiPointer<BSMultiBoundNode>, BSTDefaultScatterTable> *GetMultiboundRefMap();
    BSTHashMap<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTDefaultScatterTable> *GetRefMultiboundMap();
    void SetLightingTemplate(BGSLightingTemplate *apTemplate);
    BGSLightingTemplate *GetLightingTemplate() const;
    unsigned int GetLightingTemplateInheritanceFlags();
    bool GetLightingTemplateInheritanceFlag(unsigned int aiFlag) const;
    void SetLightingTemplateInheritanceFlag(unsigned int aiFlag, bool abVal);
    BGSTerrainVisibilityData *GetVisibilityData();
    void GetPrecomputedVisibilityData(BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount> &arspOUTVisibilityData);
    bool HasPrecomputedVisibilityData() const;
    void ActivateAllSubmergedReferencesIslands();
    unsigned int HasRootVisibilityCellID() const;
    unsigned int GetRootVisibilityCellID() const { return RootVisibilityCellID != 0xFFFFFFFF ? RootVisibilityCellID : GetFormID(); }
    void SetRootVisibilityCellID(const unsigned int);
    void QueueGrassData();
    bool LoadGrassData();
    BSTArray<CellGrassData *, BSTArrayHeapAllocator> *GetGrassHandleArray(bool abCreate) {
        return QExtra().GetGrassHandleArray(abCreate);
    }
    CellGrassData *GetGrassData(BSInstanceTriShape *apTriShape);
    void ShowGrass(bool abShow);
    void SetAddGrassTask(AddCellGrassTask *apAddGrassTask);
    void GetAddGrassTask(NiPointer<AddCellGrassTask> &arTask) { QExtra().GetAddGrassTask(arTask); }
    NiPoint3 GetAutoWaterLinearVelocity();
    NiPoint3 GetAutoWaterRotationalVelocity();
    const ExtraDataList &QExtra() const { return *spExtraList.GetPtr(); }
    ExtraDataList &QExtra() { return *spExtraList.GetPtr(); }
    static unsigned int QMaxHeightXYGranularity() { return 128; }
    static void KillSDM();
    void DetachHavokForReferences();
    void DetachHavokForActors();
private:
    bool GetWaterHeightForLoadedData(LOADED_CELL_DATA *apLoadedData, bhkWorld *apWorld, const NiPoint3 &arPos, float &arHeight, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > *aphOutWaterRef) const;
    LOADED_CELL_DATA *GetLoadedData() { return pLoadedData; }
    void SaveReferences(TESFile *);
    void AttachToWorldRefHelper(const NiPointer<TESObjectREFR> &arspRef, bool abPreLoading) const;
    void DetachRefHelper(const NiPointer<TESObjectREFR> &arspRef, BSTObjectArena<NiPointer<TESObjectREFR>, BSTObjectArenaScrapAlloc, 32> &arOutObstaclesToRemove, BSTObjectArena<NiPointer<TESObjectREFR>, BSTObjectArenaScrapAlloc, 32> &arOutDoorsToRemove) const;
    bool AttachObjectToRoom(TESObjectREFR *apRef, NiAVObject *apRef3D, TESObjectREFR *apBoundRef, bool &arFoundRoom, bool aMultipleRoomTest);
    bool AttemptNearbyRoomAttach(TESObjectREFR *apRef, NiAVObject *apRef3D, BSTScrapSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > &arMultiboundsExamined, bool &arFoundRoom);
    bool AttemptMultiboundRefMapAttach(TESObjectREFR *apRef, NiAVObject *apRef3D, bool aFindMultibound, bool aForceRoomTest, bool aMultipleRoomTest, BSTScrapSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > &arMultiboundsExamined, bool &arFoundRoom);
    void PerformCellNodeAttach(TESObjectREFR *apRef, NiNode *apParent, bool aMultiboundTest);
    static void PerformCellNodeAttachHelper(TESObjectREFR &aRef, NiNode *apParent, bool aMultiboundTest);
    void AddMovingRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void RemoveMovingRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void CellRefLockEnter();
    void CellRefLockLeave();
    void CreateLoadedData();
    void FreeLoadedData();
    static void InitStatics();
    static void KillStatics();
    static void InitQueuedAttachSystem();
    static void KillQueuedAttachSystem();
    static bhkWorld *CreateWorld(NiPoint3 &arCenter, TESObjectCELL *apCell);
    static void MoveExteriorWorld(const NiPoint3 &arCenter);
    void DetachHavok(const NiPointer<TESObjectREFR> &arspRef) const;
    void DetachHavok();
    void ProcessAddonNodesForRefs(bool abAttach);
    float GetMaxHeightBase() const;
    const unsigned char *GetMaxHeightDeltas() const;
public:
    template <class Functor>
    void ForEachCombinedObjectRoot(const Functor &arFunc) const {
        if (pLoadedData)
            pLoadedData->PreCombinedA.ForEach(arFunc);
    }

    template <class Functor>
    void ForEachAttachedTransitionCell(const Functor &arFunc) {
        if (pLoadedData)
            pLoadedData->AttachedTransitionCellA.ForEach(arFunc);
    }

    // From the last one to the first: a functor can remove the reference that it gets.
    template <class Functor>
    BSContainer::ForEachResult ForEachReference(Functor &aFunc) {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> lock(kSpinLock);
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (int i = ReferencesA.QSize() - 1; i >= 0 && eresult == BSContainer::Continue; --i)
            eresult = aFunc(ReferencesA[i]);
        return eresult;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachReference(const Functor &aFunc) {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> lock(kSpinLock);
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (int i = ReferencesA.QSize() - 1; i >= 0 && eresult == BSContainer::Continue; --i)
            eresult = aFunc(ReferencesA[i]);
        return eresult;
    }

    template <class Functor>
    void ForEachCombinedRef(const Functor &arFunctor) const {
        const BSTSet<TESObjectREFR *, BSTScatterTableDefaultHashPolicy> *pcombinedRefSet = GetCombinedRefSet();
        if (pcombinedRefSet) {
            pcombinedRefSet->ForEach([&](TESObjectREFR *apRef) -> BSContainer::ForEachResult {
                arFunctor(apRef);
                return BSContainer::Continue;
            });
        }
    }

    template <class Functor>
    void ForEachFlightAvoidArea(const Functor &arFunc) const {
        if (pLoadedData)
            pLoadedData->FlightAvoidAreasA.ForEach(arFunc);
    }
public:
    static const unsigned int uiTypeID = CELL_ID;
private:
    static const TESObjectCELL *pOptWorldSearchCell;
    static TESWorldSpace *pOptWorldFound;
    static int iNodeCullFlags;
    static SettingT<GameSettingCollection> sDefaultCellName;
    static SettingT<GameSettingCollection> fSeenDataUpdateRadius;
    static SettingT<GameSettingCollection> iHoursToClearCorpses;
    static SettingT<GameSettingCollection> iHoursToRespawnCell;
    static SettingT<GameSettingCollection> iHoursToRespawnCellCleared;
    static SettingT<GameSettingCollection> fSkyCellRefProcessDistanceMult;
    static SettingT<GameSettingCollection> sDefaultInteriorCubeMapName;
    static float fLodFadeTime;
    static float fLodFadeThreshold;
    static float fLodFadeInThreshold;
    static float fLodFadeOutThreshold;
    static bool bLoadingTempData;
    static BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > AutoWaterReflectList;
    static BSNonReentrantSpinLock AutoWaterListLock;
    static const unsigned int uiMAX_CELL_NAME_LENGTH = 33;
    static const unsigned int sMaxHeightXYGranularity = 128;
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
private:
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    union {
        void *pCellData;
        EXTERIOR_DATA *pCellDataExterior;
        INTERIOR_DATA *pCellDataInterior;
    };
    TESObjectLAND *pCellLand;
    float fWaterHeight;
    NavMeshArray *pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;
    BSTSmartPointer<BGSWaterCollisionManager::AutoWater, BSTSmartPointerIntrusiveRefCount> spAutoWater;
    BSTSet<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultHashPolicy> WaterSet;
    BSSpinLock kSpinLock;
    union {
        TESWorldSpace *pWorldSpace;
        unsigned int iTempDataOffset;
    };
    LOADED_CELL_DATA *pLoadedData;
    BGSLightingTemplate *pLightingTemplate;
    BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > hVisibilityData;
    unsigned int RootVisibilityCellID;
    unsigned short usVisCalcDate;
    unsigned short usPreCombineDate;
};

struct CellAttachDetachEvent {
    enum EVENT_TYPE {
        PRE_CELL_ATTACH,
        POST_CELL_ATTACH,
        PRE_CELL_DETACH,
        POST_CELL_DETACH,
    };
private:
    CellAttachDetachEvent(const CellAttachDetachEvent &);
public:
    CellAttachDetachEvent(TESObjectCELL &arCell, CellAttachDetachEvent::EVENT_TYPE aeType) : rCell(arCell), eType(aeType) {}
private:
    const CellAttachDetachEvent &operator=(const CellAttachDetachEvent &);
public:
    TESObjectCELL &rCell;
    CellAttachDetachEvent::EVENT_TYPE eType;
};
