#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1401e10b0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1401e10c0 {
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
}   // namespace f4m_1401e10c0

// @f4 0x1401e10d0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1401e10e0 {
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
}   // namespace f4m_1401e10e0

// @f4 0x1401e1110
// MiscStatManager::InitSDM   miscstats.cpp:65
namespace f4m_1401e1120 {
extern unsigned char DAT_1458de820;

void MiscStatManager_InitSDM()
{
    DAT_1458de820 = 1;
}
}   // namespace f4m_1401e1120

// @f4 0x1401e11d0
// MiscStatManager::SetVal   miscstats.cpp:98
namespace f4m_1401e11e0 {
extern unsigned char DAT_1458de820;
extern unsigned __int64 DAT_1458de838;
extern unsigned DAT_1458de848;

// Sets the value of an existing misc statistic, returning the stored value.  // src: PDB 1.10.155
int MiscStatManager__SetVal(void* astrID, int aiVal)
{
    int foundValue = -1;

    if (DAT_1458de820)
    {
        unsigned int count = DAT_1458de848;
        unsigned int index = 0;

        if (count != 0)
        {
            char* pBuffer = reinterpret_cast<char*>(DAT_1458de838);

            do
            {
                unsigned __int64 offset = 32ULL * index;
                if (*reinterpret_cast<void**>(&pBuffer[offset]) == *reinterpret_cast<void**>(astrID))
                {
                    *reinterpret_cast<int*>(&pBuffer[offset + 0x10]) = aiVal;
                    pBuffer = reinterpret_cast<char*>(DAT_1458de838);
                    count = DAT_1458de848;
                    foundValue = *reinterpret_cast<int*>(&pBuffer[offset + 0x10]);
                    index = count;
                }
                ++index;
            } while (index < count);
        }
    }

    return foundValue;
}
}   // namespace f4m_1401e11e0

// @f4 0x1401e1250
// MiscStatManager::ModVal   miscstats.cpp:78
namespace f4m_1401e1260 {
struct Key_1401e1260 { uint64_t id; };

struct Slot_1401e1260
{
    uint64_t key;
    uint64_t pad08;
    uint32_t count;
    uint32_t pad14;
    uint64_t pad18;
};

extern bool DAT_1458de820;
extern Slot_1401e1260* DAT_1458de838;
extern uint32_t DAT_1458de848;

void TESObjectREFR_Events_SendTrackedStatsEvent(Key_1401e1260* key, uint32_t count);

int MiscStatManager_ModVal(Key_1401e1260* key, uint32_t delta, bool notify)
{
    int result = -1;
    if (DAT_1458de820)
    {
        for (uint32_t i = 0; i < DAT_1458de848; i++)
        {
            if (DAT_1458de838[i].key == key->id)
            {
                DAT_1458de838[i].count += delta;
                result = DAT_1458de838[i].count;
                i = DAT_1458de848;
                if (notify && delta)
                    TESObjectREFR_Events_SendTrackedStatsEvent(key, result);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401e1260

// @f4 0x1401e1310
// MiscStatManager::Increment   miscstats.cpp:128
namespace f4m_1401e1320 {
struct Object_1401e1320 {
    uint64_t key;      
    void* unk08;       
    uint32_t counter;  
    uint32_t unk14;    
    uint64_t unk18;    
};

extern uint8_t DAT_1458de820;
extern Object_1401e1320* DAT_1458de838;
extern uint32_t DAT_1458de848;

void TESObjectREFR_Events_SendTrackedStatsEvent(uint64_t* key, int counter);

int MiscStatManager_Increment(uint64_t* key, bool notify)
{
    int result = -1;
    if (DAT_1458de820 != 0) {
        for (uint32_t index = 0; index < DAT_1458de848; ++index) {
            if (DAT_1458de838[index].key == *key) {
                ++DAT_1458de838[index].counter;
                result = DAT_1458de838[index].counter;
                index = DAT_1458de848;
                if (notify)
                    TESObjectREFR_Events_SendTrackedStatsEvent(key, result);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401e1320

// @f4 0x1401e13d0
// MiscStatManager::SendStatUpdateEvent   miscstats.cpp:135
namespace f4m_1401e13e0 {
class MiscStatManager
{
public:
    static void SendStatUpdateEvent(BSFixedString const& astrID);
};

struct MiscStatEntry
{
    BSFixedString id;
    uint8_t pad08[0x8];
    int istatValue;
    uint8_t pad14[0xC];
};

extern bool DAT_1458de820;
extern uint32_t DAT_1458de848;
extern MiscStatEntry* DAT_1458de838;

extern "C" void TESObjectREFR_Events_SendTrackedStatsEvent(BSFixedString const& astrID, int istatValue);

// src: PC_PDB_2019 0x1401e13e0
void MiscStatManager::SendStatUpdateEvent(BSFixedString const& astrID)
{
    bool found = false;
    if (!DAT_1458de820)
        return;

    uint32_t count = DAT_1458de848;
    uint32_t index = 0;
    if (!count)
        return;

    MiscStatEntry* entry = DAT_1458de838;
    int istatValue;
    do {
        if (found)
            break;
        void* id = astrID.pData;
        istatValue = entry->istatValue;
        found = entry->id.pData == id;
        ++index;
        entry = (MiscStatEntry*)((uint8_t*)entry + 0x20);
    } while (index < count);

    if (!found)
        return;

    TESObjectREFR_Events_SendTrackedStatsEvent(astrID, istatValue);
}
}   // namespace f4m_1401e13e0

// @f4 0x1401e1430
// MiscStatManager::QueryStat   miscstats.cpp:142
namespace f4m_1401e1440 {
// One misc stat.  src: reasoned name
struct MiscStat
{
    BSFixedString m_id;   // 0x00
    char pad008[8];
    int m_value;          // 0x10
    char pad014[0xc];
};

// Whether the stats were initialized.  src: PC_PDB_2019 (bMiscStatsInitialized)
extern "C" bool DAT_1458de820;

// The stat array's block.  src: PC_PDB_2019 (MiscStatsA)
extern "C" MiscStat* DAT_1458de838;

// The stat count.  src: reasoned name
extern "C" unsigned int DAT_1458de848;

// The misc stat manager.  src: PC_PDB_2019
class MiscStatManager
{
public:
    static bool QueryStat(BSFixedString const& astrID, int& val);
};

// Looks the stat up and copies its value out.
// src: PC_PDB_2019 0x1401e1440
bool MiscStatManager::QueryStat(BSFixedString const& astrID, int& val)
{
    bool found = false;
    if (DAT_1458de820)
    {
        for (unsigned int i = 0; i < DAT_1458de848; ++i)
        {
            if (found)
                break;
            int v = DAT_1458de838[i].m_value;
            found = (DAT_1458de838[i].m_id.pData == astrID.pData);
            val = v;
        }
    }
    return found;
}
}   // namespace f4m_1401e1440

// @f4 0x1401e1490
// MiscStatManager::AddStat   miscstats.cpp:114
namespace f4m_1401e14a0 {
void AddStatPriv(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned char);

void MiscStatManager_AddStat(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned char auiArg4)
{
	AddStatPriv(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned char)((unsigned char)auiArg4), 0);
}
}   // namespace f4m_1401e14a0

// @f4 0x1401e14c0
// MiscStatManager::SetStat   miscstats.cpp:119
namespace f4m_1401e14d0 {
void AddStatPriv(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned char);

void MiscStatManager_SetStat(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned char auiArg4)
{
	AddStatPriv(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned char)((unsigned char)auiArg4), 1);
}
}   // namespace f4m_1401e14d0

// @f4 0x1401e14f0
// MiscStatManager::VisitStats   miscstats.cpp:172
namespace f4m_1401e1500 {
// src: PC_PDB_2019 0x1401e1500
// MiscStatManager::VisitStats -- walk the global misc-stat array and forward
// each entry to the visitor until it stops.

namespace MiscStatManager
{
    struct BSFixedString { void* data; };
    struct IMiscStatVisitor {
        virtual int Visit(BSFixedString const&, BSFixedString const&, unsigned int, int, bool) = 0;
    };
    void VisitStats(IMiscStatVisitor& arVisitor);
}

struct MiscStatEntry
{
    MiscStatManager::BSFixedString name;        // +0
    MiscStatManager::BSFixedString displayName; // +8
    int value;                                  // +0x10
    unsigned int type;                          // +0x14
    bool flag;                                  // +0x18
    unsigned char pad[7];
};

extern "C" {
    extern MiscStatEntry* DAT_1458de838;
    extern unsigned int DAT_1458de848;
}

void MiscStatManager::VisitStats(IMiscStatVisitor& arVisitor)
{
    unsigned int count = DAT_1458de848;
    MiscStatEntry* base = DAT_1458de838;
    MiscStatEntry* p = (count == 0) ? 0 : base;
    MiscStatEntry* end = count ? base + count : 0;
    if (p == end) return;
    char* cur = (char*)&p->value;
    do
    {
        MiscStatEntry& e = *(MiscStatEntry*)(cur - 0x10);
        if (arVisitor.Visit(e.name, e.displayName, e.type, e.value, e.flag) != 1) break;
        cur += 0x20;
    } while ((char*)(cur - 0x10) != (char*)end);
}
}   // namespace f4m_1401e1500

// @f4 0x1401e1580
// MiscStatManager::FindStatByCRC::Visit   miscstats.cpp:178
namespace f4m_1401e1590 {
struct Local8;
struct Object;

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned int u10;
};

unsigned __int64 BSFixedString_QString(unsigned __int64);
void BSCRC32_GenerateCRC(void*, unsigned __int64, unsigned int, unsigned int);
void BSFixedString_op_assign(void*, unsigned __int64);

unsigned int MiscStatManager_FindStatByCRC_Visit(Object* apThis, unsigned __int64 auiArg1)
{
	Local8 kLocal8;
	kLocal8.u0 = 0;
	unsigned __int64 r0 = BSFixedString_QString(auiArg1);
	BSCRC32_GenerateCRC(&kLocal8, r0, 0, 0);
	if (kLocal8.u0 == apThis->u10)
	{
	BSFixedString_op_assign(&apThis->k8, auiArg1);
	return 0;
	}
	return 1;
}
}   // namespace f4m_1401e1590

// @f4 0x1401e15f0
// MiscStatManager::GetValue   miscstats.cpp:191
namespace f4m_1401e1600 {
// One entry of the global table.  src: reasoned name
struct Entry
{
    void* m_p0;          // 0x00
    char pad008[8];
    int m_i10;           // 0x10
    char pad014[0x0c];
};

// The entry array's block.  src: reasoned name
extern "C" Entry* DAT_1458de838;

// The number of live entries.  src: reasoned name
extern "C" unsigned int DAT_1458de848;

// The object being looked up.  src: reasoned name
struct Self
{
    void* m_p0;   // 0x00
};

// Finds the entry whose pointer matches and copies its value out.
// src: reasoned name
bool MiscStatManager_GetValue(Self* self, int* a2)
{
    bool found = false;
    for (unsigned int i = 0; i < DAT_1458de848; ++i)
    {
        if (found)
            break;

        found = (DAT_1458de838[i].m_p0 == self->m_p0);
        if (found)
            *a2 = DAT_1458de838[i].m_i10;
    }
    return found;
}
}   // namespace f4m_1401e1600

// @f4 0x1401e1640
// MiscStatManager::GetNumberOfStats   miscstats.cpp:203
namespace f4m_1401e1650 {
extern "C" int DAT_1458de848;

// src: reasoned - reads a global dword
int MiscStatManager_GetNumberOfStats()
{
    return DAT_1458de848;
}
}   // namespace f4m_1401e1650

// @f4 0x1401e1830
// <lambda_0bbe06c35e4c3eadd765adf45c755285>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401e1840 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_0bbe06c3_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401e1840

// @f4 0x1401e18b0
// <lambda_912f32ba51427ebf27c940c042ecf73c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401e18c0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_912f32ba_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401e18c0

// @f4 0x1401e1940
// <lambda_548ada1b5c10ab3bbcd91c795dbc650f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401e1950 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_548ada1b_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1401e1950

// @f4 0x1401e1990
// <lambda_548ada1b5c10ab3bbcd91c795dbc650f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401e19a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_548ada1b(ManagedObject* const& object)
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
}   // namespace f4m_1401e19a0

// @f4 0x1401e1a10
// <lambda_6e3368fcdae21a9da3170d404cd1ab01>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401e1a20 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_6e3368fc_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401e1a20

// @f4 0x1401e1a30
// <lambda_6e3368fcdae21a9da3170d404cd1ab01>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401e1a40 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_6e3368fc(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1401e1a40

// @f4 0x1401e1a60
// BSTArray<`anonymous namespace'::MiscStat,BSTArrayHeapAllocator>::ConstructItems<`anonymous namespace'::MiscStat const &>   bstarray.inl:1352
namespace f4m_1401e1a70 {
class BSFixedString;
extern void BSFixedString_ctor(BSFixedString* destination, const BSFixedString& source) throw();

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) { BSFixedString_ctor(this, other); }
private:
    const char* data;
};

namespace {
struct MiscStat {
    BSFixedString name;
    BSFixedString displayName;
    int value;
    unsigned index;
    unsigned char flags;
};
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x1401e1a70
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<MiscStat, BSTArrayHeapAllocator>::ConstructItems<const MiscStat&>(
    unsigned, unsigned, const MiscStat&);
}   // namespace f4m_1401e1a70

// @f4 0x1401e1ad0
// BSTArray<`anonymous namespace'::MiscStat,BSTArrayHeapAllocator>::ForEach<MiscStatManager::`anonymous namespace'::IMiscStatVisitorWrapper>   bstarray.h:676
namespace f4m_1401e1ae0 {
struct Visitor {
    virtual int Visit(void* a, void* b, uint32_t c, uint32_t d, uint8_t e);
};

struct Entry {
    uint64_t first;
    uint64_t second;
    uint32_t d;
    uint32_t c;
    uint8_t e;
};

struct EntryArray {
    Entry* entries;
    uint32_t pad8;
    uint32_t padc;
    uint32_t count;
};

int BSTArray_ForEach(EntryArray* arr, Visitor** holder)
{
    Entry* end = nullptr;
    Entry* it = nullptr;
    if (arr->count != 0) {
        it = arr->entries;
        end = it + arr->count;
    }
    int result = 1;
    while (it != end) {
        result = (*holder)->Visit(&it->first, &it->second, it->c, it->d, it->e);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1401e1ae0

// @f4 0x1401e1b60
// BSTArray<`anonymous namespace'::MiscStat,BSTArrayHeapAllocator>::BSTArray<`anonymous namespace'::MiscStat,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1401e1b70 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1401e1b70

// @f4 0x1401e1bb0
// `anonymous namespace'::MiscStat::MiscStat
namespace f4m_1401e1bc0 {
struct BSFixedString;

void BSFixedString_ctor(BSFixedString* string, const BSFixedString* other) throw();

// Interned engine string.
struct BSFixedString
{
    const char* data;

    BSFixedString(const BSFixedString& other) { BSFixedString_ctor(this, &other); }
};

// Two names with two values and a flag.
struct NamedEntry
{
    BSFixedString first;   // 0x00
    BSFixedString second;  // 0x08
    uint32_t valueA;       // 0x10
    uint32_t valueB;       // 0x14
    bool flag;             // 0x18

    NamedEntry* MiscStat_ctor(const NamedEntry& other);
};

// Copy constructor.
NamedEntry* NamedEntry::MiscStat_ctor(const NamedEntry& other)
{
    this->NamedEntry::NamedEntry(other);
    return this;
}
}   // namespace f4m_1401e1bc0

// @f4 0x1401e1c00
// `anonymous namespace'::MiscStat::MiscStat
namespace f4m_1401e1c10 {
// MiscStat_ctor_2: runs BSFixedString_ctor_2 on itself and BSFixedString_ctor_2 on its part at +0x08; returns itself.
// src: reasoned (name unknown)
struct Part_1401e1c10 {
    uint64_t unk00;  // 00

    void BSFixedString_ctor_2();
};

struct Object_1401e1c10 {
    uint64_t unk00;  // 00
    Part_1401e1c10 part;  // 08

    void BSFixedString_ctor_2();
    Object_1401e1c10* MiscStat_ctor_2();
};

Object_1401e1c10* Object_1401e1c10::MiscStat_ctor_2()
{
    BSFixedString_ctor_2();
    part.BSFixedString_ctor_2();
    return this;
}
}   // namespace f4m_1401e1c10

// @f4 0x1401e1c20
// BSTArray<`anonymous namespace'::MiscStat,BSTArrayHeapAllocator>::~BSTArray<`anonymous namespace'::MiscStat,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1401e1c30 {
void BSFixedString_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_dtor(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        value1 = value1 + 0x20;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_1401e1c30

// @f4 0x1401e1cb0
// `anonymous namespace'::MiscStat::~MiscStat
namespace f4m_1401e1cc0 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void MiscStat_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace f4m_1401e1cc0

// @f4 0x1401e1d10
// MiscStatManager::`anonymous namespace'::IMiscStatVisitorWrapper::operator()   miscstats.cpp:159
namespace f4m_1401e1d20 {
struct Arg1;
struct Object;
class Type2_0;

struct Member8_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x8];
	Member8_Arg1 k8;
	unsigned int u10;
	unsigned int u14;
	unsigned char u18;
};

struct Object
{
	Type2_0* p0;
};

class Type2_0
{

public:
	virtual void V0(Arg1*, void*, unsigned int, unsigned int, unsigned char);
};



void MiscStatManager_IMiscStatVisitorWrapper_op_call(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apArg1->u10;
	apThis->p0->V0(apArg1, &apArg1->k8, apArg1->u14, v0, (unsigned char)apArg1->u18);
}
}   // namespace f4m_1401e1d20

// @f4 0x1401e1d40
// `anonymous namespace'::MiscStat::`scalar deleting destructor'
namespace f4m_1401e1d50 {
class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// A pair of interned strings.
struct StringPair
{
	BSFixedString first;   // 00
	BSFixedString second;  // 08

	StringPair* MiscStat_scalar_deleting_destructor(unsigned int a_flags);
};

// The pair's deleting destructor: both strings are released (the second first), and with bit 0 of the flags the
// object goes back to the game's memory manager, set up first if needed.
StringPair* StringPair::MiscStat_scalar_deleting_destructor(unsigned int a_flags)
{
	second.~BSFixedString();
	first.~BSFixedString();
	if (a_flags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(this, false);
	}
	return this;
}
}   // namespace f4m_1401e1d50

// @f4 0x1401e1db0
// BSTArray<`anonymous namespace'::MiscStat,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1401e1dc0 {
extern const unsigned char DAT_142c496c8[];  // BSTArrayBase::IAllocatorFunctor vftable  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vftable  // src: PDB 1.10.155

// BSFixedString copy constructor  // src: PDB 1.10.155
void BSFixedString_ctor(BSFixedString* destination, const BSFixedString* source);

// An entry of the misc stats table.  // src: PDB 1.10.155
struct MiscStat {  // src: PDB 1.10.155
    BSFixedString strID;
    BSFixedString strDisplayName;
    int iValue;
    int eType;
    bool bShowIfZero;
};

// BSTArray<MiscStat, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct MiscStatArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// Allocation functor for the heap-backed array.  // src: PDB 1.10.155
struct HeapAllocatorFunctor {
    const unsigned char* vftable;
    MiscStatArray* allocator;

    HeapAllocatorFunctor(MiscStatArray* a)
        : vftable(DAT_142c4a948), allocator(a) {}
};

// BSTArray<`anonymous namespace'::MiscStat,BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t BSTArray_Add(MiscStatArray* aArray, const MiscStat* aValue)
{
    HeapAllocatorFunctor functor(aArray);
    uint32_t capacity = aArray->allocator.capacity;
    uint32_t index = aArray->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity, 0x20);
    functor.vftable = DAT_142c496c8;

    if (index != 0xFFFFFFFF) {
        MiscStat* slot = static_cast<MiscStat*>(aArray->allocator.data) + index;
        if (slot != nullptr) {
            BSFixedString_ctor(&slot->strID, &aValue->strID);
            BSFixedString_ctor(&slot->strDisplayName, &aValue->strDisplayName);
            slot->iValue = aValue->iValue;
            slot->eType = aValue->eType;
            slot->bShowIfZero = aValue->bShowIfZero;
        }
    }
    return index;
}
}   // namespace f4m_1401e1dc0

// @f4 0x1401e1e70
// BSTArray<`anonymous namespace'::MiscStat,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401e1e80 {
struct Anonymous_namespace_MiscStat;  // `anonymous_namespace'::MiscStat

// BSTArray<`anonymous_namespace'::MiscStat, BSTArrayHeapAllocator>
struct Anonymous_namespace_MiscStatArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_MiscStatArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(`anonymous_namespace'::MiscStat) */);
}
}   // namespace f4m_1401e1e80

// @f4 0x1401e1eb0
// BSTArray<`anonymous namespace'::MiscStat,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401e1ec0 {
void BSFixedString_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_Clear(int64_t *argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        value1 = value1 + 0x20;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_1401e1ec0

// @f4 0x1401e1f30
// BSTArray<`anonymous namespace'::MiscStat,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1401e1f40 {
class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

struct Entry_1401e1f40
{
    BSFixedString first;        // 0x00
    BSFixedString second;       // 0x08
    uint64_t pad10[2];
};

struct EntryArray_1401e1f40
{
    Entry_1401e1f40* data;
};

// Destroys count entries starting at index start.
void BSTArray_DestructItems(EntryArray_1401e1f40* array, uint32_t start, uint32_t count)
{
    Entry_1401e1f40* entries = &array->data[start];
    for (uint32_t i = 0; i < count; ++i)
        entries[i].~Entry_1401e1f40();
}
}   // namespace f4m_1401e1f40

// @f4 0x1429b2df0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429b2e00 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429b2e00

// @f4 0x1429b2e00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429b2e10 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429b2e10

// @f4 0x1429b2e10
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429b2e20 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429b2e20

// @f4 0x1429b2e20
// `anonymous namespace'::`dynamic initializer for 'MiscStatsA''   miscstats.cpp:27
namespace f4m_1429b2e30 {
extern unsigned char DAT_1458de838[];
extern unsigned char DAT_1458de848[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MiscStatsA();

void init_MiscStatsA()
{
    BSTArrayHeapAllocator_ctor(DAT_1458de838);
    BSTArrayBase_ctor(DAT_1458de848);
    atexit_f(destroy_MiscStatsA);
}
}   // namespace f4m_1429b2e30

// @f4 0x1429b2e50
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429b2e60 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429b2e60

// @f4 0x1429b2e70
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429b2e80 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458de864;
extern "C" float DAT_1458de868;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458de864 = v;
    DAT_1458de868 = v;
}
}   // namespace f4m_1429b2e80

// @f4 0x1429b2ea0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429b2eb0 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458de854;
extern "C" float DAT_1458de858;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458de854 = v;
    DAT_1458de858 = v;
}
}   // namespace f4m_1429b2eb0

// @f4 0x142b5af60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b5af70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b5af70

// @f4 0x142b5af70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b5af80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b5af80

// @f4 0x142b5af80
// `anonymous namespace'::`dynamic atexit destructor for 'MiscStatsA''
namespace f4m_142b5af90 {
extern int DAT_1458de848;
extern void* DAT_1458de838;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);
void BSFixedString_dtor(void*);

void destroy_MiscStatsA()
{
    void* value6 = DAT_1458de838;
    if (DAT_1458de838 != 0)
    {
        void* value5 = DAT_1458de838;
        if (DAT_1458de848 != 0)
        {
            void* value = DAT_1458de838;
            int value2 = DAT_1458de848;
            void* cur = value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                BSFixedString_dtor((uint8_t*)cur + 8);
                BSFixedString_dtor(cur);
                cur = (uint8_t*)cur + 0x20;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value5 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&DAT_1458de838);
        DAT_1458de848 = 0;
        value6 = value5;
    }
    BSTArrayBase_dtor(&DAT_1458de848);
    BSTArrayHeapAllocator_dtor(&DAT_1458de838);
}
}   // namespace f4m_142b5af90
