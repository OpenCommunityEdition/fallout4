#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiMatrix3.h"
#include <xmmintrin.h>
#include <new>
#include "Setting.h"

// @f4 0x1407c1630
// BGSTerrainManager::~BGSTerrainManager   bgsterrainmanager.cpp:211
namespace f4m_1407c1640 {
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    long refCount;
};

extern NiAVObject *BGSTerrainManager_spLODObjectRoot, *BGSTerrainManager_spLODLandRoot, *BGSTerrainManager_spLODRoot;
extern void* DAT_1458d0aa8;
extern void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(void* self, NiAVObject* ap3D);
class BGSTerrainManager;
extern BGSTerrainManager* BGSTerrainManager_pActiveManager;
extern void BGSTerrainManager_UnloadAll(BGSTerrainManager* self, bool abUnloadStaticData, bool abShutdown);
extern void BGSTerrainManager_KillChildNodeBuffer(BGSTerrainManager* self);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
};

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence);

class BGSTerrainNode {
public:
    ~BGSTerrainNode();
    static void operator delete(void* block) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(block, false);
    }
};

template<class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~BSTArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class TESWorldSpace;
class BGSTerrainManager {
    bool bMapMode;
    TESWorldSpace* pWorld;
    BGSTerrainNode* pRootNode;
    char terrainSettings[0x50];
    BSTArray<BGSTerrainNode*> UpdateNodes;
    unsigned uiNextUpdateNode;
    BSTArray<BGSTerrainNode*> ImmediateUpdates;
    BSSpinLock ImmediateUpdateLock;
    bool bLockedLOD;
    unsigned uiLockedTerrainLOD, uiLockedObjectLOD, uiTotalChildNodes;
    unsigned char *pChildNodeBufferStart, *pChildNodeBufferCurr, *pChildNodeBufferEnd;
    unsigned uiNodeCount, LoadedRectUpdateDelay;
    float InteriorAdjustedOffset[3];
    BSTArray<BGSTerrainNode*> FadeNodeA;
public:
    ~BGSTerrainManager();
};

// src: PC_PDB_2019 0x1407c1640
BGSTerrainManager::~BGSTerrainManager() {
    MemoryContext context(0x51);
    if (DAT_1458d0aa8) {
        if (BGSTerrainManager_spLODObjectRoot)
            BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(DAT_1458d0aa8, BGSTerrainManager_spLODObjectRoot);
        if (BGSTerrainManager_spLODLandRoot)
            BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(DAT_1458d0aa8, BGSTerrainManager_spLODLandRoot);
    }
    BGSTerrainManager_UnloadAll(this, true, true);
    BGSTerrainManager_pActiveManager = this == BGSTerrainManager_pActiveManager ? 0 : BGSTerrainManager_pActiveManager;
    unsigned char* root = reinterpret_cast<unsigned char*>(pRootNode);
    if (root < pChildNodeBufferStart || root >= pChildNodeBufferEnd)
        delete pRootNode;
    BGSTerrainManager_KillChildNodeBuffer(this);
    NiAVObject* old = BGSTerrainManager_spLODRoot;
    if (old) {
        BGSTerrainManager_spLODRoot = 0;
        unsigned remaining = _InterlockedDecrement(&old->refCount);
        if (remaining == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_1407c1640

// @f4 0x1407c2380
// BGSTerrainManager::UpdateNodeFade   bgsterrainmanager.cpp:1145
namespace f4m_1407c2390 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    // Removes the elements the functor marks, until the functor stops.
    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        BSTArrayIterator<T> it = begin();
        while (it != end() && eResult == BSContainer::Continue)
        {
            bool bRemove = false;
            eResult = aFunctor(*it, bRemove);
            if (bRemove)
            {
                if (abRemoveFast)
                    it = RemoveFastAt(it);
                else
                    it = RemoveAt(it);
            }
            else
                ++it;
        }
    }
};

// src: PC_PDB_2019 (BGSTerrainNode: its fade flags at 0x40)
class BGSTerrainNode
{
public:
    void UpdateFade();

    // Whether any fade (in, out or a pending one) still runs.
    bool IsFading() const { return (uiFlags & 0x38000) != 0; }

    char cData00[0x40];
    unsigned int uiFlags;   // 0x40
};

// src: PC_PDB_2019 (BGSTerrainManager: the fading nodes at 0xe8)
class BGSTerrainManager
{
public:
    void UpdateNodeFade();

    char cData00[0xe8];
    BSTArray<BGSTerrainNode*> FadingNodes;   // 0xe8
};

// Advances the fade of every fading node and drops the nodes whose fade has ended.
// src: PC_PDB_2019 0x1407c2390
void BGSTerrainManager::UpdateNodeFade()
{
    FadingNodes.ConditionalRemove([](BGSTerrainNode* apNode, bool& rbRemove) -> BSContainer::ForEachResult
    {
        apNode->UpdateFade();
        rbRemove = !apNode->IsFading();
        return BSContainer::Continue;
    }, true);
}
}   // namespace f4m_1407c2390

// @f4 0x1407c2480
// BGSTerrainManager::UnloadAll   bgsterrainmanager.cpp:530
namespace f4m_1407c2490 {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
};


class NiTexture;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() throw() {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
};
class NiAVObject : public NiRefObject {};

template <class T> class NiPointer {
public:
    T *m_pObject;
    NiPointer(T *pObject) throw() : m_pObject(pObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() throw() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    bool operator!=(const NiPointer &ptr) const { return m_pObject != ptr.m_pObject; }
};

template <class T> class NiTNewInterface {};

template <class T, class TAlloc> class NiTArray {
public:
    virtual ~NiTArray();
    T *m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    void Compact() throw();
    void UpdateSize() {
        while (m_usSize > 0) {
            if (m_pBase[m_usSize - 1] != T(0))
                break;
            m_usSize--;
        }
    }
};

class NiNode {
public:
    char pad0[0x120];
    NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > > m_kChildren;

    void DetachAllChildren() throw();
    void CompactChildArray() {
        m_kChildren.Compact();
        m_kChildren.UpdateSize();
    }
};

class BGSTerrainNode {
public:
    enum CONTENT_TYPE {};
    void UnloadDataRecurse(CONTENT_TYPE aeDataToUnload) throw();
};

class BGSTerrainChunk {
public:
    static void DeallocateStaticData(bool abShutdown) throw();
};

class BGSDistantTreeBlock {
public:
    static void DeallocateStaticData() throw();
};

class BSDistantObjectInstanceRenderer {
public:
    static BSDistantObjectInstanceRenderer &QInstance() throw();
    void SetTextures(NiTexture *apDiffuse, NiTexture *apNormal, NiTexture *apSpecular) throw();
};

struct ElementArray;
void ReleaseAll(ElementArray *apArray) throw();
extern ElementArray *BGSTerrainManager_pUpdateManager;

template <unsigned int SIZE> struct LODBlock {
    char data[SIZE];
};
template <class TBlock> struct LODBlockCache {
    virtual void Unk00() throw();
    virtual void Reset() throw();
    char pad08[0xf8];
    TBlock aBlocks[128];
    char kBlockPool[8];
};
typedef LODBlock<0x26c> LODBlockA;
typedef LODBlock<0x28c> LODBlockB;
typedef LODBlock<0x44c> LODBlockC;
extern LODBlockCache<LODBlockA> *DAT_145a40070;
extern LODBlockCache<LODBlockB> *DAT_145a077c8;
extern LODBlockCache<LODBlockC> *DAT_145a1cc18;
extern void BSResource_EntryBucketQueue_Process(void *self, LODBlockA **appBlock) throw();
extern void BSResource_EntryBucketQueue_Process_2(void *self, LODBlockB **appBlock) throw();
extern void BSResource_EntryBucketQueue_Process_3(void *self, LODBlockC **appBlock) throw();
extern NiNode *BGSTerrainManager_spTreeNode;

class TESWorldSpace;
class BGSTerrainManager {
public:
    bool bMapMode;
    TESWorldSpace *pWorld;
    BGSTerrainNode *pRootNode;
    char pad18[0x3d - 0x18];
    bool bHasLOD;
    char pad3e[0x60 - 0x3e];
    bool bStaticDataLoaded;

    void UnloadAll(bool abUnloadStaticData, bool abShutdown);
};

// src: PC_PDB_2019 0x1407c2490
void BGSTerrainManager::UnloadAll(bool abUnloadStaticData, bool abShutdown) {
    MemoryContext context(0x51);
    if (!bHasLOD)
        return;
    BGSTerrainNode::CONTENT_TYPE eDataToUnload = (BGSTerrainNode::CONTENT_TYPE)0x7f;
    if (!abShutdown)
        eDataToUnload = (BGSTerrainNode::CONTENT_TYPE)0x6f;
    if (pRootNode)
        pRootNode->UnloadDataRecurse(eDataToUnload);
    ReleaseAll(BGSTerrainManager_pUpdateManager);
    DAT_145a40070->Reset();
    DAT_145a077c8->Reset();
    DAT_145a1cc18->Reset();
    {
        LODBlockA *pBlock = DAT_145a40070->aBlocks;
        LODBlockA *pEnd = pBlock + 128;
        for (int i = 0; i < 128; ++i)
            BSResource_EntryBucketQueue_Process(pEnd, &pBlock);
    }
    {
        LODBlockB *pBlock = DAT_145a077c8->aBlocks;
        LODBlockB *pEnd = pBlock + 128;
        for (int i = 0; i < 128; ++i)
            BSResource_EntryBucketQueue_Process_2(pEnd, &pBlock);
    }
    {
        LODBlockC *pBlock = DAT_145a1cc18->aBlocks;
        LODBlockC *pEnd = pBlock + 128;
        for (int i = 0; i < 128; ++i)
            BSResource_EntryBucketQueue_Process_3(pEnd, &pBlock);
    }
    if (abUnloadStaticData) {
        BGSTerrainChunk::DeallocateStaticData(false);
        BGSDistantTreeBlock::DeallocateStaticData();
        bStaticDataLoaded = false;
    }
    if (BGSTerrainManager_spTreeNode) {
        BGSTerrainManager_spTreeNode->DetachAllChildren();
        BGSTerrainManager_spTreeNode->CompactChildArray();
    }
    if (abShutdown)
        BSDistantObjectInstanceRenderer::QInstance().SetTextures(0, 0, 0);
}
}   // namespace f4m_1407c2490

// @f4 0x1407c3580
// BGSTerrainManager::UpdateLODLighting   bgsterrainmanager.cpp:1028
namespace f4m_1407c3590 {
class NiColor
{
  public:
    float r, g, b;
    NiColor() : r(0), g(0), b(0) {}
    NiColor& operator=(const NiColor& color)
    {
        r = color.r;
        g = color.g;
        b = color.b;
        return *this;
    }
};
static inline void CopyRow(NiPoint4& dst, const NiPoint4& src)
{
    dst.v.x = src.v.x;
    dst.v.y = src.v.y;
    dst.v.z = src.v.z;
    dst.v.w = src.v.w;
}
extern const NiMatrix3 NiMatrix3_IDENTITY;
extern const __m128 DirectX_g_XMNegateX, DirectX_g_XMIdentityR2, DirectX_g_XMNegateZ, DirectX_g_XMIdentityR1;
extern float DEG_TO_RAD;
struct NiUpdateData
{
    float fTime;
    void* pCamera;
    unsigned uiFlags, uiRenderObjects, uiFadeNodeDepth;
    NiUpdateData() : fTime(0), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}
};
class NiAVObject
{
  public:
    char objectState[0x30];
    NiMatrix3 m_kLocalRotate;
    char transformState[0x120 - 0x60];
};
class NiDirectionalLight : public NiAVObject
{
  public:
    NiColor m_kAmb, m_kDiff, m_kSpec;
    char lightState[0x190 - 0x144];
    NiDirectionalLight();
};
static inline NiDirectionalLight* CreateLight()
{
    void* memory = MemoryManager::Instance().Allocate(sizeof(NiDirectionalLight), 16, true);
    return memory ? new (memory) NiDirectionalLight : 0;
}
class TESObjectCELL
{
  public:
    char formState[64];
    unsigned short sCellFlags;
    bool HasFlag(unsigned bit) const { return (sCellFlags >> bit) & 1; }
};
class TES;
class ShadowSceneNode;
extern TES* tes_f;
extern ShadowSceneNode* BSShaderManager_St;
extern bool BGSTerrainManager_Debug_LODLightingEnabled;
extern TESObjectCELL* TES_GetCurrentCell(TES*);
extern unsigned TESObjectCELL_GetDataDirectionalXY(TESObjectCELL*);
extern unsigned TESObjectCELL_GetDataDirectionalZ(TESObjectCELL*);
extern void DirectX_XMScalarSinCos(float*, float*, float);
extern void TESObjectCELL_GetDataDirectionalColor(TESObjectCELL*, NiColor&);
extern void ShadowSceneNode_SetLocalSunLight(ShadowSceneNode*, NiDirectionalLight*);
extern void NiAVObject_Update(NiAVObject*, NiUpdateData&);
extern void TESObjectCELL_GetDataDirectionalAmbientColors(const TESObjectCELL*, NiColor (*)[2], NiColor&, float&);
extern void BSShaderManager_SetLocalDirectionalAmbientColors(const NiColor (*)[2]);

struct PackedRow
{
    __m128 lanes;
    PackedRow(__m128 v) : lanes(v) {}
    PackedRow operator*(PackedRow v) const { return _mm_mul_ps(lanes, v.lanes); }
    PackedRow operator+(PackedRow rhs) const { return _mm_add_ps(lanes, rhs.lanes); }
    template <int N> PackedRow splat() const { return _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(N, N, N, N)); }
};

struct RotationRows
{
    __m128 x, y, z;
};
static inline RotationRows RotationZ(float angle)
{
    float sine, cosine;
    DirectX_XMScalarSinCos(&sine, &cosine, angle);
    __m128 cs = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
    RotationRows r = {cs, _mm_mul_ps(_mm_shuffle_ps(cs, cs, 0xe1), DirectX_g_XMNegateX), DirectX_g_XMIdentityR2};
    return r;
}
static inline RotationRows RotationY(float angle)
{
    float sine, cosine;
    DirectX_XMScalarSinCos(&sine, &cosine, angle);
    __m128 sc = _mm_shuffle_ps(_mm_set_ss(sine), _mm_set_ss(cosine), 0xcc);
    RotationRows r;
    r.x = _mm_mul_ps(_mm_shuffle_ps(sc, sc, 0xc6), DirectX_g_XMNegateZ);
    r.y = DirectX_g_XMIdentityR1;
    r.z = sc;
    return r;
}
class BGSTerrainManager
{
  public:
    static void UpdateLODLighting();
};
// src: PC_PDB_2019 0x1407c3590
void BGSTerrainManager::UpdateLODLighting()
{
    TESObjectCELL* cell = TES_GetCurrentCell(tes_f);
    if (cell && cell->HasFlag(8) && cell->HasFlag(12) && BGSTerrainManager_Debug_LODLightingEnabled)
    {
        NiDirectionalLight* light = CreateLight();
        NiMatrix3 lightDir = NiMatrix3_IDENTITY;
        RotationRows xy = RotationZ(-(TESObjectCELL_GetDataDirectionalXY(cell) * DEG_TO_RAD));
        RotationRows z = RotationY(-(TESObjectCELL_GetDataDirectionalZ(cell) * DEG_TO_RAD));
        NiMatrix3 vertical;
        _mm_store_ps(vertical.m_pEntry[0].m_pt, z.x);
        _mm_store_ps(vertical.m_pEntry[1].m_pt, z.y);
        _mm_store_ps(vertical.m_pEntry[2].m_pt, z.z);
        PackedRow basisX = xy.x, basisY = xy.y, basisZ = xy.z;
        {
            PackedRow row = _mm_load_ps(vertical.m_pEntry[0].m_pt);
            PackedRow xPart = row.splat<0>() * basisX;
            _mm_store_ps(lightDir.m_pEntry[0].m_pt,
                         (row.splat<1>() * basisY + xPart + row.splat<2>() * basisZ).lanes);
        }
        {
            PackedRow row = _mm_load_ps(vertical.m_pEntry[1].m_pt);
            PackedRow xPart = row.splat<0>() * basisX;
            _mm_store_ps(lightDir.m_pEntry[1].m_pt,
                         (row.splat<1>() * basisY + xPart + row.splat<2>() * basisZ).lanes);
        }
        {
            PackedRow row = _mm_load_ps(vertical.m_pEntry[2].m_pt);
            PackedRow xPart = row.splat<0>() * basisX;
            _mm_store_ps(lightDir.m_pEntry[2].m_pt,
                         (xPart + row.splat<1>() * basisY + row.splat<2>() * basisZ).lanes);
        }
        for (int i = 0; i < 3; ++i)
            CopyRow(light->m_kLocalRotate.m_pEntry[i], lightDir.m_pEntry[i]);
        NiColor kcolor;
        TESObjectCELL_GetDataDirectionalColor(cell, kcolor);
        light->m_kDiff = kcolor;
        ShadowSceneNode_SetLocalSunLight(BSShaderManager_St, light);
        NiUpdateData kupdate;
        NiAVObject_Update(light, kupdate);
        NiColor directionalambient[3][2], ambientspecular;
        float ffresnel = 1;
        TESObjectCELL_GetDataDirectionalAmbientColors(cell, directionalambient, ambientspecular, ffresnel);
        BSShaderManager_SetLocalDirectionalAmbientColors(directionalambient);
    }
    else
    {
        ShadowSceneNode_SetLocalSunLight(BSShaderManager_St, 0);
    }
}
}   // namespace f4m_1407c3590

// @f4 0x142a675b0
// `dynamic initializer for 'bShowLODInEditor''   bgsterrainmanager.cpp:54
namespace f4m_142a675c0 {
// src: PC_PDB_2019 0x142a675c0: bShowLODInEditor. One definition, two functions: its dynamic initializer 0x142a675c0 and its atexit
// destructor 0x142bbedd0.
SettingT<INIPrefSettingCollection> bShowLODInEditor("bShowLODInEditor:TerrainManager", false);
}   // namespace f4m_142a675c0

// @f4 0x142a67610
// `dynamic initializer for 'bUseNewTerrainSystem''   bgsterrainmanager.cpp:53
namespace f4m_142a67620 {
// src: PC_PDB_2019 0x142a67620: bUseNewTerrainSystem. One definition, two functions: its dynamic initializer 0x142a67620 and its atexit
// destructor 0x142bbee10.
SettingT<INISettingCollection> bUseNewTerrainSystem("bUseNewTerrainSystem:TerrainManager", true);
}   // namespace f4m_142a67620

// @f4 0x142bbedc0
// `dynamic atexit destructor for 'bShowLODInEditor''
namespace f4m_142bbedd0 {
// src: PC_PDB_2019 0x142a675c0: bShowLODInEditor. One definition, two functions: its dynamic initializer 0x142a675c0 and its atexit
// destructor 0x142bbedd0.
SettingT<INIPrefSettingCollection> bShowLODInEditor("bShowLODInEditor:TerrainManager", false);
}   // namespace f4m_142bbedd0

// @f4 0x142bbee00
// `dynamic atexit destructor for 'bUseNewTerrainSystem''
namespace f4m_142bbee10 {
// src: PC_PDB_2019 0x142a67620: bUseNewTerrainSystem. One definition, two functions: its dynamic initializer 0x142a67620 and its atexit
// destructor 0x142bbee10.
SettingT<INISettingCollection> bUseNewTerrainSystem("bUseNewTerrainSystem:TerrainManager", true);
}   // namespace f4m_142bbee10

// @f4 0x142bbee40
// `dynamic atexit destructor for 'fCameraAboveMaxHeightThreshold''
namespace f4m_142bbee50 {
// src: PC_PDB_2019 0x142a676b0: fCameraAboveMaxHeightThreshold. One definition, two functions: its dynamic initializer 0x142a676b0 and its atexit
// destructor 0x142bbee50.
SettingT<INISettingCollection> fCameraAboveMaxHeightThreshold("fCameraAboveMaxHeightThreshold:TerrainManager", 2048.0f);
}   // namespace f4m_142bbee50
