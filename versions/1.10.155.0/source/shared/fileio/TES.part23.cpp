#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x140103b10
// TES::ForEachLoadedReference<`anonymous namespace'::GatherQueuedRefFunctor>   tes.h:728
namespace f4m_140103b20 {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class GatherQueuedRefFunctor;
typedef GatherQueuedRefFunctor LoadedRefFunc;

class TESWorldSpace {
public:
    class TESObjectCELL* GetSkyCell();
};
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
template<class F> struct ForEachReferenceFunc {
    const F& arFunc;
    ForEachReferenceFunc(const F& f) : arFunc(f) {}
};
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult GridCellArray_ForEachAttachedCell(const ForEachReferenceFunc<LoadedRefFunc>& func);
};

struct TESForm {
    virtual ~TESForm();
    void* pFormData;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sFormInfo;
};

struct TESFullName {
    virtual ~TESFullName();
    const char* cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult TESObjectCELL_ForEachReference(const GatherQueuedRefFunctor& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
class PositionPlayerEvent;
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    char pad60[0xd8 - 0x60];
    TESWorldSpace* pWorldSpace;

    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
    template<class F> ForEachResult ForEachLoadedCell(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_f;

// src: PC_PDB_2019 0x140103b20
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = tes_f->pInteriorCell;
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        GridCellArray* pGrid = pGridCellA;
        result = pGrid->GridCellArray_ForEachAttachedCell(func);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
        if (sky && sky->cCellState == 8)
            result = sky->TESObjectCELL_ForEachReference(arFunc);
    }
    goto done;

visitInterior:
    result = interior->TESObjectCELL_ForEachReference(arFunc);
done:
    return result;
}
}   // namespace f4m_140103b20

// @f4 0x140103bb0
// TES::ForEachLoadedReferenceWithinRadius<`anonymous namespace'::FilterReferencesForAllKeywordsOfSet<`anonymous namespace'::CollectReferences> >   tes.h:833
namespace f4m_140103bc0 {
// Packs its arguments into a query record and hands the visitor a pointer to a pointer to it.
struct QueryData
{
    void* first;
    void* second;
    float radius;
    float radiusSquared;
    bool flagA;
    bool flagB;
};

void TES_ForEachLoadedCellOverlappingAABB(void* a_owner, QueryData** a_context);

void TES_ForEachLoadedReferenceWithinRadius(void* a_owner, void* a_first, void* a_second, float a_radius, bool a_flagA, bool a_flagB)
{
    QueryData data;
    data.first = a_first;
    data.second = a_second;
    data.radiusSquared = a_radius * a_radius;
    data.radius = a_radius;
    data.flagA = a_flagA;
    data.flagB = a_flagB;
    QueryData* context = &data;
    TES_ForEachLoadedCellOverlappingAABB(a_owner, &context);
}
}   // namespace f4m_140103bc0

// @f4 0x140103c00
// TES::ForEachLoadedReferenceWithinRadius<`anonymous namespace'::FilterReferencesForAllKeywordsOfSet<`anonymous namespace'::FindClosestReference> >   tes.h:833
namespace f4m_140103c10 {
// Packs its arguments into a query record and hands the visitor a pointer to a pointer to it.
struct QueryData_140103c10
{
    void* first;
    void* second;
    float radius;
    float radiusSquared;
    bool flagA;
    bool flagB;
};

void TES_ForEachLoadedCellOverlappingAABB_2(void* a_owner, QueryData_140103c10** a_context);

void TES_ForEachLoadedReferenceWithinRadius_2(void* a_owner, void* a_first, void* a_second, float a_radius, bool a_flagA, bool a_flagB)
{
    QueryData_140103c10 data;
    data.first = a_first;
    data.second = a_second;
    data.radiusSquared = a_radius * a_radius;
    data.radius = a_radius;
    data.flagA = a_flagA;
    data.flagB = a_flagB;
    QueryData_140103c10* context = &data;
    TES_ForEachLoadedCellOverlappingAABB_2(a_owner, &context);
}
}   // namespace f4m_140103c10

// @f4 0x140103c50
// TES::ForEachLoadedReferenceWithinRadius<`anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::CollectReferences> >   tes.h:833
namespace f4m_140103c60 {
// Packs its arguments into a query record and hands the visitor a pointer to a pointer to it.
struct QueryData_140103c60
{
    void* first;
    void* second;
    float radius;
    float radiusSquared;
    bool flagA;
    bool flagB;
};

void TES_ForEachLoadedCellOverlappingAABB_3(void* a_owner, QueryData_140103c60** a_context);

void TES_ForEachLoadedReferenceWithinRadius_3(void* a_owner, void* a_first, void* a_second, float a_radius, bool a_flagA, bool a_flagB)
{
    QueryData_140103c60 data;
    data.first = a_first;
    data.second = a_second;
    data.radiusSquared = a_radius * a_radius;
    data.radius = a_radius;
    data.flagA = a_flagA;
    data.flagB = a_flagB;
    QueryData_140103c60* context = &data;
    TES_ForEachLoadedCellOverlappingAABB_3(a_owner, &context);
}
}   // namespace f4m_140103c60

// @f4 0x140103ca0
// TES::ForEachLoadedReferenceWithinRadius<`anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::FindClosestReference> >   tes.h:833
namespace f4m_140103cb0 {
// Forward declarations
struct NiPoint3; // src: PDB 1.10.155
class TES;       // src: PDB 1.10.155

// TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::FindClosestReference> > // src: PDB 1.10.155
struct FilterRefsByRadius
{
    const void* rFunc;
    const NiPoint3* rCenter;
    float fRadius;
    float fRadiusSqr;
    bool bOriginOnly;
    bool bXYOnly;
};

// ForEachReferenceFunc<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::FindClosestReference> > > // src: PDB 1.10.155
struct ForEachReferenceFunc
{
    const FilterRefsByRadius* rFunc;
};

// TES::ForEachLoadedCellOverlappingAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::FindClosestReference> > > > // src: PDB 1.10.155
uint32_t TES_ForEachLoadedCellOverlappingAABB_4(TES* apThis, const ForEachReferenceFunc* apFunc, const NiPoint3* arCenter, float afRadius);

// TES::ForEachLoadedReferenceWithinRadius<`anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::FindClosestReference> > // src: PDB 1.10.155
uint32_t TES_ForEachLoadedReferenceWithinRadius_4(
    TES* apThis,
    const void* arFunc,
    const NiPoint3* arCenter,
    float afRadius,
    bool abOriginOnly,
    bool abXYOnly)
{
    FilterRefsByRadius filterRef;
    ForEachReferenceFunc func;

    filterRef.rFunc = arFunc;
    filterRef.bOriginOnly = abOriginOnly;
    filterRef.fRadius = afRadius;
    filterRef.fRadiusSqr = afRadius * afRadius;
    filterRef.bXYOnly = abXYOnly;
    filterRef.rCenter = arCenter;
    func.rFunc = &filterRef;
    return TES_ForEachLoadedCellOverlappingAABB_4(apThis, &func, arCenter, afRadius);
}
}   // namespace f4m_140103cb0

// @f4 0x140103cf0
// TES::ForEachLoadedReferenceWithinRadius<`anonymous namespace'::FilterReferencesOfBaseObject<`anonymous namespace'::CollectReferences> >   tes.h:833
namespace f4m_140103d00 {
// Packs its arguments into a query record and hands the visitor a pointer to a pointer to it.
struct QueryData_140103d00
{
    void* first;
    void* second;
    float radius;
    float radiusSquared;
    bool flagA;
    bool flagB;
};

void TES_ForEachLoadedCellOverlappingAABB_5(void* a_owner, QueryData_140103d00** a_context);

void TES_ForEachLoadedReferenceWithinRadius_5(void* a_owner, void* a_first, void* a_second, float a_radius, bool a_flagA, bool a_flagB)
{
    QueryData_140103d00 data;
    data.first = a_first;
    data.second = a_second;
    data.radiusSquared = a_radius * a_radius;
    data.radius = a_radius;
    data.flagA = a_flagA;
    data.flagB = a_flagB;
    QueryData_140103d00* context = &data;
    TES_ForEachLoadedCellOverlappingAABB_5(a_owner, &context);
}
}   // namespace f4m_140103d00

// @f4 0x140103d40
// TES::ForEachLoadedReferenceWithinRadius<`anonymous namespace'::FilterReferencesOfBaseObject<`anonymous namespace'::FindClosestReference> >   tes.h:833
namespace f4m_140103d50 {
// Packs its arguments into a query record and hands the visitor a pointer to a pointer to it.
struct QueryData_140103d50
{
    void* first;
    void* second;
    float radius;
    float radiusSquared;
    bool flagA;
    bool flagB;
};

void TES_ForEachLoadedCellOverlappingAABB_6(void* a_owner, QueryData_140103d50** a_context);

void TES_ForEachLoadedReferenceWithinRadius_6(void* a_owner, void* a_first, void* a_second, float a_radius, bool a_flagA, bool a_flagB)
{
    QueryData_140103d50 data;
    data.first = a_first;
    data.second = a_second;
    data.radiusSquared = a_radius * a_radius;
    data.radius = a_radius;
    data.flagA = a_flagA;
    data.flagB = a_flagB;
    QueryData_140103d50* context = &data;
    TES_ForEachLoadedCellOverlappingAABB_6(a_owner, &context);
}
}   // namespace f4m_140103d50

// @f4 0x140103ed0
// TESObjectCELL::ForEachReference<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::CollectReferences> > >   tesobjectcell.h:780
namespace f4m_140103ee0 {
class TESObjectREFR;
struct SpatialReferenceVisitor;
struct TESFileArray;
struct ExtraDataList;
struct CellData;
struct CellLandscape;
struct NavMeshArray;
struct AutoWater;
struct WaterUpdateEntry;

enum class TraversalResult : uint32_t
{
    Stop = 0,
    Continue = 1
};

struct ReferencePointer
{
    TESObjectREFR* reference;

    TESObjectREFR* Get() const { return reference; }
};

struct ReferenceArray
{
    struct Allocator
    {
        ReferencePointer* entries;
        uint32_t capacity;
    };

    Allocator storage;
    uint32_t count;

    const ReferencePointer& At(ptrdiff_t index) const { return storage.entries[index]; }
};

struct ReferenceLock
{
    uint32_t owningThread;
    volatile long depth;

    void Release()
    {
        const long held = depth;
        const long remaining = held - 1;
        if (!remaining)
        {
            owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, remaining, held);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

struct WaterUpdateSet
{
    uint64_t hashPolicy;
    uint32_t allocatorFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    WaterUpdateEntry* chainEnd;
    void* allocator;
    WaterUpdateEntry* entries;
};

void BSSpinLock_Lock(ReferenceLock* lock, uint32_t spinCount);
TraversalResult TES_FilterRefsByRadius_op_call(SpatialReferenceVisitor* visitor, TESObjectREFR* reference);

struct ScopedReferenceLock
{
    ReferenceLock* lock;

    void Enter(ReferenceLock* referencesLock)
    {
        lock = referencesLock;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Release();
    }
};

class TESObjectCELL
{
public:
    TraversalResult TESObjectCELL_ForEachReference_2(SpatialReferenceVisitor* visitor);

private:
    void* formVtable;
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t formType;
    void* fullNameVtable;
    const char* fullName;
    ReferenceLock grassCreateLock;
    ReferenceLock grassTaskLock;
    uint16_t cellFlags;
    uint16_t cellGameFlags;
    uint8_t cellState;
    bool autoWaterLoaded;
    bool cellDetached;
    ExtraDataList* extraData;
    CellData* cellData;
    CellLandscape* landscape;
    float waterHeight;
    NavMeshArray* navMeshes;
    ReferenceArray references;
    AutoWater* autoWater;
    WaterUpdateSet waterUpdates;
    ReferenceLock referencesLock;
};

TraversalResult TESObjectCELL::TESObjectCELL_ForEachReference_2(SpatialReferenceVisitor* visitor)
{
    ScopedReferenceLock guard;
    guard.Enter(&referencesLock);

    TraversalResult result = TraversalResult::Continue;
    for (ptrdiff_t index = static_cast<int32_t>(references.count) - 1;
         index >= 0 && result == TraversalResult::Continue; --index)
    {
        result = TES_FilterRefsByRadius_op_call(visitor, references.At(index).Get());
    }

    guard.Leave();
    return result;
}
}   // namespace f4m_140103ee0
