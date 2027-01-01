#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"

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
