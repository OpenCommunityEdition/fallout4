#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niplane.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitpointerlistsinglethread.h"
#include "gamebryo/corelibs/nimain/nitpointermap.h"

class Actor;
class BSCubeMapCamera;
class BSCullingProcess;
class BSFixedString;
class BSGeometryListCullingProcess;
class BSMultiBoundAABB;
class BSMultiBoundNode;
class BSShaderAccumulator;
class BSTArrayHeapAllocator;
class BSWaterShaderMaterial;
class INIPrefSettingCollection;
class INISettingCollection;
class NiAVObject;
class NiCamera;
class NiColorA;
class NiNode;
class NiPlane;
class NiPoint3;
class NiTexture;
class TESObjectCELL;
class TESObjectREFR;
class TESWaterDisplacement;
class TESWaterForm;
class TESWaterNormals;
class TESWaterObject;
class TESWaterReflections;
class TESWaterSystem;
class TESWorldSpace;
class WadingWaterData;
struct CubeMapSide;
template <class T, class U> class BSPointerHandle;
template <class T, class U> class BSTArray;
template <class T> class NiPointer;
template <class T> class SettingT;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }
namespace BSTextureDB { struct DBTraits; }

class WadingWaterData {
public:
    WadingWaterData() : fDisplaceOffset(NiPoint2::ZERO), fLastDisplaceOffset(NiPoint2::ZERO), fLastPosition(NiPoint3::ZERO) {}
    ~WadingWaterData() {}
    NiPoint2 fDisplaceOffset;  // 0x0
    NiPoint2 fLastDisplaceOffset;  // 0x8
    NiPoint3 fLastPosition;  // 0x10
};

class TESWaterObject : public NiRefObject {
public:
    enum eWaterObjectFlag {
        WATER_OBJECT_FLAG_VISIBLE = 1,
        WATER_OBJECT_FLAG_LOD,
        WATER_OBJECT_FLAG_NO_DISPLACEMENTS = 4,
        WATER_OBJECT_FLAG_PROCEDURAL_WATER = 8,
    };
    TESWaterObject(NiAVObject * apObj);
    virtual ~TESWaterObject();
    void SetPosition(const NiPoint3 & arPos);
    bool GetFlag(TESWaterObject::eWaterObjectFlag aeFlag) const { return (ucFlags & aeFlag) != 0; }
    void SetFlag(TESWaterObject::eWaterObjectFlag aeFlag, bool abSetting) {
        if (abSetting)
            ucFlags |= aeFlag;
        else
            ucFlags &= ~aeFlag;
    }
    unsigned int QFlags() const;
    NiPlane kWaterPlane;  // 0x10
    NiPointer<NiAVObject> spWaterObject;  // 0x20
    NiPointer<NiAVObject> spWaterRipplesObject;  // 0x28
    TESWaterForm * pWaterType;  // 0x30
    NiPointer<TESWaterReflections> spWaterReflections;  // 0x38
    NiPointer<TESWaterNormals> spWaterNormals;  // 0x40
    NiPointer<TESWaterDisplacement> spWaterDisplacement;  // 0x48
    BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator> MultiBoundShapeA;  // 0x50
private:
    unsigned char ucFlags;  // 0x68
};

struct ReflectedObject {
    ReflectedObject(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
    ReflectedObject();
    ~ReflectedObject();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x0
    unsigned int uiRefCount;  // 0x4
};

struct CubeMapSide {
    CubeMapSide(unsigned int);
    CubeMapSide() {}
    ~CubeMapSide() {}
    unsigned int uiSide;  // 0x0
    float fRenderTime;  // 0x4
};

class TESWaterReflections : public NiRefObject {
public:
    enum eReflectionFlag {
        REFLECTION_FLAG_DIRTY = 1,
        REFLECTION_FLAG_STATIC_CUBEMAP,
        REFLECTION_FLAG_DYNAMIC_CUBEMAP = 4,
        REFLECTION_FLAG_INTERIOR = 8,
        REFLECTION_FLAG_SILHOUETTE = 16,
        REFLECTION_FLAG_LOD_SCENE = 32,
        REFLECTION_FLAG_FULL_SCENE = 64,
        REFLECTION_FLAG_LAND = 128,
        REFLECTION_FLAG_SKY = 256,
        REFLECTION_FLAG_EXPLOSIONS = 512,
        REFLECTION_FLAG_SELECTIVE = 0x400,
        REFLECTION_FLAG_DONT_UPDATE = 0x800,
        REFLECTION_FLAG_MAP_MODE = 0x1000,
    };
    TESWaterReflections(const NiPlane & arPlane, BSWaterShaderMaterial * apMaterial, unsigned short ausFlags, const char * apReflectionTexture);
    virtual ~TESWaterReflections();
    bool Update();
    void SetStaticReflections(NiTexture * apTexture);
    NiTexture * QStaticReflections();
    bool GetFlag(TESWaterReflections::eReflectionFlag aeFlag) { return (aeFlag & usFlags) != 0; }
    void SetFlag(TESWaterReflections::eReflectionFlag aeFlag, bool abSetting) {
        if (abSetting)
            usFlags |= aeFlag;
        else
            usFlags &= ~aeFlag;
    }
    void SetPosition(const NiPoint3 & arPos);
    const NiPlane &GetReflectPlane() const { return ReflectWaterPlane; }
    bool QActiveThisFrame() { return bActiveThisFrame; }
    CubeMapSide *QCubeMapSide(unsigned int auiWhichSide) { return auiWhichSide < 6 ? &SortedCubeMapSideA[auiWhichSide] : 0; }
    static BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> ExplosionsList;
private:
    static bool bCull3rdPerson;
#ifdef BETAVERSION
public:
    bool bNothingToReflectError;  // 0x10
private:
#endif
    unsigned short usFlags;  // 0x10
    NiPlane ReflectWaterPlane;  // 0x14
    NiPointer<BSCubeMapCamera> spCubeMapCamera;  // 0x28
    NiPointer<BSShaderAccumulator> spSorter;  // 0x30
    BSCullingProcess * pCullingProcess;  // 0x38
    BSTSmartPointer<BSWaterShaderMaterial, BSTSmartPointerIntrusiveRefCount> spWaterMaterial;  // 0x40
    float fReflectionUpdateTimer;  // 0x48
    unsigned int uiCurrentCubeMapFace;  // 0x4c
    CubeMapSide SortedCubeMapSideA[6];  // 0x50
    bool bActiveThisFrame;  // 0x80
};

class TESWaterDisplacement : public NiRefObject {
public:
    enum eDisplacementFlag {
        DISPLACEMENT_FLAG_DIRTY = 1,
    };
    TESWaterDisplacement(float afHeight, TESWaterForm * apWaterType, BSWaterShaderMaterial * apMaterial);
    virtual ~TESWaterDisplacement();
    bool GetFlag(TESWaterDisplacement::eDisplacementFlag aeFlag) const { return (ucFlags & aeFlag) != 0; }
    void SetFlag(TESWaterDisplacement::eDisplacementFlag aeFlag, bool abSetting) {
        if (abSetting)
            ucFlags |= aeFlag;
        else
            ucFlags &= ~aeFlag;
    }
    void SetPosition(const NiPoint3 & arPos);
    float GetHeight() const { return fHeight; }
    TESWaterForm *GetWaterType() const { return pWaterType; }
    unsigned int GetStencilBit() const;
    unsigned int SetStencilBit();
    void ResetStencilBit() { uiStencilBit = 0; }
    NiAVObject *GetDisplacementGeometry() { return spDisplacementGeometry; }
    static unsigned int uiCurrentStencilBit;
    static NiPoint3 vLastValidPosition;
private:
    BSTSmartPointer<BSWaterShaderMaterial, BSTSmartPointerIntrusiveRefCount> spWaterMaterial;  // 0x10
    TESWaterForm * pWaterType;  // 0x18
    float fHeight;  // 0x20
    unsigned int uiStencilBit;  // 0x24
    unsigned char ucFlags;  // 0x28
    NiPointer<NiAVObject> spDisplacementGeometry;  // 0x30
};

class TESWaterNormals : public NiRefObject {
public:
    enum eNormalsFlag {
        NORMALS_FLAG_DIRTY = 1,
    };
    TESWaterNormals(TESWaterForm * apType, BSWaterShaderMaterial * apMaterial);
    virtual ~TESWaterNormals();
    void Update();
    bool GetFlag(TESWaterNormals::eNormalsFlag aeFlag) { return (ucFlags &aeFlag) != 0; }
    void SetFlag(TESWaterNormals::eNormalsFlag aeFlag, bool abSetting) {
        if (abSetting)
            ucFlags |= aeFlag;
        else
            ucFlags &= ~aeFlag;
    }
    void SetNoiseScale(float);
    float GetNoiseScale();
    TESWaterForm *GetWaterType() { return pWaterType; }
    void SetWaterMaterial(BSWaterShaderMaterial *);
    BSWaterShaderMaterial * QWaterMaterial();
private:
    unsigned char ucFlags;  // 0x10
    TESWaterForm * pWaterType;  // 0x18
    float fNoiseScale;  // 0x20
    BSTSmartPointer<BSWaterShaderMaterial, BSTSmartPointerIntrusiveRefCount> spWaterMaterial;  // 0x28
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > hNormalMap01;  // 0x30
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > hNormalMap02;  // 0x38
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > hNormalMap03;  // 0x40
};

class TESWaterSystem : public BSTSingletonSDM<TESWaterSystem, BSTSingletonSDMOpStaticBuffer> {
public:
    TESWaterSystem();
    ~TESWaterSystem();
    void UpdateWaterSystem(BSCullingProcess * apCullingProcess);
    void UpdateWaterDisplacementGeometry();
    void UpdateWaterDisplacementSimulation();
    void ResetWaterDisplacementSimulation();
    void AddWaterRecurse(NiAVObject * apScene, TESWaterForm * apWaterType, float afForcedHeight, const BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator> * apMultiBoundShapeA, bool abNoDisplacements, bool abProceduralWater);
    bool AddWater(NiAVObject * apWaterObj, TESWaterForm * apWaterType, float afForcedHeight, const BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator> * apMultiBoundShapeA, bool abNoDisplacements, bool abProceduralWater);
    void MoveWater(NiAVObject * apScene);
    void RemoveWaterRecurse(NiAVObject * apScene);
    bool RemoveWater(NiAVObject * apWaterObj);
    void DisplayWater(bool abVisible, bool abLOD, bool abInverseCull);
    bool GetUseWaterShader();
    bool GetUseWaterReflections();
    NiNode * GetWaterRoot();
    void ClearWaterRoot();
    TESWaterForm *GetCurrentWaterType() { return pCurrentWaterType; }
    void SetCurrentWaterType(TESWaterForm * apType);
    NiAVObject * GetWaterGeometry(TESObjectREFR * apWaterRef);
    bool IsWaterVisible() { return bWaterVisible; }
    bool IsWaterObjectVisible(NiAVObject * apWaterObj);
    bool ComputeWaterVisibility(TESWaterObject * apWaterObject, const NiPoint3 & arViewPoint, BSCullingProcess * apCullingProcess);
    void SetClipPlane(NiColorA, int);
    TESWaterObject * FindWaterObject(const NiPlane & arPlane, const TESWaterForm * apType);
    TESWaterObject * FindWaterObject(const NiAVObject * apWaterObj);
    TESWaterReflections * FindWaterReflection(const NiPlane & arPlane);
    TESWaterReflections * FindWaterReflectionSkyOnly();
    TESWaterReflections * FindWaterReflectionCubeMap(bool abFindStaticCubeMap);
    TESWaterNormals * FindWaterNormals(const TESWaterForm * apType);
    TESWaterDisplacement * FindWaterDisplacement(const float afHeight, const TESWaterForm * apWaterType);
    void AddLODWater(NiAVObject * apLODWater, TESWorldSpace * apWorldSpace, NiNode * apWaterLODRoot, BSMultiBoundNode * apBound, bool abLODWaterHeight);
    void RemoveLODWater(NiAVObject * apLODWater, NiNode * apWaterLODRoot, BSMultiBoundNode * apBound);
    void SetCustomWorldSpace(TESWorldSpace *apWorldSpace) { pCustomWorldSpace = apWorldSpace; }
    TESWorldSpace * GetActiveWorldSpace();
private:
    void CreateHeightMapTexture(NiCamera *);
public:
    bool EnableWaterSystem();
    bool DisableWaterSystem(bool abFreeMemory, bool abFinal);
    bool GetPlayerUnderwater() const { return bUnderWater; }
    void SetPlayerUnderwater(bool abVal) { bUnderWater = abVal; }
    float GetCameraWaterHeight() const { return fCameraWaterHeight; }
    void SetCameraWaterHeight(float);
    void SetUnderwaterVariables(bool abUnderwater, float afCameraZ);
    void ForceNextWaterUpdate() { bForceWaterUpdate = true; }
    static void UpdateWaterSystemCallback(BSGeometryListCullingProcess * apGeometryListCullingProcess);
    void SetUseWaterDisplacements(bool abFlag);
    bool GetUseWaterDisplacements() const;
    bool GetWaterEnabled() const { return bWaterEnabled; }
    bool GetUseWaterLOD() const;
    int GetLODWaterCount() const { return iLODWaterObjects; }
    void SkipNextUpdate();
    TESObjectCELL *GetLastWaterCell() { return pLastWaterCell; }
    void SetLastWaterCell(TESObjectCELL *apCell) { pLastWaterCell = apCell; }
    void AddRipple(const NiPoint3 & arPosition, float afSize);
    float GetTimeSinceLastRipplePlaced() const;
    void UpdateActorInWater(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, bool abAdd);
    void HideAllDisplacementWater();
    void ResetAllStencilBits();
    bool QWaterRipples() { return bWaterRipplesEnabled; }
    void ToggleWaterRipples(bool abEnable, float afFadeAmount);
    NiAVObject * CreateDisplacementGeometry(const NiPoint3 & arInitialPosition);
    static SettingT<INISettingCollection> bUseWater;
    static SettingT<INISettingCollection> bUseWaterShader;
    static SettingT<INISettingCollection> bUseWaterHiRes;
    static SettingT<INISettingCollection> bUseWaterHDR;
    static SettingT<INIPrefSettingCollection> bUseWaterDepth;
    static SettingT<INISettingCollection> bUsePerWorldSpaceWaterNoise;
    static SettingT<INIPrefSettingCollection> bUseWaterReflections;
    static SettingT<INISettingCollection> bUseWaterReflectionBlur;
    static SettingT<INISettingCollection> bUseCubeMapReflections;
    static SettingT<INISettingCollection> iWaterBlurAmount;
    static SettingT<INISettingCollection> bReflectExplosions;
    static SettingT<INISettingCollection> bAutoWaterSilhouetteReflections;
    static SettingT<INISettingCollection> bForceHighDetailReflections;
    static SettingT<INISettingCollection> bForceLowDetailReflections;
    static SettingT<INISettingCollection> fCubeMapRefreshRate;
    static SettingT<INISettingCollection> bReflectLODLand;
    static SettingT<INISettingCollection> bReflectLODObjects;
    static SettingT<INISettingCollection> bReflectLODTrees;
    static SettingT<INISettingCollection> bReflectSky;
    static SettingT<INIPrefSettingCollection> bUseWaterRefractions;
    static SettingT<INISettingCollection> fSurfaceTileSize;
    static SettingT<INISettingCollection> fTileTextureDivisor;
    static SettingT<INISettingCollection> fWadingWaterQuadSize;
    static SettingT<INISettingCollection> fWadingWaterTextureRes;
    static SettingT<INISettingCollection> fWaterGroupHeightRange;
    static SettingT<INISettingCollection> uMaxExteriorWaterReflections;
    static SettingT<INISettingCollection> uMaxInteriorWaterReflections;
    static SettingT<INISettingCollection> fExteriorWaterReflectionThreshold;
    static SettingT<INISettingCollection> fInteriorWaterReflectionThreshold;
private:
    static SettingT<INIPrefSettingCollection> bUseWaterDisplacements;
    static SettingT<INISettingCollection> bUseBulletWaterDisplacements;
    static SettingT<INISettingCollection> bUseWaterLOD;
    static SettingT<INISettingCollection> iAnimFPS;
public:
    BSFixedString * pTag;  // 0x8
    int iAccumulationCount;  // 0x10
    int iGlobalGetWaterGeometryCount;  // 0x14
    BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator> WaterObjects;  // 0x18
    BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator> WaterReflections;  // 0x30
    BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator> WaterNormals;  // 0x48
    BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator> WaterDisplacements;  // 0x60
private:
    float fBlendTimer;  // 0x78
    NiPoint2 fLastDisplaceOffset;  // 0x7c
    NiPointer<NiNode> spWaterRoot;  // 0x88
    TESWaterForm * pCurrentWaterType;  // 0x90
    unsigned int uiNumExteriorReflectionsAllowed;  // 0x98
    unsigned int uiNumInteriorReflectionsAllowed;  // 0x9c
    TESWorldSpace * pCustomWorldSpace;  // 0xa0
    bool bWaterEnabled;  // 0xa8
    int iLODWaterObjects;  // 0xac
    bool bUnderWater;  // 0xb0
    bool bPartiallyUnderWater;  // 0xb1
    bool bWaterVisible;  // 0xb2
    unsigned int iLastFrameCounter;  // 0xb4
    float fCameraWaterHeight;  // 0xb8
    bool bForceWaterUpdate;  // 0xbc
public:
    bool bDisplayWaterSoundPlacement;  // 0xbd
    bool bForceWaterSettings;  // 0xbe
    bool bWaterRipplesEnabled;  // 0xbf
    bool bClearDisplacementSimulation;  // 0xc0
    int iMaxActorDisplacement;  // 0xc4
    int iActiveWaterGroups;  // 0xc8
    float fTimeSinceLastRipplePlaced;  // 0xcc
    NiTPointerMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, WadingWaterData *> WadingWaterMap;  // 0xd0
    NiTPointerListSingleThread<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > > ActorsInWaterList;  // 0xf0
private:
    bool bSkipNextUpdate;  // 0x108
    TESObjectCELL * pLastWaterCell;  // 0x110
    BSSpinLock WaterLock;  // 0x118
    NiPointer<NiAVObject> spDefaultDisplacementWaterObject;  // 0x120
};
