#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x140754f60
// PrecomputedNavmeshInfoPathMap::PrecomputedNavmeshInfoPathMap   precomputednavmeshinfopath.cpp:34
namespace f4m_140754f70 {
void BSPrecomputedNavmeshInfoPathMap_ctor();

void *PrecomputedNavmeshInfoPathMap_ctor(void *object) {
  BSPrecomputedNavmeshInfoPathMap_ctor();
  return object;
}
}   // namespace f4m_140754f70

// @f4 0x140754f80
// PrecomputedNavmeshInfoPathMap::~PrecomputedNavmeshInfoPathMap   precomputednavmeshinfopath.cpp:40
namespace f4m_140754f90 {
void BSPrecomputedNavmeshInfoPathMap_dtor(void*);
void BSPrecomputedNavmeshInfoPathMap_ClearPrecomputedPaths(void*);

void PrecomputedNavmeshInfoPathMap_dtor(void* apArg1)
{
    BSPrecomputedNavmeshInfoPathMap_ClearPrecomputedPaths(apArg1);
    BSPrecomputedNavmeshInfoPathMap_dtor(apArg1);
}
}   // namespace f4m_140754f90

// @f4 0x140755400
// <lambda_dbf33b2a57f63854dd518332200584dc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140755410 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_dbf33b2a_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140755410

// @f4 0x1407555a0
// <lambda_9f6f04dc184aee8977cf3cc6ef371a5f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407555b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_9f6f04dc_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407555b0

// @f4 0x1407555c0
// <lambda_9f6f04dc184aee8977cf3cc6ef371a5f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407555d0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_9f6f04dc(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407555d0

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

// @f4 0x140755970
// TES::ForEachCell<ForEachReferenceFunc<`anonymous namespace'::FindRoadMarkersFunctor> >   tes.h:603
namespace f4m_140755980 {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TESObjectCELL;

struct FindRoadMarkersFunctor;

template <class F>
struct ForEachReferenceFunc {
    const F& rFunc;
};

class TESWorldSpace {
public:
    BSContainer::ForEachResult TESWorldSpace_ForEachCell(const ForEachReferenceFunc<FindRoadMarkersFunctor>& arFunc, TESObjectCELL* apStartCell);   // TESWorldSpace::ForEachCell
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator() : pPosition(0) {}
        bool operator!=(const iterator& arOther) const { return pPosition != arOther.pPosition; }
        iterator& operator++() { ++pPosition; return *this; }
        T& operator*() const { return *pPosition; }
        T* pPosition;
    };
    iterator begin() const { iterator it; if (size) it.pPosition = static_cast<T*>(data); return it; }
    iterator end() const { iterator it; if (size) it.pPosition = static_cast<T*>(data) + size; return it; }
};

class TESDataHandler {
public:
    BSContainer::ForEachResult TESDataHandler_ForEachInteriorCell(const ForEachReferenceFunc<FindRoadMarkersFunctor>& arFunc, TESObjectCELL* apStartCell);   // TESDataHandler::ForEachInteriorCell
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6a0;
    uint64_t unk6a8;
    uint64_t unk6b0;
    uint64_t unk6b8;
    uint64_t unk6c0;
    uint64_t unk6c8;
    uint64_t unk6d0;
    uint64_t unk6d8;
    uint64_t unk6e0;
    uint64_t unk6e8;
    uint64_t unk6f0;
    uint64_t unk6f8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    BSTArray<TESWorldSpace*> WorldSpaces;   // 758
};

extern TESDataHandler* DAT_1458cf080;   // TESDataHandler::pinstanceS

class TES {
public:
    template <class F>
    BSContainer::ForEachResult TES_ForEachCell(const F& arFunc, TESObjectCELL* apStartCell, TESWorldSpace* apStartWorld);
};

template <>
BSContainer::ForEachResult TES::TES_ForEachCell<ForEachReferenceFunc<FindRoadMarkersFunctor> >(const ForEachReferenceFunc<FindRoadMarkersFunctor>& arFunc, TESObjectCELL* apStartCell, TESWorldSpace* apStartWorld) {
    if (!apStartWorld) {
        BSContainer::ForEachResult eInteriorResult = DAT_1458cf080->TESDataHandler_ForEachInteriorCell(arFunc, apStartCell);
        if (eInteriorResult != BSContainer::kContinue)
            return eInteriorResult;
    }
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (TESWorldSpace* pWorld : DAT_1458cf080->WorldSpaces) {
        if (pWorld) {
            eResult = pWorld->TESWorldSpace_ForEachCell(arFunc, apStartCell);
            if (eResult == BSContainer::kStop)
                break;
        }
    }
    return eResult;
}
}   // namespace f4m_140755980

// @f4 0x140755a10
// TESDataHandler::ForEachFormOfType<TES::WorldspaceForEachCellFunctor<ForEachReferenceFunc<`anonymous namespace'::FindRoadMarkersFunctor> > >   tesdatahandler.h:384
namespace f4m_140755a20 {
// One pointer list of the owner.
struct ObjectList140755a20 {
    BSTArrayHeapAllocator items;
    BSTArrayBase itemCount;

    struct Iterator {
        void** current;
        Iterator(void** at) : current(at) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }
        void operator++() { ++current; }
        void* operator*() const { return *current; }
    };

    Iterator begin() { return Iterator(itemCount.size == 0 ? 0 : static_cast<void**>(items.data)); }
    Iterator end() { return Iterator(itemCount.size == 0 ? 0 : static_cast<void**>(items.data) + itemCount.size); }
};

struct ObjectListOwner140755a20 {
    uint8_t unknown00[0x68];
    ObjectList140755a20 lists[1];
};

// Arguments and running result of a visit.
struct ObjectVisitContext140755a20 {
    void* first;
    void* second;
    int result;
};

int TESWorldSpace_ForEachCell(void* object, void* first, void* second);

// src: reasoned name (visits every object of one list until the visitor returns 0)
void TESDataHandler_ForEachFormOfType(ObjectListOwner140755a20* owner, int listIndex, ObjectVisitContext140755a20* context)
{
    ObjectList140755a20& list = owner->lists[listIndex];
    for (ObjectList140755a20::Iterator it = list.begin(), end = list.end(); it != end; ++it) {
        if (*it) {
            context->result = TESWorldSpace_ForEachCell(*it, context->first, context->second);
            if (!context->result)
                break;
        }
    }
}
}   // namespace f4m_140755a20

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

// @f4 0x140756120
// TES::WorldspaceForEachCellFunctor<ForEachReferenceFunc<`anonymous namespace'::FindRoadMarkersFunctor> >::operator()   tes.h:583
namespace f4m_140756130 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
};

unsigned int TESWorldSpace_ForEachCell(unsigned __int64, unsigned __int64, unsigned __int64);

void TES_WorldspaceForEachCellFunctor_op_call(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned int r0 = TESWorldSpace_ForEachCell(auiArg1, apThis->u0, apThis->u8);
	unsigned __int64 v0 = r0;
	apThis->u10 = (unsigned int)v0;
}
}   // namespace f4m_140756130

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
