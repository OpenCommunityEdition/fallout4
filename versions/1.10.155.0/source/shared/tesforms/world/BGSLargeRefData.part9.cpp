#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x140374420
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140374430 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140374430

// @f4 0x140374440
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140374450 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140374450

// @f4 0x140374480
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140374490 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140374490

// @f4 0x140374490
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1403744a0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403744a0

// @f4 0x1403744e0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403744f0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1403744f0

// @f4 0x140374550
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140374560 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140374560

// @f4 0x1403745b0
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1403745c0 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_op_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_1403745c0

// @f4 0x1403745f0
// BGSLargeRefData::BGSLargeRefData   bgslargerefdata.cpp:123
namespace f4m_140374600 {
// The end marks of the hash maps.  src: reasoned (.data)
extern uint32_t DAT_1436e8b40;
extern uint32_t DAT_1436e8b44;

// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};

// The large references of a world space, by cell and by reference.  src: modding community (Buffout 4 PDB, name);
// layout src: reasoned
class BGSLargeRefData {
public:
    BGSLargeRefData();

    BSTHashMap<&DAT_1436e8b40> cellRefs;
    BSTHashMap<&DAT_1436e8b44> refCells;
};

// src: modding community (Buffout 4 PDB)
BGSLargeRefData::BGSLargeRefData()
{
}
}   // namespace f4m_140374600

// @f4 0x140374630
// BGSLargeRefData::~BGSLargeRefData   bgslargerefdata.cpp:128
namespace f4m_140374640 {
struct Object;

struct Member8_Object
{
	char data[0x30];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Member38_Object k38;
};

void BGSLargeRefData_ClearAllOverlapData();
void BSTScatterTableBase_dtor(void*);
void BSTScatterTableBase_dtor_2(void*);

void BGSLargeRefData_dtor(Object* apThis)
{
	BGSLargeRefData_ClearAllOverlapData();
	BSTScatterTableBase_dtor(&apThis->k38);
	BSTScatterTableBase_dtor_2(&apThis->k8);
}
}   // namespace f4m_140374640

// @f4 0x140374bd0
// BGSLargeRefData::RemoveOverlapDataForRef   bgslargerefdata.cpp:397
namespace f4m_140374be0 {
class BSTArrayHeapAllocator;

template <class T, class Allocator>
class BSTArray;

namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

extern __declspec(thread) uint32_t etMemContextS;

struct SavedContext
{
	uint32_t uiValue;
};

class BGSLargeRefData
{
public:
	struct REF_CELL_DATA
	{
		uint32_t uiRefID;
		uint32_t uiCellID;
	};

	typedef BSTArray<REF_CELL_DATA, BSTArrayHeapAllocator> RefCellArray;

	struct OverlapEntry
	{
		uint32_t uiKey;
		RefCellArray* pValue;
		OverlapEntry* pNext;
	};

	struct OverlapMap
	{
		struct iterator
		{
			iterator(OverlapEntry* apEntry, OverlapEntry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}

			iterator& operator++()
			{
				do
				{
					++pEntry;
				} while (pEntry < pEnd && !pEntry->pNext);
				return *this;
			}

			bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
			OverlapEntry* operator->() const { return pEntry; }

			OverlapEntry* pEntry;
			OverlapEntry* pEnd;
		};

		iterator begin()
		{
			OverlapEntry* pentry = 0;
			OverlapEntry* plast = 0;
			if (pEntries)
			{
				pentry = pEntries;
				plast = pEntries + uiCapacity;
				bool bFound = false;
				while (!bFound && pentry < plast)
				{
					if (pentry->pNext)
						bFound = true;
					else
						++pentry;
				}
			}
			return iterator(pentry, plast);
		}

		iterator end()
		{
			OverlapEntry* plast = 0;
			if (pEntries)
				plast = pEntries + uiCapacity;
			return iterator(plast, plast);
		}

		template <class F>
		void ForEach(F& arFunc)
		{
			
		}

		uint32_t uiPad00;
		uint32_t uiSize;
		uint32_t uiFree;
		uint32_t uiCapacity;
		uint64_t unk10;
		const OverlapEntry* pSentinel;
		uint64_t unk20;
		OverlapEntry* pEntries;
	};

	void RemoveOverlapDataForRef(unsigned int auiRefID);

	OverlapMap CellOverlappingRefMap;
	OverlapMap CellPromoteTaskMap;
};

class OverlapRefDataRemoverFunc
{
public:
	OverlapRefDataRemoverFunc(unsigned int auiRefID) : uiRefID(auiRefID) {}

	BSContainer::ForEachResult operator()(BGSLargeRefData::RefCellArray* apArray);

	unsigned int uiRefID;
};

// src: PC_PDB_2019 0x140374be0
void BGSLargeRefData::RemoveOverlapDataForRef(unsigned int auiRefID)
{
	SavedContext ksaved = { etMemContextS };
	etMemContextS = 0x68;
	OverlapRefDataRemoverFunc refremover(auiRefID);
	OverlapMap::iterator it = CellOverlappingRefMap.begin();
	OverlapMap::iterator itEnd = CellOverlappingRefMap.end();
	BSContainer::ForEachResult eResult = BSContainer::kContinue;
	while (it != itEnd && eResult == BSContainer::kContinue)
	{
		eResult = refremover(it->pValue);
		++it;
	}
	etMemContextS = ksaved.uiValue;
}
}   // namespace f4m_140374be0

// @f4 0x140374cb0
// BGSLargeRefData::ClearAllOverlapData   bgslargerefdata.cpp:407
#pragma push_macro("MemoryManager_140374cc0")
namespace f4m_140374cc0 {
// addr: 0x140374cc0
// src: PC_PDB_2019 0x140374cc0
// src: public symbol name BGSLargeRefData::ClearAllOverlapData

#define MemoryManager_140374cc0 MemoryManager

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext_140374cc0 {
public:
    explicit ScopedMemoryContext_140374cc0(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext_140374cc0() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager_140374cc0 {
public:
    static MemoryManager_140374cc0& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager_140374cc0*>(DAT_1438cc980);
    }

    void Deallocate(void* apMemory, bool abAligned) throw();

    static void Free(void* apMemory) { GetSingleton().Deallocate(apMemory, false); }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
};

void BSTArrayHeapAllocator_Deallocate(void* apAllocator) throw();   // BSTArrayHeapAllocator::Deallocate
void BSTArrayBase_dtor(void* apBase) throw();        // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_dtor(void* apAllocator) throw();   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

// An array of overlapping references: heap allocator followed by the array base.
struct OverlapArray_140374cc0 {
    ~OverlapArray_140374cc0() {
        if (pBuffer) {
            BSTArrayHeapAllocator_Deallocate(this);
            uiSize = 0;
        }
        BSTArrayBase_dtor(&uiSize);
        BSTArrayHeapAllocator_dtor(this);
    }

    void* pBuffer;
    uint32_t uiCapacity;
    uint32_t uiPad0C;
    uint32_t uiSize;
    uint32_t uiPad14;
};

// One slot of the overlap map.
struct OverlapEntry_140374cc0 {
    uint32_t key;
    OverlapArray_140374cc0* value;
    OverlapEntry_140374cc0* pNext;
};

class BGSLargeRefData_140374cc0 {
public:
    void BGSLargeRefData_ClearAllOverlapData();

    uint64_t uiUnknown00;
    uint32_t uiUnknown08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    OverlapEntry_140374cc0* pSentinel;
    void* pAllocator;
    OverlapEntry_140374cc0* pTable;
};

void BGSLargeRefData_140374cc0::BGSLargeRefData_ClearAllOverlapData() {
    ScopedMemoryContext_140374cc0 memoryContext(0x68);
    if (pTable) {
        OverlapEntry_140374cc0* pEntry = pTable;
        uint32_t uiCount = uiCapacity;
        while (uiCount) {
            --uiCount;
            if (pEntry->pNext) {
                OverlapArray_140374cc0* pArray = pEntry->value;
                if (pArray) {
                    pArray->~OverlapArray_140374cc0();
                    MemoryManager_140374cc0::Free(pArray);
                }
                pEntry->pNext = nullptr;
            }
            ++pEntry;
        }
    } else {
        uiCapacity = 0;
    }
    uiFree = uiCapacity;
    uiLastFree = uiCapacity;
}
}   // namespace f4m_140374cc0
#pragma pop_macro("MemoryManager_140374cc0")

// @f4 0x140374dd0
// BGSLargeRefData::AddOverlapDataForRef   bgslargerefdata.cpp:416
namespace f4m_140374de0 {
extern __declspec(thread) int32_t etMemContextS;

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

// A cell of the exterior grid.
struct TESObjectCELL
{
    void TESObjectCELL_GetDataXandY(int16_t* cellX, int16_t* cellY);
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);

// An array of cells built on the stack: constructed and destroyed explicitly.
struct CellArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Construct()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

// Placement data embedded in a reference; its home cell follows from it.
struct PositionData
{
    float x;
    float y;
    float z;
};

uint32_t TESWorldSpace_GetKeyForWorldCoord(PositionData* position);

struct WorldReference
{
    bool BGSLargeRefData_IsLargeRef();
    bool IsDeleted() const { return (flags >> 5) & 1; }
    void TESObjectREFR_FindOverlappedCells(CellArray* cells);

    uint8_t unknown00[0x10];
    uint32_t flags;
    uint32_t formID;
    uint8_t unknown18[0xa0];
    TESObjectCELL* parentCell;
    uint8_t unknownC0[0x10];
    PositionData position;
};

inline uint32_t PackCellCoordinates(int16_t cellX, int16_t cellY)
{
    return (cellX << 16) | static_cast<uint16_t>(cellY);
}

void BGSLargeRefData_AddOverlapData(void* occupancyMap, uint32_t formID, uint32_t homeCell, uint32_t cell);

// Records, for every cell the reference spans, that the reference from its home cell occupies it.
void BGSLargeRefData_AddOverlapDataForRef(void* occupancyMap, WorldReference* reference)
{
    AllocationContextScope scope;
    scope.Enter(0x68);
    if (reference && reference->BGSLargeRefData_IsLargeRef() && !reference->IsDeleted())
    {
        CellArray cells;
        cells.Construct();
        reference->TESObjectREFR_FindOverlappedCells(&cells);
        uint32_t count = cells.base.size;
        if (count)
        {
            uint32_t formID = reference->formID;
            uint32_t homeCell;
            int16_t cellX;
            int16_t cellY;
            if (reference->parentCell)
            {
                reference->parentCell->TESObjectCELL_GetDataXandY(&cellX, &cellY);
                homeCell = PackCellCoordinates(cellX, cellY);
            }
            else
            {
                homeCell = TESWorldSpace_GetKeyForWorldCoord(&reference->position);
            }
            for (uint32_t index = 0; index < count; ++index)
            {
                static_cast<TESObjectCELL**>(cells.allocator.data)[index]->TESObjectCELL_GetDataXandY(&cellX, &cellY);
                BGSLargeRefData_AddOverlapData(occupancyMap, formID, homeCell, PackCellCoordinates(cellX, cellY));
            }
        }
        cells.Destroy();
    }
    scope.Leave();
}
}   // namespace f4m_140374de0

// @f4 0x140375020
// BGSLargeRefData::ShouldAttachLargeRef   bgslargerefdata.cpp:586
namespace f4m_140375030 {
struct Cell {
    char field_00[0x10];
    uint32_t flags;
    bool IsLarge() const { return ((flags >> 13) & 1) != 0; }
};

struct Reference {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual void slot_33();
    virtual void slot_34();
    virtual void slot_35();
    virtual void slot_36();
    virtual void slot_37();
    virtual void slot_38();
    virtual void slot_39();
    virtual void slot_40();
    virtual void slot_41();
    virtual void slot_42();
    virtual void slot_43();
    virtual void slot_44();
    virtual void slot_45();
    virtual void slot_46();
    virtual void slot_47();
    virtual void slot_48();
    virtual void slot_49();
    virtual void slot_50();
    virtual void slot_51();
    virtual void slot_52();
    virtual void slot_53();
    virtual void slot_54();
    virtual void slot_55();
    virtual void slot_56();
    virtual void slot_57();
    virtual void slot_58();
    virtual void slot_59();
    virtual void slot_60();
    virtual void slot_61();
    virtual void slot_62();
    virtual void slot_63();
    virtual void slot_64();
    virtual void slot_65();
    virtual void slot_66();
    virtual void slot_67();
    virtual void slot_68();
    virtual void slot_69();
    virtual void slot_70();
    virtual void slot_71();
    virtual void slot_72();
    virtual void slot_73();
    virtual void slot_74();
    virtual void slot_75();
    virtual void slot_76();
    virtual void slot_77();
    virtual void slot_78();
    virtual void slot_79();
    virtual void slot_80();
    virtual void slot_81();
    virtual void slot_82();
    virtual void slot_83();
    virtual void slot_84();
    virtual bool IsDisabled();
    char field_08[0xb0];
    Cell* parentCell;
};

struct ExtraData {
    char field_00[0x18];
    char entries[8];
};

struct OwnerCellChecker {
    Reference* reference;
    bool result;
};

extern BSSpinLock ExtraLargeRefOwnerCells_Lock;
ExtraData* TESObjectREFR_GetExtraData(Reference* reference, uint8_t type);
void BSTArray_ForEach(void* entries, OwnerCellChecker* checker);

bool BGSLargeRefData_ShouldAttachLargeRef(Reference* reference)
{
    if (reference) {
        Cell* cell = reference->parentCell;
        if (cell && cell->IsLarge() && !reference->IsDisabled()) {
            ExtraData* extra = TESObjectREFR_GetExtraData(reference, 0xa5);
            if (extra) {
                OwnerCellChecker checker;
                checker.reference = reference;
                checker.result = false;
                ExtraLargeRefOwnerCells_Lock.Lock();
                BSTArray_ForEach(extra->entries, &checker);
                ExtraLargeRefOwnerCells_Lock.Unlock();
                return checker.result;
            }
            return false;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140375030

// @f4 0x140375b10
// BGSLargeRefData::ClearPromoteTask   bgslargerefdata.cpp:779
namespace f4m_140375b20 {
// Memory context id of the calling thread.
extern __declspec(thread) uint32_t etMemContextS;

struct SavedContext
{
    uint32_t value;
};

namespace BSCRC32
{
void GenerateCRC(unsigned int& crc, unsigned int data, unsigned int seed);
}

class TESObjectCELL
{
public:
    void GetDataXandY(int& x, int& y) const;
};

class QueuedPromoteLargeReferencesTask;

struct PromoteTaskEntry
{
    unsigned int key;
    QueuedPromoteLargeReferencesTask* task;
    PromoteTaskEntry* next;
};

// BSTScatterTableKernel<..., NiPointer<QueuedPromoteLargeReferencesTask>, ...>
struct PromoteTaskKernel
{
    struct AlwaysMatchFunctor
    {
    };

    bool BSTScatterTableKernel_ConditionalRemoveAt(PromoteTaskEntry* entries, unsigned int hash, const unsigned int& key, AlwaysMatchFunctor& functor);

    bool Remove(const unsigned int& key)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        AlwaysMatchFunctor functor;
        return BSTScatterTableKernel_ConditionalRemoveAt(entries, crc, key, functor);
    }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    PromoteTaskEntry* sentinel;
    uint64_t unk18;
    PromoteTaskEntry* entries;
};

// BSTHashMap<unsigned int, NiPointer<QueuedPromoteLargeReferencesTask>, BSTDefaultScatterTable>
struct PromoteTaskMap
{
    uint64_t unk00;
    PromoteTaskKernel kernel;
};

struct OverlappingRefMap
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    void* sentinel;
    uint64_t unk20;
    void* entries;
};

class BGSLargeRefData
{
public:
    void ClearPromoteTask(TESObjectCELL* apCell);

    OverlappingRefMap CellOverlappingRefMap;
    PromoteTaskMap CellPromoteTaskMap;
};

// src: PC_PDB_2019 0x140375b20
void BGSLargeRefData::ClearPromoteTask(TESObjectCELL* apCell)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x68;
    if (apCell)
    {
        int icellX;
        int icellY;
        apCell->GetDataXandY(icellX, icellY);
        unsigned int uicellkey = (static_cast<short>(icellX) << 16) | static_cast<unsigned short>(icellY);
        CellPromoteTaskMap.kernel.Remove(uicellkey);
    }
    etMemContextS = saved.value;
}
}   // namespace f4m_140375b20

// @f4 0x140375bc0
// <lambda_2cbeff401504ad1275065b057af7a710>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140375bd0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_2cbeff40_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140375bd0

// @f4 0x140375c40
// <lambda_f735bd7a18cc8fa5b24e781b4faedd4e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140375c50 {
extern void* DAT_1458d08a8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_f735bd7a_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1458d08a8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140375c50

// @f4 0x140375cc0
// <lambda_3612e03b80aeefa5340a3e0547572d9b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140375cd0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_4(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3612e03b_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_4(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140375cd0

// @f4 0x140375d50
// <lambda_fdd6f4e251cbd1397589026ecd593088>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140375d60 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_fdd6f4e2_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140375d60

// @f4 0x140375d70
// <lambda_fdd6f4e251cbd1397589026ecd593088>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140375d80 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_fdd6f4e2(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140375d80

// @f4 0x140375e00
// <lambda_fca242d3ba95716b0102dfb8e42284c5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140375e10 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458d08a8;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_fca242d3_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a8;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140375e10

// @f4 0x140375e50
// <lambda_fca242d3ba95716b0102dfb8e42284c5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140375e60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fca242d3(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140375e60

// @f4 0x140375ef0
// <lambda_45edbe284973aa70deddd1ca4226162f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140375f00 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_3(DispatchSink* sink, Record* record);

bool lambda_45edbe28_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140375f00

// @f4 0x140375f40
// <lambda_45edbe284973aa70deddd1ca4226162f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140375f50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_45edbe28(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140375f50

// @f4 0x140376050
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<QueuedPromoteLargeReferencesTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapA   bstscattertable.h:606
namespace f4m_140376060 {
struct RefObj_140376060 {
    virtual ~RefObj_140376060();
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct NiPtr_140376060 {
    RefObj_140376060* ptr;

    __forceinline ~NiPtr_140376060() {
        RefObj_140376060* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                delete p;
            }
        }
    }

};

struct ScatterEntry_140376060 {
    uint32_t key;
    NiPtr_140376060 value;
    ScatterEntry_140376060* next;

    __forceinline ~ScatterEntry_140376060() {
        next = 0;
    }
};

struct AlwaysMatch_140376060 {};

struct ScatterTable_140376060 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140376060* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_140376060* entries, uint32_t hash, const uint32_t* key, AlwaysMatch_140376060* pred);
};

// src: PC_PDB_2019 0x140376060
bool ScatterTable_140376060::ConditionalRemoveAt(ScatterEntry_140376060* entries, uint32_t hash, const uint32_t* key, AlwaysMatch_140376060* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_140376060* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_140376060* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry_140376060* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_140376060();
                    } else {
                        cur->~ScatterEntry_140376060();
                        memcpy_s(cur, sizeof(ScatterEntry_140376060), next, sizeof(ScatterEntry_140376060));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140376060

// @f4 0x1403761a0
// BSTArray<TESForm *,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::OwnerCellChecker>   bstarray.h:676
namespace f4m_1403761b0 {
// addr: 0x1403761b0
// src: public symbol name, PC_PDB_2019 0x1403761b0
// BSTArray<TESForm_1403761b0*>::ForEach with the functor that looks for a loaded owner cell
// holding the reference as a combined object

class TESObjectREFR_1403761b0;

class TESForm_1403761b0
{
public:
    char pad00[0x1a];
    unsigned char ucFormType;                                   // 0x1a
};

class TESObjectCELL_1403761b0 : public TESForm_1403761b0
{
public:
    // IsCombinedObjectRef
    bool TESObjectCELL_IsCombinedObjectRef(const TESObjectREFR_1403761b0& arRef) const;
};

class TES_1403761b0
{
public:
    // IsCellLoaded
    bool TES_IsCellLoaded(TESObjectCELL_1403761b0* apCell, bool abIgnoreBuffered);
    // IsCellInLoadedArea
    bool TES_IsCellInLoadedArea(TESObjectCELL_1403761b0* apCell, bool abCheckAttached);
};

extern TES_1403761b0* tes_f;

enum ForEachResult_1403761b0
{
    kStop_1403761b0 = 0,
    kContinue_1403761b0 = 1
};

struct OwnerCellChecker_1403761b0
{
    const TESObjectREFR_1403761b0* pRef;                                  // 0x00
    bool bLoadedOwnerMissing;                                   // 0x08

    ForEachResult_1403761b0 operator()(TESForm_1403761b0* apForm)
    {
        bool bFound = false;
        if (apForm && apForm->ucFormType == 0x3f)
        {
            TESObjectCELL_1403761b0* pCell = static_cast<TESObjectCELL_1403761b0*>(apForm);
            if (tes_f->TES_IsCellLoaded(pCell, true) || tes_f->TES_IsCellInLoadedArea(pCell, false))
            {
                bLoadedOwnerMissing = true;
                if (pCell->TESObjectCELL_IsCombinedObjectRef(*pRef))
                {
                    bFound = true;
                    bLoadedOwnerMissing = false;
                }
            }
        }
        return bFound ? kStop_1403761b0 : kContinue_1403761b0;
    }
};

struct FormArray_1403761b0
{
    TESForm_1403761b0** data;                                             // 0x00
    uint32_t capacity;                                          // 0x08
    uint32_t pad0c;
    uint32_t size;                                              // 0x10

    struct iterator_1403761b0
    {
        TESForm_1403761b0** p;
        TESForm_1403761b0*& operator*() const { return *p; }
        iterator_1403761b0& operator++() { ++p; return *this; }
        bool operator!=(TESForm_1403761b0** o) const { return p != o; }
    };
    iterator_1403761b0 begin() { iterator_1403761b0 r; r.p = size == 0 ? 0 : data; return r; }
    TESForm_1403761b0** end() { return size == 0 ? 0 : data + size; }

    ForEachResult_1403761b0 BSTArray_ForEach(OwnerCellChecker_1403761b0& arFunctor);
};

ForEachResult_1403761b0 FormArray_1403761b0::BSTArray_ForEach(OwnerCellChecker_1403761b0& arFunctor)
{
    iterator_1403761b0 it = begin();
    TESForm_1403761b0** itEnd = end();
    ForEachResult_1403761b0 eResult = kContinue_1403761b0;
    for (; it != itEnd; ++it)
    {
        eResult = arFunctor(*it);
        if (eResult != kContinue_1403761b0)
            break;
    }
    return eResult;
}
}   // namespace f4m_1403761b0

// @f4 0x1403762a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<BGSLargeRefData::REF_CELL_DATA,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,B   bstscattertable.h:1520
namespace f4m_1403762b0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace BGSLargeRefData {
// The large-reference data of one cell.  src: modding community (Buffout 4 PDB, name)
struct REF_CELL_DATA;
}

// Removes overlapping large-reference data.  src: modding community (Buffout 4 PDB, name)
struct OverlapRefDataRemoverFunc {
    // OverlapRefDataRemoverFunc::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult OverlapRefDataRemoverFunc_op_call(BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>* data);

    BSContainer::ForEachResult operator()(BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>* data)
    {
        return OverlapRefDataRemoverFunc_op_call(data);
    }
};

namespace BSContainer {
// Calls a functor with the key of each entry.  src: modding community (Buffout 4 PDB, name)
template <class K, class V, class F>
struct ForEachKeyFunctor {
    ForEachResult operator()(K& key, V& value) { return functor(key); }

    F& functor;
};

// Calls a functor with the value of each entry.  src: modding community (Buffout 4 PDB, name)
template <class K, class V, class F>
struct ForEachValueFunctor {
    ForEachResult operator()(K& key, V& value) { return functor(value); }

    F& functor;
};
}

// A hash table: cell ids to large reference data.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class LargeRefTable {
public:
    struct Entry {
        uint32_t key;
        BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSContainer::ForEachValueFunctor<uint,BSTArray<BGSLargeRefData::REF_CELL_DATA,  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// Calls the functor on each used entry until it says to stop.
template <>
void LargeRefTable::BSTScatterTableBase_ForEachImpl<BSContainer::ForEachValueFunctor<uint32_t, BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>*, OverlapRefDataRemoverFunc>>(BSContainer::ForEachValueFunctor<uint32_t, BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>*, OverlapRefDataRemoverFunc>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1403762b0

// @f4 0x140376340
// ExtraLargeRefOwnerCells::ForEachOwner<`anonymous namespace'::OwnerCellChecker>   extradataobjects.h:2685
namespace f4m_140376350 {
extern BSSpinLock ExtraLargeRefOwnerCells_Lock;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct GlobalLock_140376350
{
    GlobalLock_140376350() throw() { BSSpinLock_Lock(&ExtraLargeRefOwnerCells_Lock, 0); }
    ~GlobalLock_140376350() throw()
    {
        uint32_t expected = ExtraLargeRefOwnerCells_Lock.lockCount;
        uint32_t count = expected - 1;
        if (count == 0)
        {
            ExtraLargeRefOwnerCells_Lock.owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&ExtraLargeRefOwnerCells_Lock.lockCount, count, expected);
        }
        else
        {
            _InterlockedDecrement((long*)&ExtraLargeRefOwnerCells_Lock.lockCount);
        }
    }
};

struct Inner_140376350
{
    void BSTArray_ForEach(void* arg) throw();
};

struct Owner_140376350
{
    char pad00[0x18];
    Inner_140376350 inner;      // 0x18

    void ExtraLargeRefOwnerCells_ForEachOwner(void* arg);
};

void Owner_140376350::ExtraLargeRefOwnerCells_ForEachOwner(void* arg)
{
    GlobalLock_140376350 guard;
    inner.BSTArray_ForEach(arg);
}
}   // namespace f4m_140376350

// @f4 0x1403763b0
// BSContainer::ForEachValue<unsigned int,BSTArray<BGSLargeRefData::REF_CELL_DATA,BSTArrayHeapAllocator> *,BSTDefaultScatterTable,OverlapRefDataRemoverFunc>   bsthashmaputils.h:99
namespace f4m_1403763c0 {
// Calls a functor on every value of a hash map until it asks to stop.

template <class T, class Allocator>
class BSTArray;

class BGSLargeRefData {
public:
    struct REF_CELL_DATA;
};

namespace BSContainer {
// What a visitor returns: keep walking or stop.  src: reasoned name
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// Removes the overlapping large-reference data held in one array.  src: modding community
class OverlapRefDataRemoverFunc {
public:
    BSContainer::ForEachResult operator()(BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>* cells);
};

// The scatter table policy of BSTHashMap.  src: modding community
struct BSTDefaultScatterTable;

// A hash map stored as a scatter table; a slot is free while its `next` is null.  src: modding community
template <class Key, class Value, class Table>
class BSTHashMap {
public:
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    // Walks the used slots of the table.
    struct Iterator {
        Iterator(Entry* first, uint32_t count) : current(0), end(0)
        {
            if (first) {
                current = first;
                end = first + count;
                SkipFree();
            }
        }

        bool OnFreeSlot() const { return current < end && !current->next; }
        void SkipFree()
        {
            while (OnFreeSlot()) {
                ++current;
            }
        }
        Iterator& operator++()
        {
            do {
                ++current;
            } while (OnFreeSlot());
            return *this;
        }

        Entry* current;
        Entry* end;
    };

    Iterator begin() const { return Iterator(entries, capacity); }
    Entry* end() const { return entries ? entries + capacity : 0; }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    uint64_t sentinel;
    uint64_t allocator;
    Entry* entries;
};

namespace BSContainer {
// src: PC_PDB_2019 0x1403763c0
template <class Key, class Value, class Table, class Func>
void ForEachValue(const BSTHashMap<Key, Value, Table>& map, Func& func)
{
    typename BSTHashMap<Key, Value, Table>::Iterator it = map.begin();
    typename BSTHashMap<Key, Value, Table>::Entry* last = map.end();
    ForEachResult result = kContinue;
    for (; it.current != last && result == kContinue; ++it) {
        result = func(it.current->value);
    }
}

template void ForEachValue<uint32_t, BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>*, BSTDefaultScatterTable, OverlapRefDataRemoverFunc>(
    const BSTHashMap<uint32_t, BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>*, BSTDefaultScatterTable>& map,
    OverlapRefDataRemoverFunc& func);
}
}   // namespace f4m_1403763c0

// @f4 0x1403764c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<QueuedPromoteLargeReferencesTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapA   bstscattertable.h:342
namespace f4m_1403764d0 {
// Reference-counted object whose release goes through the vtable's first slot.
struct RefObject
{
    virtual void Delete(uint32_t flags);

    uint8_t reserved08[0x28];   // 0x08 - 0x2F
    long refCount;              // +0x30
};

// One entry of the chained bucket array: key, referenced object, chain link.
struct HashEntry
{
    uint32_t key;               // +0x00
    uint32_t reserved04;        // +0x04
    RefObject* value;           // +0x08
    HashEntry* next;            // +0x10
};

// The owner of the bucket array.
struct HashTable
{
    uint32_t reserved00;        // +0x00
    uint32_t bucketCount;       // +0x04
    uint32_t reserved08;        // +0x08
    uint32_t reserved0C;        // +0x0C
    HashEntry* lastEntry;       // +0x10
};

bool BSTScatterTableKernel_GetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, RefObject** out)
{
    HashEntry* found = 0;
    if (entries)
    {
        uint64_t index = (uint64_t)(table->bucketCount - 1) & hash;
        HashEntry* entry = &entries[index];
        if (entry)
        {
            if (entry->next)
            {
                uint32_t id = *key;
                do
                {
                    if (entry->key == id)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != table->lastEntry);
            }
        }
    }

    bool result = found != 0;
    if (result)
    {
        RefObject* value = found->value;
        RefObject* old = *out;
        if (old != value)
        {
            if (value)
                _InterlockedIncrement(&value->refCount);
            *out = value;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->Delete(1);
        }
    }
    return result;
}
}   // namespace f4m_1403764d0

// @f4 0x140376620
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<QueuedPromoteLargeReferencesTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAll   bstscattertable.h:962
namespace f4m_140376630 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);

class RefTarget_140376630
{
public:
	virtual ~RefTarget_140376630() throw();
	char pad08[0x30 - 8];
	volatile long refCount;        // 0x30
};

struct Entry_140376630
{
	void* key;                     // 0x00
	RefTarget_140376630* value;    // 0x08
	void* next;                    // 0x10: null when the slot is empty
};

struct Table_140376630
{
	uint32_t pad00;
	uint32_t capacity;             // 0x04
	uint32_t freeCount;            // 0x08
	uint32_t freeIndex;            // 0x0c
	char pad10[0x10];
	Entry_140376630* entries;      // 0x20

	void BSTScatterTableBase_KillTable_2(void (*destroyKey)(Entry_140376630*, RefTarget_140376630**), bool freeStorage);
};

void Table_140376630::BSTScatterTableBase_KillTable_2(void (*destroyKey)(Entry_140376630*, RefTarget_140376630**), bool freeStorage)
{
	Entry_140376630* entry = entries;
	if (entry)
	{
		uint32_t n = capacity;
		if (n)
		{
			do
			{
				--n;
				if (entry->next)
				{
					destroyKey(entry, &entry->value);
					RefTarget_140376630* v = entry->value;
					entry->next = 0;
					if (v && AtomicDecrement(&v->refCount) == 0)
						delete v;
				}
				++entry;
			} while (n);
		}
		if (freeStorage)
		{
			Entry_140376630* storage = entries;
			if (DAT_1438cce00 != 2)
				MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
			((MemoryManager*)&DAT_1438cc980)->Deallocate(storage, false);
			capacity = 0;
			entries = 0;
		}
	}
	else
	{
		capacity = 0;
	}
	freeCount = capacity;
	freeIndex = capacity;
}
}   // namespace f4m_140376630

// @f4 0x140376820
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<BGSLargeRefData::REF_CELL_DATA,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>   bstscattertable.h:438
namespace f4m_140376830 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140376830

// @f4 0x140376990
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<QueuedPromoteLargeReferencesTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapA   bstscattertable.h:438
namespace f4m_1403769a0 {
struct RefObj_1403769a0 {
    virtual ~RefObj_1403769a0();
    uint64_t unk08[5];
    volatile long refCount;
};

struct Ptr_1403769a0 {
    RefObj_1403769a0* ptr;

    __forceinline Ptr_1403769a0& operator=(const Ptr_1403769a0& other) {
        RefObj_1403769a0* old = ptr;
        RefObj_1403769a0* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    Ptr_1403769a0(const Ptr_1403769a0& other) : ptr(other.ptr) {
        RefObj_1403769a0* p = other.ptr;
        if (p) { _InterlockedIncrement(&p->refCount); }
        ptr = p;
    }
};

struct ScatterEntry_1403769a0 {
    uint32_t key;
    Ptr_1403769a0 value;
    ScatterEntry_1403769a0* next;
    ScatterEntry_1403769a0(const uint32_t& newKey, const Ptr_1403769a0& newValue, ScatterEntry_1403769a0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1403769a0;
extern ScatterEntry_1403769a0* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_1403769a0* table, ScatterEntry_1403769a0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1403769a0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1403769a0* sentinel;
    bool SetAt(ScatterEntry_1403769a0* entries, uint32_t hash, const uint32_t* key, const Ptr_1403769a0* value);
};

// src: PC_PDB_2019 0x1403769a0
bool ScatterTable_1403769a0::SetAt(ScatterEntry_1403769a0* entries, uint32_t hash, const uint32_t* key, const Ptr_1403769a0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1403769a0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1403769a0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1403769a0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1403769a0* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1403769a0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1403769a0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1403769a0), entry, sizeof(ScatterEntry_1403769a0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1403769a0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1403769a0

// @f4 0x140376b60
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<BGSLargeRefData::REF_CELL_DATA,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,B   bstscattertable.h:1058
namespace f4m_140376b70 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_140376b70

// @f4 0x140376bf0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<QueuedPromoteLargeReferencesTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAll   bstscattertable.h:1058
namespace f4m_140376c00 {
struct Entry;
struct FormReference;

struct FormTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(FormTable* table, Entry* entries, uint32_t hash, const uint32_t& key,
                   const FormReference& value, void* insertionResult);
void BSTScatterTableBase_Rehash_2(FormTable* table);

inline uint32_t HashFormKey(uint32_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_2(FormTable* table, const uint32_t& key,
                   const FormReference& value, void* insertionResult)
{
    const uint32_t hash = HashFormKey(key);
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, hash, key, value, insertionResult))
        BSTScatterTableBase_Rehash_2(table);
}
}   // namespace f4m_140376c00

// @f4 0x140376fd0
// QueuedPromoteLargeReferencesTask::QueuedPromoteLargeReferencesTask   bgslargerefdata.cpp:51
namespace f4m_140376fe0 {
class TESObjectCELL;

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_NORMAL = 2
};

class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY priority, bool flag);
    virtual void Run();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct PromoteArray
{
    PromoteArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint32_t pad14;
};

class QueuedPromoteReferencesTask : public IOTask
{
public:
    QueuedPromoteReferencesTask(TESObjectCELL* apOwner)
        : IOTask(IO_TASK_PRIORITY_NORMAL, true)
        , references()
        , largeReferences()
        , owner(apOwner)
    {
    }

    virtual void Run();

    PromoteArray references;
    PromoteArray largeReferences;
    TESObjectCELL* owner;
};

class QueuedPromoteLargeReferencesTask : public QueuedPromoteReferencesTask
{
public:
    QueuedPromoteLargeReferencesTask(TESObjectCELL* apOwner);
    virtual void Run();
};

// src: PC_PDB_2019 0x140376fe0
QueuedPromoteLargeReferencesTask::QueuedPromoteLargeReferencesTask(TESObjectCELL* apOwner)
    : QueuedPromoteReferencesTask(apOwner)
{
}
}   // namespace f4m_140376fe0

// @f4 0x140377050
// QueuedPromoteReferencesTask::QueuedPromoteReferencesTask   bgsdynamicpersistencemanager.h:39
namespace f4m_140377060 {
// src: PC_PDB_2019 0x140377060

class TESForm;
struct UnloadedRefData;
class TESObjectREFR;

void BSTArrayHeapAllocator_ctor(void* apThis);
void BSTArrayBase_ctor(void* apThis);

enum IO_TASK_PRIORITY
{
    kIOTaskPriorityTwo = 2
};

class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY aePriority, bool abFlag);
    virtual void Unk00();

private:
    uint64_t m_unk08; // +0x08
    uint64_t m_unk10; // +0x10
    uint64_t m_unk18; // +0x18
    uint64_t m_unk20; // +0x20
    uint64_t m_unk28; // +0x28
    uint64_t m_unk30; // +0x30
    uint64_t m_unk38; // +0x38
};

template <class T, class Allocator>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&m_kAllocator);
        BSTArrayBase_ctor(&m_kBase);
    }

private:
    Allocator m_kAllocator; // +0x00
    BSTArrayBase m_kBase;   // +0x10
};

class QueuedPromoteReferencesTask : public IOTask
{
public:
    QueuedPromoteReferencesTask(TESForm* apOwner);

private:
    BSTArray<UnloadedRefData, BSTArrayHeapAllocator> RefDataArray;     // +0x40
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> PromotedRefsArray; // +0x58
    TESForm* pOwner;                                                   // +0x70
};

QueuedPromoteReferencesTask::QueuedPromoteReferencesTask(TESForm* apOwner)
    : IOTask(kIOTaskPriorityTwo, true)
{
    pOwner = apOwner;
}
}   // namespace f4m_140377060

// @f4 0x140377240
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<QueuedPromoteLargeReferencesTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAll   bstscattertable.h:1024
namespace f4m_140377250 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

class QueuedResource
{
public:
    virtual ~QueuedResource();
    uint8_t unk08[0x28];
    long refCount;  // 30
};

struct ResourceEntry;
void BSTScatterTableKernel_NoOpFunctor_2(ResourceEntry* entry, QueuedResource** value);

struct ResourceEntry
{
    uint64_t key;              // 00
    QueuedResource* value;     // 08
    ResourceEntry* next;       // 10
};

struct ResourceTable
{
    uint32_t unk00;            // 00
    uint32_t capacity;         // 04
    uint32_t free;             // 08
    uint32_t good;             // 0C
    ResourceEntry* sentinel;   // 10
    void* allocator;           // 18
    ResourceEntry* entries;    // 20

    void FreeMemory(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(memory, false);
    }

    void BSTScatterTableBase_dtor();
};

// Releases every occupied entry and frees the entry storage.
void ResourceTable::BSTScatterTableBase_dtor()
{
    ResourceEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->value);
                QueuedResource* value = entry->value;
                entry->next = 0;
                if (value)
                {
                    long count = _InterlockedDecrement(&value->refCount);
                    if (count == 0)
                        delete value;
                }
            }
            ++entry;
        }
        FreeMemory(entries);
        capacity = 0;
        free = 0;
        entries = 0;
    }
    else
    {
        capacity = 0;
        free = 0;
    }
    good = 0;
}
}   // namespace f4m_140377250

// @f4 0x140377400
// NiPointer<QueuedPromoteLargeReferencesTask>::operator=   nismartpointer.h:143
namespace f4m_140377410 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_op_assign(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apThis = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_140377410

// @f4 0x140377530
// OverlapRefDataRemoverFunc::operator()   bgslargerefdata.cpp:368
namespace f4m_140377540 {
struct KeyedItem {
    uint32_t key;
    uint32_t value;
};

struct KeyedArray {
    BSTArrayHeapAllocator alloc;    // data +0, capacity +8
    BSTArrayBase count;             // size +0x10
};

int OverlapRefDataRemoverFunc_op_call(const uint32_t* key, KeyedArray* array)
{
    if (array) {
        uint32_t n = array->count.size;
        for (uint32_t i = 0; i < n; ++i) {
            KeyedItem* items = (KeyedItem*)array->alloc.data;
            if (items[i].key == *key) {
                uint32_t remaining = array->count.size - i - 1;
                uint32_t moved = remaining < 1 ? remaining : 1;
                array->count.MoveItems(items, i, array->count.size - moved, moved, 8);
                --array->count.size;
                --i;
                --n;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140377540

// @f4 0x1403775e0
// `anonymous namespace'::OwnerCellChecker::operator()   bgslargerefdata.cpp:554
namespace f4m_1403775f0 {
struct Form_1403775f0 {
    uint8_t unk00[0x1a];  
    uint8_t type;         
};

struct State_1403775f0 {
    void* unk00;  
    bool unk08;   
};

extern "C" void* tes_f;

bool TES_IsCellLoaded(void* manager, Form_1403775f0* form, bool flag);
bool TES_IsCellInLoadedArea(void* manager, Form_1403775f0* form, bool flag);
bool TESObjectCELL_IsCombinedObjectRef(Form_1403775f0* form, void* arg);

int OwnerCellChecker_op_call(State_1403775f0* state, Form_1403775f0* form)
{
    bool succeeded = false;
    if (form != 0 && form->type == 0x3f)
    {
        if (TES_IsCellLoaded(tes_f, form, true) ||
            TES_IsCellInLoadedArea(tes_f, form, false))
        {
            state->unk08 = true;
            if (TESObjectCELL_IsCombinedObjectRef(form, state->unk00))
            {
                succeeded = true;
                state->unk08 = false;
            }
        }
    }
    return !succeeded;
}
}   // namespace f4m_1403775f0

// @f4 0x140377730
// BSTScatterTableEntry<unsigned int,NiPointer<QueuedPromoteLargeReferencesTask>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140377740 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Object counted at 0x30 and deleted through its first virtual (the deleting destructor).
class SharedResource
{
public:
    virtual void DeleteThis(uint32_t flags);

    uint8_t pad08[0x28];
    volatile long refCount;  // 0x30
};

// Counted pointer to a shared resource.
struct ResourcePointer
{
    ~ResourcePointer()
    {
        SharedResource* current = resource;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            current->DeleteThis(1);
    }

    SharedResource* resource;
};

// Heap-allocated reference to a shared resource with a cached view.
struct ResourceHandle
{
    ~ResourceHandle() { view = 0; }

    void* unk00;
    ResourcePointer resource;  // 0x08
    void* view;                // 0x10

    ResourceHandle* BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t flags);
};

// Deleting destructor: drops the view and the resource reference, then frees the handle when asked to.
ResourceHandle* ResourceHandle::BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t flags)
{
    this->~ResourceHandle();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_140377740

// @f4 0x1403777b0
// QueuedPromoteLargeReferencesTask::`scalar deleting destructor'
namespace f4m_1403777c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void QueuedPromoteReferencesTask_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* QueuedPromoteLargeReferencesTask_scalar_deleting_destructor(void* object, uint32_t flags)
{
    QueuedPromoteReferencesTask_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403777c0

// @f4 0x140377b30
// QueuedPromoteLargeReferencesTask::Finish   bgslargerefdata.cpp:64
namespace f4m_140377b40 {
extern void* pIOManager;
void QueuedPromoteReferencesTask_Finish(void*);
void IOManager_AddPostProcessTask(void*, void*);

void QueuedPromoteLargeReferencesTask_Finish(void* apArg1)
{
    QueuedPromoteReferencesTask_Finish(apArg1);
    IOManager_AddPostProcessTask(pIOManager, apArg1);
}
}   // namespace f4m_140377b40

// @f4 0x140377d80
// QueuedPromoteLargeReferencesTask::GetDescription   bgslargerefdata.cpp:56
namespace f4m_140377d90 {
int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

extern "C" const char DAT_142c83028[];

struct Target_FUN_140377d90 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual const char* GetName();  // +0x1d0

    uint64_t unk08;
    uint32_t unk10;
    uint32_t value;  // +0x14
};

uint32_t TESObjectCELL_GetDataY(Target_FUN_140377d90* target);
uint32_t TESObjectCELL_GetDataX(Target_FUN_140377d90* target);

struct Owner_FUN_140377d90 {
    uint8_t unk00[0x70];
    Target_FUN_140377d90* target;  // +0x70
};

bool QueuedPromoteLargeReferencesTask_GetDescription(Owner_FUN_140377d90* owner, char* buffer, uint32_t size)
{
    Target_FUN_140377d90* target = owner->target;
    uint32_t value = target->value;
    FormatTextBuffer(buffer, size, DAT_142c83028, TESObjectCELL_GetDataX(target), TESObjectCELL_GetDataY(target), target->GetName(), value);
    return true;
}
}   // namespace f4m_140377d90

// @f4 0x140378070
// QueuedPromoteLargeReferencesTask::PostProcess   bgslargerefdata.cpp:72
namespace f4m_140378080 {
struct QueuedPromoteLargeReferencesTask;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct QueuedPromoteLargeReferencesTask
{
    uint8_t pad0[0x58];
    void* m58;
    uint8_t pad60[0x8];
    unsigned int m68;
    uint8_t pad6c[0x4];
    Object5* m70;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void* vf132(int);
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual Object3* vf140();
    uint8_t pad8[0x18];
    unsigned char m20;
    uint8_t pad21[0x97];
    void* mb8;
    uint8_t padc0[0x40];
    void* m100;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45(unsigned char);
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object5
{
    uint8_t pad0[0x40];
    unsigned char m40;
    uint8_t pad41[0x87];
    Object6* mc8;
};

struct Object6
{
    uint8_t pad0[0x258];
    unsigned char m258;
};

extern void* tes_f;
void* TESObjectCELL_GetWorldSpace(void*);
void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* ExtraDataList_AddLargeRefOwnerCell(void*, void*);
void* TES_GetSkyCell(void*);
void* BGSLargeRefData_IsLargeRef(void*);
void BGSLargeRefData_ClearPromoteTask(void*, void*);
unsigned char TESObjectCELL_IsCombinedObjectRef(void*, void*);
void* TESWorldSpace_AddToSky(void*, void*);

void QueuedPromoteLargeReferencesTask_PostProcess(QueuedPromoteLargeReferencesTask* apThis)
{
    Object5* lrd = apThis->m70;
    void* skyCell = TES_GetSkyCell(tes_f);
    void* nullRef = 0;
    unsigned int i = (unsigned int)(uintptr_t)nullRef;
    if (apThis->m68 > (unsigned int)(uintptr_t)nullRef)
    {
        do
        {
            void* spref = nullRef;
            BSPointerHandleManagerInterface_GetSmartPointer((uint8_t*)apThis->m58 + ((unsigned __int64)i) * 4, &spref);
            Object2* refr = (Object2*)spref;
            if (spref != 0)
            {
                BGSLargeRefData_IsLargeRef(spref);
                ExtraDataList_AddLargeRefOwnerCell(refr->m100, lrd);
                if (refr->mb8 != skyCell && skyCell != 0)
                {
                    void* worldSpace = TESObjectCELL_GetWorldSpace(skyCell);
                    TESWorldSpace_AddToSky(worldSpace, refr);
                }
                Object3* refrBase = refr->vf140();
                if (refrBase != 0)
                {
                    unsigned char combined = TESObjectCELL_IsCombinedObjectRef(lrd, refr);
                    if (combined != 0)
                    {
                        Object3* combinedBase = refr->vf140();
                        combinedBase->vf45(1);
                        refr->vf132(0);
                    }
                }
                Object4* sub = (Object4*)((uint8_t*)refr + 0x20);
                long result12 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
                if (((result12 - 1) & 0x3ff) == 0)
                {
                    sub->vf1();
                }
            }
        } while (++i < apThis->m68);
    }
    if ((lrd->m40 & 1) == 0 && lrd->mc8 != 0)
    {
        BGSLargeRefData_ClearPromoteTask(&lrd->mc8->m258, lrd);
        return;
    }
}
}   // namespace f4m_140378080

// @f4 0x1429cabf0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429cac00 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429cac00

// @f4 0x142b68020
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b68030 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142b68030
