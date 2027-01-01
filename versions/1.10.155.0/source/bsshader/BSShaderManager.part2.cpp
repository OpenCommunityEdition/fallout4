#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <math.h>
#include <string.h>
#include <new>
#include "NiRefObject.h"
#include <utility>
#include "Setting.h"

// @f4 0x1427d4f80
// BSShaderManager::Initialize   bsshadermanager.cpp:383
namespace f4m_1427d4f90 {
// Renderer start-up: loads the shader package, builds the shader sets, fills the
// shader callback tables and makes the eye cube map and the gore test texture set.

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) int etMemContextS;
void MemoryManager_UpdateInitState(MemoryManager*, int*);

static inline void* HeapAllocate(size_t size)
{
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

struct RefObject {
    virtual ~RefObject();
    virtual void DeleteThis();
    long refCount;
    uint32_t DecRefCount()
    {
        uint32_t count = _InterlockedDecrement((long*)&refCount);
        if (count == 0) DeleteThis();
        return count;
    }
};

static inline void Assign(RefObject*& slot, RefObject* const& value)
{
    RefObject* previous = slot;
    if (previous != value) {
        if (value) _InterlockedIncrement((long*)&value->refCount);
        slot = value;
        if (previous) previous->DecRefCount();
    }
}

struct ShaderStream {
    void* file;
    void* buffer;
    bool open;
    const char* name;
};

extern bool BSShaderManager_bInitialized;
extern unsigned BSShaderManager_uiGlobalShaderVersion;
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
void BSIStream_ctor(ShaderStream*, const char*, void*, bool);
void BSIStream_dtor(ShaderStream*);
void BSShader_Load(RefObject*, ShaderStream*);
RefObject* BSBloodSplatterShader_ctor(void*);
RefObject* BSDistantTreeShader_ctor(void*);
RefObject* BSParticleShader_ctor(void*);
RefObject* BSSkyShader_ctor(void*);
RefObject* BSEffectShader_ctor(void*);
RefObject* BSLightingShader_ctor(void*);
RefObject* BSUtilityShader_ctor(void*);
RefObject* BSWaterShader_ctor(void*);
RefObject* BSDFPrePassShader_ctor(void*);
RefObject* BSDFLightShader_ctor(void*);
RefObject* BSDFCompositeShader_ctor(void*);
RefObject* BSFaceCustomizationShader_ctor(void*);
extern RefObject* DAT_146721fa8;
extern RefObject* DAT_146721f70;
extern RefObject* DAT_146721f78;
extern RefObject* DAT_146721f98;
extern RefObject* BSShaderManager_pspShader;
extern RefObject* DAT_146721fa0;
extern RefObject* DAT_146721f68;
extern RefObject* DAT_146721fb0;
extern RefObject* DAT_146721f80;
extern RefObject* DAT_146721f88;
extern RefObject* DAT_146721f90;
extern RefObject* DAT_146721fb8;
void BSDFTiledLighting_InitSDM(ShaderStream*);
void BSDFDecals_Compute_InitSDM(ShaderStream*);
void BSMeshCombinerComputeShader_InitSDM(ShaderStream*);
void BSDismemberCompute_InitSDM(ShaderStream*);
void BSSkinnedDecalCompute_InitSDM(ShaderStream*);

struct EffectState { void* vtable; bool enabled; };
struct EffectList { uint8_t header[0x88]; EffectState* fxaa; };
struct ShaderManager { void* vtable; void* device; void* renderer; EffectList* effects; };
ShaderManager* ImageSpaceManager_ctor(void*);
extern ShaderManager* ImageSpaceManager_pInstance;
extern ShaderStream* BSImagespaceShader_pLoadStream;

struct Renderer;
extern Renderer BSGraphics_gRenderer;
extern Renderer BSGraphics_gState;
void BSGraphics_Renderer_LoadZPrePassShader(Renderer*, ShaderStream*);
void BSGraphics_State_CreateDefaultTextures(Renderer*);
extern const char* DAT_1438c51b8;
extern int DAT_146541f98;
extern int DAT_1438ca538;
extern int BSShadowLight_uiPrimaryResolution;
extern bool DAT_1438c4d00;
extern bool DAT_1438c4d18;
extern bool DAT_146721bd1;
extern bool DAT_146721bd2;
void BSShaderManager_RegisterStreamables();
void BSBatchRenderer_InitSDM();
void UpdateMeshLODFadeSettings();
void BSLightingShaderProperty_InitINISettings();
void BSLightingShaderMaterialLandscape_InitINISettings();
void BSLight_InitSDM();

typedef void (*ShaderCallback)();
extern ShaderCallback BSShaderAccumulator_pRegisterObjectFunc[40];
extern ShaderCallback BSShaderAccumulator_pFinishAccumulatingFunc[40];
extern "C" void BSShaderAccumulator_RegisterObject_Frozen();
void BSShaderAccumulator_RegisterObject_ScreenSplatter();
void BSShaderAccumulator_RegisterObject_LocalMap();
void BSShaderAccumulator_RegisterObject_ShadowMapOrMask();
void BSShaderAccumulator_RegisterObject_LODOnly();
void BSShaderAccumulator_RegisterObject_VatsMask();
void BSShaderAccumulator_RegisterObject_Standard();
void BSShaderAccumulator_RegisterObject_VatsQuery();
void BSShaderAccumulator_FinishAccumulating_Standard();
void BSShaderAccumulator_RegisterObject_OcclusionMap();
void BSShaderAccumulator_FinishAccumulating_VatsMask();
extern "C" void BSShaderAccumulator_FinishAccumulating_ScreenSplatter();
void BSShaderAccumulator_FinishAccumulating_ShadowMapOrMask();
void BSShaderAccumulator_FinishAccumulating_LODOnly();
void BSShaderAccumulator_FinishAccumulating_VatsMaskDebug();
void BSShaderAccumulator_FinishAccumulating_VatsQuery();
void BSShaderAccumulator_FinishAccumulating_OcclusionMap();

extern float DAT_1438cb428;
extern float BSShadowLight_fFadeDistance;
extern float BSShadowLight_fFadeDistanceSquared;
extern float DAT_1438cb440;
extern float BSShadowLight_fDirShadowDistance;
extern float BSShadowLight_fDepthBiasScale;
extern float BSShadowLight_fSecondSplitBiasScale;
extern float DAT_1438c93b0;
extern float BSShadowLight_fSunShadowBlend;
extern float DAT_1438c5040;
extern float DAT_1438c5058;
extern float DAT_146721bfc;
extern float DAT_146721c00;
int NiTexture_QLoadLevel();
void BSTextureDB_Demand(const char*, RefObject**, bool, bool, int, bool, bool, bool);
extern RefObject* DAT_146541fc8;

// One texture file name of a texture set.
struct TextureName_FUN_141b41ca0 {
    TextureName_FUN_141b41ca0();
    const char* name;
};

// The texture set base (NiObject + texture lookups).
class BSTextureSet_FUN_141b94ee0 {
public:
    BSTextureSet_FUN_141b94ee0();
    virtual ~BSTextureSet_FUN_141b94ee0();
    virtual void DeleteThis();
    virtual void* GetRTTI();
    virtual void* IsNode();
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsGeometry();
    virtual void* IsTriStrips();
    virtual void* IsTriShape();
    virtual void* IsDynamicTriShape();
    virtual void* IsSegmentedTriShape();
    virtual void* IsSubIndexTriShape();
    virtual void* IsNiGeometry();
    virtual void* IsNiTriBasedGeometry();
    virtual void* IsNiTriShape();
    virtual void* IsParticlesGeom();
    virtual void* IsParticleSystem();
    virtual void* IsLinesGeom();
    virtual void* IsLight();
    virtual void* IsBhkNiCollisionObject();
    virtual void* IsBhkBlendCollisionObject();
    virtual void* IsBhkRigidBody();
    virtual void* IsBhkLimitedHingeConstraint();
    virtual void* IsBhkNPCollisionObject();
    virtual void* IsAccumulator();
    virtual void* CreateClone(void* cloning);
    virtual void LoadBinary(void* stream);
    virtual void LinkObject(void* stream);
    virtual bool RegisterStreamables(void* stream);
    virtual void SaveBinary(void* stream);
    virtual bool IsEqual(void* object);
    virtual void ProcessClone(void* cloning);
    virtual void PostLinkObject(void* stream);
    virtual bool StreamCanSkip();
    virtual void* GetStreamableRTTI();
    virtual uint32_t GetBlockAllocationSize();
    virtual void* GetGroup();
    virtual void SetGroup(void* group);
    virtual void* IsNiControllerManager();
    virtual void AddViewerStrings(void* strings);
    virtual const void* GetTextureFilenameFS(int type);
    virtual const char* GetTextureFilename(int type);
    virtual void GetTexture(int type, void* texture, bool srgb);
    virtual void SetTextureFilename(int type, const char* name);
    long refCount;
};

// src: RTTI (vtable ??_7BSShaderTextureSet@@6B@)
class BSShaderTextureSet : public BSTextureSet_FUN_141b94ee0 {
public:
    BSShaderTextureSet() {}
    TextureName_FUN_141b41ca0 textures[10];
};

extern BSTArrayHeapAllocator BSShaderManager_DismembermentTextureArray;
extern BSTArrayBase DAT_146721b68;

struct AllocationContext {
    int previous;
    void Enter(int context) { previous = etMemContextS; etMemContextS = context; }
    void Leave() { etMemContextS = previous; }
};

class BSShaderManager {
public:
    static void Initialize();
};

// src: PC_PDB_2019 0x1427d4f90
void BSShaderManager::Initialize()
{
    AllocationContext scope;
    scope.Enter(26);
    if (!BSShaderManager_bInitialized) {
        char filename[260];
        FormatTextBuffer(filename, sizeof(filename), "SHADERSFX/Shaders%03u.fxp", BSShaderManager_uiGlobalShaderVersion);
        ShaderStream stream;
        BSIStream_ctor(&stream, filename, 0, true);
        void* storage;
        storage = HeapAllocate(0x120);
        Assign(DAT_146721fa8, storage ? BSBloodSplatterShader_ctor(storage) : 0);
        storage = HeapAllocate(0x120);
        Assign(DAT_146721f70, storage ? BSDistantTreeShader_ctor(storage) : 0);
        storage = HeapAllocate(0x120);
        Assign(DAT_146721f78, storage ? BSParticleShader_ctor(storage) : 0);
        storage = HeapAllocate(0x120);
        Assign(DAT_146721f98, storage ? BSSkyShader_ctor(storage) : 0);
        storage = HeapAllocate(0x120);
        Assign(BSShaderManager_pspShader, storage ? BSEffectShader_ctor(storage) : 0);
        storage = HeapAllocate(0x158);
        Assign(DAT_146721fa0, storage ? BSLightingShader_ctor(storage) : 0);
        storage = HeapAllocate(0x120);
        Assign(DAT_146721f68, storage ? BSUtilityShader_ctor(storage) : 0);
        storage = HeapAllocate(0x120);
        Assign(DAT_146721fb0, storage ? BSWaterShader_ctor(storage) : 0);
        storage = HeapAllocate(0x120);
        Assign(DAT_146721f80, storage ? BSDFPrePassShader_ctor(storage) : 0);
        storage = HeapAllocate(0x140);
        Assign(DAT_146721f88, storage ? BSDFLightShader_ctor(storage) : 0);
        storage = HeapAllocate(0x128);
        Assign(DAT_146721f90, storage ? BSDFCompositeShader_ctor(storage) : 0);
        storage = HeapAllocate(0x128);
        Assign(DAT_146721fb8, storage ? BSFaceCustomizationShader_ctor(storage) : 0);
        BSShader_Load(DAT_146721fa8, &stream);
        BSShader_Load(DAT_146721f70, &stream);
        BSShader_Load(DAT_146721f78, &stream);
        BSShader_Load(DAT_146721f98, &stream);
        BSShader_Load(BSShaderManager_pspShader, &stream);
        BSShader_Load(DAT_146721fa0, &stream);
        BSShader_Load(DAT_146721f68, &stream);
        BSShader_Load(DAT_146721fb0, &stream);
        BSShader_Load(DAT_146721f80, &stream);
        BSShader_Load(DAT_146721f88, &stream);
        BSShader_Load(DAT_146721f90, &stream);
        BSShader_Load(DAT_146721fb8, &stream);
        BSDFTiledLighting_InitSDM(&stream);
        BSDFDecals_Compute_InitSDM(&stream);
        BSMeshCombinerComputeShader_InitSDM(&stream);
        AllocationContext shaderContext;
        shaderContext.Enter(31);
        BSImagespaceShader_pLoadStream = &stream;
        storage = HeapAllocate(0x1b8);
        ImageSpaceManager_pInstance = storage ? ImageSpaceManager_ctor(storage) : 0;
        shaderContext.Leave();
        BSGraphics_Renderer_LoadZPrePassShader(&BSGraphics_gRenderer, &stream);
        BSDismemberCompute_InitSDM(&stream);
        BSSkinnedDecalCompute_InitSDM(&stream);
        BSShaderManager_RegisterStreamables();
        ImageSpaceManager_pInstance->effects->fxaa->enabled = _stricmp(DAT_1438c51b8, "fxaa") == 0;
        DAT_146541f98 = _stricmp(DAT_1438c51b8, "taa") == 0;
        BSShaderManager_bInitialized = true;
        BSShadowLight_uiPrimaryResolution = DAT_1438ca538;
        DAT_146721bd1 = DAT_1438c4d00;
        DAT_146721bd2 = DAT_1438c4d18;
        BSIStream_dtor(&stream);
    }
    for (unsigned index = 0; index < 39; ++index) BSShaderAccumulator_pFinishAccumulatingFunc[index] = 0;
    for (unsigned index = 0; index < 39; ++index) BSShaderAccumulator_pRegisterObjectFunc[index] = BSShaderAccumulator_RegisterObject_Standard;
    BSShaderAccumulator_pRegisterObjectFunc[19] = BSShaderAccumulator_RegisterObject_Frozen;
    BSShaderAccumulator_pRegisterObjectFunc[20] = BSShaderAccumulator_RegisterObject_ScreenSplatter;
    BSShaderAccumulator_pRegisterObjectFunc[18] = BSShaderAccumulator_RegisterObject_LocalMap;
    BSShaderAccumulator_pRegisterObjectFunc[13] = BSShaderAccumulator_RegisterObject_ShadowMapOrMask;
    BSShaderAccumulator_pRegisterObjectFunc[15] = BSShaderAccumulator_RegisterObject_ShadowMapOrMask;
    BSShaderAccumulator_pRegisterObjectFunc[16] = BSShaderAccumulator_RegisterObject_ShadowMapOrMask;
    BSShaderAccumulator_pRegisterObjectFunc[17] = BSShaderAccumulator_RegisterObject_ShadowMapOrMask;
    BSShaderAccumulator_pRegisterObjectFunc[37] = BSShaderAccumulator_RegisterObject_LocalMap;
    BSShaderAccumulator_pRegisterObjectFunc[21] = BSShaderAccumulator_RegisterObject_LODOnly;
    BSShaderAccumulator_pRegisterObjectFunc[22] = BSShaderAccumulator_RegisterObject_LODOnly;
    BSShaderAccumulator_pRegisterObjectFunc[33] = BSShaderAccumulator_RegisterObject_VatsMask;
    BSShaderAccumulator_pRegisterObjectFunc[34] = BSShaderAccumulator_RegisterObject_VatsMask;
    BSShaderAccumulator_pRegisterObjectFunc[35] = BSShaderAccumulator_RegisterObject_VatsMask;
    BSShaderAccumulator_pRegisterObjectFunc[0] = BSShaderAccumulator_RegisterObject_Standard;
    BSShaderAccumulator_pRegisterObjectFunc[36] = BSShaderAccumulator_RegisterObject_VatsQuery;
    BSShaderAccumulator_pFinishAccumulatingFunc[0] = BSShaderAccumulator_FinishAccumulating_Standard;
    BSShaderAccumulator_pRegisterObjectFunc[14] = BSShaderAccumulator_RegisterObject_OcclusionMap;
    BSShaderAccumulator_pFinishAccumulatingFunc[33] = BSShaderAccumulator_FinishAccumulating_VatsMask;
    BSShaderAccumulator_pFinishAccumulatingFunc[20] = BSShaderAccumulator_FinishAccumulating_ScreenSplatter;
    BSShaderAccumulator_pFinishAccumulatingFunc[35] = BSShaderAccumulator_FinishAccumulating_VatsMask;
    BSShaderAccumulator_pFinishAccumulatingFunc[13] = BSShaderAccumulator_FinishAccumulating_ShadowMapOrMask;
    BSShaderAccumulator_pFinishAccumulatingFunc[15] = BSShaderAccumulator_FinishAccumulating_ShadowMapOrMask;
    BSShaderAccumulator_pFinishAccumulatingFunc[16] = BSShaderAccumulator_FinishAccumulating_ShadowMapOrMask;
    BSShaderAccumulator_pFinishAccumulatingFunc[17] = BSShaderAccumulator_FinishAccumulating_ShadowMapOrMask;
    BSShaderAccumulator_pRegisterObjectFunc[39] = BSShaderAccumulator_RegisterObject_Standard;
    BSShaderAccumulator_pFinishAccumulatingFunc[21] = BSShaderAccumulator_FinishAccumulating_LODOnly;
    BSShaderAccumulator_pFinishAccumulatingFunc[22] = BSShaderAccumulator_FinishAccumulating_LODOnly;
    BSShaderAccumulator_pFinishAccumulatingFunc[34] = BSShaderAccumulator_FinishAccumulating_VatsMaskDebug;
    BSShaderAccumulator_pFinishAccumulatingFunc[39] = BSShaderAccumulator_FinishAccumulating_Standard;
    BSShaderAccumulator_pFinishAccumulatingFunc[36] = BSShaderAccumulator_FinishAccumulating_VatsQuery;
    BSShaderAccumulator_pFinishAccumulatingFunc[14] = BSShaderAccumulator_FinishAccumulating_OcclusionMap;
    BSBatchRenderer_InitSDM();
    UpdateMeshLODFadeSettings();
    BSLightingShaderProperty_InitINISettings();
    BSLightingShaderMaterialLandscape_InitINISettings();
    BSLight_InitSDM();
    BSShadowLight_fFadeDistance = DAT_1438cb428;
    BSShadowLight_fFadeDistanceSquared = powf(DAT_1438cb428, 2.0f);
    BSShadowLight_fDirShadowDistance = DAT_1438cb440 > 1000.0f ? DAT_1438cb440 : 1000.0f;
    BSShadowLight_fDepthBiasScale = 1.0f;
    BSShadowLight_fSecondSplitBiasScale = 1.0f;
    BSShadowLight_fSunShadowBlend = !(DAT_1438c93b0 >= 0.0f) ? 0.0f : DAT_1438c93b0;
    DAT_146721bfc = DAT_1438c5040;
    DAT_146721c00 = DAT_1438c5058;
    BSGraphics_State_CreateDefaultTextures(&BSGraphics_gState);
    RefObject* eye = 0;
    BSTextureDB_Demand("Textures\\Shared\\Cubemaps\\EyeCubeMap.dds", &eye, true, true, NiTexture_QLoadLevel(), false, true, false);
    if (!eye && DAT_146541fc8) {
        RefObject* fallback = DAT_146541fc8;
        _InterlockedIncrement((long*)&fallback->refCount);
        eye = fallback;
    }
    Assign(DAT_146541fc8, eye);
    RefObject* retained = eye;
    BSShaderTextureSet* textures;
    void* block = HeapAllocate(sizeof(BSShaderTextureSet));
    if (block) {
        textures = new (block) BSShaderTextureSet;
    } else {
        textures = 0;
    }
    char path[260];
    strcpy_s(path, sizeof(path), "Data\\Textures\\Effects\\TestMeatcapGore01_d.dds");
    textures->SetTextureFilename(0, path);
    strcpy_s(path, sizeof(path), "Data\\Textures\\Effects\\TestMeatcapGore01_n.dds");
    textures->SetTextureFilename(1, path);
    strcpy_s(path, sizeof(path), "Data\\Textures\\Effects\\TestMeatcapGore01_h.dds");
    textures->SetTextureFilename(3, path);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&BSShaderManager_DismembermentTextureArray);
    uint32_t index = DAT_146721b68.AddUninitialized(allocator, BSShaderManager_DismembermentTextureArray.capacity, sizeof(BSShaderTextureSet*));
    if (index != (uint32_t)-1) {
        BSShaderTextureSet** slot = static_cast<BSShaderTextureSet**>(BSShaderManager_DismembermentTextureArray.data) + index;
        if (slot) *slot = textures;
    }
    if (retained && !_InterlockedDecrement((long*)&retained->refCount)) eye->DeleteThis();
    scope.Leave();
}
}   // namespace f4m_1427d4f90

// @f4 0x1427d61e0
// BSShaderManager::GetTexture   bsshadermanager.cpp:958
namespace f4m_1427d61f0 {
class NiTexture : public NiRefObject
{
public:
    static unsigned int QLoadLevel();
};

template<class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& other)
    {
        if (m_pObject != other.m_pObject)
        {
            T* old = m_pObject;
            T* next = other.m_pObject;
            if (next)
                next->IncRefCount();
            m_pObject = next;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

namespace BSResource { enum ErrorCode : int; }
namespace BSTextureDB
{
    BSResource::ErrorCode Demand(const char*, NiPointer<NiTexture>&, bool, bool, unsigned int, bool, bool, bool);
    bool GetTexture(const char*, NiPointer<NiTexture>&);
}

extern NiPointer<NiTexture> DAT_146541fc8, DAT_146541ff8, DAT_146542000;

class BSShaderManager
{
public:
    static void GetTexture(const char*, bool, NiPointer<NiTexture>&, bool, bool, bool);
};

// src: PC_PDB_2019 0x1427d61f0
void BSShaderManager::GetTexture(const char* apFilename, bool abCheckHardDrive, NiPointer<NiTexture>& aspTexture,
                                 bool abCubeMap, bool abSRGB, bool abAllowDegrade)
{
    NiPointer<NiTexture> sptex;
    if (apFilename && *apFilename)
    {
        if (*apFilename == '\b')
        {
            if (strncmp(apFilename, "\bERR", 4) == 0)
                sptex = abSRGB ? DAT_146542000 : DAT_146541ff8;
            else if (strncmp(apFilename, "\bNOR", 4) == 0)
                sptex = abSRGB ? DAT_146542000 : DAT_146541ff8;
        }
        else if (abCheckHardDrive)
            BSTextureDB::Demand(apFilename, sptex, abCheckHardDrive, abCubeMap,
                                NiTexture::QLoadLevel(), false, abSRGB, abAllowDegrade);
        else
            BSTextureDB::GetTexture(apFilename, sptex);
    }
    if (!sptex.m_pObject)
    {
        if (abCubeMap)
            sptex = DAT_146541fc8;
        else
            sptex = abSRGB ? DAT_146542000 : DAT_146541ff8;
    }

    std::swap(aspTexture.m_pObject, sptex.m_pObject);
}
}   // namespace f4m_1427d61f0

// @f4 0x1427d7160
// BSShaderManager::StartMapForInstancing   bsshadermanager.cpp:1318
namespace f4m_1427d7170 {
class NiAVObject : public NiRefObject {};

class BSInstanceGroup : public NiAVObject {
public:
    void RemoveAll();
};

class BSPortalGraph {
public:
    void DetachAlwaysRenderChild(NiAVObject* object);
};

struct InstanceMapContext {
    char unknown[0x238];
    BSPortalGraph* portalGraph;
};

template<class T> class NiPointer {
public:
    NiPointer(const NiPointer& other) : ptr(other.ptr) { if (ptr) ptr->IncRefCount(); }
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
    T* get() const { return ptr; }
private:
    T* ptr;
};

typedef NiPointer<BSInstanceGroup> InstanceGroupPtr;
struct InstanceGroups : BSTArrayHeapAllocator, BSTArrayBase {
    InstanceGroupPtr* items() { return static_cast<InstanceGroupPtr*>(data); }
    void clear() {
        InstanceGroupPtr* item = items();
        if (item) {
            if (size) {
                size_t left = size;
                do {
                    item->~InstanceGroupPtr();
                    ++item;
                } while (--left);
            }
            Deallocate();
            size = 0;
        }
    }
};

extern InstanceGroups BSShaderManager_InstanceGroups;
extern InstanceMapContext* BSShaderManager_St;
extern bool binstancing;

class BSShaderManager {
public:
    static bool StartMapForInstancing();
};

// src: PC_PDB_2019 0x1427d7170
bool BSShaderManager::StartMapForInstancing()
{
    if (binstancing) {
        for (unsigned int i = 0; i < BSShaderManager_InstanceGroups.size; ++i) {
            InstanceGroupPtr group = BSShaderManager_InstanceGroups.items()[i];
            if (group.get()) {
                group.get()->RemoveAll();
                BSShaderManager_St->portalGraph->DetachAlwaysRenderChild(group.get());
            }
        }
        BSShaderManager_InstanceGroups.clear();
        binstancing = false;
        return false;
    }
    binstancing = true;
    return true;
}
}   // namespace f4m_1427d7170

// @f4 0x142b4af40
// `dynamic initializer for 'bDo30VFog''   bsshadermanager.cpp:122
namespace f4m_142b4af50 {
// src: PC_PDB_2019 0x142b4af50: bDo30VFog. One definition, two functions: its dynamic initializer 0x142b4af50 and its atexit
// destructor 0x142c08be0.
SettingT<INISettingCollection> bDo30VFog("bDo30VFog:Display", true);
}   // namespace f4m_142b4af50

// @f4 0x142b4afa0
// `dynamic initializer for 'bDoTestHDR''   bsshadermanager.cpp:125
namespace f4m_142b4afb0 {
// src: PC_PDB_2019 0x142b4afb0: bDoTestHDR. One definition, two functions: its dynamic initializer 0x142b4afb0 and its atexit
// destructor 0x142c08c20.
SettingT<INISettingCollection> bDoTestHDR("bDoTestHDR:Display", false);
}   // namespace f4m_142b4afb0

// @f4 0x142b4b000
// `dynamic initializer for 'bImageSpace''   bsshadermanager.cpp:123
namespace f4m_142b4b010 {
// src: PC_PDB_2019 0x142b4b010: bImageSpace. One definition, two functions: its dynamic initializer 0x142b4b010 and its atexit
// destructor 0x142c08c60.
SettingT<INISettingCollection> bImageSpace("bImageSpaceEffects:Display", true);
}   // namespace f4m_142b4b010

// @f4 0x142b4b210
// `dynamic initializer for 'sAntiAliasing''   bsshadermanager.cpp:128
namespace f4m_142b4b220 {
// src: PC_PDB_2019 0x142b4b220: sAntiAliasing. One definition, two functions: its dynamic initializer 0x142b4b220 and its atexit
// destructor 0x142c08da0.
SettingT<INIPrefSettingCollection> sAntiAliasing("sAntiAliasing:Display", "TAA");
}   // namespace f4m_142b4b220

// @f4 0x142c08bd0
// `dynamic atexit destructor for 'bDo30VFog''
namespace f4m_142c08be0 {
// src: PC_PDB_2019 0x142b4af50: bDo30VFog. One definition, two functions: its dynamic initializer 0x142b4af50 and its atexit
// destructor 0x142c08be0.
SettingT<INISettingCollection> bDo30VFog("bDo30VFog:Display", true);
}   // namespace f4m_142c08be0

// @f4 0x142c08c10
// `dynamic atexit destructor for 'bDoTestHDR''
namespace f4m_142c08c20 {
// src: PC_PDB_2019 0x142b4afb0: bDoTestHDR. One definition, two functions: its dynamic initializer 0x142b4afb0 and its atexit
// destructor 0x142c08c20.
SettingT<INISettingCollection> bDoTestHDR("bDoTestHDR:Display", false);
}   // namespace f4m_142c08c20

// @f4 0x142c08c50
// `dynamic atexit destructor for 'bImageSpace''
namespace f4m_142c08c60 {
// src: PC_PDB_2019 0x142b4b010: bImageSpace. One definition, two functions: its dynamic initializer 0x142b4b010 and its atexit
// destructor 0x142c08c60.
SettingT<INISettingCollection> bImageSpace("bImageSpaceEffects:Display", true);
}   // namespace f4m_142c08c60

// @f4 0x142c08c90
// `dynamic atexit destructor for 'fMipBias''
namespace f4m_142c08ca0 {
// src: PC_PDB_2019 0x142b4b070: fMipBias. One definition, two functions: its dynamic initializer 0x142b4b070 and its atexit
// destructor 0x142c08ca0.
SettingT<INISettingCollection> fMipBias("fMipBias:Display", 0.0f);
}   // namespace f4m_142c08ca0

// @f4 0x142c08cd0
// `dynamic atexit destructor for 'fTessFactorMaxDistanceScale''
namespace f4m_142c08ce0 {
// src: PC_PDB_2019 0x142b4b0e0: fTessFactorMaxDistanceScale. One definition, two functions: its dynamic initializer 0x142b4b0e0 and its atexit
// destructor 0x142c08ce0.
SettingT<INIPrefSettingCollection> fTessFactorMaxDistanceScale("fTessFactorMaxDistanceScale:Display", 500.0f);
}   // namespace f4m_142c08ce0

// @f4 0x142c08d10
// `dynamic atexit destructor for 'fTessFactorMinDistanceScale''
namespace f4m_142c08d20 {
// src: PC_PDB_2019 0x142b4b150: fTessFactorMinDistanceScale. One definition, two functions: its dynamic initializer 0x142b4b150 and its atexit
// destructor 0x142c08d20.
SettingT<INIPrefSettingCollection> fTessFactorMinDistanceScale("fTessFactorMaxDistanceScale:Display", 100.0f);
}   // namespace f4m_142c08d20

// @f4 0x142c08d90
// `dynamic atexit destructor for 'sAntiAliasing''
namespace f4m_142c08da0 {
// src: PC_PDB_2019 0x142b4b220: sAntiAliasing. One definition, two functions: its dynamic initializer 0x142b4b220 and its atexit
// destructor 0x142c08da0.
SettingT<INIPrefSettingCollection> sAntiAliasing("sAntiAliasing:Display", "TAA");
}   // namespace f4m_142c08da0
