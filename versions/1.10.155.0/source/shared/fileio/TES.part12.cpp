#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <atomic>
#include "NiPoint3.h"

// @f4 0x1400fe050
// TES::KillSDM   tes.cpp:8886
namespace f4m_1400fe060 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 (TESIdleManager)
class TESIdleManager
{
public:
    ~TESIdleManager() throw();
};

extern TESIdleManager* DAT_1458d0aa0;   // TESIdleManager::pinstanceS

// src: PC_PDB_2019 (namespaces BGSBttDB, BGSBtoDB, BGSBtrDB)
namespace BGSBttDB { void KillSDM() throw(); }
namespace BGSBtoDB { void KillSDM() throw(); }
namespace BGSBtrDB { void KillSDM() throw(); }

// src: PC_PDB_2019 (static KillSDM members)
class BSFaceGenAnimationData { public: static void KillSDM() throw(); };
class BSFaceGenModelExtraData { public: static void KillSDM() throw(); };
class BSFaceGenBaseMorphExtraData { public: static void KillSDM() throw(); };
class BGSAddonNodeSoundHandleExtra { public: static void KillSDM() throw(); };
class BSSplatterExtraData { public: static void KillSDM() throw(); };

// src: PC_PDB_2019 0x1400fe060
class TES
{
public:
    static void KillSDM();
};

// Tears down the small data managers the world keeps, inside memory context 0x56.
void TES::KillSDM()
{
    MemoryContextScope scope(0x56);
    BGSBttDB::KillSDM();
    BGSBtoDB::KillSDM();
    BGSBtrDB::KillSDM();
    BSFaceGenAnimationData::KillSDM();
    BSFaceGenModelExtraData::KillSDM();
    BSFaceGenBaseMorphExtraData::KillSDM();
    if (DAT_1458d0aa0)
    {
        DAT_1458d0aa0->~TESIdleManager();
        DAT_1458d0aa0 = 0;
    }
    BGSAddonNodeSoundHandleExtra::KillSDM();
    BSSplatterExtraData::KillSDM();
}
}   // namespace f4m_1400fe060

// @f4 0x1400fe0e0
// TES::ClearOptimizationData   tes.cpp:8905
namespace f4m_1400fe0f0 {
struct AllocatorNode_1400fe0f0 {
    AllocatorNode_1400fe0f0* next;
    void* data;
    uint32_t unk10;
    uint32_t unk14;
};

extern AllocatorNode_1400fe0f0* DAT_1458d08b8;

void TES_ClearOptimizationData()
{
    AllocatorNode_1400fe0f0* node = DAT_1458d08b8;
    while (node)
    {
        uint32_t zero = 0;
        node->data = reinterpret_cast<void*>(zero);
        node->unk10 = 0x7fffffff;
        node->unk14 = 0x7fffffff;
        node = node->next;
    }
}
}   // namespace f4m_1400fe0f0

// @f4 0x1400fe120
// TES::UpdateMultiBoundVisibility   tes.cpp:8920
namespace f4m_1400fe130 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct Point3 {
    float x, y, z;
    Point3() {}
    Point3(float px, float py, float pz) : x(px), y(py), z(pz) {}
    Point3(const Point3& o) : x(o.x), y(o.y), z(o.z) {}
    Point3 operator*(float s) const { Point3 r(*this); r.x *= s; r.y *= s; r.z *= s; return r; }
    Point3 operator+(const Point3& o) const { return Point3(x + o.x, y + o.y, z + o.z); }
};

struct RefObject {
    virtual void Destroy();
    virtual void DeleteThis();
    long refCount;
};

struct CollisionFilter { uint8_t data[0x10]; uint32_t layer; };
struct CollisionData { uint8_t data[0x18]; CollisionFilter* filter; };

struct AVObject : RefObject {
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V00a();
    virtual void V00b();
    virtual void V00c();
    virtual void V00d();
    virtual void V00e();
    virtual void V00f();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V01a();
    virtual void V01b();
    virtual void V01c();
    virtual void V01d();
    virtual void V01e();
    virtual void V01f();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V02a();
    virtual void V02b();
    virtual void V02c();
    virtual void V02d();
    virtual void V02e();
    virtual void V02f();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void Reset();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V03a();
    virtual void V03b();
    virtual void V03c();
    virtual void V03d();
    virtual void V03e();
    virtual void V03f();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void* GetController();
    virtual bool Contains(Point3* point);
    uint8_t data10[0x130];
    CollisionData* collision;
};

struct NodeArray {
    uint8_t data[0x128];
    AVObject** children;
    uint16_t unk130;
    uint16_t count;
    NodeArray* GetAt(uint16_t index) const { return index < count ? (NodeArray*)children[index] : 0; }
};

struct PhaseList : RefObject {
    uint8_t data10[0x30];
    AVObject** items;
    uint8_t data48[8];
    uint32_t count;
    uint8_t data54[0x6c];
    uint32_t phase;
};

struct PhantomEntry { uint8_t data[0x68]; CollisionData* phantom; };

struct EntryIterator {
    PhantomEntry** p;
    EntryIterator(PhantomEntry** v) : p(v) {}
    bool operator!=(const EntryIterator& o) const { return p != o.p; }
    void operator++() { ++p; }
    PhantomEntry* operator*() const { return *p; }
};

struct EntryArray {
    PhantomEntry** entries;
    uint8_t data08[8];
    uint32_t entryCount;
    EntryIterator begin(uint32_t n) { return EntryIterator(n == 0 ? 0 : entries); }
    EntryIterator end(uint32_t n) { return EntryIterator(n == 0 ? 0 : entries + n); }
};

struct PhysicsWorld {
    uint8_t data[0x1d8];
    EntryArray phantoms;
    long lock;
    uint8_t data1f4[0x44];
    PhaseList* phases;
};

struct Shape {
    uint8_t data[0x30];
    AVObject* current;
    uint8_t data38[0x108];
    uint32_t phase;
};

struct Body {
    uint8_t data00[0x18];
    struct Mover* mover;
    uint8_t data20[0x1c];
    Point3 position;
    uint8_t data48[0x108];
    Shape* shape;
};

struct Mover {
    uint8_t data00[0x70];
    Point3 velocity;
    uint8_t data7c[0x24];
    Point3 position;
    uint8_t dataac[0xc4];
    float scale;
};

struct Cell {
    uint8_t data00[0x18];
    void* grid;
    uint8_t data20[0x38];
    void* root;
    uint8_t data60[0x63];
    bool unloading;
    uint8_t datac4[0x14];
    void* water;
};

extern PhysicsWorld* BSShaderManager_St;
extern uint32_t DAT_1436d9b50;

void BSOcclusionShape_SetAdjustedViewPlanes(Point3* out, Point3* position);
void BSPortalGraphEntry_ClearVisibility(Shape* shape);
void BSPortalGraphEntry_ResetRoomAccumList(Shape* shape);
bool BSPortalGraph_IsCompatibleEntry(PhaseList* list, Shape* shape);
void BSPortalGraphEntry_SetPortalGraph(Shape* shape, PhaseList* list);
void ShadowSceneNode_UpdateRoomAndPortalVisibility(PhysicsWorld* world, AVObject* object, Body* body, Point3* out, bool first, bool force);
void BSPortalGraphEntry_SetRoomRoot(Shape* shape, AVObject* object);
NodeArray* TESObjectCELL_Get3D(void* root);
void ShadowSceneNode_UpdateMultiboundVisibility(PhysicsWorld* world, AVObject* object, Point3* position, Body* body);
void ShadowSceneNode_UpdateMultiboundVisibility_2(PhysicsWorld* world, CollisionFilter* filter, Point3* position, Body* body);
void* TESWorldSpace_GetTerrainManager(void* water, int unk);
void BGSTerrainManager_RecomputeQuickCullData(void* water, Mover* mover);
void BGSTerrainManager_UpdateMultiBoundVisibility(void* water, Mover* mover);
void** GridCellArray_Get(void* grid, uint32_t x, uint32_t y);

static inline void* GetGridRoot(void* grid, const uint32_t& x, const uint32_t& y)
{
    return *GridCellArray_Get(grid, x, y);
}

static inline void ReleaseObject(RefObject* object)
{
    if (!_InterlockedDecrement(&object->refCount))
        object->DeleteThis();
}

struct ObjectPtr {
    AVObject* p;
    explicit ObjectPtr(AVObject* object) : p(object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ObjectPtr& operator=(AVObject* object)
    {
        if (p != object) {
            if (object)
                _InterlockedIncrement(&object->refCount);
            AVObject* old = p;
            p = object;
            if (old)
                ReleaseObject(old);
        }
        return *this;
    }
    operator AVObject*() const { return p; }
    AVObject* operator->() const { return p; }
};

struct SpinGuard {
    long* lock;
    SpinGuard(long* l) : lock(l)
    {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else
                Sleep(1);
        }
        _mm_mfence();
    }
    void Release()
    {
        if (lock) {
            _mm_mfence();
            _InterlockedExchange(lock, 0);
        }
    }
};

static inline void UpdateChildren(PhysicsWorld* world, NodeArray* node, Point3* position, Body* body)
{
    for (uint32_t i = 0; i < node->count; ++i) {
        AVObject* child = node->children[i];
        if (child) {
            child->collision->filter->layer = 0;
            ShadowSceneNode_UpdateMultiboundVisibility(world, child, position, body);
        }
    }
}

void TES_UpdateMultiBoundVisibility(Cell* cell, Body* body)
{
    Mover* mover = body->mover;
    Point3* bodyPos = &body->position;
    Point3* position = &mover->position;
    BSOcclusionShape_SetAdjustedViewPlanes(bodyPos, position);
    PhysicsWorld* world = BSShaderManager_St;
    Point3 start(*position);
    PhaseList** phases = &world->phases;
    if (*phases) {
        Shape** shape = &body->shape;
        BSPortalGraphEntry_ClearVisibility(*shape);
        BSPortalGraphEntry_ResetRoomAccumList(*shape);
        ObjectPtr found((*shape)->current);
        Point3 next = mover->velocity * mover->scale + *position;
        Shape* current = *shape;
        PhaseList* list = BSShaderManager_St->phases;
        if (!BSPortalGraph_IsCompatibleEntry(list, current) || !BSShaderManager_St->phases->count) {
            found = 0;
            BSPortalGraphEntry_SetPortalGraph(*shape, BSShaderManager_St->phases);
            (*shape)->phase = BSShaderManager_St->phases->phase;
        }
        if (found) {
            if (!found->Contains(&next))
                found = 0;
            else
                ShadowSceneNode_UpdateRoomAndPortalVisibility(world, found, body, bodyPos, true, false);
        }
        bool first = true;
        if (!found) {
            PhaseList* list = *phases;
            for (uint32_t i = 0; i < list->count; ++i) {
                AVObject* item = list->items[i];
                if (item && item->Contains(&next)) {
                    ShadowSceneNode_UpdateRoomAndPortalVisibility(world, item, body, bodyPos, first, false);
                    if (!found) {
                        found = item;
                        first = false;
                    }
                }
            }
            if (!found)
                ShadowSceneNode_UpdateRoomAndPortalVisibility(world, 0, body, bodyPos, first, false);
        }
        BSPortalGraphEntry_SetRoomRoot(*shape, found);
        if (found)
            ReleaseObject(found.p);
    }
    auto refresh = [&](AVObject* child) {
        child->collision->filter->layer = 0;
        ShadowSceneNode_UpdateMultiboundVisibility(world, child, &start, body);
    };
    if (cell->root && !cell->unloading) {
        NodeArray* node = TESObjectCELL_Get3D(cell->root);
        NodeArray* group;
        if (node && (group = node->GetAt(7)) != 0) {
            {
                for (uint32_t i = 0; i < group->count; ++i) {
                    AVObject* child = group->children[i];
                    if (child && !child->GetController())
                        refresh(child);
                }
            }
        }
    } else {
        if (cell->water) {
            void* water = TESWorldSpace_GetTerrainManager(cell->water, 0);
            if (water) {
                BGSTerrainManager_RecomputeQuickCullData(water, mover);
                BGSTerrainManager_UpdateMultiBoundVisibility(water, mover);
            }
        }
        for (uint32_t x = 0; x < DAT_1436d9b50; ++x) {
            for (uint32_t y = 0; y < DAT_1436d9b50; ++y) {
                void* root = GetGridRoot(cell->grid, x, y);
                if (root) {
                    NodeArray* node = TESObjectCELL_Get3D(root);
                    NodeArray* group;
                    if (node && (group = node->GetAt(7)) != 0) {
                        {
                            AVObject* child;
                            for (uint32_t i = 0; i < group->count; ++i) {
                                child = group->children[i];
                                if (child) {
                                    child->Reset();
                                    refresh(child);
                                }
                            }
                        }
                    }
                    node = TESObjectCELL_Get3D(root);
                    if (node && (group = node->GetAt(2)) != 0) {
                        for (uint32_t i = 0; i < group->count; ++i) {
                            AVObject* child = group->children[i];
                            if (child)
                                refresh(child);
                        }
                    }
                }
            }
        }
    }
    SpinGuard guard(&world->lock);
    uint32_t phantomCount = world->phantoms.entryCount;
    EntryIterator it = world->phantoms.begin(phantomCount);
    auto refreshPhantom = [&]() {
        PhantomEntry* entry = *it;
        if (entry->phantom) {
            entry->phantom->filter->layer = 0;
            ShadowSceneNode_UpdateMultiboundVisibility_2(world, entry->phantom->filter, &start, body);
        }
    };
    for (EntryIterator end = world->phantoms.end(phantomCount); it != end; ++it)
        refreshPhantom();
    guard.Release();
}
}   // namespace f4m_1400fe130

// @f4 0x1400fe750
// TES::ResetAllMultiBoundNodes   tes.cpp:9158
namespace f4m_1400fe760 {
class BSPortalGraphEntry;
void TES_ResetAllMultiBoundNodes(uint8_t *self,uint8_t *a1,bool a2,bool a3);
class BSPortalGraphEntry {
public:
    void ResetRoomAccumList();
};

extern int64_t BSShaderManager_St;

inline uint32_t decref_34(int64_t * v1, int64_t * v4)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v4 + 8))(v4);
    }
    return count;
}

void TES_ResetAllMultiBoundNodes(uint8_t *self,uint8_t *a1,bool a2,bool a3)
{
    int64_t *v1;
    uint64_t *v2;
    int64_t v3;
    int64_t *v4;
    uint32_t v5;

    ((BSPortalGraphEntry *)(*(uint8_t **)(a1 + 0x150)))->ResetRoomAccumList();
    if (*(int64_t *)(BSShaderManager_St + 0x238) != 0) {
        v2 = *(uint64_t **)(*(int64_t *)(BSShaderManager_St + 0x238) + 0x10);
        while (v2 != (uint64_t *)0x0) {
            v4 = (int64_t *)(v2 + 2);
            v2 = (uint64_t *)*v2;
            if (*v4 != 0) {
                *(uint32_t *)(*v4 + 0x50) = 0;
            }
        }
        v3 = *(int64_t *)(BSShaderManager_St + 0x238);
        for (v5 = 0; v5 < *(uint32_t *)(v3 + 0x50); v5 = v5 + 1) {
            if (!a3) {
                return;
            }
            v4 = *(int64_t **)(*(int64_t *)(v3 + 0x40) + (uint64_t)v5 * 8);
            if (v4 != (int64_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v4 + 1));
                (*(void (**)(int64_t *))(*v4 + 0x198))(v4);
                v2 = (uint64_t *)v4[0x2d];
                while (v2 != (uint64_t *)0x0) {
                    v1 = (int64_t *)(v2 + 2);
                    v2 = (uint64_t *)*v2;
                    if (*v1 != 0) {
                        *(uint32_t *)(*v1 + 0x50) = 0;
                    }
                }
                v1 = v4 + 1;
                decref_34(v1, v4);
            }
        }
    }
    return;
}
}   // namespace f4m_1400fe760

// @f4 0x1400fe860
// TES::AddMultiBoundsToDebugLines   tes.cpp:9221
namespace f4m_1400fe870 {
class NiRTTI;
class BSPortal;
class BSPortalGraph;
class BSPortalGraphEntry;
class BSMultiBound;
class BSMultiBoundShape;
class BSOcclusionShape;
class BSMultiBoundRoom;
class ShadowSceneNode;
class BSCullingProcess;

// src: PDB 1.10.155
class NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// src: PDB 1.10.155
template <class T>
struct NiTListItem
{
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

// src: PDB 1.10.155
template <class T>
class NiTPointerList
{
public:
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    unsigned int m_uiCount;
};

// BSTArray<T, Allocator>: the allocator's block members first, the element count second.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return ((T*)data)[index]; }
};

// src: PDB 1.10.155
class BSMultiBoundShape : public NiRefObject
{
public:
    // src: PDB 1.10.155
    enum BSMBCullResult
    {
        BS_CULL_UNTESTED = 0x0,
        BS_CULL_VISIBLE = 0x1,
        BS_CULL_CULLED = 0x2,
        BS_CULL_OCCLUDED = 0x3
    };

    virtual const NiRTTI* GetRTTI() const;   // slot 2 (+0x10)

    bool IsKindOf(const NiRTTI* apRTTI) const
    {
        const NiRTTI* pRTTI = GetRTTI();
        while (pRTTI != nullptr)
        {
            if (pRTTI == apRTTI)
                return true;
            pRTTI = pRTTI->m_pkBaseRTTI;
        }
        return false;
    }
};

// src: PDB 1.10.155
class BSMultiBound : public NiRefObject
{
public:
    unsigned int uiBoundFrameCount;          // +0x10
    BSMultiBoundShape* spShape;              // +0x18
};

// src: PDB 1.10.155
class BSOcclusionShape : public NiRefObject
{
public:
    unsigned char unk0010[0x40];
    BSMultiBoundShape::BSMBCullResult kCullResult;   // +0x50
};

// src: PDB 1.10.155
class BSMultiBoundRoom
{
public:
    unsigned char unk0000[0x140];
    BSMultiBound* spMultiBound;                          // +0x140
    int CullingMode;                                     // +0x148
    float fLastAccumTime;                                // +0x14C
    NiTPointerList<BSPortal*> kPortalList;               // +0x150
    NiTPointerList<BSOcclusionShape*> lOccluderList;     // +0x168
    NiTPointerList<BSMultiBound*> kJoinedMultiBoundList; // +0x180
};

// src: PDB 1.10.155
class BSPortalGraph : public NiRefObject
{
public:
    NiTPointerList<BSOcclusionShape*> lOccluderList;                            // +0x10
    NiTPointerList<BSPortal*> lPortalList;                                      // +0x28
    BSTArray<BSMultiBoundRoom*, BSTArrayHeapAllocator> lMultiBoundRoomList;     // +0x40
};

// src: PDB 1.10.155
class BSPortalGraphEntry : public NiRefObject
{
public:
    void ResetRoomAccumList();
};

// src: PDB 1.10.155
class ShadowSceneNode
{
public:
    unsigned char unk0000[0x238];
    BSPortalGraph* pBSPortalGraph;           // +0x238
};

// src: PDB 1.10.155
class BSCullingProcess
{
public:
    unsigned char unk0000[0x150];
    BSPortalGraphEntry* pPortalGraphEntry;   // +0x150
};

// src: PDB 1.10.155
class TES
{
public:
    // src: PC_PDB_2019 0x1400fe870
    void AddMultiBoundsToDebugLines(BSCullingProcess* apCullingProcess);
};

int BSsprintf(char* apBuffer, size_t auiSize, const char* apFormat, ...);

extern ShadowSceneNode* BSShaderManager_St;     // BSShaderManager::St.pShadowSceneNode
extern const NiRTTI BSMultiBoundAABB_ms_RTTI;         // BSMultiBoundAABB::ms_RTTI
extern const char DAT_142c56110[];         // "Room : %p"
extern const char DAT_142c56120[];         // "RoomT : %p"

// src: PC_PDB_2019 0x1400fe870
void TES::AddMultiBoundsToDebugLines(BSCullingProcess* apCullingProcess)
{
    char pnodename[256];

    apCullingProcess->pPortalGraphEntry->ResetRoomAccumList();

    ShadowSceneNode* pNode = BSShaderManager_St;   // placeholder local
    if (pNode->pBSPortalGraph != nullptr)
    {
        NiTListItem<BSOcclusionShape*>* pItem = pNode->pBSPortalGraph->lOccluderList.m_pkHead;
        if (pItem != nullptr)
        {
            do
            {
                BSOcclusionShape*& rpShape = pItem->m_element;
                pItem = pItem->m_pkNext;
                if (rpShape != nullptr)
                    rpShape->kCullResult = BSMultiBoundShape::BS_CULL_UNTESTED;
            } while (pItem != nullptr);
            pNode = BSShaderManager_St;
            __nop();
        }
    }

    BSPortalGraph* pPortalGraph = pNode->pBSPortalGraph;
    for (unsigned int i = 0; i < pPortalGraph->lMultiBoundRoomList.size; i++)
    {
        BSMultiBoundRoom* pRoom = pPortalGraph->lMultiBoundRoomList[i];
        if (pRoom != nullptr)
        {
            BSsprintf(pnodename, 0xFF, DAT_142c56110, pRoom);

            BSMultiBoundShape* pShape = pRoom->spMultiBound->spShape;
            if (pShape != nullptr && pShape->IsKindOf(&BSMultiBoundAABB_ms_RTTI))
            {
                BSsprintf(pnodename, 0xFF, DAT_142c56120, pRoom);
                for (NiTListItem<BSPortal*>* pPortalItem = pRoom->kPortalList.m_pkHead; pPortalItem != nullptr; pPortalItem = pPortalItem->m_pkNext)
                {
                }
            }

            if (pRoom->kJoinedMultiBoundList.m_uiCount != 0)
            {
                for (NiTListItem<BSMultiBound*>* pBoundItem = pRoom->kJoinedMultiBoundList.m_pkHead; pBoundItem != nullptr; pBoundItem = pBoundItem->m_pkNext)
                {
                }
            }
        }
    }
}
}   // namespace f4m_1400fe870

// @f4 0x1400fe9d0
// TES::RangedNodeVisibilityChangedCB   tes.cpp:9589
namespace f4m_1400fe9e0 {
extern "C" void* BSFadeNode_FindParentFadeNode(void* self);
extern "C" void bhkNPCollisionObject_ResetSim(void* self, uint8_t flag);
extern "C" void NiAVObject_Update(void* self, void* req);
extern "C" void TESObjectREFR_AddMasterParticleAddonNodes(void* self, int flag);
extern "C" void TESObjectREFR_RemoveMasterParticleAddonNodes(void* self);

struct RefCounted_1400fe9e0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_1400fe9e0 {
    uint8_t unk00[0x28];
    void* unk28;
};

struct Req_1400fe9e0 {
    float f00;
    uint8_t unk04[4];
    void* unk08;
    uint64_t unk10;
    uint32_t unk18;
};

extern "C" void TES_RangedNodeVisibilityChangedCB(Cls_1400fe9e0* self, uint8_t flag)
{
    void* rbx = BSFadeNode_FindParentFadeNode(self);
    if (rbx != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<RefCounted_1400fe9e0*>(rbx)->refCount);
        do {
            *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rbx) + 0x108) &= 0xffffffffbfffffffULL;
            std::atomic_signal_fence(std::memory_order_seq_cst);
            void* next = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x28);
            void* rax = BSFadeNode_FindParentFadeNode(next);
            if (rbx != rax) {
                void* rcx = rbx;
                if (rax != nullptr) {
                    _InterlockedIncrement(&reinterpret_cast<RefCounted_1400fe9e0*>(rax)->refCount);
                }
                rbx = rax;
                if (rcx != nullptr) {
                    if (_InterlockedDecrement(&reinterpret_cast<RefCounted_1400fe9e0*>(rcx)->refCount) == 0) {
                        void** vtbl = *reinterpret_cast<void***>(rcx);
                        reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx);
                    }
                }
            }
        } while (rbx != nullptr);
    }

    if (flag != 0) {
        bhkNPCollisionObject_ResetSim(self, 1);
        Req_1400fe9e0 req;
        req.f00 = 0.0f;
        req.unk08 = nullptr;
        req.unk10 = 1;
        req.unk18 = 0;
        NiAVObject_Update(self, &req);
        TESObjectREFR_AddMasterParticleAddonNodes(self, 0);
    } else {
        TESObjectREFR_RemoveMasterParticleAddonNodes(self);
    }

    if (rbx != nullptr) {
        long count66 = _InterlockedDecrement(&reinterpret_cast<RefCounted_1400fe9e0*>(rbx)->refCount);
        if (count66 == 0) {
            void** vtbl = *reinterpret_cast<void***>(rbx);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rbx);
        }
    }
}
}   // namespace f4m_1400fe9e0

// @f4 0x1400feac0
// TES::GetLODMult   tes.cpp:9618
namespace f4m_1400fead0 {
struct Form_1400fead0
{
    bool IsBit1() const { return (flags >> 1) & 1; }

    char pad00[0x1a];
    uint8_t type;               // 0x1a
    char pad1b[0x154 - 0x1b];
    uint32_t flags;             // 0x154
};

int TES_GetLODMult(Form_1400fead0* form)
{
    switch (form->type)
    {
    case 0x2d:
        return 3;
    case 0x1a:
    case 0x1d:
    case 0x1e:
    case 0x21:
    case 0x23:
    case 0x2b:
    case 0x2c:
    case 0x2f:
    case 0x30:
    case 0x34:
    case 0x36:
        return 2;
    case 0x22:
        return form->IsBit1() ? 2 : 1;
    default:
        return 1;
    }
}
}   // namespace f4m_1400fead0

// @f4 0x1400feb50
// TES::InitDistantTextureBlending   tes.cpp:9733
namespace f4m_1400feb60 {
extern uint32_t DAT_1436d9b50;

struct Owner {
    uint8_t pad0[0x18];
    void* grid;
};

void** GridCellArray_Get(void* grid, uint32_t x, uint32_t y);
void* TESObjectCELL_GetLand(void* obj);
void TESObjectLAND_InitDistantTextureBlending(void* obj);

struct Node {
    uint8_t pad[1];
};

struct Inner {
    uint8_t pad0[0x40];
    void* p;
};

void TES_InitDistantTextureBlending(Owner* self)
{
    uint32_t x = 0;
    if (DAT_1436d9b50 != 0)
    {
        do
        {
            uint32_t y = 0;
            if (DAT_1436d9b50 != 0)
            {
                do
                {
                    void* obj = *GridCellArray_Get(self->grid, x, y);
                    if (obj)
                    {
                        Inner* r = (Inner*)TESObjectCELL_GetLand(obj);
                        if (r && r->p)
                        {
                            TESObjectLAND_InitDistantTextureBlending(TESObjectCELL_GetLand(obj));
                        }
                    }
                    ++y;
                } while (y < DAT_1436d9b50);
            }
            ++x;
        } while (x < DAT_1436d9b50);
    }
}
}   // namespace f4m_1400feb60

// @f4 0x1400febf0
// TES::ActivateAllSubmergedReferencesIslands   tes.cpp:10222
namespace f4m_1400fec00 {
extern "C" {
extern uint32_t DAT_1436d9b50;
void** GridCellArray_Get(void* grid, uint32_t row, uint32_t column);
void TESObjectCELL_ActivateAllSubmergedReferencesIslands(void* cell);
}

// src: reasoned name from the single-cell and grid traversal paths.
void ProcessLoadedCells(void* world)
{
    unsigned char* state = static_cast<unsigned char*>(world);
    void* cell = *reinterpret_cast<void**>(state + 0x58);
    if (cell) {
        return TESObjectCELL_ActivateAllSubmergedReferencesIslands(cell);
    }

    for (uint32_t row = 0; row < DAT_1436d9b50; ++row) {
        for (uint32_t column = 0; column < DAT_1436d9b50; ++column) {
            void* grid = *reinterpret_cast<void**>(state + 0x18);
            void* gridCell = *GridCellArray_Get(grid, row, column);
            if (gridCell) {
                TESObjectCELL_ActivateAllSubmergedReferencesIslands(gridCell);
            }
        }
    }
}
}   // namespace f4m_1400fec00

// @f4 0x1400fec80
// TES::IncrementPlaceableWaterCount   tes.cpp:10249
namespace f4m_1400fec90 {
// inc dword ptr [rcx + 0x120]. // src: reasoned name

void TES_IncrementPlaceableWaterCount(void* self, void* a2)
{
    ++(*(int*)((char*)self + 0x120));
}
}   // namespace f4m_1400fec90

// @f4 0x1400fec90
// TES::DecrementPlaceableWaterCount   tes.cpp:10254
namespace f4m_1400feca0 {
// dec dword ptr [rcx + 0x120]. // src: reasoned name

void TES_DecrementPlaceableWaterCount(void* self, void* a2)
{
    --(*(int*)((char*)self + 0x120));
}
}   // namespace f4m_1400feca0

// @f4 0x1400feca0
// TES::QPlaceableWaterCount   tes.cpp:10260
namespace f4m_1400fecb0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    unsigned int unk120;
};

unsigned int TES_QPlaceableWaterCount(C* self)
{
    return self->unk120;
}
}   // namespace f4m_1400fecb0

// @f4 0x1400fed50
// TES::ProcessEvent   tes.cpp:10349
namespace f4m_1400fed60 {
struct RenderSystem;
struct SceneManager;
struct WorldStreaming;
struct WorldEffects;

extern bool DAT_1436d4db0;
extern RenderSystem* pIOManager;
extern SceneManager* DAT_1458cee90;
extern WorldStreaming* DAT_1458d0888;
extern WorldEffects* pExteriorCellLoader;

void BSSystemFileStreamer_SetThreadAffinityEnabled(bool enabled);
void BSTextureStreamer_SetThreadAffinityEnabled(bool enabled);
void BGSCombinedCellGeometryDB_SetThreadAffinityEnabled(bool enabled);
void IOManager_SetThreadAffinityEnabled(RenderSystem* renderer, bool enabled);
void ModelLoader_SetThreadAffinityEnabled(SceneManager* scene, bool enabled);
void BGSDynamicPersistenceManager_Resume(WorldStreaming* streaming);
void BGSDynamicPersistenceManager_Pause(WorldStreaming* streaming);
void ExteriorCellLoader_CancelAllCellLoads(WorldEffects* effects);

inline void SetWorldSystemsEnabled(bool enabled)
{
    if (DAT_1436d4db0)
    {
        BSSystemFileStreamer_SetThreadAffinityEnabled(enabled);
        BSTextureStreamer_SetThreadAffinityEnabled(enabled);
        BGSCombinedCellGeometryDB_SetThreadAffinityEnabled(enabled);
        IOManager_SetThreadAffinityEnabled(pIOManager, enabled);
        ModelLoader_SetThreadAffinityEnabled(DAT_1458cee90, enabled);
    }
}

struct WorldEvent
{
    enum State
    {
        Suspend = 0,
        Resume = 3
    };

    State state;
};

struct TES
{
    uint32_t TES_ProcessEvent(const WorldEvent& event);
};

uint32_t TES::TES_ProcessEvent(const WorldEvent& event)
{
    switch (event.state)
    {
    case WorldEvent::Resume:
        SetWorldSystemsEnabled(true);
        BGSDynamicPersistenceManager_Resume(DAT_1458d0888);
        break;
    case WorldEvent::Suspend:
        SetWorldSystemsEnabled(false);
        ExteriorCellLoader_CancelAllCellLoads(pExteriorCellLoader);
        BGSDynamicPersistenceManager_Pause(DAT_1458d0888);
        break;
    }

    return 0;
}
}   // namespace f4m_1400fed60

// @f4 0x1400fee10
// TES::FindClosestReferenceOfBaseObjectWithinRadius   tes.cpp:10766
namespace f4m_1400fee20 {
// twin propagate: copied from matched 0x1400ff130 (byte-identical normalised body), references renamed positionally

// src: PC_PDB_2019 0x1400fee20 (bool TES::FindClosestReferenceOfBaseObjectWithinRadius(const TESBoundObject& arBaseObject)), skeleton-driven port.
// Stand-ins: the closest-reference state, the base-object filter, the radius filter and the functor wrapper.

extern float DAT_142c48d68;

struct NiPointerStub {
    void* m_pObject;
};

struct FindClosestRefStub {
    NiPoint3 m_center;
    float m_fBestDistSq;
    NiPointerStub* m_pOut;
};

struct FilterBaseObjectStub {
    const void* m_pBaseObjects;
    FindClosestRefStub* m_pClosest;
};

struct FilterRadiusStub {
    FilterBaseObjectStub* m_pInner;
    const NiPoint3* m_pCenter;
    float m_fRadius;
    float m_fRadiusSq;
    bool m_bFlag0;
    bool m_bFlag1;
};

struct ForEachFuncStub {
    FilterRadiusStub* m_pFilter;
};

extern int TES_ForEachLoadedCellOverlappingAABB(const void* self, const ForEachFuncStub* func, const NiPoint3* center, float radius);

bool TES_FindClosestReferenceOfBaseObjectWithinRadius(const void* self, const void* arBaseObjectsA, const NiPoint3* arCenter, float afRadius,
                   NiPointerStub* aspOutRef)
{
    FindClosestRefStub closestRef;
    closestRef.m_center = *arCenter;
    closestRef.m_fBestDistSq = DAT_142c48d68;

    FilterBaseObjectStub inner;
    inner.m_pBaseObjects = arBaseObjectsA;
    inner.m_pClosest = &closestRef;

    FilterRadiusStub filter;
    filter.m_pInner = &inner;
    filter.m_pCenter = arCenter;
    filter.m_fRadius = afRadius;
    filter.m_fRadiusSq = afRadius * afRadius;
    filter.m_bFlag0 = true;
    filter.m_bFlag1 = false;

    closestRef.m_pOut = aspOutRef;

    ForEachFuncStub func;
    func.m_pFilter = &filter;

    TES_ForEachLoadedCellOverlappingAABB(self, &func, arCenter, afRadius);
    return aspOutRef->m_pObject != 0;
}
}   // namespace f4m_1400fee20

// @f4 0x1400feeb0
// TES::FindRandomReferenceOfBaseObjectWithinRadius   tes.cpp:10781
namespace f4m_1400feec0 {
class BSScrapArrayAllocator {
public:
    void* heap;
    void* data;
    uint32_t capacity;
};

struct RefCounted {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;
    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct SharedNode {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    RefCounted counted;

};

struct NodeRef {
    SharedNode* node;
};

struct NodeList {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
    NodeRef* begin() { return static_cast<NodeRef*>(allocator.data); }
};

struct SearchOrigin {
    uint64_t origin;
    NodeList** list;
};

struct SearchFilter {
    SearchOrigin* origin;
    uint64_t target;
    float radius;
    float radiusSquared;
    bool exact;
    bool unused;
};

struct Visitor {
    SearchFilter* filter;
};

struct Space;

BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, uint32_t count, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
uint32_t BSRandom_UnsignedInt(uint32_t limit);
void TES_ForEachLoadedCellOverlappingAABB_2(Space* space, Visitor* visitor, uint64_t target, float radius);

// Collects candidates within a radius into a temporary list, picks one at random into the output.
bool TES_FindRandomReferenceOfBaseObjectWithinRadius(Space* space, uint64_t origin, uint64_t target, float radius, NodeRef* out)
{
    NodeList list;
    list.allocator.heap = 0;
    list.allocator.data = 0;
    list.allocator.capacity = 0;
    BSTArrayBase_ctor(&list.base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&list.allocator);
    BSTArrayBase_InitialReserve(&list.base, &functor, 0x20, 8);
    NodeList* listPtr = &list;
    SearchOrigin searchOrigin = { origin, &listPtr };
    SearchFilter filter = { &searchOrigin, target, radius, radius * radius, true, false };
    Visitor visitor = { &filter };
    TES_ForEachLoadedCellOverlappingAABB_2(space, &visitor, target, radius);
    if (list.base.size != 0) {
        uint32_t index = BSRandom_UnsignedInt(list.base.size);
        SharedNode* previous = out->node;
        SharedNode* chosen = list.begin()[index].node;
        if (previous != chosen) {
            if (chosen)
                chosen->counted.IncRef();
            out->node = chosen;
            if (previous)
                previous->counted.DecRef();
        }
    }
    bool found = out->node != 0;
    if (list.allocator.data) {
        NodeRef* it = list.begin();
        if (list.base.size) {
            size_t n = list.base.size;
            do {
                if (it->node)
                    it->node->counted.DecRef();
                ++it;
                --n;
            } while (n);
        }
        BSScrapArrayAllocator_Deallocate(&list.allocator);
        list.base.size = 0;
    }
    BSTArrayBase_dtor(&list.base);
    return found;
}
}   // namespace f4m_1400feec0
