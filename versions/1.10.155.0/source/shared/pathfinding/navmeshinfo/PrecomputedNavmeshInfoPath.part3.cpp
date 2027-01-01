#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x140755820
// TESWorldSpace::ForEachCell<ForEachReferenceFunc<`anonymous namespace'::FindRoadMarkersFunctor> const >   tesworldspace.h:382
namespace f4m_140755830 {
namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

template <class E>
class BSTScatterTableIterator {
public:
    BSTScatterTableIterator(E* apTable, uint32_t size) : entry(0), last(0)
    {
        if (apTable) {
            entry = apTable;
            last = apTable + size;
            Skip();
        }
    }
    explicit BSTScatterTableIterator(E* apEnd) : entry(apEnd), last(apEnd) {}

    bool IsValid() const { return entry >= last || entry->next; }
    void Skip()
    {
        while (!IsValid())
            ++entry;
    }

    BSTScatterTableIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && !entry->next);
        return *this;
    }
    bool operator!=(const BSTScatterTableIterator& other) const { return entry != other.entry; }

    E* entry;
    E* last;
};

template <class K, class V>
struct BSTScatterTableEntry {
    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K, class V>
class BSTCellMap {
public:
    typedef BSTScatterTableEntry<K, V> Entry;
    typedef BSTScatterTableIterator<Entry> iterator;

    iterator begin() const { return iterator(entries, size); }
    iterator end() const { return iterator(entries ? entries + size : 0); }
    void GetAt(const iterator& aIter, V& aValue) const
    {
        if (aIter.entry)
            aValue = aIter.entry->second;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;
};

namespace {
struct FindRoadMarkersFunctor;
}

class TESObjectCELL {
public:
    BSContainer::ForEachResult TESObjectCELL_ForEachReference(const FindRoadMarkersFunctor& aFunc);
};

template <class F>
struct ForEachReferenceFunc {
    BSContainer::ForEachResult operator()(TESObjectCELL* apCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (apCell)
            result = apCell->TESObjectCELL_ForEachReference(rFunc);
        return result;
    }

    const F& rFunc;
};

class TESWorldSpace {
public:
    TESObjectCELL* GetPersistentCell() const;

    template <class T>
    BSContainer::ForEachResult ForEachCell(T& aFunc, TESObjectCELL* apStartCell);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    BSTCellMap<int, TESObjectCELL*> CellMap;
};

// src: PC_PDB_2019 0x140755830
template <>
BSContainer::ForEachResult TESWorldSpace::ForEachCell<const ForEachReferenceFunc<FindRoadMarkersFunctor> >(
    const ForEachReferenceFunc<FindRoadMarkersFunctor>& aFunc, TESObjectCELL* apStartCell)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (GetPersistentCell())
        result = aFunc(GetPersistentCell());

    BSTCellMap<int, TESObjectCELL*>::iterator iterEnd = CellMap.end();
    BSTCellMap<int, TESObjectCELL*>::iterator iter = CellMap.begin();
    if (apStartCell) {
        while (iter != iterEnd && result == BSContainer::kContinue) {
            TESObjectCELL* pCell = 0;
            CellMap.GetAt(iter, pCell);
            ++iter;
            if (apStartCell == pCell) {
                result = aFunc(pCell);
                break;
            }
        }
    }
    while (iter != iterEnd && result == BSContainer::kContinue) {
        TESObjectCELL* pCell = 0;
        CellMap.GetAt(iter, pCell);
        ++iter;
        result = aFunc(pCell);
    }
    return result;
}
}   // namespace f4m_140755830

// @f4 0x140755aa0
// TESDataHandler::ForEachInteriorCell<ForEachReferenceFunc<`anonymous namespace'::FindRoadMarkersFunctor> >   tesdatahandler.h:719
namespace f4m_140755ab0 {
// TESDataHandler::ForEachInteriorCell<ForEachReferenceFunc<`anonymous namespace'::CheckRefAgainstConditionsFunc> >
// src: PC_PDB_2019 0x1405ea310
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

namespace { struct CheckRefAgainstConditionsFunc { void* p; }; }

class TESObjectCELL;
BSContainer::ForEachResult TESObjectCELL_ForEachReference(TESObjectCELL* apCell, CheckRefAgainstConditionsFunc& arFunc); // TESObjectCELL::ForEachReference<...>

template <class F> struct ForEachReferenceFunc
{
    F& rFunc;
    BSContainer::ForEachResult operator()(TESObjectCELL* apCell) const { return TESObjectCELL_ForEachReference(apCell, rFunc); }
};

template <class T> struct NiTPrimitiveArray_1405ea310
{
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
};

class TESDataHandler
{
public:
    char pad[0xf60];
    NiTPrimitiveArray_1405ea310<TESObjectCELL*> interiorCells; // +0xf60
    template <class F> BSContainer::ForEachResult ForEachInteriorCell(const F& arFunc, TESObjectCELL* apStartInt);
};

template <class F> BSContainer::ForEachResult TESDataHandler::ForEachInteriorCell(const F& arFunc, TESObjectCELL* apStartInt)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    unsigned int uiCount = interiorCells.m_usSize;
    unsigned int i = 0;
    if (apStartInt)
    {
        for (; i < uiCount; i++)
        {
            if (apStartInt == interiorCells.m_pBase[i])
                break;
        }
    }
    for (; i < uiCount && result == BSContainer::kContinue; i++)
    {
        TESObjectCELL* pCell = interiorCells.m_pBase[i];
        if (pCell)
            result = arFunc(pCell);
    }
    return result;
}

template BSContainer::ForEachResult TESDataHandler::ForEachInteriorCell<ForEachReferenceFunc<CheckRefAgainstConditionsFunc> >(const ForEachReferenceFunc<CheckRefAgainstConditionsFunc>&, TESObjectCELL*);
}   // namespace f4m_140755ab0

// @f4 0x140755b50
// TES::ForEachReference<`anonymous namespace'::FindRoadMarkersFunctor>   tes.h:739
namespace f4m_140755b60 {
// src: PC_PDB_2019 0x140755b60


namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace {
struct FindRoadMarkersFunctor {};
}

template <class F>
struct ForEachReferenceFunc {
    const F* functor;
};

class TESObjectCELL {
public:
    template <class F>
    BSContainer::ForEachResult ForEachReference(const F& functor);
};

class TESWorldSpace {
public:
    template <class F>
    BSContainer::ForEachResult ForEachCell(F& func, TESObjectCELL* startCell);
};

namespace detail {
template <class T>
struct ArrayView : BSTArrayHeapAllocator, BSTArrayBase {
    T* begin() { return (T*)data; }
    T* end() { return (T*)data + size; }
    bool empty() const { return size == 0; }
};
}

struct TESDataHandler {
    uint8_t pad_0000[0x758];
    detail::ArrayView<TESWorldSpace*> worldSpaces;
    uint8_t pad_0770[0xf60 - 0x770];
    TESObjectCELL** interiorCells;
    uint16_t interiorCellAlloc;
    uint16_t interiorCellCount;
};

extern TESDataHandler* DAT_1458cf080;

BSContainer::ForEachResult TES_ForEachReference(void* self, const FindRoadMarkersFunctor& functor, TESObjectCELL* startCell, TESWorldSpace* worldSpace) {
    TESDataHandler* dh = DAT_1458cf080;
    const ForEachReferenceFunc<FindRoadMarkersFunctor> func = { &functor };
    BSContainer::ForEachResult result = BSContainer::kContinue;

    if (!worldSpace) {
        uint32_t count = dh->interiorCellCount;
        BSContainer::ForEachResult cellResult = BSContainer::kContinue;
        uint32_t idx = 0;
        if (startCell) {
            uint32_t i = 0;
            for (; i < count; ++i) {
                if (startCell == dh->interiorCells[i]) {
                    break;
                }
            }
            idx = i;
        }
        for (; idx < count; ++idx) {
            if (cellResult != BSContainer::kContinue) {
                break;
            }
            TESObjectCELL* cell = dh->interiorCells[idx];
            if (cell) {
                cellResult = cell->ForEachReference(functor);
            }
        }
        dh = DAT_1458cf080;
        if (cellResult != BSContainer::kContinue) {
            return cellResult;
        }
    }

    detail::ArrayView<TESWorldSpace*>& wsArr = dh->worldSpaces;
    TESWorldSpace** it = wsArr.empty() ? 0 : wsArr.begin();
    TESWorldSpace** end = wsArr.empty() ? 0 : wsArr.end();
    for (; it != end; ++it) {
        TESWorldSpace* ws = *it;
        if (ws) {
            result = ws->ForEachCell(func, startCell);
            if (result == BSContainer::kStop) {
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_140755b60

// @f4 0x140755ea0
// `anonymous namespace'::FindRoadMarkersFunctor::FindRoadMarkersFunctor   precomputednavmeshinfopath.cpp:57
namespace f4m_140755eb0 {
extern "C" void* BSTSingletonImplicit_QInstance();

struct Cls_140755eb0 {
    void* unk00;
    void* unk08;
};

extern "C" Cls_140755eb0* FindRoadMarkersFunctor_ctor(Cls_140755eb0* self, void* arg)
{
    self->unk00 = arg;
    self->unk08 = nullptr;
    BSTSingletonImplicit_QInstance();
    void* rax = BSTSingletonImplicit_QInstance();
    uint8_t* p = static_cast<uint8_t*>(rax);
    void* rcx = *reinterpret_cast<void**>(p + 0x8a0);
    if (rcx != nullptr && *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(rcx) + 0x1a) == 0x24) {
        self->unk08 = rcx;
    } else {
        self->unk08 = nullptr;
    }
    return self;
}
}   // namespace f4m_140755eb0

// @f4 0x140755f40
// BSScrapArray<BSNavmeshInfo const *>::~BSScrapArray<BSNavmeshInfo const *>
namespace f4m_140755f50 {
struct BSNavmeshInfo;  // BSNavmeshInfo
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>
struct BSNavmeshInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSNavmeshInfoPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140755f50

// @f4 0x140756150
// `anonymous namespace'::FindRoadMarkersFunctor::operator()   precomputednavmeshinfopath.cpp:66
#pragma push_macro("BSTObjectArenaScrapAlloc_140756160")
#pragma push_macro("BSTObjectArena_140756160")
namespace f4m_140756160 {
// addr: 0x140756160
// src: Fallout FindRoadMarkersFunctor::operator() (PC_PDB_2019 0x140756160)
// FindRoadMarkersFunctor::operator() (anonymous namespace)
// Adds a reference to the marker arena when its road matches and it is not already present.
// Shared/Pathfinding/NavMeshInfo/PrecomputedNavmeshInfoPath.cpp

class TESObjectREFR;
#define BSTObjectArenaScrapAlloc_140756160 BSTObjectArenaScrapAlloc
struct BSTObjectArenaScrapAlloc_140756160 {
};

struct RefHdr_140756160 {
    char pad[0xE0];
    void* pRoad;
};

struct ArenaIter_140756160 {
    TESObjectREFR** pPos;
    char* pPage;

    ArenaIter_140756160() {}
    ArenaIter_140756160(const ArenaIter_140756160& o) : pPos(o.pPos), pPage(o.pPage) {}
    ArenaIter_140756160(TESObjectREFR** apPos, char* apPage) : pPos(apPos), pPage(apPage) {}
};

struct Functor_140756160;

#define BSTObjectArena_140756160 BSTObjectArena
template <class T, class Alloc, int PageSize>
class BSTObjectArena_140756160 {
    friend struct Functor_140756160;
public:
    char pad00[8];
    char* pPage;
    char pad10[8];
    char* pBase;
    char pad20[8];
    TESObjectREFR** pEnd;
    TESObjectREFR** pCur;

    TESObjectREFR** Fix(TESObjectREFR** p) const
    {
        if (pBase && (char*)p >= pBase + 0x100) {
            TESObjectREFR** n = *(TESObjectREFR***)(pBase + 0x100);
            if (n)
                p = n;
        }
        return p;
    }

    static bool Find(const BSTObjectArena_140756160* self, const ArenaIter_140756160& first, TESObjectREFR* apRef, unsigned int& aIdx)
    {
        TESObjectREFR** end = self->Fix(self->pEnd);
        ArenaIter_140756160 it(first);
        while (it.pPos != end) {
            if (*it.pPos == apRef)
                return true;
            char* lim = it.pPage + 0x100;
            ++it.pPos;
            ++aIdx;
            if ((char*)it.pPos >= lim) {
                it.pPage = *(char**)lim;
                if (it.pPage)
                    it.pPos = (TESObjectREFR**)it.pPage;
            }
        }
        return false;
    }

    ArenaIter_140756160 Begin() const
    {
        return pCur == pEnd ? ArenaIter_140756160(Fix(pEnd), 0) : ArenaIter_140756160(pPage ? pCur : 0, pPage);
    }

private:
    void* Reserve();
};

typedef BSTObjectArena_140756160<const TESObjectREFR*, BSTObjectArenaScrapAlloc_140756160, 32> Arena_140756160;

struct Functor_140756160 {
    Arena_140756160* pArena;
    void* pRoad;

    int FindRoadMarkersFunctor_op_call(TESObjectREFR* apRef);
};

int Functor_140756160::FindRoadMarkersFunctor_op_call(TESObjectREFR* apRef)
{
    void* road = ((RefHdr_140756160*)apRef)->pRoad;
    if (road && road == pRoad) {
        Arena_140756160* a = pArena;
        unsigned int idx = 0;
        bool found = Arena_140756160::Find(a, a->Begin(), apRef, idx);
        if (!found || idx == 0xFFFFFFFF) {
            TESObjectREFR** slot = (TESObjectREFR**)a->Reserve();
            if (slot)
                *slot = apRef;
        }
    }
    return 1;
}
}   // namespace f4m_140756160
#pragma pop_macro("BSTObjectArenaScrapAlloc_140756160")
#pragma pop_macro("BSTObjectArena_140756160")

// @f4 0x1407564e0
// BSTObjectArena<TESObjectREFR const *,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1407564f0 {
// BSTObjectArena_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_1407564f0
