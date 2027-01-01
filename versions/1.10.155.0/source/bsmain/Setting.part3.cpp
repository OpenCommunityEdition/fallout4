#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <new>
#include <stdlib.h>
#include <string.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "NiRefObject.h"
#include "BSTArray.h"

// @f4 0x141c91bc0
// SettingHandlerMap::InstallSettingHandler   setting.cpp:61
namespace f4m_141c91bd0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

__declspec(noalias) void BSCRC32_GenerateCRC(uint32_t* __restrict, uint64_t, uint32_t);
__int64 SettingHandlerMap_QSettingEventHandlers();
__declspec(noalias) bool BSTScatterTableKernel_SetAt(__int64, __int64, uint32_t, Setting* const* __restrict, void (* const* __restrict)(const Setting&), __int64);
void BSTScatterTableBase_Rehash(__int64);

void SettingHandlerMap_InstallSettingHandler(Setting* pSetting, void (*apFn)(const Setting&))
{
    Setting* v1006;
    void (*v1005)(const Setting&);
    __int64 v1011;
    unsigned int v1037;
    __int64 v1038;
    __int64 v1043;
    __int64 v1048;
    __int64 v1057;
    __int64 v1071;
    unsigned char v1081;
    __int64 v1100;
    __int64 v1112;
    __int64 v1126;
    unsigned int v1127;
    unsigned int v1128;
    unsigned int v1129;
    __int64 v1130;
    __int64 v1131;
    __int64 v1132;
    __int64 v1133;
    __int64 v1134;
    __int64 v1138;
    __int64 v1139;
    __int64 v1144;
    __int64 t26;
    __int64 t27;
    if (pSetting == 0) return;
    v1005 = apFn;
    v1006 = pSetting;
    if (apFn != 0) {
        {
            uint32_t v_lh3;
            char v_lh2;
            v1011 = (__int64)SettingHandlerMap_QSettingEventHandlers();
            v1043 = (__int64)(v1011 + (__int64)8);
            BSCRC32_GenerateCRC(&v_lh3, (uint64_t)v1006, 0);
            v1037 = v_lh3;
            v1038 = (__int64)(*(__int64*)((char*)(v1043) + 32));
            v1048 = BSTScatterTableKernel_SetAt(v1043, v1038, v1037, &pSetting, &apFn, (__int64)&v_lh2);
            if ((unsigned char)(v1048) == (unsigned char)0) {
                do {
                    v1057 = (__int64)(v1043);
                    BSTScatterTableBase_Rehash((__int64)(v1057));
                    v1071 = (__int64)(*(__int64*)((char*)(v1043) + 32));
                    v1081 = BSTScatterTableKernel_SetAt(v1043, v1071, v1037, &pSetting, &apFn, (__int64)&v_lh2);
                } while (v1081 == (unsigned char)0);
            }
        }
        v1005(*v1006);
        return;
    }
    v1100 = (__int64)SettingHandlerMap_QSettingEventHandlers();
    v1112 = (__int64)(v1100);
    BSCRC32_GenerateCRC((uint32_t*)&pSetting, (uint64_t)v1006, 0);
    v1126 = (__int64)(*(__int64*)((char*)(v1112) + 40));
    if (v1126 != (__int64)0) {
        v1127 = (unsigned int)(*(unsigned int*)((char*)(v1112) + 12));
        v1128 = (unsigned int)(*(uint32_t*)&pSetting);
        v1129 = (unsigned int)(v1127 - (unsigned int)1);
        v1130 = (__int64)(v1129 & v1128);
        t26 = (__int64)(v1130 << (int)1);
        v1131 = (__int64)(v1130 + t26);
        t27 = (__int64)(v1131 << (int)3);
        v1132 = (__int64)(v1126 + t27);
        if ((__int64)*(__int64*)((char*)(v1126) + (v1131)*8 + 16) != (__int64)0) {
            v1133 = 0;
            v1134 = 0;
            L141c91ce2:;
            if ((__int64)*(__int64*)((char*)(v1132)) != (__int64)v1006) {
                v1134 = (__int64)(v1132);
                v1132 = (__int64)(*(__int64*)((char*)(v1132) + 16));
                if (v1132 != (__int64)*(__int64*)((char*)(v1112) + 24)) goto L141c91ce2;
                return;
            }
            v1138 = (__int64)(*(__int64*)((char*)(v1132) + 16));
            v1139 = (__int64)(*(__int64*)((char*)(v1112) + 24));
            if (v1138 == v1139) {
                if (v1134 != (__int64)0) {
                    *(__int64*)((char*)(v1134) + 16) = (__int64)(v1139);
                }
                *(__int64*)((char*)(v1132) + 16) = (__int64)(v1133);
                *(int*)((char*)(v1112) + 16) += (int)1;
                return;
            }
            v1144 = (__int64)(v1138);
            *(__int64*)((char*)(v1132) + 16) = (__int64)(v1133);
            memcpy_s((void*)v1132, 24, (const void*)v1144, 24);
            *(__int64*)((char*)(v1138) + 16) = (__int64)(v1133);
            *(int*)((char*)(v1112) + 16) += (int)1;
        }
    }
}
}   // namespace f4m_141c91bd0

// @f4 0x141c91d50
// SettingHandlerMap::UninstallSettingHandler   setting.cpp:71
namespace f4m_141c91d60 {
extern "C" int __cdecl atexit(void (__cdecl*)(void));
extern "C" void __cdecl QSettingEventHandlers_2_destroy_mHandlers(void);

extern unsigned int DAT_145edb518;
extern volatile uint64_t DAT_145edb4f4;
extern uint32_t DAT_145edb4fc;
extern void* DAT_145edb500;
extern void* __restrict DAT_145edb510;
extern uint8_t DAT_145edb4f0;
extern uint8_t DAT_14384d494;

struct Object3;

struct MatchFunctor
{
    void* fn;
    ~MatchFunctor() throw() {}
};

void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);
void BSTScatterTableKernel_ConditionalRemoveAt(Object3*, void*, uint32_t, void*, void*);

__forceinline void Help_1()
{
    atexit(&QSettingEventHandlers_2_destroy_mHandlers);
}

__forceinline void Help_2()
{
    DAT_145edb4f4 = 0;
}

void SettingHandlerMap_UninstallSettingHandler(Setting* __restrict pSetting, void (__cdecl* apFn)(const Setting&))
{
    int64_t key;
    MatchFunctor functor;
    
    key = (uint64_t)pSetting;

    if ((int32_t)((DAT_145edb518 & 1)) == 0)
    {
        Help_2();
        DAT_145edb518 |= 1;
        DAT_145edb4fc = 0;
        DAT_145edb500 = &DAT_14384d494;
        DAT_145edb510 = 0;
        Help_1();
    }

    
    (&functor.fn)[0] = (void*)apFn;

    
    uint32_t crc;
    BSCRC32_GenerateCRC(&crc, key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt((Object3*)&DAT_145edb4f0, DAT_145edb510, (int)crc, (void*)&pSetting, (void*)&functor);
}
}   // namespace f4m_141c91d60

// @f4 0x141c91e00
// SettingHandlerMap::SettingUpdated   setting.cpp:78
namespace f4m_141c91e10 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 aValue, unsigned int aStart);
}

// Handler invoked when a setting changes.
typedef void (*SettingHandler)(const Setting&);

// Minimal private view of the engine's scatter-table hash map keyed by setting address.
struct SettingHandlerEntry {
    const Setting* pKey;
    SettingHandler pHandler;
    SettingHandlerEntry* pNext;
};

extern char DAT_14384d494;  // end-of-chain sentinel marker

struct SettingHandlerTable {
    unsigned int uiUnknown00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    SettingHandlerEntry* pEOL;
    void* pUnknown18;
    SettingHandlerEntry* pEntries;

    SettingHandlerTable() : uiCapacity(0), uiFree(0), uiLastFree(0),
        pEOL((SettingHandlerEntry*)&DAT_14384d494), pEntries(0) {}
    ~SettingHandlerTable();

    // inlined at its call sites in the game
    __forceinline bool Find(const Setting* const& arKey, SettingHandler& arOut) {
        SettingHandlerEntry* pEntry = FindEntry(arKey);
        bool bFound = pEntry != 0;
        if (bFound) arOut = pEntry->pHandler;
        return bFound;
    }
    __forceinline SettingHandlerEntry* FindEntry(const Setting* apKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)apKey, 0);
        SettingHandlerEntry* pResult = 0;
        if (pEntries) {
            SettingHandlerEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                SettingHandlerEntry* pEnd = pEOL;
                do {
                    if (pEntry->pKey == apKey) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pEnd);
            }
        }
        return pResult;
    }
    SettingHandlerEntry* End() { return 0; }
};

extern unsigned int DAT_145edb518;           // static-init guard bits (runtime-initialized)
extern SettingHandlerTable DAT_145edb4f0;    // the handler table (runtime-initialized)
void QSettingEventHandlers_2_destroy_mHandlers_2();                        // exit-time destructor of the handler table

namespace SettingHandlerMap {
// src: PC_PDB_2019 0x141c91e10
void SettingUpdated(const Setting& arSetting) {
    // The handler table is a function-local static in the game; its guard and object are bound by address here.
    if (!(DAT_145edb518 & 1)) {
        DAT_145edb518 |= 1;
        new (&DAT_145edb4f0) SettingHandlerTable();
        atexit(QSettingEventHandlers_2_destroy_mHandlers_2);
    }
    SettingHandlerTable& kHandlers = DAT_145edb4f0;
    SettingHandler pHandler;
    if (kHandlers.Find(&arSetting, pHandler)) pHandler(arSetting);
}
}
}   // namespace f4m_141c91e10

// @f4 0x141c91ee0
// Setting::~Setting   setting.cpp:31
namespace f4m_141c91ef0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c4a690;
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Setting_141c91ef0 {
    void* vtable;
    uint64_t unk08;
    char* name;
};

extern "C" void Setting_dtor(Setting_141c91ef0* self)
{
    char* name = self->name;
    self->vtable = &DAT_142c4a690;
    if (name != nullptr && *name == 'S') {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, name, false);
    }
}
}   // namespace f4m_141c91ef0

// @f4 0x141c91f40
// Setting::operator=   setting.cpp:181
namespace f4m_141c91f50 {
extern unsigned DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void MemoryManager_UpdateInitState(uint64_t* manager, unsigned* state);
void* MemoryManager_Allocate(uint64_t* manager, size_t size, unsigned alignment, bool aligned);
void SettingHandlerMap_SettingUpdated(const Setting& setting);
void op_delete_array(const char* buffer);

Setting& Setting_op_assign(Setting* setting, const char* apString)
{
    const char* key = setting->pKey;
    const size_t keySize = key ? strlen(key) + 1 : 0;
    if (apString)
    {
        char* existing = const_cast<char*>(setting->uValue.str);
        if (!existing || strcmp(apString, existing) != 0)
        {
            const size_t valueSize = strlen(apString) + 1;
            if (key[0] != 'S' || !existing || valueSize > strlen(existing) + 1)
            {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                char* storage = static_cast<char*>(MemoryManager_Allocate(&DAT_1438cc980, valueSize + keySize, 0, false));
                if (storage)
                {
                    char* value = storage + keySize;
                    char* destination = value;
                    const char* source = apString;
                    do
                    {
                        *destination = *source;
                        ++source;
                    } while (*destination++ != '\0');
                    setting->uValue.str = value;
                    SettingHandlerMap_SettingUpdated(*setting);
                    if (keySize)
                    {
                        strcpy_s(storage, keySize, setting->pKey);
                        storage[0] = 'S';
                        if (setting->pKey[0] == 'S')
                            op_delete_array(setting->pKey);
                        setting->pKey = storage;
                    }
                }
            }
            else
            {
                char byte;
                do
                {
                    byte = *apString++;
                    *existing++ = byte;
                } while (byte);
            }
        }
    }
    else
    {
        setting->uValue.str = 0;
    }
    return *setting;
}
}   // namespace f4m_141c91f50

// @f4 0x141c920d0
// Setting::DataSize   setting.cpp:93
namespace f4m_141c920e0 {
// A value described by a one-letter type code.
struct TypedValue {
    uint32_t Setting_DataSize() const;

    uint64_t unk00;
    const char* text;
    const char* typeCode;
};

// The number of bytes the value takes when stored: 1 for the byte-sized codes, 4 for the four-byte codes, the
// length with its terminator for strings, and 0 for anything else.
uint32_t TypedValue::Setting_DataSize() const
{
    uint32_t size = 0;
    if (typeCode) {
        switch (*typeCode) {
        case 'b':
        case 'c':
        case 'h':
            size = 1;
            break;
        case 'a':
        case 'f':
        case 'i':
        case 'r':
        case 'u':
            size = 4;
            break;
        case 'S':
        case 's':
            if (text) {
                size = static_cast<uint32_t>(strlen(text)) + 1;
            }
            break;
        }
    }
    return size;
}
}   // namespace f4m_141c920e0

// @f4 0x141c92240
// Setting::IsPrefSetting   setting.cpp:36
namespace f4m_141c92250 {
class Setting;

bool Setting_IsPrefSetting(const Setting*)
{
    return false;
}
}   // namespace f4m_141c92250

// @f4 0x141c92250
// SettingHandlerMap::`anonymous namespace'::QSettingEventHandlers   setting.cpp:45
namespace f4m_141c92260 {
struct ResourceCache
{
    void* entries;
    uint32_t entryCount;
    uint32_t pendingRead;
    uint32_t pendingWrite;
    uint32_t pendingCount;
    const uint32_t* defaultKey;
    void* resourceOwner;
    void* pendingEntries;

    void Initialize(const uint32_t* key)
    {
        pendingRead = 0;
        pendingWrite = 0;
        pendingCount = 0;
        defaultKey = key;
        pendingEntries = 0;
    }
};

extern ResourceCache mHandlers_f;
extern uint32_t DAT_145edb518;
extern const uint32_t DAT_14384d494;
void QSettingEventHandlers_2_destroy_mHandlers();
int atexit_f(void (*cleanup)());

ResourceCache* SettingHandlerMap_QSettingEventHandlers()
{
    if (!(DAT_145edb518 & 1))
    {
        DAT_145edb518 |= 1;
        mHandlers_f.Initialize(&DAT_14384d494);
        atexit_f(QSettingEventHandlers_2_destroy_mHandlers);
    }
    return &mHandlers_f;
}
}   // namespace f4m_141c92260

// @f4 0x141c922b0
// BSTScatterTableKernel<BSTScatterTableTraits<Setting const *,void (__cdecl*)(Setting const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapAlloca   bstscattertable.h:606
namespace f4m_141c922c0 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_141c922c0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141c922c0

// @f4 0x141c92380
// BSTHashMapBase<BSTHashMapTraits<Setting const *,void (__cdecl*)(Setting const &),BSTDefaultScatterTable<Setting const *,void (__cdecl*)(Setting const &)> > >::ConditionalRemoveAt<SettingHandlerMap::`a   bsthashmap.h:244
namespace f4m_141c92390 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_ConditionalRemoveAt(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        return BSTScatterTableKernel_ConditionalRemoveAt(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_ConditionalRemoveAt(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_141c92390

// @f4 0x141c923e0
// BSTScatterTableKernel<BSTScatterTableTraits<Setting const *,void (__cdecl*)(Setting const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapAlloca   bstscattertable.h:606
namespace f4m_141c923f0 {
struct RmEntry_141c923f0 {
    uint64_t key;
    uint64_t val;
    RmEntry_141c923f0* next;
};

struct MatchFunctor_141c923f0 {
    uint64_t target;
};

struct RmTable_141c923f0 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    RmEntry_141c923f0* sentinel;

    // Conditionally removes a 64-bit keyed entry from the scatter table if its value matches the functor target.
    // src: PC_PDB_2019 0x141c923f0
    bool ConditionalRemoveAt(RmEntry_141c923f0* entries, uint32_t hash, const uint64_t& key, MatchFunctor_141c923f0& matchFn);
};

bool RmTable_141c923f0::ConditionalRemoveAt(RmEntry_141c923f0* entries, uint32_t hash, const uint64_t& key, MatchFunctor_141c923f0& matchFn) {
    bool removed = false;
    if (entries) {
        RmEntry_141c923f0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint64_t k = key;
            RmEntry_141c923f0* prev = 0;
            do {
                if (cur->key == k) {
                    removed = (matchFn.target == cur->val);
                    if (removed) {
                        RmEntry_141c923f0* next = cur->next;
                        if (next == sentinel) {
                            if (prev) {
                                prev->next = sentinel;
                            }
                            cur->next = 0;
                        } else {
                            cur->next = 0;
                            memcpy_s(cur, sizeof(RmEntry_141c923f0), next, sizeof(RmEntry_141c923f0));
                            next->next = 0;
                        }
                        ++freeCount;
                    } else {
                        cur = sentinel;
                    }
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141c923f0

// @f4 0x141c924c0
// BSTScatterTableBase<BSTScatterTableTraits<Setting const *,void (__cdecl*)(Setting const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapAllocato   bstscattertable.h:1167
namespace f4m_141c924d0 {
struct Table141c924d0;
struct Value141c924d0;

struct Map141c924d0 {
    uint8_t unk00[0x20];
    Table141c924d0* table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, const char* key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(Map141c924d0* map, Table141c924d0* table, uint32_t hash, const char** key, Value141c924d0* value);

// Hashes the key and looks it up in the map's table.
bool BSTScatterTableBase_ConditionalRemoveAtImpl(Map141c924d0* map, const char** key, Value141c924d0* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->table, hash, key, value);
}
}   // namespace f4m_141c924d0

// @f4 0x141c92650
// BSTScatterTableKernel<BSTScatterTableTraits<Setting const *,void (__cdecl*)(Setting const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapAlloca   bstscattertable.h:438
namespace f4m_141c92660 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141c92660

// @f4 0x141c927c0
// BSTScatterTableBase<BSTScatterTableTraits<Setting const *,void (__cdecl*)(Setting const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapAllocato   bstscattertable.h:1058
namespace f4m_141c927d0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_141c927d0

// @f4 0x141c92f30
// BSTHashMapBase<BSTHashMapTraits<Setting const *,void (__cdecl*)(Setting const &),BSTDefaultScatterTable<Setting const *,void (__cdecl*)(Setting const &)> > >::Remove   bsthashmap.h:238
namespace f4m_141c92f40 {
struct UnkTable_141c92f40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141c92f40
{
    uint64_t unk00;
    UnkTable_141c92f40 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_2(UnkTable_141c92f40* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_141c92f40* owner, uint64_t* key)
{
    UnkTable_141c92f40* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_2(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141c92f40

// @f4 0x141c92f80
// BSTScatterTableKernel<BSTScatterTableTraits<Setting const *,void (__cdecl*)(Setting const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapAlloca   bstscattertable.h:691
namespace f4m_141c92f90 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_2(self, a, b, c, scratch);
}
}   // namespace f4m_141c92f90

// @f4 0x141c92fa0
// BSTScatterTableBase<BSTScatterTableTraits<Setting const *,void (__cdecl*)(Setting const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapAllocato   bstscattertable.h:1159
namespace f4m_141c92fb0 {
struct HashMap_141c92fb0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(HashMap_141c92fb0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_141c92fb0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_2(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141c92fb0

// @f4 0x142bfe340
// `SettingHandlerMap::`anonymous namespace'::QSettingEventHandlers'::`2'::`dynamic atexit destructor for 'mHandlers''
namespace f4m_142bfe350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145edb4f0;
void BSTScatterTableBase_dtor(void *object);

void QSettingEventHandlers_2_destroy_mHandlers_2() { BSTScatterTableBase_dtor(&DAT_145edb4f0); }
}   // namespace f4m_142bfe350
