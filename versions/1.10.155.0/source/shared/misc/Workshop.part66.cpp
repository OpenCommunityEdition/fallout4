#include "f4_common.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1402261d0
// ExtraDataList::ForEachLinkedRefChild<<lambda_7ea01dca917a8139256d93872040a643> >   extradatalist.h:1210
namespace f4m_1402261e0 {
struct VisitContext;
struct BGSKeyword;

struct ReferenceHandle
{
    uint32_t value;
};

struct LinkedReference
{
    BGSKeyword* keyword;
    ReferenceHandle handle;
};

struct LinkedReferenceStorage
{
    uint32_t capacityAndFlags;
    union
    {
        LinkedReference* heap;
        LinkedReference inlineReference;
    };

    const LinkedReference* Data() const
    {
        return capacityAndFlags & 0x80000000u ? &inlineReference : heap;
    }
};

struct ExtraLinkedReferences
{
    const void* vtable;
    void* next;
    uint8_t recordFlags;
    uint8_t listFlags;
    uint8_t type;
    uint32_t extraFlags;
    LinkedReferenceStorage storage;
    uint32_t count;

    const LinkedReference* Begin() const
    {
        if (!count)
            return nullptr;
        return storage.Data();
    }

    const LinkedReference* End() const
    {
        if (!count)
            return nullptr;
        return storage.Data() + count;
    }
};

struct ExtraRecordList
{
    void* head;
    void** tail;
    uint8_t* presence;
};

struct ExtraListLock
{
    uint32_t state;
    uint32_t owner;
};

struct ExtraDataList
{
    const void* vtable;
    ExtraRecordList records;
    ExtraListLock lock;
};

void BSReadWriteLock_LockForRead(ExtraListLock* lock);
void BSReadWriteLock_UnlockRead(ExtraListLock* lock);
ExtraLinkedReferences* BaseExtraList_GetExtraData(ExtraRecordList* list, uint8_t type);
int lambda_7ea01dca_op_call(const VisitContext* context, const ReferenceHandle* handle);

struct ReadLockScope
{
    ExtraListLock* lock;

    void Enter(ExtraListLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

void ExtraDataList_ForEachLinkedRefChild(ExtraDataList* extraList, const VisitContext* context, BGSKeyword* keyword)
{
    ReadLockScope scope;
    scope.Enter(&extraList->lock);
    const ExtraLinkedReferences* linked = BaseExtraList_GetExtraData(&extraList->records, 0x51);
    scope.Leave();

    if (linked)
    {
        const LinkedReference* entry = linked->Begin();
        const LinkedReference* end = linked->End();
        for (; entry != end; ++entry)
        {
            if (entry->keyword == keyword)
            {
                ReferenceHandle handle = entry->handle;
                if (lambda_7ea01dca_op_call(context, &handle) != 1)
                    break;
            }
        }
    }
}
}   // namespace f4m_1402261e0

// @f4 0x140226960
// ExtraDataList::ForEachLinkedRefChildPair<<lambda_6a5107356313abfd0bb485140bf7f92a> >   extradatalist.h:1227
namespace f4m_140226970 {
struct BSReadWriteLock_140226970
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140226970
{
    explicit BSAutoWriteLock_140226970(BSReadWriteLock_140226970* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock_140226970() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock_140226970* lock;
};

struct Entry_140226970
{
    void* key;
    uint32_t value;
    uint32_t pad;
};

struct Found_140226970
{
    char pad00[0x18];
    uint32_t flags;                 // 0x18
    uint32_t pad1c;
    Entry_140226970* dataSlot;      // 0x20 (inline storage start, or the data pointer)
    char pad28[0x30 - 0x28];
    uint32_t count;                 // 0x30

    Entry_140226970* Data() { return (flags & 0x80000000) ? (Entry_140226970*)&dataSlot : dataSlot; }
    Entry_140226970* begin() { return count == 0 ? 0 : Data(); }
    Entry_140226970* end() { return count == 0 ? 0 : Data() + count; }
};

Found_140226970* BaseExtraList_GetExtraData(void* chain, uint8_t type) throw();
int lambda_6a510735_op_call(void* visitor, void* key, uint32_t* value) throw();

class Holder_140226970
{
public:
    char pad00[8];
    char chain[0x18];                        // 0x08
    BSReadWriteLock_140226970 lock;          // 0x20

    void ExtraDataList_ForEachLinkedRefChildPair(void* visitor);
};

void Holder_140226970::ExtraDataList_ForEachLinkedRefChildPair(void* visitor)
{
    Found_140226970* found;
    {
        BSAutoWriteLock_140226970 guard(&lock);
        found = BaseExtraList_GetExtraData(chain, 0x51);
    }
    if (found)
    {
        Entry_140226970* it = found->begin();
        Entry_140226970* last = found->end();
        for (; it != last; ++it)
        {
            uint32_t value = it->value;
            if (lambda_6a510735_op_call(visitor, it->key, &value) != 1)
                break;
        }
    }
}
}   // namespace f4m_140226970

// @f4 0x140226a30
// TES::ForEachLoadedCell<ForEachReferenceFunc<<lambda_0d86108d67c861dee69e49cf010e39ce> > >   tes.h:522
namespace f4m_140226a40 {
// addr: 0x14053fd70
// src: Fallout4 PC_PDB_2019 0x14053fd70 TES::ForEachLoadedCell

struct TESObjectCELL_14053fd70 {
    char pad[0x44];
    unsigned char cCellState;
};

struct ForEachReferenceFunc_14053fd70 {
    void* pLambda;
};

struct TES_14053fd70 {
    char pad[0x18];
    void* pGridCells;
};

extern "C" void* tes_f;
extern "C" int GridCellArray_ForEachAttachedCell(void* apGrid, ForEachReferenceFunc_14053fd70& arFunc);
extern "C" TESObjectCELL_14053fd70* TES_GetSkyCell(const TES_14053fd70* apTES);
extern "C" int TESObjectCELL_ForEachReference(TESObjectCELL_14053fd70* apCell, ForEachReferenceFunc_14053fd70 aFunc);

int TES_ForEachLoadedCell(TES_14053fd70* self, ForEachReferenceFunc_14053fd70& arFunc) {
    int iResult;
    TESObjectCELL_14053fd70* pInterior = *(TESObjectCELL_14053fd70**)((char*)tes_f + 0x58);
    if (pInterior) {
        iResult = TESObjectCELL_ForEachReference(pInterior, arFunc);
    } else {
        iResult = GridCellArray_ForEachAttachedCell(self->pGridCells, arFunc);
        if (iResult == 1) {
            TESObjectCELL_14053fd70* pSky = TES_GetSkyCell(self);
            if (pSky && pSky->cCellState == 8)
                iResult = TESObjectCELL_ForEachReference(pSky, arFunc);
        }
    }
    return iResult;
}
}   // namespace f4m_140226a40

// @f4 0x140226ac0
// TES::ForEachLoadedCell<ForEachReferenceFunc<<lambda_e6d372fb0353050c23c27b164e4f5965> > >   tes.h:522
namespace f4m_140226ad0 {
// addr: 0x14053fd70
// src: Fallout4 PC_PDB_2019 0x14053fd70 TES::ForEachLoadedCell

struct TESObjectCELL_14053fd70 {
    char pad[0x44];
    unsigned char cCellState;
};

struct ForEachReferenceFunc_14053fd70 {
    void* pLambda;
};

struct TES_14053fd70 {
    char pad[0x18];
    void* pGridCells;
};

extern "C" void* tes_f;
extern "C" int GridCellArray_ForEachAttachedCell_2(void* apGrid, ForEachReferenceFunc_14053fd70& arFunc);
extern "C" TESObjectCELL_14053fd70* TES_GetSkyCell(const TES_14053fd70* apTES);
extern "C" int TESObjectCELL_ForEachReference_2(TESObjectCELL_14053fd70* apCell, ForEachReferenceFunc_14053fd70 aFunc);

int TES_ForEachLoadedCell_2(TES_14053fd70* self, ForEachReferenceFunc_14053fd70& arFunc) {
    int iResult;
    TESObjectCELL_14053fd70* pInterior = *(TESObjectCELL_14053fd70**)((char*)tes_f + 0x58);
    if (pInterior) {
        iResult = TESObjectCELL_ForEachReference_2(pInterior, arFunc);
    } else {
        iResult = GridCellArray_ForEachAttachedCell_2(self->pGridCells, arFunc);
        if (iResult == 1) {
            TESObjectCELL_14053fd70* pSky = TES_GetSkyCell(self);
            if (pSky && pSky->cCellState == 8)
                iResult = TESObjectCELL_ForEachReference_2(pSky, arFunc);
        }
    }
    return iResult;
}
}   // namespace f4m_140226ad0

// @f4 0x140226b50
// TES::ForEachLoadedCell<<lambda_1b331e4343800d0e4e1fa335c350a4a7> >   tes.h:522
namespace f4m_140226b60 {
namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}
using BSContainer::ForEachResult;

class TESWorldSpace;
class BGSLocalizedString {
    const char* pData;
};

class TESFullName {
public:
    virtual ~TESFullName();
    BGSLocalizedString cFullName;
};

template <class T>
struct BSTSmartPointer { T* pPtr; };
template <class T>
struct NiPointer { T* m_pObject; };
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};

template <class T> struct BSTScatterTableTraits {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTScatterTableHeapAllocator {};
template <class T> struct BSTHashMapTraits {};
template <class T> struct BSTScatterTableEntry;

template <class T>
struct BSTScatterTableKernel : BSTScatterTableTraits<T>, BSTScatterTableDefaultHashPolicy<T> {
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry<T>* pTerminator;
};

template <class T>
struct BSTScatterTableBase : BSTScatterTableKernel<T> {
    BSTScatterTableHeapAllocator<T> allocator;
    BSTScatterTableEntry<T>* pTable;
};

template <class T>
struct BSTSet : BSTHashMapTraits<T>, BSTScatterTableBase<T> {};

class ExtraDataList;
class TESObjectLAND;
class NavMeshArray;
class TESObjectREFR;
namespace BGSWaterCollisionManager { class AutoWater; class BGSWaterUpdateI; }

class TESObjectCELL : public TESForm, public TESFullName {
public:
    TESWorldSpace* GetWorldSpace() const
    {
        return (sCellFlags & 1) ? 0 : pWorldSpace;
    }

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList> spExtraList;
    void* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR> > ReferencesA;
    BSTSmartPointer<BGSWaterCollisionManager::AutoWater> spAutoWater;
    BSTSet<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI> > WaterSet;
    BSSpinLock kSpinLock;
    TESWorldSpace* pWorldSpace;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }
struct PositionPlayerEvent;
class GridDistantArray;
class GridCellArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent> {
public:
    TESObjectCELL* GetSkyCell() const;
    template <class Func>
    ForEachResult ForEachLoadedCell(const Func& arFunc, TESObjectCELL* apStartCell) const;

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
};
extern TES* tes_f;

// Capture names are inferred from the world-space comparison and reference traversal.
struct lambda_3f2169ccefc70eb09a2669d4a0b9edc6;
ForEachResult TESObjectCELL_ForEachReference_3(TESObjectCELL*, const lambda_3f2169ccefc70eb09a2669d4a0b9edc6&);
struct lambda_1b331e4343800d0e4e1fa335c350a4a7 {
    TESObjectCELL* const& rpCell;
    const lambda_3f2169ccefc70eb09a2669d4a0b9edc6& rVisitReferences;

    ForEachResult operator()(TESObjectCELL* pCell) const
    {
        if (pCell->GetWorldSpace() == rpCell->GetWorldSpace())
            TESObjectCELL_ForEachReference_3(pCell, rVisitReferences);
        return BSContainer::Continue;
    }
};

ForEachResult GridCellArray_ForEachAttachedCell_3(GridCellArray*, const lambda_1b331e4343800d0e4e1fa335c350a4a7&, TESObjectCELL*);

// Out-of-line copy of lambda_1b331e4343800d0e4e1fa335c350a4a7::operator().
ForEachResult lambda_1b331e43_op_call(const lambda_1b331e4343800d0e4e1fa335c350a4a7&, TESObjectCELL*);

// src: PC_PDB_2019 0x140226b60
template <>
ForEachResult TES::ForEachLoadedCell<lambda_1b331e4343800d0e4e1fa335c350a4a7>(const lambda_1b331e4343800d0e4e1fa335c350a4a7& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* pCell = tes_f->pInteriorCell;
    if (pCell) {
        result = arFunc(pCell);
    } else {
        result = GridCellArray_ForEachAttachedCell_3(pGridCellA, arFunc, apStartCell);
        if (result == BSContainer::Continue) {
            TESObjectCELL* pSkyCell = GetSkyCell();
            if (pSkyCell && pSkyCell->cCellState == 8)
                result = lambda_1b331e43_op_call(arFunc, pSkyCell);
        }
    }
    return result;
}
}   // namespace f4m_140226b60

// @f4 0x140226c10
// TES::ForEachLoadedCell<<lambda_d67039b4bb0ed6e15dcb3987e7d94e6d> >   tes.h:522
namespace f4m_140226c20 {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class LambdaD67039b4 { public: void* pArg; };
typedef LambdaD67039b4 LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult GridCellArray_ForEachAttachedCell_4(LoadedRefFunc const& arFunc);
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
    void TESObjectCELL_ForEachReference_4(void* apArg);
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

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedCell(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_f;

static __forceinline ForEachResult VisitCell(TESObjectCELL* apCell, LoadedRefFunc const& arFunc)
{
    apCell->TESObjectCELL_ForEachReference_4(arFunc.pArg);
    return BSContainer::kContinue;
}

// src: PC_PDB_2019 0x140226c20
template<> ForEachResult TES::ForEachLoadedCell(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    if (TESObjectCELL* interior = tes_f->pInteriorCell) {
        result = VisitCell(interior, arFunc);
    } else {
        ForEachResult r = pGridCellA->GridCellArray_ForEachAttachedCell_4(arFunc);
        result = r;
        if (r == BSContainer::kContinue) {
            TESObjectCELL* sky = GetSkyCell();
            if (sky && sky->cCellState == 8) {
                VisitCell(sky, arFunc);
                result = r;
            }
        }
    }
    return result;
}
}   // namespace f4m_140226c20

// @f4 0x140226ca0
// TES::ForEachLoadedReference<<lambda_0d86108d67c861dee69e49cf010e39ce> >   tes.h:728
namespace f4m_140226cb0 {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class Lambda0d86108d;
typedef Lambda0d86108d LoadedRefFunc;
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
    ForEachResult TESObjectCELL_ForEachReference(const Lambda0d86108d& func);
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

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_f;

// src: PC_PDB_2019 0x140226cb0
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = tes_f->pInteriorCell;
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        result = pGridCellA->GridCellArray_ForEachAttachedCell(func);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = GetSkyCell();
        if (sky && sky->cCellState == 8)
            result = sky->TESObjectCELL_ForEachReference(arFunc);
    }
    goto done;

visitInterior:
    result = interior->TESObjectCELL_ForEachReference(arFunc);
done:
    return result;
}
}   // namespace f4m_140226cb0

// @f4 0x140226d30
// TES::ForEachLoadedReference<<lambda_e6d372fb0353050c23c27b164e4f5965> >   tes.h:728
namespace f4m_140226d40 {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class lambda_3f2169ccefc70eb09a2669d4a0b9edc6 {};
class lambda_e6d372fb0353050c23c27b164e4f5965 : public lambda_3f2169ccefc70eb09a2669d4a0b9edc6 {};
typedef lambda_e6d372fb0353050c23c27b164e4f5965 LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
template<class F> struct ForEachReferenceFunc {
    const F& arFunc;
    ForEachReferenceFunc(const F& f) : arFunc(f) {}
};
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult GridCellArray_ForEachAttachedCell_2(const ForEachReferenceFunc<LoadedRefFunc>& func);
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
    ForEachResult TESObjectCELL_ForEachReference_2(const lambda_3f2169ccefc70eb09a2669d4a0b9edc6& func);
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

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_f;

// src: PC_PDB_2019 0x140226d40
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = tes_f->pInteriorCell;
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        result = pGridCellA->GridCellArray_ForEachAttachedCell_2(func);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = GetSkyCell();
        if (sky && sky->cCellState == 8)
            result = sky->TESObjectCELL_ForEachReference_2(arFunc);
    }
    goto done;

visitInterior:
    result = interior->TESObjectCELL_ForEachReference_2(arFunc);
done:
    return result;
}
}   // namespace f4m_140226d40

// @f4 0x140226dc0
// BGSObjectInstanceExtra::ForEachMod<<lambda_1e44b046de0b2f675cffab26b3ecdfa3> >   bgsobjectinstanceextra.h:162
namespace f4m_140226dd0 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData(owner, &saved);
}
}   // namespace f4m_140226dd0

// @f4 0x140226de0
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_b40b585f3ca50043ffa0bcb553940547> >   bgsobjectinstanceextra.h:144
namespace f4m_140226df0 {
extern "C" void* BGSObjectInstanceExtra_GetModFromID(uint32_t value);
extern "C" void* BGSConstructibleObject_FindRecipe(void* object);
extern "C" void lambda_b620b0be_op_call(void* target, void* object);

struct SubBlock {
    void* base;
    uint32_t offset;
};

struct OwnerBlock {
    uint64_t reserved0;
    uint64_t reserved8;
    uint64_t reserved10;
    SubBlock* sub;
};

// Walks a packed table of records, resolves each id and notifies a listener.
void BGSObjectInstanceExtra_ForEachModIndexData(OwnerBlock* owner, void** out)
{
    SubBlock* sub = owner->sub;
    if (!sub)
        return;

    void* base = sub->base;
    uint32_t index = 0;
    uint32_t sum;
    uint32_t passes;
    uint32_t count;
    uint8_t* items;

    if (!base)
        goto empty;
    uint8_t* cursor = (uint8_t*)base + sub->offset;
    if (!cursor)
        goto empty;

    sum = index;
    passes = index;
parse_loop:
    {
        uint8_t tag = cursor[3];
        if (tag == 0)
            goto parse_zero;
        if (tag == 0xff)
            goto empty;
        uint32_t word = *(uint32_t*)cursor;
        ++passes;
        cursor += 4;
        sum += word & 0xffffff;
        if (passes < 1)
            goto parse_loop;
    }

empty:
    items = (uint8_t*)index;
    count = index;

loop_check:
    {
        uint8_t* entry = items;
        for (; index < count; ++index, entry += 8) {
            uint32_t value = *(uint32_t*)entry;
            void* resolved = BGSObjectInstanceExtra_GetModFromID(value);
            if (!resolved)
                goto next_item;
            void** node = (void**)*out;
            if (entry[6] != 0)
                goto next_item;
            if (*(uint8_t*)node[0] != 0) {
                uint8_t bit = (uint8_t)(*(uint32_t*)((uint8_t*)resolved + 0x10) >> 7);
                if ((bit & 1) != 0)
                    goto next_item;
            }
            void* sink = node[1];
            void* next = BGSConstructibleObject_FindRecipe(resolved);
            if (!next)
                goto next_item;
            uint8_t bit2 = (uint8_t)(*(uint32_t*)((uint8_t*)next + 0x10) >> 5);
            if ((bit2 & 1) != 0)
                goto next_item;
            lambda_b620b0be_op_call(*(void**)sink, next);
        next_item:
            ;
        }
    }
    return;

parse_zero:
    {
        uint32_t packed = *(uint32_t*)cursor;
        uint32_t shifted = packed >> 3;
        items = (uint8_t*)((uintptr_t)sum + (uintptr_t)base);
        count = shifted & 0x1fffff;
        goto loop_check;
    }
}
}   // namespace f4m_140226df0
