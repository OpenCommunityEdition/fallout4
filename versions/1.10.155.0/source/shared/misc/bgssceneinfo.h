#pragma once
#include "bsshader/bsshaderproperty.h"
#ifdef BETAVERSION
#include "bsmain/setting.h"
#endif

class BGSSceneInfo;
class BSGeometry;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiNode;
class NiTexture;
class TESForm;
class TESObjectREFR;
struct SCENE_INFO_DATA_STRUCT;
template <class T, class U> class BSPointerHandle;
template <class T, class U> class BSTArray;
template <class T, class U> class NiTMap;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> class BSSimpleList;
template <int T, int U> class BSUntypedPointerHandle;

enum SCENE_INFO_DATA {
    SID_REFERENCE_COUNT,
    SID_ACTOR_REF_COUNT,
    SID_ACTIVE_REF_COUNT,
    SID_UNIQUE_ANIM_COUNT,
    SID_PARTICLES_COUNT,
    SID_EMITTERS_COUNT,
    SID_GEOMETRY_COUNT,
    SID_TRIANGLE_COUNT,
    SID_WATER_COUNT,
    SID_GEOMETRY_MEM,
    SID_TEXTURE_MEM,
    SID_WATER_MEM,
    SID_LIGHT_COUNT,
    SID_LIGHT_COUNT_EXCESS_GEOM,
    SID_DECAL_COUNT,
    SID_HAVOK_FACE_COUNT,
    SID_MATERIAL_COUNT,
    SID_COUNT,
};

struct SCENE_INFO_DATA_STRUCT {
    SCENE_INFO_DATA_STRUCT() {
        for (unsigned int i = 0; i < 17; ++i)
            pData[i] = 0;
    }
    unsigned int pData[17];  // 0x0
};

class BGSSceneInfo {
public:
    class TextureUse : public BSShaderProperty::ForEachVisitor {
    public:
        TextureUse() {}
        virtual int operator()(NiTexture * apTexture);
    };
    virtual ~BGSSceneInfo();
    BGSSceneInfo();
    unsigned int GetSceneData(SCENE_INFO_DATA aeIndex);
    float GetSceneDataPercent(SCENE_INFO_DATA aeIndex);
    void SetSceneData(SCENE_INFO_DATA aeIndex, unsigned int aiVal);
    static const char * GetSceneDataName(SCENE_INFO_DATA aeIndex);
    TESForm * GetAssociatedForm();
    void SetAssociatedForm(TESForm * apForm);
    bool GetInterior();
    void CollectSceneDataFromAddonNodes();
    void CollectSceneDataFromNode(NiNode * apNode, bool abIncludeAddonNodes, bool abTrackActors);
    void CollectSceneDataFromNodeArray(NiNode ** apNodeArray, unsigned int aiNodeCount, bool abIncludeAddonNodes);
    void CollectSceneDataRecursive(NiAVObject * ap3D, SCENE_INFO_DATA_STRUCT * pStructToFill, bool abTrackActors, NiAVObject * apParent);
    static void CollectSceneDataForLoadedArea(float & afOutTNumber, float & afOutMNumber, bool abCollectTextures, bool abIncludeAddonNodes);
    static void CollectMemoryDataForStandaloneNode(NiNode * apNode, unsigned int & auiGeometryMemory, unsigned int & auiTextureMemory);
    float CalcMsUsage();
    float GetMsUsage(SCENE_INFO_DATA aeIndex);
    float CalcTNumber();
    float GetMaxBudgetPercentage();
    static unsigned int GetBudgetCap(SCENE_INFO_DATA aeIndex, bool abInterior);
    static void ReloadBudgetCaps();
    static unsigned int GetLoadedAreaNonActorMemoryBudgetCap();
    static unsigned int GetActorMemoryBudgetCap();
    static void BuildMNumberString(float afMnumber, BSStringT<char, -1, DynamicMemoryManagementPol> & aOutText, bool abForActor);
    static void ClearTextureUserMap();
    static void ClearAnimated3DList();
    static void SetAggregateInstances(bool);
    static bool GetAggregateInstances() { return bAggregateInstances; }
    static void SetIncludeAddons(bool);
    static bool GetIncludeAddons();
    static NiTMap<NiTexture *, bool> * pTextureIgnoreMap;
    static NiTMap<BSGeometry *, bool> * pGeometryIgnoreMap;
    static NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, bool> * pReferenceIgnoreMap;
protected:
    static bool bAggregateInstances;
    static bool bIncludeAddons;
    static BSSimpleList<BGSSceneInfo *> CellInfoList;
    static BSSimpleList<BGSSceneInfo *> CellChildInfoList;
    static NiTMap<BSGeometry *, bool> GeometryTracker;
    static BSSimpleList<unsigned int> Animated3DList;
    static BSTArray<SCENE_INFO_DATA_STRUCT, BSTArrayHeapAllocator> SceneDataAddonNodes;
    SCENE_INFO_DATA_STRUCT SceneData;  // 0x8
    TESForm * pAssociatedForm;  // 0x50
};

#ifdef BETAVERSION
struct BGSSceneInfoMapManager {
    static void KillSDM();
};
#endif

#ifdef BETAVERSION
class INISettingCollection;

struct SCENE_INFO_INFO {
    const char *pSceneInfoName;
    SettingT<INISettingCollection> *pSceneInfoThreshhold;
    SettingT<INISettingCollection> *pSceneInfoThreshholdInterior;
    SettingT<INISettingCollection> *pSceneInfoMsCount;
    bool bMemoryRelated;
    bool bTimeRelated;
};
#endif
