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

// @f4 0x140755380
// <lambda_bb642053b6e94345da3aff27640f21e2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140755390 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_bb642053_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140755390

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

// @f4 0x1407554d0
// <lambda_de6c6672054d4a495383138d20778c10>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407554e0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1407554e0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1407554e0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1407554e0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1407554e0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_de6c6672_op_call(void* context, Entry1407554e0** item)
{
    EntryManager1407554e0* manager = DAT_1438ccfd0;
    Entry1407554e0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1407554e0

// @f4 0x140755520
// <lambda_de6c6672054d4a495383138d20778c10>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140755530 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_de6c6672(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140755530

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

// @f4 0x140755620
// AddUnique<TESObjectREFR const *,BSTObjectArenaScrapAlloc,32>   bstarrayalg.h:364
namespace f4m_140755630 {
struct TESObjectREFR;

// src: PC_PDB_2019 0x140755630 (BSTObjectArena<TESObjectREFR const*,BSTObjectArenaScrapAlloc,32>, size field only)
struct Arena_140755630 {
    uint8_t pad[0x38];   // src: reasoned
    uint32_t uiSize;     // src: reasoned
};

// src: PC_PDB_2019 Find<TESObjectREFR const*,ArrayEqualFunctor,BSTObjectArenaScrapAlloc,...>
int Find_f(Arena_140755630* arena, const TESObjectREFR* const* value, uint32_t* outIndex);
// src: PC_PDB_2019 BSTObjectArena<...>::Reserve
const TESObjectREFR** BSTObjectArena_Reserve(Arena_140755630* arena);

uint32_t AddUnique_f(Arena_140755630& arObjectArena, const TESObjectREFR* const& arValue) {
    uint32_t index;
    uint32_t result = Find_f(&arObjectArena, &arValue, &index);
    if (result == (uint32_t)-1) {
        result = arObjectArena.uiSize;
        const TESObjectREFR** slot = BSTObjectArena_Reserve(&arObjectArena);
        if (slot) {
            *slot = arValue;
        }
    }
    return result;
}
}   // namespace f4m_140755630

// @f4 0x1407556a0
// Find<BSNavmeshInfo const *,ArrayEqualFunctor<BSNavmeshInfo const *,BSNavmeshInfo const *>,BSScrapArrayAllocator,BSNavmeshInfo const *>   bstarrayalg.h:197
namespace f4m_1407556b0 {
int32_t Find_2(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_1407556b0

// @f4 0x1407556f0
// Find<BSNavmeshInfo const *,BSScrapArrayAllocator,BSNavmeshInfo const *>   bstarrayalg.h:220
namespace f4m_140755700 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_3(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_140755700

// @f4 0x140755740
// Find<TESObjectREFR const *,ArrayEqualFunctor<TESObjectREFR const *,TESObjectREFR const *>,BSTObjectArenaScrapAlloc,TESObjectREFR const *,32>   bstarrayalg.h:226
namespace f4m_140755750 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock140755750 {
    void* items[32];
    PointerBlock140755750* next;
};

struct SegmentIterator140755750 {
    void** current;
    PointerBlock140755750* block;

    SegmentIterator140755750(void** position, PointerBlock140755750* owner) : current(position), block(owner) {}
    SegmentIterator140755750(const SegmentIterator140755750& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray140755750 {
    void* unk00;
    PointerBlock140755750* readBlock;
    void* unk10;
    PointerBlock140755750* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock140755750* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator140755750 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator140755750(Normalize(writeCursor), 0)
                                         : SegmentIterator140755750(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_140755750(SegmentedPointerArray140755750* array, void* const* value)
{
    int index = 0;
    SegmentIterator140755750 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock140755750* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_140755750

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

// @f4 0x140755d50
// BSScrapArray<BSNavmeshInfo const *>::BSScrapArray<BSNavmeshInfo const *>   bsscraparray.inl:35
namespace f4m_140755d60 {
class BSNavmeshInfo;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSNavmeshInfo*>: a BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>.
class BSNavmeshInfoPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSNavmeshInfoPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSNavmeshInfoPtrScrapArray* BSNavmeshInfoPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(BSNavmeshInfo*));
    return this;
}
}   // namespace f4m_140755d60

// @f4 0x140755dc0
// BSTArray<BSNavmeshInfo const *,BSScrapArrayAllocator>::BSTArray<BSNavmeshInfo const *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_140755dd0 {
class BSNavmeshInfo;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>
class BSNavmeshInfoPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSNavmeshInfoPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSNavmeshInfoPtrScrapBSTArray* BSNavmeshInfoPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(BSNavmeshInfo*));
    return this;
}
}   // namespace f4m_140755dd0

// @f4 0x140755e30
// BSTObjectArena<TESObjectREFR const *,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<TESObjectREFR const *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_140755e40 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140755e40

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

// @f4 0x140755f70
// BSTObjectArena<TESObjectREFR const *,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<TESObjectREFR const *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_140755f80 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace f4m_140755f80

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

// @f4 0x140756250
// BSTArray<BSNavmeshInfo const *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140756260 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_140756260

// @f4 0x1407562b0
// BSTObjectArena<TESObjectREFR const *,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_1407562c0 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_1407562c0

// @f4 0x1407562e0
// BSTArray<BSNavmeshInfo const *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407562f0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_1407562f0

// @f4 0x140756320
// BSTObjectArena<TESObjectREFR const *,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_140756330 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140756330

// @f4 0x140756390
// BSTObjectArena<TESObjectREFR const *,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_1407563a0 {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_Clear(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace f4m_1407563a0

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

// @f4 0x1407565b0
// BSTArray<BSNavmeshInfo const *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1407565c0 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1407565c0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1407565c0::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1407565c0

// @f4 0x140756630
// BSTObjectArena<TESObjectREFR const *,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140756640 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_140756640

// @f4 0x1407566b0
// BSTObjectArena<TESObjectREFR const *,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_1407566c0 {
struct PoolBlock_1407566c0
{
    void* items[32];
    PoolBlock_1407566c0* next;
};

struct BlockPool_1407566c0
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_1407566c0** tailLink;
    PoolBlock_1407566c0* current;
    PoolBlock_1407566c0* freeList;
    void** cursor;
    PoolBlock_1407566c0* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool_1407566c0* pool, size_t size);

void** BSTObjectArena_Reserve(BlockPool_1407566c0* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_1407566c0* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_1407566c0*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock_1407566c0));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1407566c0

// @f4 0x140756740
// BSTObjectArena<TESObjectREFR const *,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_140756750 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140756750

// @f4 0x142a64d20
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a64d30 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a64d30
