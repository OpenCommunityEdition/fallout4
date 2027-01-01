#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include <string.h>
#include <type_traits>
#include "MemoryManager.h"

// @f4 0x140c1dba0
// PipboyLogData::Populate   pipboylogdata.cpp:122
namespace f4m_140c1dbb0 {
struct PipboyLogData;
struct Object2;
struct Object3;

struct PipboyLogData
{
    uint8_t pad0[0x98];
    unsigned char m98;
    uint8_t pad99[0x7];
    void* ma0;
    uint8_t pada8[0xc];
    int mb4;
    int mb8;
    int mbc;
    uint8_t padc0[0x10];
    void* md0;
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10;
};

struct Object3
{
    int m0;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern int DAT_1438cce00;
extern int PipboyLogData_VisibleStatTypes;
extern unsigned char DAT_142d2aaf8[];
extern uint64_t TESTrackedEvents_StatCategories[];
extern unsigned char DAT_1438cc980[];
extern unsigned char PipboyLogData_StatTypeNameKeySC[];
extern unsigned char PipboyLogData_StatArrayKeySC[];
void* MiscStatManager_VisitStats(void*);
void* TESObjectREFR_Events_RegisterForTrackedStatsEvent(void*);
void* PipboyArray_ctor(void*, void*);
void* PipboyArray_Clear(void*);
void* PipboyArray_AddElement(void*, void*);
void* BSTScatterTableKernel_NoOpFunctor(void*, void*);
void* PipboyObject_CreateMember(void*, void*, void*);
void* PipboyObject_ctor(void*, void*);
void* PipboyObject_AddMember(void*, void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void PipboyLogData_Populate(PipboyLogData* apThis)
{
    StackObj20 tmp;
    void* result;
    void* result2;
    void* value4;
    int value5;
    Object2* cur;
    int cur2;
    void* result3;
    void* result4;
    void* value10;
    int value13;
    int64_t count;
    Object3* cur4;
    void* value16;
    void* result5;
    void* result6;
    void* value22;
    void* result7;
    void* result8;
    void* result9;
    void* result10;
    void* result11;
    void* value28;
    void* result12;
    void* result13;
    void* result14;
    void* value;
    if (apThis != 0)
    {
        value = &apThis->m98;
    }
    else
    {
        value = 0;
    }
    result = TESObjectREFR_Events_RegisterForTrackedStatsEvent(value);
    result2 = PipboyArray_Clear(apThis->ma0);
    Object2* value11;
    if (apThis->md0 != 0)
    {
        if (apThis->mb4 == 0)
        {
            goto L_91;
        }
        value4 = apThis->md0;
        value5 = apThis->mb4;
        cur = (Object2*)value4;
        cur2 = value5;
        do
        {
            cur2 = cur2 - 1;
            if (cur->m10 != 0)
            {
                result3 = BSTScatterTableKernel_NoOpFunctor(cur, (uint8_t*)cur + 8);
                cur->m10 = 0;
                result4 = BSFixedString_dtor(cur);
            }
            cur = (Object2*)((uint8_t*)cur + 0x18);
        } while (cur2 != 0);
        value11 = cur;
    }
    else
    {
        value10 = apThis->md0;
        apThis->mb4 = 0;
        value11 = (Object2*)value10;
    }
L_91:
    value13 = apThis->mb4;
    cur4 = (Object3*)&PipboyLogData_VisibleStatTypes;
    count = 5;
    apThis->mb8 = value13;
    apThis->mbc = value13;
    do
    {
        value16 = apThis->ma0;
        if (DAT_1438cce00 != 2)
        {
            result5 = MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        result6 = MemoryManager_Allocate(DAT_1438cc980, 0x98, 0, 0);
        if (result6 != 0)
        {
            result7 = PipboyObject_ctor(result6, value16);
            value22 = result7;
        }
        else
        {
            value22 = 0;
        }
        result8 = PipboyArray_AddElement(value16, value22);
        result9 = PipboyObject_CreateMember(value22, PipboyLogData_StatTypeNameKeySC, (void*)TESTrackedEvents_StatCategories[cur4->m0]);
        if (DAT_1438cce00 != 2)
        {
            result10 = MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        result11 = MemoryManager_Allocate(DAT_1438cc980, 0x80, 0, 0);
        if (result11 != 0)
        {
            result12 = PipboyArray_ctor(result11, value22);
            value28 = result12;
        }
        else
        {
            value28 = 0;
        }
        result13 = PipboyObject_AddMember(value22, PipboyLogData_StatArrayKeySC, value28);
        cur4 = (Object3*)((uint8_t*)cur4 + 4);
        count = count - 1;
    } while (count != 0);
    tmp.m8 = apThis;
    tmp.m0 = DAT_142d2aaf8;
    result14 = MiscStatManager_VisitStats(&tmp);
}
}   // namespace f4m_140c1dbb0

// @f4 0x140c1dd80
// PipboyLogData::DoClearData   pipboylogdata.cpp:106
namespace f4m_140c1dd90 {
// A pooled, case-insensitive game string.  src: modding community
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct LogValue;
struct LogEntry {
    BSFixedString key;
    uint64_t value;
    LogEntry* next;
};

void PipboyArray_Clear(LogValue* root);
void BSTScatterTableKernel_NoOpFunctor(LogEntry* entry, uint64_t* value);

struct PipboyLogData {
    void PipboyLogData_DoClearData();

    uint8_t unk00[0xa0];
    LogValue* root;
    uint8_t unka8[0xc];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint64_t unkc0;
    uint64_t unkc8;
    LogEntry* entries;
};

// Releases the value tree and clears the log map.
void PipboyLogData::PipboyLogData_DoClearData() {
    PipboyArray_Clear(root);
    LogEntry* entry = entries;
    if (entry) {
        for (uint32_t remaining = capacity; remaining; ++entry) {
            --remaining;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                entry->next = 0;
                entry->key.~BSFixedString();
            }
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    freeOffset = capacity;
}
}   // namespace f4m_140c1dd90

// @f4 0x140c1de20
// PipboyLogData::DoClearSink   pipboylogdata.cpp:115
namespace f4m_140c1de30 {
uint32_t TESObjectREFR_Events_UnregisterForTrackedStatsEvent(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyLogData_DoClearSink(char* arg0)
{
    if (arg0 != 0) {
        return TESObjectREFR_Events_UnregisterForTrackedStatsEvent((arg0 + 0x98));
    }
    return TESObjectREFR_Events_UnregisterForTrackedStatsEvent(arg0);
}
}   // namespace f4m_140c1de30

// @f4 0x140c1de40
// PipboyLogData::ProcessEvent   pipboylogdata.cpp:163
namespace f4m_140c1de50 {
void PipboyLogData_UpdateStat(char*, char*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyLogData_ProcessEvent(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg1 + 0x8));
    PipboyLogData_UpdateStat((arg0 - 0x98), arg1, value1);
    return 0;
}
}   // namespace f4m_140c1de50

// @f4 0x140c1ded0
// PipboyLogData::UpdateStat   pipboylogdata.cpp:144
namespace f4m_140c1dee0 {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned __int64 key, unsigned int seed);
}

template <class T>
class PipboyPrimitiveValue {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void OnValueChanged();
    uint64_t pad08[2];
    T value;
};

class PipboyObject {
public:
    template <class T>
    T* GetMember(BSFixedString const& name);
};

extern "C" const BSFixedString PipboyLogData_StatValueKeySC;

class PipboyArray;

struct StatEntry {
    void* key;
    PipboyObject* value;
    StatEntry* next;
};

struct StatHashMap {
    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    StatEntry* pSentinel;
    uint64_t pad20;
    StatEntry* pEntries;

    __forceinline StatEntry* FindEntry(BSFixedString const& arId) {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, (unsigned __int64)arId.pData, 0);
        if (!pEntries) return 0;
        StatEntry* entry = &pEntries[crc & (uiSize - 1)];
        if (!entry || !entry->next) return 0;
        
        StatEntry* res = 0;
        do {
            if (entry->key == arId.pData) { res = entry; break; }
            entry = entry->next;
        } while (entry && entry != pSentinel);
        return res;
    }
};

class PipboyDataGroup {
public:
    char pad00[152];
};

template <class T>
class BSTEventSink {
public:
    char pad00[8];
};

class TESTrackedStatsEvent;

class PipboyLogData : public PipboyDataGroup, public BSTEventSink<TESTrackedStatsEvent> {
public:
    PipboyArray& rStatTypeArray;
    StatHashMap StatMap;

private:
    void UpdateStat(BSFixedString const& arId, int aiValue);
};

// src: PC_PDB_2019 0x140c1dee0
void PipboyLogData::UpdateStat(BSFixedString const& arId, int aiValue) {
    StatEntry* entry = StatMap.FindEntry(arId);
    if (entry && entry->value) {
        PipboyPrimitiveValue<int>* pVal = entry->value->GetMember<PipboyPrimitiveValue<int> >(PipboyLogData_StatValueKeySC);
        if (pVal->value != aiValue) {
            pVal->value = aiValue;
            pVal->OnValueChanged();
        }
    }
}
}   // namespace f4m_140c1dee0

// @f4 0x142a8fb80
// `dynamic initializer for 'PipboyLogData::StatArrayKeySC''   pipboylogdata.cpp:41
namespace f4m_142a8fb90 {
class BSFixedString;

extern BSFixedString PipboyLogData_StatArrayKeySC;
extern BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_StatArrayKeySC();

// src: The initializer's string literal supplies the name.
void InitializeStatArrayFixedString()
{
    BSFixedString_ctor_2(&PipboyLogData_StatArrayKeySC, "statArray");
    atexit_f(destroy_StatArrayKeySC);
}
}   // namespace f4m_142a8fb90

// @f4 0x142a8fbb0
// `dynamic initializer for 'PipboyLogData::StatNameKeySC''   pipboylogdata.cpp:42
namespace f4m_142a8fbc0 {
struct BSFixedString;
extern BSFixedString PipboyLogData_StatNameKeySC;
void BSFixedString_ctor_2(BSFixedString* string, const char* text);
void destroy_StatNameKeySC();
int atexit_f(void (*function)());

// Builds the global "text" string and schedules its release.  src: STRING "text"
int init_StatNameKeySC()
{
    BSFixedString_ctor_2(&PipboyLogData_StatNameKeySC, "text");
    return atexit_f(destroy_StatNameKeySC);
}
}   // namespace f4m_142a8fbc0

// @f4 0x142a8fbe0
// `dynamic initializer for 'PipboyLogData::StatShowIfZeroKeySC''   pipboylogdata.cpp:43
namespace f4m_142a8fbf0 {
class BSFixedString;

extern BSFixedString PipboyLogData_StatShowIfZeroKeySC;
extern BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_StatShowIfZeroKeySC();

// src: The initializer's string literal supplies the name.
void InitializeShowIfZeroFixedString()
{
    BSFixedString_ctor_2(&PipboyLogData_StatShowIfZeroKeySC, "showIfZero");
    atexit_f(destroy_StatShowIfZeroKeySC);
}
}   // namespace f4m_142a8fbf0

// @f4 0x142a8fc10
// `dynamic initializer for 'PipboyLogData::StatTypeNameKeySC''   pipboylogdata.cpp:40
namespace f4m_142a8fc20 {
struct BSFixedString;
extern BSFixedString PipboyLogData_StatTypeNameKeySC;
void BSFixedString_ctor_2(BSFixedString* string, const char* text);
void destroy_StatTypeNameKeySC();
int atexit_f(void (*function)());

// Builds the global "text" string and schedules its release.  src: STRING "text"
int init_StatTypeNameKeySC()
{
    BSFixedString_ctor_2(&PipboyLogData_StatTypeNameKeySC, "text");
    return atexit_f(destroy_StatTypeNameKeySC);
}
}   // namespace f4m_142a8fc20

// @f4 0x142a8fc40
// `dynamic initializer for 'PipboyLogData::StatValueKeySC''   pipboylogdata.cpp:44
namespace f4m_142a8fc50 {
struct BSFixedString;
extern BSFixedString PipboyLogData_StatValueKeySC;
void BSFixedString_ctor_2(BSFixedString* string, const char* text);
void destroy_StatValueKeySC();
int atexit_f(void (*function)());

// Builds the global "value" string and schedules its release.  src: STRING "value"
int init_StatValueKeySC()
{
    BSFixedString_ctor_2(&PipboyLogData_StatValueKeySC, "value");
    return atexit_f(destroy_StatValueKeySC);
}
}   // namespace f4m_142a8fc50

// @f4 0x142bd2b00
// `dynamic atexit destructor for 'PipboyLogData::StatArrayKeySC''
namespace f4m_142bd2b10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyLogData_StatArrayKeySC;
void BSFixedString_dtor(void *object);

void destroy_StatArrayKeySC() { BSFixedString_dtor(&PipboyLogData_StatArrayKeySC); }
}   // namespace f4m_142bd2b10

// @f4 0x142bd2b10
// `dynamic atexit destructor for 'PipboyLogData::StatNameKeySC''
namespace f4m_142bd2b20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyLogData_StatNameKeySC;
void BSFixedString_dtor(void *object);

void destroy_StatNameKeySC() { BSFixedString_dtor(&PipboyLogData_StatNameKeySC); }
}   // namespace f4m_142bd2b20

// @f4 0x142bd2b20
// `dynamic atexit destructor for 'PipboyLogData::StatShowIfZeroKeySC''
namespace f4m_142bd2b30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyLogData_StatShowIfZeroKeySC;
void BSFixedString_dtor(void *object);

void destroy_StatShowIfZeroKeySC() { BSFixedString_dtor(&PipboyLogData_StatShowIfZeroKeySC); }
}   // namespace f4m_142bd2b30

// @f4 0x142bd2b30
// `dynamic atexit destructor for 'PipboyLogData::StatTypeNameKeySC''
namespace f4m_142bd2b40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyLogData_StatTypeNameKeySC;
void BSFixedString_dtor(void *object);

void destroy_StatTypeNameKeySC() { BSFixedString_dtor(&PipboyLogData_StatTypeNameKeySC); }
}   // namespace f4m_142bd2b40

// @f4 0x142bd2b40
// `dynamic atexit destructor for 'PipboyLogData::StatValueKeySC''
namespace f4m_142bd2b50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyLogData_StatValueKeySC;
void BSFixedString_dtor(void *object);

void destroy_StatValueKeySC() { BSFixedString_dtor(&PipboyLogData_StatValueKeySC); }
}   // namespace f4m_142bd2b50
