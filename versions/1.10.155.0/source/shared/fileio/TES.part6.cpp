#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"

// @f4 0x1401026a0
// BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>,BSTArrayHeapAllocator>::ForEach<<lambda_48b4e6ef70b3e0f119d90c05d69bbed2> >   bstarray.h:700
namespace f4m_1401026b0 {
class BSCullingProcess;

class BSMultiBoundShape {
public:
    void* vtable;
    uint64_t unk08;
    uint32_t uiCullResult;
};

class BSMultiBound {
public:
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    BSMultiBoundShape* spShape;
};

class ShadowSceneNode {
public:
    void UpdateMultiboundVisibility(BSMultiBoundShape* apShape, const NiPoint3& arPoint, BSCullingProcess& arCuller);
};

namespace BSDeferredDecal {
    class BSDFDecal {
    public:
        void* vtable;
        uint64_t unk08[12];
        BSMultiBound* pMultiBound;
    };
}

template <class T>
class NiPointer {
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// Updates the multibound visibility of every decal.
struct DecalVisibilityUpdate {
    ShadowSceneNode*& pSceneNode;
    const NiPoint3& kPoint;
    BSCullingProcess*& pCuller;

    BSContainer::ForEachResult operator()(NiPointer<BSDeferredDecal::BSDFDecal>& decal) const
    {
        BSDeferredDecal::BSDFDecal* pDecal = decal.m_pObject;
        if (pDecal->pMultiBound) {
            pDecal->pMultiBound->spShape->uiCullResult = 0;
            pSceneNode->UpdateMultiboundVisibility(pDecal->pMultiBound->spShape, kPoint, *pCuller);
        }
        return BSContainer::kContinue;
    }

private:
    DecalVisibilityUpdate& operator=(const DecalVisibilityUpdate&);
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        T* first = 0;
        if (size)
            first = static_cast<T*>(this->data);
        return first;
    }
    T* end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// src: PC_PDB_2019 0x1401026b0
template <>
template <>
BSContainer::ForEachResult BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator>::ForEach<DecalVisibilityUpdate>(const DecalVisibilityUpdate& functor)
{
    for (NiPointer<BSDeferredDecal::BSDFDecal>& element : *this) {
        if (functor(element) != BSContainer::kContinue)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1401026b0

// @f4 0x140102730
// BSTArray<TESObjectCELL *,BSTArrayHeapAllocator>::ForEach<<lambda_91663e76d646086c547dee74e961dd75> >   bstarray.h:700
namespace f4m_140102740 {
// Hands each item of an array of pointers to a visitor in order, until the visitor answers other than 1; returns
// that answer, or 1 when every item was visited.


class Item;

class ItemVisitor
{
public:
    uint32_t lambda_91663e76_op_call(Item* item);  // visits one item
};

// A BSTArray of item pointers; a private stand-in until include/ has the BSTArray template.
class ItemArray
{
public:
    bool empty() const { return items.size == 0; }
    Item** begin() const { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return empty() ? 0 : static_cast<Item**>(allocator.data) + items.size; }

    uint32_t BSTArray_ForEach(ItemVisitor* visitor) const;

    BSTArrayHeapAllocator allocator;
    BSTArrayBase items;
};

uint32_t ItemArray::BSTArray_ForEach(ItemVisitor* visitor) const
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->lambda_91663e76_op_call(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140102740

// @f4 0x1401027a0
// BSTArray<TESObjectCELL *,BSTArrayHeapAllocator>::ForEach<<lambda_9f930c2ec4450ec47e6cefc7b35cf98f> >   bstarray.h:700
namespace f4m_1401027b0 {
class TESObjectCELL
{
public:
    void QueueReferences(bool abForce);
};

// The closure that queues the references of every cell it is given.
struct QueueCellReferencesFunctor
{
    void operator()(TESObjectCELL* pCell) const { pCell->QueueReferences(false); }
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct CellPointerArray
{
    BSTArrayHeapAllocator items;
    BSTArrayBase itemCount;

    TESObjectCELL** begin() const
    {
        TESObjectCELL** pBegin = nullptr;
        if (itemCount.size)
            pBegin = static_cast<TESObjectCELL**>(items.data);
        return pBegin;
    }
    TESObjectCELL** end() const
    {
        TESObjectCELL** pEnd = nullptr;
        if (itemCount.size)
            pEnd = static_cast<TESObjectCELL**>(items.data) + itemCount.size;
        return pEnd;
    }
};

// src: PC_PDB_2019 0x1401027b0
BSContainer::ForEachResult BSTArray_ForEach_2(const CellPointerArray* pArray, const QueueCellReferencesFunctor& functor)
{
    TESObjectCELL** pIter = pArray->begin();
    TESObjectCELL** pEnd = pArray->end();
    for (; pIter != pEnd; ++pIter)
        functor(*pIter);
    return BSContainer::kContinue;
}
}   // namespace f4m_1401027b0

// @f4 0x140102cd0
// GridCellArray::ForEachAttachedCell<<lambda_1476e22cf91a71e3a9fa5d3e4bd39d8f> >   gridcell.h:118
namespace f4m_140102ce0 {
// GridCellArray_ForEachAttachedCell_8: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to
// TESObjectCELL_SetAllRefsLoaded. When a start occupant is given, the walk begins at it (the occupants before it are passed over).
// Always returns 1; the second argument is not used. The grid and its occupants are private stand-ins in own words.

struct Occupant
{
    uint8_t unknown000[0x44];
    uint8_t kind;
};

struct Grid
{
    uint8_t unknown000[0x10];
    uint32_t dimension;
};

Occupant** GridCellArray_Get(Grid* grid, uint32_t column, uint32_t row);
void TESObjectCELL_SetAllRefsLoaded(Occupant* occupant);

uint32_t GridCellArray_ForEachAttachedCell_8(Grid* grid, void* context, Occupant* start)
{
    for (uint32_t column = 0; column < grid->dimension; ++column)
    {
        for (uint32_t row = 0; row < grid->dimension; ++row)
        {
            Occupant* occupant = *GridCellArray_Get(grid, column, row);
            if (occupant && occupant->kind == 8)
            {
                if (start)
                {
                    if (start != occupant)
                        continue;
                    start = 0;
                }
                TESObjectCELL_SetAllRefsLoaded(occupant);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140102ce0

// @f4 0x140102d60
// ShadowSceneNode::ForEachDecal<<lambda_48b4e6ef70b3e0f119d90c05d69bbed2> >   shadowscenenode.h:244
namespace f4m_140102d70 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct Spin_140102d70
{
    uint32_t n;
    Spin_140102d70() throw() : n(0) {}
    void Yield() throw() { if (n < 10000) { ++n; Sleep(0); } else Sleep(1); }
};
struct G_140102d70
{
    volatile long* l;
    explicit G_140102d70(volatile long* p) throw() : l(p)
    {
        Spin_140102d70 s;
        while (_InterlockedCompareExchange(l, 1, 0) != 0) s.Yield();
        _mm_mfence();
    }
    ~G_140102d70() throw() { if (l) { _mm_mfence(); _InterlockedExchange(l, 0); } }
};
struct Inner_140102d70
{
    void BSTArray_ForEach_3(void* arg) throw();
};

struct Owner_140102d70
{
    char pad00[0x1d8];
    Inner_140102d70 inner;
    char pad1d8[0x1f0 - 0x1d9];
    volatile long lock;

    void ShadowSceneNode_ForEachDecal(void* arg);
};
void Owner_140102d70::ShadowSceneNode_ForEachDecal(void* arg)
{
    G_140102d70 g(&lock);
    inner.BSTArray_ForEach_3(arg);
}
}   // namespace f4m_140102d70

// @f4 0x140102e60
// TES::ForEachLoadedCell<ForEachReferenceFunc<`anonymous namespace'::GatherQueuedRefFunctor> >   tes.h:522
namespace f4m_140102e70 {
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
    ForEachResult GridCellArray_ForEachAttachedCell_7(const ForEachReferenceFunc<LoadedRefFunc>& func);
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

// src: PC_PDB_2019 0x140102e70
template<> ForEachResult TES::ForEachLoadedCell(const ForEachReferenceFunc<LoadedRefFunc>& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = tes_f->pInteriorCell;
    if (interior) {
        result = interior->TESObjectCELL_ForEachReference(arFunc.arFunc);
    } else {
        ForEachResult grid = pGridCellA->GridCellArray_ForEachAttachedCell_7(arFunc);
        result = grid;
        if (grid == BSContainer::kContinue) {
            TESObjectCELL* sky = pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
            if (sky && sky->cCellState == 8) {
                result = sky->TESObjectCELL_ForEachReference(arFunc.arFunc);
            }
        }
    }
    return result;
}
}   // namespace f4m_140102e70

// @f4 0x140102ef0
// TES::ForEachLoadedCell<<lambda_1476e22cf91a71e3a9fa5d3e4bd39d8f> >   tes.h:522
namespace f4m_140102f00 {
namespace BSContainer
{
    enum ForEachResult
    {
        ForEachResult_Continue = 0,
        ForEachResult_Stop = 1
    };
}

struct GridCellArray;
class TESObjectCELL;

struct TESFinishLoadGameLambda
{
    BSContainer::ForEachResult operator()(TESObjectCELL* apCell) const;
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

class TES
{
public:
    uint8_t pad00[0x18];
    GridCellArray* gridCellArray;
    uint8_t pad20[0x38];
    TESObjectCELL* currentCell;
    uint8_t pad60[0x78];
    TESWorldSpace* worldSpace;
};

class TESObjectCELL
{
public:
    uint8_t pad00[0x44];
    uint8_t cellState;
};

extern "C" TES* tes_f;
void TESObjectCELL_SetAllRefsLoaded(TESObjectCELL* apCell);
BSContainer::ForEachResult GridCellArray_ForEachAttachedCell_8(
    GridCellArray* apGridCellArray,
    const TESFinishLoadGameLambda& arFunc,
    TESObjectCELL* apStartCell);


inline BSContainer::ForEachResult TESFinishLoadGameLambda::operator()(TESObjectCELL* apCell) const
{
    TESObjectCELL_SetAllRefsLoaded(apCell);
    return BSContainer::ForEachResult_Stop;
}

// src: PC_PDB_2019 0x140102f00
BSContainer::ForEachResult TES_ForEachLoadedCell(
    const TES* apThis,
    const TESFinishLoadGameLambda& arFunc,
    TESObjectCELL* apStartCell)
{
    BSContainer::ForEachResult result = BSContainer::ForEachResult_Continue;
    if (tes_f->currentCell)
    {
        result = arFunc(tes_f->currentCell);
    }
    else
    {
        result = GridCellArray_ForEachAttachedCell_8(apThis->gridCellArray, arFunc, apStartCell);
        if (result == BSContainer::ForEachResult_Stop)
        {
            TESWorldSpace* worldSpace = apThis->worldSpace;
            TESObjectCELL* skyCell = worldSpace ? worldSpace->GetSkyCell() : 0;
            if (skyCell && skyCell->cellState == 8)
            {
                result = arFunc(skyCell);
            }
        }
    }
    return result;
}
}   // namespace f4m_140102f00
