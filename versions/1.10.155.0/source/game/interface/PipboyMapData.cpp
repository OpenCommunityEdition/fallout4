#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <atomic>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>
#include "Setting.h"
#include <vector>
#include <functional>
#include <xmmintrin.h>
#include <xutility>

// @f4 0x140c233e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c233f0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c233f0

// @f4 0x140c23430
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c23440 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c23440

// @f4 0x140c23630
// PipboyMapData::GetPlayerMarker   pipboymapdata.cpp:132
namespace f4m_140c23640 {
// Reasoned: one of two objects by index (0: 0x200, 1: 0x1f8), else NULL.
struct FUN_140c23640_Object
{
    void* PipboyMapData_GetPlayerMarker(int32_t index) const;

    uint8_t unk000[0x1f8];
    void*   second; // 0x1f8
    void*   first;  // 0x200
};

void* FUN_140c23640_Object::PipboyMapData_GetPlayerMarker(int32_t index) const
{
    void* result = NULL;
    switch (index)
    {
    case 0: result = first; break;
    case 1: result = second; break;
    }
    return result;
}
}   // namespace f4m_140c23640

// @f4 0x140c23660
// PipboyMapData::GetCustomMarker   pipboymapdata.cpp:156
namespace f4m_140c23670 {
struct Object;

struct Object
{
	char pad00[0x208];
	unsigned __int64 u208;
	unsigned __int64 u210;
};



unsigned __int64 PipboyMapData_GetCustomMarker(Object* apThis, unsigned int auiArg1)
{
	unsigned __int64 uResult = 0;
	switch (auiArg1)
	{
	case 0:
		uResult = apThis->u210;
		break;
	case 1:
		uResult = apThis->u208;
		break;
	}
	return uResult;
}
}   // namespace f4m_140c23670

// @f4 0x140c23690
// PipboyMapData::GetPowerArmorMarker   pipboymapdata.cpp:180
namespace f4m_140c236a0 {
// Reasoned: one of two objects by index (0: 0x220, 1: 0x218), else NULL.
struct FUN_140c236a0_Object
{
    void* PipboyMapData_GetPowerArmorMarker(int32_t index) const;

    uint8_t unk000[0x218];
    void*   second; // 0x218
    void*   first;  // 0x220
};

void* FUN_140c236a0_Object::PipboyMapData_GetPowerArmorMarker(int32_t index) const
{
    void* result = NULL;
    switch (index)
    {
    case 0: result = first; break;
    case 1: result = second; break;
    }
    return result;
}
}   // namespace f4m_140c236a0

// @f4 0x140c236c0
// PipboyMapData::GetTravelLocationRefr   pipboymapdata.cpp:204
namespace f4m_140c236d0 {
struct HashEntry {
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct IdMap {
    uint8_t unk00[1];
};

struct Result {
    uint32_t value;
};

struct TableOwner {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint32_t unk128;
    uint32_t capacity;
    uint64_t unk130;
    HashEntry* sentinel;
    uint64_t unk140;
    HashEntry* entries;

    Result* PipboyMapData_GetTravelLocationRefr(Result* out, uint32_t key);
};

extern uint32_t BSUntypedPointerHandle_hNull;
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

Result* TableOwner::PipboyMapData_GetTravelLocationRefr(Result* out, uint32_t key)
{
    out->value = BSUntypedPointerHandle_hNull;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    HashEntry* found = 0;
    if (entries) {
        HashEntry* e = entries + ((uint64_t)(capacity - 1) & hash);
        if (e && e->next) {
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    HashEntry* t = 0;
    if (found)
        t = found;
    {
        bool ok = t != 0;
        if (ok)
            out->value = t->value;
    }
    return out;
}
}   // namespace f4m_140c236d0

// @f4 0x140c23770
// PipboyMapData::GetCurrWorldspaceName   pipboymapdata.cpp:385
namespace f4m_140c23780 {
// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int seed) throw();
}

// src: PC_PDB_2019 (BSFixedStringCS, reduced)
class BSFixedStringCS
{
public:
    BSFixedStringCS(const BSFixedStringCS& other) throw();
    BSFixedStringCS(BSFixedStringCS&& other) throw();
    ~BSFixedStringCS() throw();

    const char* QString() const throw();

    bool operator==(const BSFixedStringCS& other) const { return data == other.data; }
    bool operator!=(const BSFixedStringCS& other) const { return data != other.data; }

    const char* data;
};

// The name of the map object's current-cell member.
extern BSFixedStringCS PipboyMapData_CurrWorldspaceNameKeySC;

// src: PC_PDB_2019 (BSTScatterTableEntry<K, V>)
template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 (BSTHashMap<K, V, BSTDefaultScatterTable>, reduced)
template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    const Entry* Find(unsigned int hash, const K& key) const
    {
        const Entry* pResult = 0;
        if (pEntries)
        {
            const Entry* p = &pEntries[hash & (uiSize - 1)];
            if (p && p->pNext)
            {
                do
                {
                    if (p->key == key)
                    {
                        pResult = p;
                        break;
                    }
                    p = p->pNext;
                } while (p && p != pSentinel);
            }
        }
        return pResult;
    }

    bool GetAt(unsigned int hash, const K& key, V& value) const
    {
        const Entry* p = Find(hash, key);
        if (p)
        {
            value = p->value;
            return true;
        }
        return false;
    }

    uint64_t pad00;           // 00
    uint32_t pad08;           // 08
    uint32_t uiSize;          // 0c
    uint32_t uiFree;          // 10
    uint32_t uiLastFree;      // 14
    Entry* pSentinel;         // 18
    uint64_t pad20;           // 20
    Entry* pEntries;          // 28
};

// src: RTTI (PipboyValue, reduced)
class PipboyValue
{
public:
    virtual ~PipboyValue();

    uint32_t uiId;            // 08
    PipboyValue* pParent;     // 10
};

// src: RTTI (PipboyPrimitiveValue<T>)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    __forceinline T GetValue() const { return Value; }

    T Value;                  // 18
};

// src: RTTI (PipboyObject, reduced)
class PipboyObject : public PipboyValue
{
public:
    template <class T>
    T GetMemberValue(const BSFixedStringCS& aName) const
    {
        PipboyValue* pValue = 0;
        Members.GetAt(aName, pValue);
        T result(static_cast<PipboyPrimitiveValue<T>*>(pValue)->GetValue());
        return result;
    }

    BSTHashMap<BSFixedStringCS, PipboyValue*> Members;   // 18
};

// src: PC_PDB_2019 (PipboyMapData, reduced)
class PipboyMapData
{
public:
    const char* GetCurrWorldspaceName() const;

    char pad00[0xe8];
    PipboyObject& rMapObject;   // e8
};

// src: PC_PDB_2019 0x140c23780
const char* PipboyMapData::GetCurrWorldspaceName() const
{
    const PipboyObject& rObject = rMapObject;
    PipboyValue* pValue = 0;
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, (unsigned __int64)PipboyMapData_CurrWorldspaceNameKeySC.data, 0);
    rObject.Members.GetAt(uiHash, PipboyMapData_CurrWorldspaceNameKeySC, pValue);
    BSFixedStringCS sName(static_cast<PipboyPrimitiveValue<BSFixedStringCS>*>(pValue)->Value);
    const char* pName = BSFixedStringCS(static_cast<BSFixedStringCS&&>(sName)).QString();
    return pName;
}
}   // namespace f4m_140c23780

// @f4 0x140c23840
// PipboyMapData::GetCurrCellName   pipboymapdata.cpp:390
namespace f4m_140c23850 {
// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int seed) throw();
}

// src: PC_PDB_2019 (BSFixedStringCS, reduced)
class BSFixedStringCS
{
public:
    BSFixedStringCS(const BSFixedStringCS& other) throw();
    BSFixedStringCS(BSFixedStringCS&& other) throw();
    ~BSFixedStringCS() throw();

    const char* QString() const throw();

    bool operator==(const BSFixedStringCS& other) const { return data == other.data; }
    bool operator!=(const BSFixedStringCS& other) const { return data != other.data; }

    const char* data;
};

// The name of the map object's current-cell member.
extern BSFixedStringCS PipboyMapData_CurrCellNameKeySC;

// src: PC_PDB_2019 (BSTScatterTableEntry<K, V>)
template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 (BSTHashMap<K, V, BSTDefaultScatterTable>, reduced)
template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    const Entry* Find(unsigned int hash, const K& key) const
    {
        const Entry* pResult = 0;
        if (pEntries)
        {
            const Entry* p = &pEntries[hash & (uiSize - 1)];
            if (p && p->pNext)
            {
                do
                {
                    if (p->key == key)
                    {
                        pResult = p;
                        break;
                    }
                    p = p->pNext;
                } while (p && p != pSentinel);
            }
        }
        return pResult;
    }

    bool GetAt(unsigned int hash, const K& key, V& value) const
    {
        const Entry* p = Find(hash, key);
        if (p)
        {
            value = p->value;
            return true;
        }
        return false;
    }

    uint64_t pad00;           // 00
    uint32_t pad08;           // 08
    uint32_t uiSize;          // 0c
    uint32_t uiFree;          // 10
    uint32_t uiLastFree;      // 14
    Entry* pSentinel;         // 18
    uint64_t pad20;           // 20
    Entry* pEntries;          // 28
};

// src: RTTI (PipboyValue, reduced)
class PipboyValue
{
public:
    virtual ~PipboyValue();

    uint32_t uiId;            // 08
    PipboyValue* pParent;     // 10
};

// src: RTTI (PipboyPrimitiveValue<T>)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    __forceinline T GetValue() const { return Value; }

    T Value;                  // 18
};

// src: RTTI (PipboyObject, reduced)
class PipboyObject : public PipboyValue
{
public:
    template <class T>
    T GetMemberValue(const BSFixedStringCS& aName) const
    {
        PipboyValue* pValue = 0;
        Members.GetAt(aName, pValue);
        T result(static_cast<PipboyPrimitiveValue<T>*>(pValue)->GetValue());
        return result;
    }

    BSTHashMap<BSFixedStringCS, PipboyValue*> Members;   // 18
};

// src: PC_PDB_2019 (PipboyMapData, reduced)
class PipboyMapData
{
public:
    const char* GetCurrCellName() const;

    char pad00[0xe8];
    PipboyObject& rMapObject;   // e8
};

// src: PC_PDB_2019 0x140c23850
const char* PipboyMapData::GetCurrCellName() const
{
    const PipboyObject& rObject = rMapObject;
    PipboyValue* pValue = 0;
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, (unsigned __int64)PipboyMapData_CurrCellNameKeySC.data, 0);
    rObject.Members.GetAt(uiHash, PipboyMapData_CurrCellNameKeySC, pValue);
    BSFixedStringCS sName(static_cast<PipboyPrimitiveValue<BSFixedStringCS>*>(pValue)->Value);
    const char* pName = BSFixedStringCS(static_cast<BSFixedStringCS&&>(sName)).QString();
    return pName;
}
}   // namespace f4m_140c23850

// @f4 0x140c23910
// PipboyMapData::GetWorldMapTextureName   pipboymapdata.cpp:395
namespace f4m_140c23920 {
// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int seed) throw();
}

// src: PC_PDB_2019 (BSFixedStringCS, reduced)
class BSFixedStringCS
{
public:
    BSFixedStringCS(const BSFixedStringCS& other) throw();
    BSFixedStringCS(BSFixedStringCS&& other) throw();
    ~BSFixedStringCS() throw();

    const char* QString() const throw();

    bool operator==(const BSFixedStringCS& other) const { return data == other.data; }
    bool operator!=(const BSFixedStringCS& other) const { return data != other.data; }

    const char* data;
};

// The name of the map object's current-cell member.
extern BSFixedStringCS PipboyMapData_WorldMapTextureKeySC;

// src: PC_PDB_2019 (BSTScatterTableEntry<K, V>)
template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 (BSTHashMap<K, V, BSTDefaultScatterTable>, reduced)
template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    const Entry* Find(unsigned int hash, const K& key) const
    {
        const Entry* pResult = 0;
        if (pEntries)
        {
            const Entry* p = &pEntries[hash & (uiSize - 1)];
            if (p && p->pNext)
            {
                do
                {
                    if (p->key == key)
                    {
                        pResult = p;
                        break;
                    }
                    p = p->pNext;
                } while (p && p != pSentinel);
            }
        }
        return pResult;
    }

    bool GetAt(unsigned int hash, const K& key, V& value) const
    {
        const Entry* p = Find(hash, key);
        if (p)
        {
            value = p->value;
            return true;
        }
        return false;
    }

    uint64_t pad00;           // 00
    uint32_t pad08;           // 08
    uint32_t uiSize;          // 0c
    uint32_t uiFree;          // 10
    uint32_t uiLastFree;      // 14
    Entry* pSentinel;         // 18
    uint64_t pad20;           // 20
    Entry* pEntries;          // 28
};

// src: RTTI (PipboyValue, reduced)
class PipboyValue
{
public:
    virtual ~PipboyValue();

    uint32_t uiId;            // 08
    PipboyValue* pParent;     // 10
};

// src: RTTI (PipboyPrimitiveValue<T>)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    __forceinline T GetValue() const { return Value; }

    T Value;                  // 18
};

// src: RTTI (PipboyObject, reduced)
class PipboyObject : public PipboyValue
{
public:
    template <class T>
    T GetMemberValue(const BSFixedStringCS& aName) const
    {
        PipboyValue* pValue = 0;
        Members.GetAt(aName, pValue);
        T result(static_cast<PipboyPrimitiveValue<T>*>(pValue)->GetValue());
        return result;
    }

    BSTHashMap<BSFixedStringCS, PipboyValue*> Members;   // 18
};

// src: PC_PDB_2019 (PipboyMapData, reduced)
class PipboyMapData
{
public:
    const char* GetWorldMapTextureName() const;

    char pad00[0xe8];
    PipboyObject& rMapObject;   // e8
};

// src: PC_PDB_2019 0x140c23920
const char* PipboyMapData::GetWorldMapTextureName() const
{
    const PipboyObject& rObject = rMapObject;
    PipboyValue* pValue = 0;
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, (unsigned __int64)PipboyMapData_WorldMapTextureKeySC.data, 0);
    rObject.Members.GetAt(uiHash, PipboyMapData_WorldMapTextureKeySC, pValue);
    BSFixedStringCS sName(static_cast<PipboyPrimitiveValue<BSFixedStringCS>*>(pValue)->Value);
    const char* pName = BSFixedStringCS(static_cast<BSFixedStringCS&&>(sName)).QString();
    return pName;
}
}   // namespace f4m_140c23920

// @f4 0x140c23fe0
// PipboyMapData::DoClearData   pipboymapdata.cpp:214
namespace f4m_140c23ff0 {
// Empties the map data: clears its four hash tables and two arrays, calls the shared reset and zeroes the
// remaining pointers.

// A hash table whose slots chain through "next"; a slot with no next link is empty.
template <class Entry>
struct HashTable
{
    uint32_t unk00;      // 00
    uint32_t capacity;   // 04
    uint32_t freeCount;  // 08
    uint32_t goodCount;  // 0C
    Entry* sentinel;     // 10
    uint64_t unk18;      // 18
    Entry* entries;      // 20
};

struct MarkerEntry;
struct SmallEntry;

void BSTScatterTableKernel_NoOpFunctor(MarkerEntry* entry, uint64_t* value);
void BSTScatterTableKernel_NoOpFunctor_2(SmallEntry* entry, uint32_t* value);
void BSTScatterTableKernel_NoOpFunctor_3(uint32_t* key, uint64_t* value);

// A table entry keyed by a 32-bit value.
struct MarkerEntry
{
    void Destroy() { BSTScatterTableKernel_NoOpFunctor(this, &value); }

    uint32_t key;        // 00
    uint64_t value;      // 08
    MarkerEntry* next;   // 10
};

// A table entry with a small value.
struct SmallEntry
{
    void Destroy() { BSTScatterTableKernel_NoOpFunctor_2(this, &value); }

    uint32_t key;        // 00
    uint32_t value;      // 04
    SmallEntry* next;    // 08
};

// A table entry whose key is passed by copy when it is destroyed.
struct KeyedEntry
{
    void Destroy()
    {
        uint32_t keyCopy = key;
        BSTScatterTableKernel_NoOpFunctor_3(&keyCopy, &value);
    }

    uint32_t key;        // 00
    uint64_t value;      // 08
    KeyedEntry* next;    // 10
};

void PipboyObject_Clear(void* owner);
void MapMarker_DeletePlayerMarker();

// An array of records.
struct RecordArray
{
    BSTArrayHeapAllocator allocator; // 00
    BSTArrayBase base;               // 10

    // Frees the records.
    void Clear()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }
};

struct MapData
{
    uint8_t unk000[0xE8];                // 000
    void* unkE8;                         // 0E8
    uint64_t unkF0;                      // 0F0
    HashTable<MarkerEntry> markers;      // 0F8
    uint64_t unk120;                     // 120
    HashTable<SmallEntry> unk128;        // 128
    RecordArray unk150;                  // 150
    RecordArray unk168;                  // 168
    uint64_t unk180;                     // 180
    HashTable<KeyedEntry> unk188;        // 188
    uint64_t unk1B0;                     // 1B0
    HashTable<KeyedEntry> unk1B8;        // 1B8
    uint8_t unk1E0[0x1F8 - 0x1E0];       // 1E0
    void* unk1F8[8];                     // 1F8
};

void PipboyMapData_DoClearData(MapData* data)
{
    PipboyObject_Clear(data->unkE8);
    {
        HashTable<MarkerEntry>* table = &data->markers;
        if (table->entries) {
            MarkerEntry* entry = table->entries;
            uint32_t count = table->capacity;
            while (count) {
                --count;
                if (entry->next) {
                    entry->Destroy();
                    entry->next = 0;
                }
                ++entry;
            }
        } else {
            table->capacity = 0;
        }
        table->freeCount = table->capacity;
        table->goodCount = table->capacity;
    }
    {
        HashTable<SmallEntry>* table = &data->unk128;
        if (table->entries) {
            SmallEntry* entry = table->entries;
            uint32_t count = table->capacity;
            while (count) {
                --count;
                if (entry->next) {
                    entry->Destroy();
                    entry->next = 0;
                }
                ++entry;
            }
        } else {
            table->capacity = 0;
        }
        table->freeCount = table->capacity;
        table->goodCount = table->capacity;
    }
    data->unk150.Clear();
    data->unk168.Clear();
    {
        HashTable<KeyedEntry>* table = &data->unk188;
        if (table->entries) {
            KeyedEntry* entry = table->entries;
            uint32_t count = table->capacity;
            while (count) {
                --count;
                if (entry->next) {
                    entry->Destroy();
                    entry->next = 0;
                }
                ++entry;
            }
        } else {
            table->capacity = 0;
        }
        table->freeCount = table->capacity;
        table->goodCount = table->capacity;
    }
    {
        HashTable<KeyedEntry>* table = &data->unk1B8;
        if (table->entries) {
            KeyedEntry* entry = table->entries;
            uint32_t count = table->capacity;
            while (count) {
                --count;
                if (entry->next) {
                    entry->Destroy();
                    entry->next = 0;
                }
                ++entry;
            }
        } else {
            table->capacity = 0;
        }
        table->freeCount = table->capacity;
        table->goodCount = table->capacity;
    }
    MapMarker_DeletePlayerMarker();
    for (int i = 0; i < 8; ++i)
        data->unk1F8[i] = 0;
}
}   // namespace f4m_140c23ff0

// @f4 0x140c241f0
// PipboyMapData::DoClearSink   pipboymapdata.cpp:239
namespace f4m_140c24200 {
template <class E> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};
template <class E> class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<E>* pSink) throw();
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();
    long uiRefCount;
    void DecRefCount() throw() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char pad30[0x60 - 0x30];
    BSTEventSource<ActorValueEvents::ActorValueChangedEvent> actorValueEvents;
};
template <class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) throw() {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                _InterlockedIncrement(&apObject->uiRefCount);
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const_iterator(const T* entry) throw() : entry(entry) {}
        const T& operator*() const throw() { return *entry; }
        const_iterator& operator++() throw() { ++entry; return *this; }
        bool operator!=(const const_iterator& other) const throw() { return entry != other.entry; }
        const T* entry;
    };
    const_iterator begin() const throw() { return size == 0 ? 0 : static_cast<const T*>(this->data); }
    const_iterator end() const throw() { return size == 0 ? 0 : static_cast<const T*>(this->data) + size; }
};

struct HandleEntry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
{
    const unsigned iBits = aHandle.value;
    if (iBits) {
        const unsigned iIndex = iBits & 0x1fffff;
        const unsigned iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}
namespace Workshop {
const BSTArray<ObjectRefHandle>& QAllWorkshopsArray() throw();
}

struct TravelMarkerStateChange { struct Event; };
struct PlayerUpdateEvent {
    static void UnregisterSink(BSTEventSink<PlayerUpdateEvent>* apSink) throw();
};
struct BGSActorCellEvent;
struct TESQuestEvent { struct Event; };
struct PlayerCharacterQuestEvent { struct Event; };
struct CustomMarkerUpdate { struct Event; };
struct LocationMarkerArrayUpdate { struct Event; };
struct LocalMapCameraUpdate { struct Event; };
struct TESLocationClearedEvent;

extern void TravelMarkerStateChange_UnregisterSink(BSTEventSink<TravelMarkerStateChange::Event>* apSink) throw();
extern void TESQuestEvent_UnregisterSink(BSTEventSink<TESQuestEvent::Event>* apSink) throw();
extern void PlayerCharacterQuestEvent_UnregisterSink(BSTEventSink<PlayerCharacterQuestEvent::Event>* apSink) throw();
extern void CustomMarkerUpdate_UnregisterSink(BSTEventSink<CustomMarkerUpdate::Event>* apSink) throw();
extern void LocationMarkerArrayUpdate_UnregisterSink(BSTEventSink<LocationMarkerArrayUpdate::Event>* apSink) throw();
extern void LocalMapCameraUpdate_UnregisterSink(BSTEventSink<LocalMapCameraUpdate::Event>* apSink) throw();
extern void TESObjectREFR_Events_UnregisterForLocationCleared(BSTEventSink<TESLocationClearedEvent>* apSink) throw();

struct PlayerUpdateSourceHolder {
    char pad[0x10];
    BSTEventSource<PlayerUpdateEvent> source;
};
struct ActorCellSourceHolder {
    char pad[0x4c8];
    BSTEventSource<BGSActorCellEvent> source;
};
extern PlayerUpdateSourceHolder* DAT_145a697b0;
inline void PlayerUpdateEvent::UnregisterSink(BSTEventSink<PlayerUpdateEvent>* apSink) throw()
{
    if (DAT_145a697b0)
        DAT_145a697b0->source.UnregisterSink(apSink);
}
extern ActorCellSourceHolder* pPlayer;

class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();
    virtual void DoClearSink();
    char pad[0x98 - 8];
};

class PipboyMapData : public PipboyDataGroup,
                      public BSTEventSink<TravelMarkerStateChange::Event>,
                      public BSTEventSink<PlayerUpdateEvent>,
                      public BSTEventSink<BGSActorCellEvent>,
                      public BSTEventSink<TESQuestEvent::Event>,
                      public BSTEventSink<PlayerCharacterQuestEvent::Event>,
                      public BSTEventSink<CustomMarkerUpdate::Event>,
                      public BSTEventSink<LocationMarkerArrayUpdate::Event>,
                      public BSTEventSink<LocalMapCameraUpdate::Event>,
                      public BSTEventSink<TESLocationClearedEvent>,
                      public BSTEventSink<ActorValueEvents::ActorValueChangedEvent> {
public:
    virtual void DoClearSink();
};

// src: PC_PDB_2019 0x140c24200
void PipboyMapData::DoClearSink()
{
    TravelMarkerStateChange_UnregisterSink(this);
    PlayerUpdateEvent::UnregisterSink(this);
    if (pPlayer)
        pPlayer->source.UnregisterSink(this);
    TESQuestEvent_UnregisterSink(this);
    PlayerCharacterQuestEvent_UnregisterSink(this);
    CustomMarkerUpdate_UnregisterSink(this);
    LocationMarkerArrayUpdate_UnregisterSink(this);
    LocalMapCameraUpdate_UnregisterSink(this);
    TESObjectREFR_Events_UnregisterForLocationCleared(this);
    const BSTArray<ObjectRefHandle>& workshops = Workshop::QAllWorkshopsArray();
    for (BSTArray<ObjectRefHandle>::const_iterator it = workshops.begin(), last = workshops.end(); it != last; ++it) {
        NiPointer<TESObjectREFR> spworkshop;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(*it, spworkshop);
        if (spworkshop)
            spworkshop->actorValueEvents.UnregisterSink(this);
    }
}
}   // namespace f4m_140c24200

// @f4 0x140c24720
// PipboyMapData::ProcessEvent   pipboymapdata.cpp:994
namespace f4m_140c24730 {
uint8_t PlayerCamera_QCameraEquals(char*, uint32_t);
void PipboyMapData_UpdatePlayerMarkerPosition(char*);
void PipboyMapData_UpdatePlayerMarkerRotation(char*);
void PipboyMapData_UpdateQuestAndDoorMarkers(char*);
void PipboyMapData_UpdateCurrLocationNames(char*);
extern char* DAT_1458ceb28;
extern char* DAT_1458d0898;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyMapData_ProcessEvent(char* arg0)
{
    char* value1 = DAT_1458d0898;
    uint32_t value2 = *reinterpret_cast<uint32_t*>((value1 + 0x1E0));
    if (value2 <= 0) {
        char* value3 = DAT_1458ceb28;
        uint8_t result4 = PlayerCamera_QCameraEquals(value3, 1);
        if (result4 == 0) {
            PipboyMapData_UpdatePlayerMarkerPosition((arg0 - 0xA0));
            PipboyMapData_UpdatePlayerMarkerRotation((arg0 - 0xA0));
            PipboyMapData_UpdateQuestAndDoorMarkers((arg0 - 0xA0));
            PipboyMapData_UpdateCurrLocationNames((arg0 - 0xA0));
        }
    }
    return 0;
}
}   // namespace f4m_140c24730

// @f4 0x140c24790
// PipboyMapData::ProcessEvent   pipboymapdata.cpp:1012
namespace f4m_140c247a0 {
extern "C" void* PipboyObject_GetMember(void* self, void* name);
extern "C" void* PipboyObject_GetMember_2(void* self, void* name);
extern "C" void PipboyMapData_PopulateDoors(void* self, void* arg);
extern "C" void* PipboyMapData_LocalMarkerKeySC;
extern "C" void* PipboyMapData_DoorMarkersKeySC;

extern "C" int32_t PipboyMapData_ProcessEvent_2(void* self, void* arg)
{
    if (*reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(arg) + 8) == 0) {
        void* a = PipboyObject_GetMember(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x40), &PipboyMapData_LocalMarkerKeySC);
        void* b = PipboyObject_GetMember_2(a, &PipboyMapData_DoorMarkersKeySC);
        PipboyMapData_PopulateDoors(reinterpret_cast<uint8_t*>(self) - 0xA8, b);
    }
    return 0;
}
}   // namespace f4m_140c247a0

// @f4 0x140c247e0
// PipboyMapData::ProcessEvent   pipboymapdata.cpp:1024
namespace f4m_140c247f0 {
void PipboyMapData_UpdateQuestAndDoorMarkers(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyMapData_ProcessEvent_3(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    if (value1 != 0) {
        if (value1 == 3) {
            PipboyMapData_UpdateQuestAndDoorMarkers((arg0 - 0xB0));
        }
        return 0;
    }
    PipboyMapData_UpdateQuestAndDoorMarkers((arg0 - 0xB0));
    return 0;
}
}   // namespace f4m_140c247f0

// @f4 0x140c24810
// PipboyMapData::ProcessEvent   pipboymapdata.cpp:1037
namespace f4m_140c24820 {
void PipboyMapData_UpdateQuestAndDoorMarkers(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyMapData_ProcessEvent_4(char* arg0)
{
    PipboyMapData_UpdateQuestAndDoorMarkers((arg0 - 0xB8));
    return 0;
}
}   // namespace f4m_140c24820

// @f4 0x140c24830
// PipboyMapData::ProcessEvent   pipboymapdata.cpp:1046
namespace f4m_140c24840 {
void PipboyMapData_UpdateCustomMarker(char*);
void PipboyMapData_UpdatePowerArmorMarker(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyMapData_ProcessEvent_5(char* arg0)
{
    PipboyMapData_UpdateCustomMarker((arg0 - 0xC0));
    PipboyMapData_UpdatePowerArmorMarker((arg0 - 0xC0));
    return 0;
}
}   // namespace f4m_140c24840

// @f4 0x140c24860
// PipboyMapData::ProcessEvent   pipboymapdata.cpp:1057
namespace f4m_140c24870 {
struct PipboyMapData;
struct PipboyObject;
struct PipboyArray;
struct FixedText;
struct ObjectWithValue28;

namespace LocationMarkerArrayUpdate {
    struct Event {
        uint8_t clear;
    };
}

template <class Event>
class BSTEventSource;

enum BSEventNotifyControl {
    kContinue = 0
};

struct Entry {
    uint32_t handle;
    uint8_t pad4[0x4];
    PipboyObject* marker;
    Entry* next;
};

extern uint64_t PipboyMapData_WorldMarkerKeySC;
extern FixedText PipboyMapData_TravelLocationMarkersKeySC;

void BSTScatterTableKernel_NoOpFunctor(const uint32_t&, PipboyObject* const&);
PipboyObject* PipboyObject_GetMember(PipboyObject*, const uint64_t&);
ObjectWithValue28* PipboyObject_GetMember_2(PipboyObject*, FixedText*);
void PipboyMapData_PopulateTravelLocations(PipboyMapData*, PipboyArray*);
void PipboyMapData_UpdateWorldMapExtents(PipboyMapData*);

struct Object {
    uint8_t pad0[0x20];
    PipboyObject* rMapObject;
    uint8_t pad28[0xc];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    uint8_t pad40[0x10];
    Entry* entries;

    BSEventNotifyControl PipboyMapData_ProcessEvent_6(
        const LocationMarkerArrayUpdate::Event& arEvent,
        BSTEventSource<LocationMarkerArrayUpdate::Event>*);
};

BSEventNotifyControl Object::PipboyMapData_ProcessEvent_6(
    const LocationMarkerArrayUpdate::Event& arEvent,
    BSTEventSource<LocationMarkerArrayUpdate::Event>*)
{
    if (arEvent.clear != 0) {
        Entry* cursor = entries;
        if (cursor != 0) {
            uint32_t count = capacity;
            if (count == 0)
                goto done;
            do {
                --count;
                if (cursor->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor(cursor->handle, cursor->marker);
                    cursor->next = 0;
                }
                ++cursor;
            } while (count != 0);
            goto done;
        }
        capacity = 0;

    done:
        uint32_t value = capacity;
        freeCount = value;
        freeIndex = value;
    }

    uint32_t size = capacity - freeCount;
    if (size == 0) {
        PipboyMapData_PopulateTravelLocations(
            reinterpret_cast<PipboyMapData*>(reinterpret_cast<uint8_t*>(this) - 0xc8),
            reinterpret_cast<PipboyArray*>(
                PipboyObject_GetMember_2(PipboyObject_GetMember(rMapObject, PipboyMapData_WorldMarkerKeySC), &PipboyMapData_TravelLocationMarkersKeySC)));
    }

    PipboyMapData_UpdateWorldMapExtents(reinterpret_cast<PipboyMapData*>(reinterpret_cast<uint8_t*>(this) - 0xc8));
    return kContinue;
}
}   // namespace f4m_140c24870

// @f4 0x140c24920
// PipboyMapData::ProcessEvent   pipboymapdata.cpp:1073
namespace f4m_140c24930 {
void PipboyMapData_UpdateLocalMapExtents(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyMapData_ProcessEvent_7(char* arg0)
{
    PipboyMapData_UpdateLocalMapExtents((arg0 - 0xD0));
    return 0;
}
}   // namespace f4m_140c24930

// @f4 0x140c24940
// PipboyMapData::ProcessEvent   pipboymapdata.cpp:1079
namespace f4m_140c24950 {
class BGSKeyword;
class TBO_InstanceData;
class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};
class BGSLocation {
    char formData[0x38];
public:
    BGSKeywordForm keywords;
};
class BGSDefaultObjectManager {
    char precedingObjects[0x818];
public:
    BGSKeyword* clearableLocationKeyword;
};
template<class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};
struct TESLocationClearedEvent { const BGSLocation* pLoc; };
template<class T> class BSTEventSource;
enum BSEventNotifyControl { kContinue, kStop };
template<class T> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T&, BSTEventSource<T>*) = 0;
};

class PipboyObject;
class MapMarkerData;
struct TravelMarkerTable {
    struct Entry {
        const MapMarkerData* marker;
        PipboyObject* object;
        Entry* next;
    };
    char allocator[12];
    unsigned capacity;
    char bookkeeping[24];
    Entry* entries;

    struct Iterator {
        Entry* current;
        Entry* limit;
        // Q14: Both iterator paths use the same empty-slot predicate.
        bool OnEmptySlot() const { return current < limit && !current->next; }
        Iterator(const TravelMarkerTable& table, bool atEnd) : current(0), limit(0) {
            if (table.entries) {
                limit = table.entries + table.capacity;
                if (atEnd) {
                    current = limit;
                } else {
                    current = table.entries;
                    while (OnEmptySlot())
                        ++current;
                }
            }
        }
        void operator++() {
            do {
                ++current;
            } while (OnEmptySlot());
        }
    };
};

class PipboyDataGroup {
protected:
    virtual ~PipboyDataGroup();
    char data[0x90];
};
class PipboyMapEventSinks : public PipboyDataGroup {
    char otherSinks[0x40];
};
class PipboyMapData : public PipboyMapEventSinks, public BSTEventSink<TESLocationClearedEvent> {
    void* actorValueSink;
    PipboyObject& rMapObject;
    TravelMarkerTable TravelLocationsMarkers;
protected:
    virtual BSEventNotifyControl ProcessEvent(const TESLocationClearedEvent&, BSTEventSource<TESLocationClearedEvent>*);
};

void PipboyDataGroup_LockDataGroup(PipboyDataGroup*); // Locks the data group.
void PipboyDataGroup_UnlockDataGroup(PipboyDataGroup*); // Unlocks the data group.
namespace BSContainer {
    enum ForEachResult { kStopIteration, kContinueIteration };
}
struct UpdateClearedMarker {
    PipboyMapData* map;
    const TESLocationClearedEvent& event;
    BSContainer::ForEachResult lambda_9253dbdd_op_call(const MapMarkerData*, PipboyObject*) const;
};

// src: PC_PDB_2019 0x140c24950
BSEventNotifyControl PipboyMapData::ProcessEvent(const TESLocationClearedEvent& arEvt, BSTEventSource<TESLocationClearedEvent>*)
{
    const BGSKeyword* keyword = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().clearableLocationKeyword;
    if (keyword && arEvt.pLoc->keywords.HasKeyword(keyword, 0)) {
        PipboyDataGroup_LockDataGroup(this);
        UpdateClearedMarker visit = { this, arEvt };
        TravelMarkerTable::Iterator iter(TravelLocationsMarkers, false);
        TravelMarkerTable::Iterator end(TravelLocationsMarkers, true);
        BSContainer::ForEachResult result = BSContainer::kContinueIteration;
        while (iter.current != end.current && result == BSContainer::kContinueIteration) {
            result = visit.lambda_9253dbdd_op_call(iter.current->marker, iter.current->object);
            ++iter;
        }
        PipboyDataGroup_UnlockDataGroup(this);
    }
    return kContinue;
}
}   // namespace f4m_140c24950

// @f4 0x140c252c0
// PipboyMapData::AddDoorFunctor::operator()   pipboymapdata.cpp:1245
namespace f4m_140c252d0 {
void TESObjectCELL_BuildLocalMapDoorList(void*, void*);

int PipboyMapData_AddDoorFunctor_op_call(void* apArg1, void* apArg2)
{
    TESObjectCELL_BuildLocalMapDoorList(apArg2, *(void**)apArg1);
    return 1;
}
}   // namespace f4m_140c252d0

// @f4 0x140c252f0
// PipboyMapData::UpdateQuestTargetFunctor::UpdateQuestTargetFunctor   pipboymapdata.cpp:1270
namespace f4m_140c25300 {
class TESObjectREFR;
class PipboyObject;
class PipboyArray;
class BGSInstancedQuestObjective;
class PipboyThrottleManager;
struct BSTDefaultScatterTable;
struct BSTScatterTableDefaultHashPolicy;
template <int A, int B> class BSUntypedPointerHandle;
template <class T, class H> class BSPointerHandle;
template <class K, class V, class S> class BSTHashMap;
template <class K, class P> class BSTSet;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace MapMarker
{
    enum MARKER_SCOPE
    {
    };
}

// The per-value change test vtables.
extern "C" char DAT_142d2bac8[];
extern "C" char DAT_142d2bb08[];
extern "C" char DAT_142d2bb48[];

struct FuncImplBase
{
    virtual void Copy() = 0;
    virtual void Move() = 0;
    virtual void DoCall() = 0;
    virtual void TargetType() = 0;
    virtual void DeleteThis(bool bDeallocate) = 0;
};

// The change test callback: a small callable is constructed in place in the storage.
struct ThrottleCompare
{
    union
    {
        void* Pfn[3];
        void* pObj;
    } Space;
    FuncImplBase* pImpl;

    ThrottleCompare() { Reset(); }
    bool Local() const { return (void*)pImpl == (void*)&Space; }
    void Set(FuncImplBase* pPtr) { pImpl = pPtr; }
    void Reset() { Set(0); }
    void Tidy()
    {
        if (pImpl != 0)
        {
            pImpl->DeleteThis(!Local());
            pImpl = 0;
        }
    }
    void Clear()
    {
        Tidy();
        Reset();
    }
    void Assign(void* pVTable)
    {
        Tidy();
        void* pVptr = &Space;
        *(void**)pVptr = pVTable;
        Set((FuncImplBase*)pVptr);
    }
};

template <class T>
struct PipboyThrottleSettings
{
    float fThreshold;
    ThrottleCompare Compare;

    PipboyThrottleSettings() { fThreshold = -1.0f; Compare.Clear(); }
};

class PipboyMapData
{
public:
    class UpdateQuestTargetFunctor
    {
    public:
        UpdateQuestTargetFunctor(
            BSTHashMap<ObjectRefHandle, PipboyObject*, BSTDefaultScatterTable>& arQuestMarkerMap,
            PipboyArray& arQuestMarkers,
            const BGSInstancedQuestObjective& arObjective,
            BSTSet<ObjectRefHandle, BSTScatterTableDefaultHashPolicy>& arActiveMarkerHandles,
            MapMarker::MARKER_SCOPE aeScope,
            float afHeightReference,
            PipboyThrottleManager& arThrottleManager);

        BSTHashMap<ObjectRefHandle, PipboyObject*, BSTDefaultScatterTable>& rQuestMarkerMap;
        PipboyArray& rQuestMarkers;
        BSTSet<ObjectRefHandle, BSTScatterTableDefaultHashPolicy>& rActiveMarkerHandles;
        const BGSInstancedQuestObjective& rObjective;
        MapMarker::MARKER_SCOPE eScope;
        const float fHeightReference;
        PipboyThrottleManager& rThrottleManager;
        PipboyThrottleSettings<float> LocalPositionThrottleSettings;
        PipboyThrottleSettings<float> WorldPositionThrottleSettings;
        PipboyThrottleSettings<unsigned char> HeightThrottleSettings;
        PipboyThrottleSettings<bool> SharedFlagThrottleSettings;
    };
};

// src: PC_PDB_2019 0x140c25300
PipboyMapData::UpdateQuestTargetFunctor::UpdateQuestTargetFunctor(
    BSTHashMap<ObjectRefHandle, PipboyObject*, BSTDefaultScatterTable>& arQuestMarkerMap,
    PipboyArray& arQuestMarkers,
    const BGSInstancedQuestObjective& arObjective,
    BSTSet<ObjectRefHandle, BSTScatterTableDefaultHashPolicy>& arActiveMarkerHandles,
    MapMarker::MARKER_SCOPE aeScope,
    float afHeightReference,
    PipboyThrottleManager& arThrottleManager)
    : rQuestMarkerMap(arQuestMarkerMap),
      rQuestMarkers(arQuestMarkers),
      rActiveMarkerHandles(arActiveMarkerHandles),
      rObjective(arObjective),
      eScope(aeScope),
      fHeightReference(afHeightReference),
      rThrottleManager(arThrottleManager)
{
    LocalPositionThrottleSettings.Compare.Assign(DAT_142d2bac8);
    LocalPositionThrottleSettings.fThreshold = 500.0f;
    WorldPositionThrottleSettings.Compare.Assign(DAT_142d2bb08);
    WorldPositionThrottleSettings.fThreshold = 500.0f;
    HeightThrottleSettings.fThreshold = 500.0f;
    SharedFlagThrottleSettings.Compare.Assign(DAT_142d2bb48);
}
}   // namespace f4m_140c25300

// @f4 0x140c25550
// PipboyMapData::CreatePlayerMarker   pipboymapdata.cpp:332
namespace f4m_140c25560 {
// Builds a node under parent and attaches three weighted children to it.

struct Impl;
struct ImplVtbl { void* pad[4]; void (*Destroy)(Impl*, bool heap); };
struct Impl { const ImplVtbl* vtbl; };

struct Weighted {               // a weight plus a small-buffer callable (40 bytes)
    float weight;               // +0x00
    char pad4[4];
    const void* storage[3];     // +0x08: the callable lives here
    Impl* impl;                 // +0x20: points at storage when set
};
struct Frame { Weighted a; Weighted b; };

struct Owner { char pad[136]; __int64 world; };   // +0x88

extern unsigned char g_142d2ba48[];
extern unsigned char g_142d2ba88[];
extern float g_142d2bb8c;
extern unsigned char g_1438cc980[];
extern int g_1438cce00;
extern unsigned char g_145a69698[];
extern unsigned char g_145a696d8[];
extern unsigned char g_145a696e0[];
extern unsigned char g_145a696f0[];
__int64 PipboyPrimitiveThrottledValue_ctor(void*, __int64, float, __int64, Weighted*);
__int64 PipboyObject_ctor(void*, __int64);
void PipboyObject_AddMember(__int64, const void*, __int64);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, int*);

static inline void* Allocate(int size)
{
    if (g_1438cce00 != 2)
        MemoryManager_UpdateInitState(g_1438cc980, &g_1438cce00);
    return MemoryManager_Allocate(g_1438cc980, size, 0, 0);
}

static inline void Destroy(Weighted* w)
{
    Impl* impl = w->impl;
    if (impl)
        impl->vtbl->Destroy(impl, impl != (Impl*)w->storage);
}

__int64 PipboyMapData_CreatePlayerMarker(Owner* self, __int64 parent, float value)
{
    Frame f;
    void* mem = Allocate(152);
    __int64 node = mem ? PipboyObject_ctor(mem, parent) : 0;
    PipboyObject_AddMember(parent, g_145a69698, node);

    __int64 world = self->world;
    float v = value;
    f.a.weight = g_142d2bb8c;
    f.a.storage[0] = g_142d2ba48;
    *(unsigned int*)&f.a.storage[1] = *(unsigned int*)&v;
    f.a.impl = (Impl*)f.a.storage;
    __int64 child = (__int64)Allocate(112);
    if (child)
        child = PipboyPrimitiveThrottledValue_ctor((void*)child, world, 0.0f, node, &f.a);
    PipboyObject_AddMember(node, g_145a696d8, child);

    world = self->world;
    child = (__int64)Allocate(112);
    if (child)
        child = PipboyPrimitiveThrottledValue_ctor((void*)child, world, 0.0f, node, &f.a);
    PipboyObject_AddMember(node, g_145a696e0, child);

    world = self->world;
    f.b.weight = g_142d2bb8c;
    f.b.storage[0] = g_142d2ba88;
    f.b.impl = (Impl*)f.b.storage;
    child = (__int64)Allocate(112);
    if (child)
        child = PipboyPrimitiveThrottledValue_ctor((void*)child, world, 0.0f, node, &f.b);
    PipboyObject_AddMember(node, g_145a696f0, child);

    if (f.b.impl) {
        Destroy(&f.b);
        f.b.impl = 0;
    }
    Destroy(&f.a);
    return node;
}
}   // namespace f4m_140c25560

// @f4 0x140c25a40
// PipboyMapData::UpdateCurrLocationNames   pipboymapdata.cpp:368
namespace f4m_140c25a50 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t);
typedef void (*StoredCallback3)(uint64_t);
typedef uint64_t (*StoredCallback4)(uint64_t);
typedef void (*StoredCallback5)(uint64_t);
extern uint8_t DAT_142c4bb83[];
extern uint8_t PipboyMapData_CurrWorldspaceNameKeySC[];
extern uint8_t PipboyMapData_CurrCellNameKeySC[];
extern uint8_t PipboyMapData_WorldMapTextureKeySC[];
extern uint64_t pPlayer;
uint64_t WorldCameraMode_DetermineMapWorld();
uint64_t BSFixedStringCS_ctor(uint64_t, uint64_t);
uint64_t PipboyObject_GetMember_3(uint64_t, uint64_t);
void BSFixedStringCS_op_assign(uint64_t, uint64_t);
void BSFixedStringCS_dtor(uint64_t);
uint64_t TESWorldSpace_GetWorldMapTextureName(uint64_t);
uint64_t PipboyObject_GetPrimitiveMember(uint64_t, uint64_t);

void PipboyMapData_UpdateCurrLocationNames(int64_t argument1)

{
  int64_t value1;
  uint64_t value2;
  int64_t *value3;
  int64_t *value4;
  uint8_t *value5;
  uint8_t *value6;
  uint8_t auStackX_10 [8];
  
  value1 = WorldCameraMode_DetermineMapWorld();
  if (value1 != 0) {
    value2 = (*reinterpret_cast<const StoredCallback1*>((*(int64_t *)(value1 + 0x20) + 0x40)))((uint64_t)(value1 + 0x20));
    value3 = (int64_t *)BSFixedStringCS_ctor((uint64_t)(auStackX_10),(uint64_t)(value2));
    value4 = (int64_t *)PipboyObject_GetMember_3((uint64_t)(*(uint64_t *)(argument1 + 0xe8)),(uint64_t)(reinterpret_cast<uintptr_t>(PipboyMapData_CurrWorldspaceNameKeySC)));
    if (value4[3] != *value3) {
      BSFixedStringCS_op_assign((uint64_t)(value4 + 3),(uint64_t)(value3));
      (*reinterpret_cast<const StoredCallback2*>((*value4 + 0x28)))((uint64_t)(value4));
    }
    BSFixedStringCS_dtor((uint64_t)(value3));
    value5 = (uint8_t *)TESWorldSpace_GetWorldMapTextureName((uint64_t)(value1));
    value6 = DAT_142c4bb83;
    if (value5 != (uint8_t *)0x0) {
      value6 = value5;
    }
    value3 = (int64_t *)BSFixedStringCS_ctor((uint64_t)(auStackX_10),(uint64_t)(value6));
    value4 = (int64_t *)PipboyObject_GetPrimitiveMember((uint64_t)(*(uint64_t *)(argument1 + 0xe8)),(uint64_t)(reinterpret_cast<uintptr_t>(PipboyMapData_WorldMapTextureKeySC)));
    if (value4[3] != *value3) {
      BSFixedStringCS_op_assign((uint64_t)(value4 + 3),(uint64_t)(value3));
      (*reinterpret_cast<const StoredCallback3*>((*value4 + 0x28)))((uint64_t)(value4));
    }
    BSFixedStringCS_dtor((uint64_t)(value3));
  }
  value1 = *(int64_t *)(pPlayer + 0xb8);
  if (value1 != 0) {
    value2 = (*reinterpret_cast<const StoredCallback4*>((*(int64_t *)(value1 + 0x20) + 0x40)))((uint64_t)(value1 + 0x20));
    value3 = (int64_t *)BSFixedStringCS_ctor((uint64_t)(auStackX_10),(uint64_t)(value2));
    value4 = (int64_t *)PipboyObject_GetMember_3((uint64_t)(*(uint64_t *)(argument1 + 0xe8)),(uint64_t)(reinterpret_cast<uintptr_t>(PipboyMapData_CurrCellNameKeySC)));
    if (value4[3] != *value3) {
      BSFixedStringCS_op_assign((uint64_t)(value4 + 3),(uint64_t)(value3));
      (*reinterpret_cast<const StoredCallback5*>((*value4 + 0x28)))((uint64_t)(value4));
    }
    BSFixedStringCS_dtor((uint64_t)(value3));
  }
  return;
}
}   // namespace f4m_140c25a50

// @f4 0x140c269b0
// PipboyMapData::UpdateQuestAndDoorMarkers   pipboymapdata.cpp:626
namespace f4m_140c269c0 {
struct CriticalSection {
  void *state[5];
};
extern "C" __declspec(dllimport) void EnterCriticalSection(CriticalSection *);
extern "C" __declspec(dllimport) void LeaveCriticalSection(CriticalSection *);
struct PipboyValue {
  void *vtable;
  unsigned id;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
};
struct PipboyObject;
struct Entry {
  const char *key;
  PipboyObject *value;
  Entry *next;
};
extern void BSCRC32_GenerateCRC_2(unsigned *, const char *, unsigned);
struct MemberMap {
  bool lookup(const char *const &key, Entry *&result) const {
    result = find(key);
    return result != 0;
  }
  void *allocatorBase;
  unsigned flags;
  unsigned capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *find(const char *const &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    if (!entries)
      return 0;
    Entry *entry = entries + (hash & (capacity - 1));
    if (entry && entry->next) {
      while (entry && entry->key != key) {
        entry = entry->next;
        if (!entry)
          break;
        if (entry == sentinel)
          return 0;
      }
      return entry;
    }
    return 0;
  }
};
struct PipboyObject : PipboyValue {
  MemberMap members;
  PipboyObject *get(const char *const &key) const {
    PipboyObject *value = 0;
    Entry *entry = 0;
    members.lookup(key, entry);
    if (entry)
      value = static_cast<PipboyObject *>(entry->value);
    return value;
  }
};
extern const char *PipboyMapData_LocalMarkerKeySC, *PipboyMapData_WorldMarkerKeySC, *PipboyMapData_QuestMarkersKeySC;
struct BSCriticalSectionGuard {
  CriticalSection *section;
  explicit BSCriticalSectionGuard(CriticalSection &s) : section(&s) {
    EnterCriticalSection(section);
  }
  ~BSCriticalSectionGuard() {
    if (section)
      LeaveCriticalSection(section);
  }
};

struct MarkerGroup {
  char state[0x30];
};
struct ObjectRefHandle {
  unsigned value;
  ObjectRefHandle(const ObjectRefHandle &other) : value(other.value) {}
};
struct PipboyMapData {
  char base[0x60];
  CriticalSection lock;
  char sourceState[0x60];
  PipboyObject *root;
  char channels[0x60];
  void **markers;
  size_t capacity;
  unsigned count;
  ObjectRefHandle *handles;
  char channelState[0x10];
  MarkerGroup localMarkers, worldMarkers;
  char interpolation[8];
  float localScale;
  float blendParameters[2];
  float worldScale;
  void PipboyMapData_UpdateQuestMarkers(PipboyObject *, MarkerGroup *, unsigned, float);
  void PipboyMapData_UpdateDoorVisibility(void *, ObjectRefHandle);
  void PipboyMapData_UpdateQuestAndDoorMarkers() throw();
};
// src: Pipboy object layout and the Local, World and Quests property names.
void PipboyMapData::PipboyMapData_UpdateQuestAndDoorMarkers() throw() {
  PipboyObject *localMap = root->get(PipboyMapData_LocalMarkerKeySC);
  PipboyObject *localQuests = localMap->get(PipboyMapData_QuestMarkersKeySC);
  PipboyMapData_UpdateQuestMarkers(localQuests, &localMarkers, true, localScale);
  PipboyObject *worldMap = root->get(PipboyMapData_WorldMarkerKeySC);
  PipboyObject *worldQuests = worldMap->get(PipboyMapData_QuestMarkersKeySC);
  PipboyMapData_UpdateQuestMarkers(worldQuests, &worldMarkers, false, worldScale);
  BSCriticalSectionGuard guard(lock);
  for (unsigned i = 0; i < count; ++i) {
    void *marker = markers[i];
    ObjectRefHandle handle = handles[i];
    PipboyMapData_UpdateDoorVisibility(marker, handle);
  }
}
}   // namespace f4m_140c269c0

// @f4 0x140c26c30
// PipboyMapData::CreateCustomMarker   pipboymapdata.cpp:644
namespace f4m_140c26c40 {
// Adds a Pipboy object under `parent` and fills it with four primitive members
// (two floats, an unsigned byte and a bool, all zero); returns the new object.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// member names (BSFixedString)
extern char PipboyMapData_CustomMarkerKeySC;
extern char PipboyMapData_MarkerPositionXKeySC;
extern char PipboyMapData_MarkerPositionYKeySC;
extern char PipboyMapData_MarkerHeightStateKeySC;
extern char PipboyMapData_MarkerVisibleKeySC;
// PipboyPrimitiveValue<float>, <unsigned char>, <bool> vtables
extern char DAT_142d2a6c0;
extern char DAT_142d2b650;
extern char DAT_142d2a618;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct PipboyValue_FUN_140c26c40
{
	void* vtbl;
	uint8_t pad08[0x10];
};

template <class T>
struct PipboyPrimitive_FUN_140c26c40 : PipboyValue_FUN_140c26c40
{
	T value; // 0x18
};

PipboyValue_FUN_140c26c40* PipboyObject_ctor(void* memory, PipboyValue_FUN_140c26c40* parent);
void PipboyValue_ctor(void* memory, PipboyValue_FUN_140c26c40* parent);
void PipboyObject_AddMember(PipboyValue_FUN_140c26c40* object, void* name, PipboyValue_FUN_140c26c40* value);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

template <class T>
static PipboyValue_FUN_140c26c40* NewPrimitive(PipboyValue_FUN_140c26c40* parent, void* vtbl)
{
	PipboyPrimitive_FUN_140c26c40<T>* value = (PipboyPrimitive_FUN_140c26c40<T>*)HeapAllocate(0x20);
	if (value)
	{
		PipboyValue_ctor(value, parent);
		value->vtbl = vtbl;
		value->value = 0;
	}
	else
		value = 0;
	return value;
}

PipboyValue_FUN_140c26c40* PipboyMapData_CreateCustomMarker(PipboyValue_FUN_140c26c40* parent)
{
	void* memory = HeapAllocate(0x98);
	PipboyValue_FUN_140c26c40* object = memory ? PipboyObject_ctor(memory, parent) : 0;
	PipboyObject_AddMember(parent, &PipboyMapData_CustomMarkerKeySC, object);
	PipboyObject_AddMember(object, &PipboyMapData_MarkerPositionXKeySC, NewPrimitive<float>(object, &DAT_142d2a6c0));
	PipboyObject_AddMember(object, &PipboyMapData_MarkerPositionYKeySC, NewPrimitive<float>(object, &DAT_142d2a6c0));
	PipboyObject_AddMember(object, &PipboyMapData_MarkerHeightStateKeySC, NewPrimitive<uint8_t>(object, &DAT_142d2b650));
	PipboyObject_AddMember(object, &PipboyMapData_MarkerVisibleKeySC, NewPrimitive<bool>(object, &DAT_142d2a618));
	return object;
}
}   // namespace f4m_140c26c40

// @f4 0x140c27140
// PipboyMapData::CreatePowerArmorMarker   pipboymapdata.cpp:690
namespace f4m_140c27150 {
// Adds a Pipboy object under `parent` and fills it with four primitive members
// (two floats, an unsigned byte and a bool, all zero); returns the new object.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// member names (BSFixedString)
extern char PipboyMapData_PowerArmorMarkerKeySC;
extern char PipboyMapData_MarkerPositionXKeySC;
extern char PipboyMapData_MarkerPositionYKeySC;
extern char PipboyMapData_MarkerHeightStateKeySC;
extern char PipboyMapData_MarkerVisibleKeySC;
// PipboyPrimitiveValue<float>, <unsigned char>, <bool> vtables
extern char DAT_142d2a6c0;
extern char DAT_142d2b650;
extern char DAT_142d2a618;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct PipboyValue_FUN_140c27150
{
	void* vtbl;
	uint8_t pad08[0x10];
};

template <class T>
struct PipboyPrimitive_FUN_140c27150 : PipboyValue_FUN_140c27150
{
	T value; // 0x18
};

PipboyValue_FUN_140c27150* PipboyObject_ctor(void* memory, PipboyValue_FUN_140c27150* parent);
void PipboyValue_ctor(void* memory, PipboyValue_FUN_140c27150* parent);
void PipboyObject_AddMember(PipboyValue_FUN_140c27150* object, void* name, PipboyValue_FUN_140c27150* value);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

template <class T>
static PipboyValue_FUN_140c27150* NewPrimitive(PipboyValue_FUN_140c27150* parent, void* vtbl)
{
	PipboyPrimitive_FUN_140c27150<T>* value = (PipboyPrimitive_FUN_140c27150<T>*)HeapAllocate(0x20);
	if (value)
	{
		PipboyValue_ctor(value, parent);
		value->vtbl = vtbl;
		value->value = 0;
	}
	else
		value = 0;
	return value;
}

PipboyValue_FUN_140c27150* PipboyMapData_CreatePowerArmorMarker(PipboyValue_FUN_140c27150* parent)
{
	void* memory = HeapAllocate(0x98);
	PipboyValue_FUN_140c27150* object = memory ? PipboyObject_ctor(memory, parent) : 0;
	PipboyObject_AddMember(parent, &PipboyMapData_PowerArmorMarkerKeySC, object);
	PipboyObject_AddMember(object, &PipboyMapData_MarkerPositionXKeySC, NewPrimitive<float>(object, &DAT_142d2a6c0));
	PipboyObject_AddMember(object, &PipboyMapData_MarkerPositionYKeySC, NewPrimitive<float>(object, &DAT_142d2a6c0));
	PipboyObject_AddMember(object, &PipboyMapData_MarkerHeightStateKeySC, NewPrimitive<uint8_t>(object, &DAT_142d2b650));
	PipboyObject_AddMember(object, &PipboyMapData_MarkerVisibleKeySC, NewPrimitive<bool>(object, &DAT_142d2a618));
	return object;
}
}   // namespace f4m_140c27150

// @f4 0x140c27650
// PipboyMapData::UpdateMarkerPositionFromRef   pipboymapdata.cpp:742
namespace f4m_140c27660 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    int m0;
};

struct Object2
{
    uint8_t pad0[0xd0];
    float md0;
    float md4;
    float md8;
};

struct Object3
{
    uint8_t pad0[0x88];
    unsigned char m88;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct StackObj28
{
    float m0;
    float m4;
    float m8;
};

void BSPointerHandleManagerInterface_GetSmartPointer(void*, void*, int);
void* TESObjectREFR_GetWorldSpace(void*);
void* TESWorldSpace_AdjustMapMarkerCoord(void*, void*, bool);
void* PipboyMapData_UpdateMarkerPosition(void*, void*, float);

void PipboyMapData_UpdateMarkerPositionFromRef(void* rMarker, Object* aObjectRefr, int aeScope, float afHeightReference)
{
    Object2* tmp;
    int tmp2;
    StackObj28 tmp3;
    int value = aObjectRefr->m0;
    tmp = 0;
    tmp2 = value;
    BSPointerHandleManagerInterface_GetSmartPointer(&tmp2, &tmp, aeScope);
    tmp3.m0 = tmp->md0;
    tmp3.m4 = tmp->md4;
    tmp3.m8 = tmp->md8;
    Object4* value5 = (Object4*)tmp;
    Object3* result2 = (Object3*)TESObjectREFR_GetWorldSpace(tmp);
    if (result2 != 0)
    {
        if (aeScope == 0 || (result2->m88 & 0x40) == 0)
        {
            TESWorldSpace_AdjustMapMarkerCoord(result2, &tmp3, false);
        }
    }
    if (value5 != 0)
    {
        Object5* sub = (Object5*)&value5->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
    PipboyMapData_UpdateMarkerPosition(rMarker, &tmp3, afHeightReference);
}
}   // namespace f4m_140c27660

// @f4 0x140c27990
// PipboyMapData::CreateMapExtents   pipboymapdata.cpp:804
namespace f4m_140c279a0 {
// Adds a Pipboy object under `parent` and fills it with six float members, all zero;
// returns the new object.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// member names (BSFixedString)
extern char PipboyMapData_MapExtentsKeySC;
extern char PipboyMapData_MapExtentsNorthWestXKeySC;
extern char PipboyMapData_MapExtentsNorthWestYKeySC;
extern char PipboyMapData_MapExtentsNorthEastXKeySC;
extern char PipboyMapData_MapExtentsNorthEastYKeySC;
extern char PipboyMapData_MapExtentsSouthWestXKeySC;
extern char PipboyMapData_MapExtentsSouthWestYKeySC;
// PipboyPrimitiveValue<float> vtable
extern char DAT_142d2a6c0;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct PipboyValue_FUN_140c279a0
{
	void* vtbl;
	uint8_t pad08[0x10];
};

template <class T>
struct PipboyPrimitive_FUN_140c279a0 : PipboyValue_FUN_140c279a0
{
	T value; // 0x18
};

PipboyValue_FUN_140c279a0* PipboyObject_ctor(void* memory, PipboyValue_FUN_140c279a0* parent);
void PipboyValue_ctor(void* memory, PipboyValue_FUN_140c279a0* parent);
void PipboyObject_AddMember(PipboyValue_FUN_140c279a0* object, void* name, PipboyValue_FUN_140c279a0* value);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

template <class T>
static PipboyValue_FUN_140c279a0* NewPrimitive(PipboyValue_FUN_140c279a0* parent, void* vtbl)
{
	PipboyPrimitive_FUN_140c279a0<T>* value = (PipboyPrimitive_FUN_140c279a0<T>*)HeapAllocate(0x20);
	if (value)
	{
		PipboyValue_ctor(value, parent);
		value->vtbl = vtbl;
		value->value = 0;
	}
	else
		value = 0;
	return value;
}

PipboyValue_FUN_140c279a0* PipboyMapData_CreateMapExtents(PipboyValue_FUN_140c279a0* parent)
{
	void* memory = HeapAllocate(0x98);
	PipboyValue_FUN_140c279a0* object = memory ? PipboyObject_ctor(memory, parent) : 0;
	PipboyObject_AddMember(parent, &PipboyMapData_MapExtentsKeySC, object);
	PipboyObject_AddMember(object, &PipboyMapData_MapExtentsNorthWestXKeySC, NewPrimitive<float>(object, &DAT_142d2a6c0));
	PipboyObject_AddMember(object, &PipboyMapData_MapExtentsNorthWestYKeySC, NewPrimitive<float>(object, &DAT_142d2a6c0));
	PipboyObject_AddMember(object, &PipboyMapData_MapExtentsNorthEastXKeySC, NewPrimitive<float>(object, &DAT_142d2a6c0));
	PipboyObject_AddMember(object, &PipboyMapData_MapExtentsNorthEastYKeySC, NewPrimitive<float>(object, &DAT_142d2a6c0));
	PipboyObject_AddMember(object, &PipboyMapData_MapExtentsSouthWestXKeySC, NewPrimitive<float>(object, &DAT_142d2a6c0));
	PipboyObject_AddMember(object, &PipboyMapData_MapExtentsSouthWestYKeySC, NewPrimitive<float>(object, &DAT_142d2a6c0));
	return object;
}
}   // namespace f4m_140c279a0

// @f4 0x140c27c80
// PipboyMapData::UpdateWorldMapExtents   pipboymapdata.cpp:835
namespace f4m_140c27c90 {
struct PipboyDataGroup;
struct PipboyMembers;

struct MapPoint {
    MapPoint(int16_t px, int16_t py) : x((float)(px << 12)), y((float)(py << 12)) {}
    float x;
    float y;
};

struct MapCell {
    char pad00[8];
    int16_t left;               // 0x08
    int16_t top;                // 0x0a
    int16_t right;              // 0x0c
    int16_t bottom;             // 0x0e
};

struct PipboyMapOwner {
    char pad00[0x228];
    PipboyMembers* members;     // 0x228
    void PipboyMapData_UpdateWorldMapExtents();
};

void* WorldCameraMode_DetermineMapWorld(PipboyMapOwner* owner) throw();
MapCell* TESWorldSpace_GetWorldMapData(void* world) throw();
void UpdatePipboyMapCorners(PipboyDataGroup* group, PipboyMembers* members, const MapPoint& a, const MapPoint& b, const MapPoint& c);

void PipboyMapOwner::PipboyMapData_UpdateWorldMapExtents()
{
    void* world = WorldCameraMode_DetermineMapWorld(this);
    if (world)
    {
        MapCell* cell = TESWorldSpace_GetWorldMapData(world);
        if (cell)
        {
            UpdatePipboyMapCorners((PipboyDataGroup*)this, members,
                MapPoint(cell->left, cell->top),
                MapPoint(cell->right, cell->top),
                MapPoint(cell->left, cell->bottom));
        }
    }
}
}   // namespace f4m_140c27c90

// @f4 0x140c27d30
// PipboyMapData::UpdateLocalMapExtents   pipboymapdata.cpp:853
namespace f4m_140c27d40 {
// A 3D point returned by the first helper.  src: reasoned name
struct Vec3 {
    float x, y, z;
};

// A 2D point handed to the second helper.  src: reasoned name
struct Vec2 {
    float x, y;
};

// The object holding the target pointer at +0x230.  src: reasoned name
struct Source {
    uint8_t pad000[0x230];
    void*   field230;  // +0x230
};

extern "C" void nsPipboy_LocalMap_GetLocalMapCameraExtents(Vec3* c, Vec3* b, Vec3* a);
extern "C" void PipboyMapData_UpdateMapExtents(Source* self, void* target, Vec2* c, Vec2* b, Vec2* a);

// Projects the three helper points to 2D and forwards them.
// src: reasoned name
void PipboyMapData_UpdateLocalMapExtents(Source* self)
{
    Vec3 a, b, c;
    nsPipboy_LocalMap_GetLocalMapCameraExtents(&c, &b, &a);

    Vec2 pa = { a.x, a.y };
    Vec2 pb = { b.x, b.y };
    Vec2 pc = { c.x, c.y };

    PipboyMapData_UpdateMapExtents(self, self->field230, &pc, &pb, &pa);
}
}   // namespace f4m_140c27d40

// @f4 0x140c28130
// <lambda_4d7452ac2e0e8d73b7ca6f803640d6c0>::operator()   bgsbasealias.h:166
namespace f4m_140c28140 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_4d7452ac_op_call: notify the optional object, then report success.
int lambda_4d7452ac_op_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140c28140

// @f4 0x140c28160
// <lambda_4d7452ac2e0e8d73b7ca6f803640d6c0>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140c28170 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_4d7452ac(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140c28170

// @f4 0x140c28240
// <lambda_ab494eda68996b2ee6fa153a8de869ea>::operator()   pipboymapdata.cpp:903
namespace f4m_140c28250 {
class BGSKeyword;
class TBO_InstanceData;

enum MARKER_TYPE
{
    kMarkerType_None = 0
};

class IKeywordFormBase
{
public:
    virtual void Unused0();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
    virtual void Unused2();
};

class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    void* pUnk00;                  // 0x00
    void* pUnk08;                  // 0x08
    void* pUnk10;                  // 0x10
    unsigned short usUnk18;        // 0x18
    unsigned char cFormType;       // 0x1a
    unsigned char ucUnk1b;         // 0x1b
    unsigned int uiUnk1c;          // 0x1c
    void* pUnk20;                  // 0x20
    void* pUnk28;                  // 0x28
    void* pUnk30;                  // 0x30
    void* pUnk38;                  // 0x38
    void* pUnk40;                  // 0x40
    void* pUnk48;                  // 0x48
    IKeywordFormBase keywordForm;  // 0x50
};

class MapMarkerData
{
public:
    MARKER_TYPE GetMarkerType() const;
};

struct MapMarkerKeywordEntry
{
    const BGSKeyword* pKeyword;  // 0x00
    unsigned int formID;         // 0x08
    unsigned int uiUnk0C;        // 0x0c
};

struct TravelMarkerStateChangeEvent
{
    unsigned int uiUnk00;              // 0x00
    unsigned int uiUnk04;              // 0x04
    MapMarkerData* pMapMarkerData;     // 0x08
};

template <typename T>
class PipboyPrimitiveValue
{
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void OnValueChanged();
    void* pUnk08;   // 0x08
    void* pUnk10;   // 0x10
    T value;        // 0x18

    void SetValue(T avValue)
    {
        if (value != avValue)
        {
            value = avValue;
            OnValueChanged();
        }
    }
};

struct MapMarkerPipboyClosure
{
    bool* pTravelLocFound;                                  // 0x00
    bool* pMarkerFound;                                     // 0x08
    BGSKeyword** ppKeyword;                                 // 0x10
    PipboyPrimitiveValue<unsigned int>** ppMarkerType;      // 0x18
    TravelMarkerStateChangeEvent* pEvent;                   // 0x20
};

extern BGSKeyword* DAT_1459dd780;
extern BGSKeyword* DAT_1459dd860;
extern BGSKeyword* DAT_1459dd828;

// src: PC_PDB_2019 0x140c28250
int lambda_ab494eda_op_call(MapMarkerPipboyClosure* self, MapMarkerKeywordEntry* arData)
{
    if (DAT_1459dd780 && arData->pKeyword == DAT_1459dd780)
    {
        *self->pTravelLocFound = true;

        TESForm* pForm = TESForm::GetFormByNumericID(arData->formID);
        if (pForm && pForm->cFormType == 0x40)
        {
            BGSKeyword* pTravelKeyword = DAT_1459dd860;
            BGSKeyword* pCityKeyword = DAT_1459dd828;
            IKeywordFormBase* pKeywords = &pForm->keywordForm;

            if (pKeywords->HasKeyword(pTravelKeyword, 0))
                *self->pMarkerFound = true;
            else if (pKeywords->HasKeyword(*self->ppKeyword, 0))
                (*self->ppMarkerType)->SetValue(0x42);
            else if (pKeywords->HasKeyword(pCityKeyword, 0))
                (*self->ppMarkerType)->SetValue(0x43);
            else
            {
                unsigned long long mt = (unsigned int)self->pEvent->pMapMarkerData->GetMarkerType();
                (*self->ppMarkerType)->SetValue((unsigned int)mt);
            }
        }

        return 0;
    }

    return 1;
}
}   // namespace f4m_140c28250

// @f4 0x140c28390
// <lambda_f6114e888cdff5f161397da877388832>::operator()   pipboymapdata.cpp:948
namespace f4m_140c283a0 {
struct TESObjectREFR;

struct FormEvent
{
    void* source;
    uint32_t formID;
};

struct FormMatcher
{
    virtual void Unk00();
    virtual bool Matches(TESObjectREFR* ref, void* context);
};

struct TESForm
{
    const void* const* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    FormMatcher matcher;
};

extern void* DAT_1459dd780;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

struct MatchFunctor
{
    TESObjectREFR** ref;
    bool* found;

    int lambda_f6114e88_op_call(const FormEvent* event);
};

int MatchFunctor::lambda_f6114e88_op_call(const FormEvent* event)
{
    if (!DAT_1459dd780 || event->source != DAT_1459dd780)
        return 1;
    TESForm* form = TESForm_GetFormByNumericID(event->formID);
    if (form && form->formType == 0x40 && form->matcher.Matches(*ref, 0))
        *found = true;
    return 0;
}
}   // namespace f4m_140c283a0

// @f4 0x140c28e70
// <lambda_5aa250a89b2f6d7493ebbcce87bba04a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c28e80 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5aa250a8_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c28e80

// @f4 0x140c28ef0
// <lambda_d66dfcb68604c95c6ba01b28eda4a5c7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c28f00 {
extern char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* destination, void* source, uint32_t identifier);

// lambda_d66dfcb6_op_call: looks up a non-null handle and, when present, forwards it
// together with the context identifier to the object at the fixed global slot.
bool lambda_d66dfcb6_op_call(uint32_t* identifier, void** handleOut)
{
    void* handle = *handleOut;
    if (handle)
    {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, handle, *identifier);
    }
    return false;
}
}   // namespace f4m_140c28f00

// @f4 0x140c28f70
// <lambda_cb9c432bce07454d1c196ff31484f534>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c28f80 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_cb9c432b_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c28f80

// @f4 0x140c29000
// <lambda_4da13f4644670558a28bdb2441822273>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c29010 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_4da13f46_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c29010

// @f4 0x140c29020
// <lambda_4da13f4644670558a28bdb2441822273>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c29030 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_4da13f46(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c29030

// @f4 0x140c29070
// <lambda_81f7546c1966240e000a5f4ff99fa38b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c29080 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c29080 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c29080 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c29080* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140c29080* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_81f7546c_op_call(void* context, Entry140c29080** item)
{
    EntryManager140c29080* manager = DAT_1438ccfd0;
    Entry140c29080* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c29080

// @f4 0x140c290c0
// <lambda_81f7546c1966240e000a5f4ff99fa38b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c290d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_81f7546c(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c290d0

// @f4 0x140c29120
// <lambda_fee687d2ab0ffaefcb81257d6fa241da>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c29130 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c29130 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c29130 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c29130* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c29130* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_fee687d2_op_call(void* context, Entry140c29130** item)
{
    EntryManager140c29130* manager = DAT_1458cd0a0;
    Entry140c29130* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c29130

// @f4 0x140c29170
// <lambda_fee687d2ab0ffaefcb81257d6fa241da>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c29180 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fee687d2(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c29180

// @f4 0x140c29230
// <lambda_1bc76ee0e9cb48c948dd7d0e600d9b56>::operator()   bgslocation.h:376
namespace f4m_140c29240 {
extern "C" uint32_t lambda_ab494eda_op_call(void* self, void* param);

struct FUN_1403836f0_Struct {
    void* unk00;
    uint32_t* unk08;
    void* unk10;
};

extern "C" uint32_t lambda_1bc76ee0_op_call(FUN_1403836f0_Struct* self, void* src)
{
    uint64_t value = *reinterpret_cast<uint64_t*>(src);
    uint8_t* dst = reinterpret_cast<uint8_t*>(self->unk00);
    *reinterpret_cast<uint64_t*>(dst) = value;
    dst = reinterpret_cast<uint8_t*>(self->unk00);
    *reinterpret_cast<uint32_t*>(dst + 8) = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 8);
    uint32_t result = lambda_ab494eda_op_call(self->unk10, self->unk00);
    *self->unk08 = result;
    return *self->unk08;
}
}   // namespace f4m_140c29240

// @f4 0x140c29290
// <lambda_4d0a7437bc6a6832f1d3318f8350f401>::operator()   bgslocation.h:376
namespace f4m_140c292a0 {
// A reference to a form: its owner and its form ID.
struct FormEntry
{
	void* m_owner;
	uint32_t m_formID;
};

// The interface at +0x50 of the form that answers the test.
struct FormTest
{
	virtual void Vfunc00();
	virtual bool Test(void* a_subject, void* a_extra);
};

// A form as far as this code reads it.
struct Form
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint16_t m_unk18;
	uint8_t m_formType;
	uint8_t m_unk1B;
	uint32_t m_unk1C;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	uint64_t m_unk40;
	uint64_t m_unk48;
	FormTest m_test;
};

Form* TESForm_GetFormByNumericID(uint32_t a_formID);

extern void* DAT_1459dd780;

// What the test is asked about and where its answer goes.
struct TestContext
{
	void** m_subject;
	bool* m_passed;
};

// The visitor: where the visited entry is copied, where the result goes, and the test.
struct FormVisitor
{
	FormEntry* m_current;
	uint32_t* m_result;
	TestContext* m_context;

	uint32_t lambda_4d0a7437_op_call(const FormEntry* a_entry);
};

// Copies the visited entry; when it belongs to the owner in DAT_1459dd780, looks its form up and, for a form of
// type 0x40, asks the form's test about the subject, noting a pass; such an entry ends the visit (0).
uint32_t FormVisitor::lambda_4d0a7437_op_call(const FormEntry* a_entry)
{
	m_current->m_owner = a_entry->m_owner;
	m_current->m_formID = a_entry->m_formID;
	FormEntry* entry = m_current;
	TestContext* context = m_context;
	uint32_t result = 1;
	if (DAT_1459dd780 && entry->m_owner == DAT_1459dd780)
	{
		Form* form = TESForm_GetFormByNumericID(entry->m_formID);
		if (form && form->m_formType == 0x40)
		{
			if (form->m_test.Test(*context->m_subject, 0))
				*context->m_passed = true;
		}
		result = 0;
	}
	*m_result = result;
	return *m_result;
}
}   // namespace f4m_140c292a0

// @f4 0x140c29340
// <lambda_ed30ce91da14e802f8a9ace4e48996fe>::operator()   bgslocation.h:376
namespace f4m_140c29350 {
extern "C" uint32_t lambda_dce3c2e4_op_call(void* self, void* param);

struct FUN_1403836f0_Struct {
    void* unk00;
    uint32_t* unk08;
    void* unk10;
};

extern "C" uint32_t lambda_ed30ce91_op_call(FUN_1403836f0_Struct* self, void* src)
{
    uint64_t value = *reinterpret_cast<uint64_t*>(src);
    uint8_t* dst = reinterpret_cast<uint8_t*>(self->unk00);
    *reinterpret_cast<uint64_t*>(dst) = value;
    dst = reinterpret_cast<uint8_t*>(self->unk00);
    *reinterpret_cast<uint32_t*>(dst + 8) = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 8);
    uint32_t result = lambda_dce3c2e4_op_call(self->unk10, self->unk00);
    *self->unk08 = result;
    return *self->unk08;
}
}   // namespace f4m_140c29350

// @f4 0x140c29580
// std::function<bool __cdecl(bool,bool)>::operator=<<lambda_203712f3aa68aac3e863990ca400c297> >   functional:689
namespace f4m_140c29590 {
// src: PC_PDB_2019 0x140c29590
extern uint8_t DAT_142d2bb48[];
struct Obj { void** vtable; char pad[0x10]; void* self; };
void* ObjDtor(Obj* self)
{
    void** tail = &self->self;
    void* p = *tail;
    if (p) {
        void** vt = *(void***)p;
        bool ne = (p != self);
        ((void(__fastcall*)(void*, bool))vt[4])(p, ne);
        *tail = 0;
    }
    void* r = self;
    self->vtable = (void**)DAT_142d2bb48;
    *tail = r;
    return r;
}
}   // namespace f4m_140c29590

// @f4 0x140c295c0
// std::function<bool __cdecl(float,float)>::operator=<<lambda_b1f3e94a04102192b8a81cc79fdbb6e3> >   functional:689
namespace f4m_140c295d0 {
extern "C" void* DAT_142d2ba88;

struct Cls_140c295d0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* obj18;
};

extern "C" Cls_140c295d0* std_function_op_assign(Cls_140c295d0* self)
{
    void* p = self->obj18;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vt[4]);
        fn(p, p != self);
        self->obj18 = nullptr;
    }
    self->vtable = &DAT_142d2ba88;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->obj18 = self;
    return self;
}
}   // namespace f4m_140c295d0

// @f4 0x140c29600
// std::function<bool __cdecl(float,float)>::operator=<<lambda_c0f98d04dfd33769154d1d2c08802bf4> >   functional:689
namespace f4m_140c29610 {
extern "C" void* DAT_142d2ba48;

struct Cls_140c29610 {
    void* vtable;
    uint32_t unk08;
    uint8_t unk0c[0xc];
    void* unk18;
};

extern "C" Cls_140c29610* std_function_op_assign_2(Cls_140c29610* self, uint32_t* src)
{
    void* p = self->unk18;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        bool flag = (p != self);
        reinterpret_cast<void(*)(void*, bool)>(vt[4])(p, flag);
        self->unk18 = nullptr;
    }
    self->vtable = &DAT_142d2ba48;
    uint32_t v = *src;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk08 = v;
    self->unk18 = self;
    return self;
}
}   // namespace f4m_140c29610

// @f4 0x140c29650
// std::function<bool __cdecl(float,float)>::operator=<<lambda_d254e71fa71d5b987fec9a73c37299ca> >   functional:689
namespace f4m_140c29660 {
extern "C" void* DAT_142d2bac8;

struct Cls_140c29660 {
    void* vtable;
    uint8_t unk08[0x10];
    void* unk18;
};

extern "C" Cls_140c29660* std_function_op_assign_3(Cls_140c29660* self)
{
    void* p = self->unk18;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        bool flag = (p != self);
        reinterpret_cast<void(*)(void*, bool)>(vtbl[4])(p, flag);
        self->unk18 = nullptr;
    }
    void* vtable = &DAT_142d2bac8;
    self->vtable = vtable;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk18 = self;
    return self;
}
}   // namespace f4m_140c29660

// @f4 0x140c29690
// std::function<bool __cdecl(float,float)>::operator=<<lambda_ed11d247ed2a6d04fca7da0c6a8f81a7> >   functional:689
namespace f4m_140c296a0 {
extern "C" void* DAT_142d2bb08;

struct Cls_140c296a0 {
    void** vtbl;
    uint8_t unk08[0x10];
    void* target;
};

extern "C" Cls_140c296a0* std_function_op_assign_4(Cls_140c296a0* self)
{
    void* p = self->target;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        uint8_t dl = (p != self) ? 1 : 0;
        reinterpret_cast<void(*)(void*, uint8_t)>(vtbl[4])(p, dl);
        self->target = nullptr;
    }
    self->vtbl = &DAT_142d2bb08;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->target = self;
    return self;
}
}   // namespace f4m_140c296a0

// @f4 0x140c29730
// BSCRC32::CRC<MapMarkerData const *>   bscrc32.h:107
namespace f4m_140c29740 {
extern "C" {
void BSCRC32_GenerateCRC_2(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140c29740

// @f4 0x140c29750
// BSCRC32::CRC<MapMarkerData const *>   bscrc32.h:96
namespace f4m_140c29760 {
void BSCRC32_GenerateCRC_2(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_2(&value, *source, scale);
    return value;
}
}   // namespace f4m_140c29760

// @f4 0x140c297e0
// PipboyObject::CreateMember<unsigned char>   pipboyobject.h:163
namespace f4m_140c297f0 {
struct Arg2;
struct Result1;

struct Arg2
{
	unsigned char u0;
};

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	unsigned char u18;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d2b650[];
void MemoryManager_UpdateInitState(void*, void*);
void PipboyValue_ctor(Result1*, unsigned __int64);
void PipboyObject_AddMember(unsigned __int64, unsigned __int64, Result1*);

Result1* PipboyObject_CreateMember(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x20, 0, false));
	Result1* v1;
	if (r1)
	{
	unsigned char v0 = apArg2->u0;
	PipboyValue_ctor(r1, auiArg0);
	r1->u18 = (unsigned char)v0;
	r1->pVtable = DAT_142d2b650;
	v1 = r1;
	}
	else
	{
	v1 = 0;
	}
	PipboyObject_AddMember(auiArg0, auiArg1, v1);
	return v1;
}
}   // namespace f4m_140c297f0

// @f4 0x140c29880
// PipboyObject::CreateMember<unsigned char>   pipboyobject.h:178
namespace f4m_140c29890 {
extern int DAT_1438cce00;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Allocator DAT_1438cc980;struct Owner;struct Object{Object* PipboyPrimitiveThrottledValue_ctor_2(void*,unsigned char,Owner*,void*);};struct Owner{void PipboyObject_AddMember(void*,Object*);Object* PipboyObject_CreateMember_2(void*,const unsigned char&,void*,void*);};Object* Owner::PipboyObject_CreateMember_2(void* key,const unsigned char& kind,void* arg,void* last){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);Object* memory=(Object*)DAT_1438cc980.MemoryManager_Allocate(0x70,0,false);Object* result;if(memory)result=memory->PipboyPrimitiveThrottledValue_ctor_2(arg,kind,this,last);else result=0;PipboyObject_AddMember(key,result);return result;}
}   // namespace f4m_140c29890

// @f4 0x140c299e0
// PipboyObject::CreateMember<BSStringT<char,-1,DynamicMemoryManagementPol> >   pipboyobject.h:163
namespace f4m_140c299f0 {
struct BSStringPool {
	struct Entry;
};

template <class T, int N>
class DynamicMemoryManagementPol {};

template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N> {
public:
	char* pString;
	unsigned short sLen;
	unsigned short sMaxLen;

	BSStringT(const BSStringT& other) : pString(0), sLen(0), sMaxLen(0)
	{
		Set(other.pString ? other.pString : "", 0);
	}
	bool Set(const char* str, unsigned long long len) throw();
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

class PipboyValue {
public:
	char header[24]; // src: PC_PDB_2019 0x140c299f0
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
	T value;
	PipboyPrimitiveValue(T val, PipboyValue* parent) throw();
	static void* operator new(size_t size) throw();
};

template <class T>
class PipboyPrimitiveValue;

class MemoryManager {
	template <class T>
	friend class PipboyPrimitiveValue;

protected:
	static void UpdateInitState(char* buf, unsigned* fence);

public:
	void* Allocate(unsigned long long size, unsigned align, bool aligned);
};

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

template <class T>
void* PipboyPrimitiveValue<T>::operator new(size_t size)
{
	if (DAT_1438cce00 != 2)
		MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
	return ((MemoryManager*)DAT_1438cc980)->Allocate(size, 0, false);
}

class PipboyObject : public PipboyValue {
public:
	char MemberMap[48];
	char AddedMemberIds[48];
	char RemovedMemberIds[24];
	bool bNewlyCreated;
private:
	void AddMember(const BSFixedString& name, PipboyValue* value);
public:
	template <class T>
	PipboyPrimitiveValue<T>& CreateMember(const BSFixedString& arName, const T& aValue);
};

template <>
PipboyPrimitiveValue<BSString>& PipboyObject::CreateMember<BSString>(const BSFixedString& arName, const BSString& aValue)
{
	PipboyPrimitiveValue<BSString>* member = new PipboyPrimitiveValue<BSString>(aValue, this);
	AddMember(arName, member);
	return *member;
}
}   // namespace f4m_140c299f0

// @f4 0x140c29ab0
// PipboyObject::CreateMember<BGSLocalizedString>   pipboyobject.h:163
namespace f4m_140c29ac0 {
// Opaque forward declarations
struct PipboyValue; // src: PDB 1.10.155
struct PipboyObject; // src: PDB 1.10.155
struct BSFixedString; // src: PDB 1.10.155
struct BSFixedStringCS; // src: PDB 1.10.155
struct PipboyPrimitiveValue_BGSLocalizedString; // src: reasoned
struct BGSLocalizedString; // src: PDB 1.10.155

// MemoryManager globals (from disassembly)
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// Vtable
extern const unsigned char DAT_142d2b618[];

// Callees
extern void MemoryManager_UpdateInitState(char* aBuffer, unsigned int* aInitFence);
extern void* MemoryManager_Allocate(char* aBuffer, unsigned int aSize, unsigned int aAlign, char aFlag);
extern void BSFixedStringCS_ctor_2(void* dst, const void* src);
extern void BSFixedStringCS_dtor(void* thisPtr);
extern void PipboyValue_ctor(void* thisPtr, void* pParent);
extern void PipboyObject_AddMember(PipboyObject* thisPtr, const BSFixedString* arName, PipboyValue* aValue);

PipboyPrimitiveValue_BGSLocalizedString* PipboyObject_CreateMember_3(
    PipboyObject* thisPtr,
    const BSFixedString* arName,
    const BGSLocalizedString* aValue)
{
    void* v6;
    __int64 aRhs[1];

    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState((char*)DAT_1438cc980, &DAT_1438cce00);
    }

    v6 = MemoryManager_Allocate((char*)DAT_1438cc980, 0x20, 0, false);

    if (v6 != nullptr)
    {
        BSFixedStringCS_ctor_2(aRhs, (const void*)aValue);
        PipboyValue_ctor(v6, thisPtr);
        *(__int64*)v6 = (__int64)DAT_142d2b618;
        BSFixedStringCS_ctor_2((void*)((char*)v6 + 0x18), aRhs);
        BSFixedStringCS_dtor(aRhs);
    }
    else
    {
        v6 = nullptr;
    }

    PipboyObject_AddMember(thisPtr, arName, (PipboyValue*)v6);
    return (PipboyPrimitiveValue_BGSLocalizedString*)v6;
}
}   // namespace f4m_140c29ac0

// @f4 0x140c29b70
// PipboyObject::CreateMember<bool>   pipboyobject.h:178
namespace f4m_140c29b80 {
extern int DAT_1438cce00;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Allocator DAT_1438cc980;struct Owner;struct Object{Object* PipboyPrimitiveThrottledValue_ctor_3(void*,unsigned char,Owner*,void*);};struct Owner{void PipboyObject_AddMember(void*,Object*);Object* PipboyObject_CreateMember_4(void*,const unsigned char&,void*,void*);};Object* Owner::PipboyObject_CreateMember_4(void* key,const unsigned char& kind,void* arg,void* last){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);Object* memory=(Object*)DAT_1438cc980.MemoryManager_Allocate(0x70,0,false);Object* result;if(memory)result=memory->PipboyPrimitiveThrottledValue_ctor_3(arg,kind,this,last);else result=0;PipboyObject_AddMember(key,result);return result;}
}   // namespace f4m_140c29b80

// @f4 0x140c29c20
// Find<BSTEventSink<BGSActorCellEvent> *,ArrayEqualFunctor<BSTEventSink<BGSActorCellEvent> *,BSTEventSink<BGSActorCellEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BGSActorCellEvent> *>   bstarrayalg.h:197
namespace f4m_140c29c30 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c29c30

// @f4 0x140c29c70
// Find<BSTEventSink<BGSActorCellEvent> *,BSTArrayHeapAllocator,BSTEventSink<BGSActorCellEvent> *>   bstarrayalg.h:220
namespace f4m_140c29c80 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c29c80

// @f4 0x140c29cc0
// Find<BSTEventSink<PlayerUpdateEvent> *,ArrayEqualFunctor<BSTEventSink<PlayerUpdateEvent> *,BSTEventSink<PlayerUpdateEvent> *>,BSTArrayHeapAllocator,BSTEventSink<PlayerUpdateEvent> *>   bstarrayalg.h:197
namespace f4m_140c29cd0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c29cd0

// @f4 0x140c29d10
// Find<BSTEventSink<PlayerUpdateEvent> *,BSTArrayHeapAllocator,BSTEventSink<PlayerUpdateEvent> *>   bstarrayalg.h:220
namespace f4m_140c29d20 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c29d20

// @f4 0x140c29d60
// PipboyArray::FindElement<PipboyObject>   pipboyarray.h:192
namespace f4m_140c29d70 {
extern "C" int PipboyValue_GetId(void* self);

struct Cls_140c29d70 {
    uint8_t unk00[0x18];
    void** data;
    uint8_t unk20[8];
    uint32_t count;
};

extern "C" int PipboyArray_FindElement(Cls_140c29d70* self, void* key)
{
    uint32_t i = 0;
    if (i < self->count) {
        do {
            void** data = self->data;
            if (PipboyValue_GetId(data[i]) == PipboyValue_GetId(key)) {
                return static_cast<int>(i);
            }
            ++i;
        } while (i < self->count);
    }
    return -1;
}
}   // namespace f4m_140c29d70

// @f4 0x140c29dc0
// BSTArray<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator>::ForEach<<lambda_1bc76ee0e9cb48c948dd7d0e600d9b56> >   bstarray.h:712
namespace f4m_140c29dd0 {
struct Entry {
    uint64_t first;
    uint32_t second;
};

struct EntryArray {
    Entry* entries;
    uint32_t pad8;
    uint32_t padc;
    uint32_t count;
};

struct Out {
    Entry* cur;
    int* result;
    void* target;
};

extern "C" int lambda_ab494eda_op_call(void* target, Entry* e);

int BSTArray_ForEach(EntryArray* arr, Out* holder)
{
    Entry* end = nullptr;
    Entry* it = nullptr;
    if (arr->count != 0) {
        it = arr->entries;
        end = it + arr->count;
    }
    int r = 1;
    while (it != end) {
        holder->cur->first = it->first;
        holder->cur->second = it->second;
        *holder->result = lambda_ab494eda_op_call(holder->target, holder->cur);
        r = *holder->result;
        if (r != 1)
            break;
        ++it;
    }
    return r;
}
}   // namespace f4m_140c29dd0

// @f4 0x140c29e50
// BSTArray<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator>::ForEach<<lambda_4d0a7437bc6a6832f1d3318f8350f401> >   bstarray.h:712
namespace f4m_140c29e60 {
// Looks up a form by id.  src: reasoned name
extern "C" void* TESForm_GetFormByNumericID(uint32_t formID);

// Special form id.  src: reasoned name
extern "C" void* DAT_1459dd780;

// One 0x10-byte array element.  src: reasoned name
struct Elem {
    void* p0;           // +0
    uint32_t f8;        // +8
    char pad00c[4];
};

// Copied element.  src: reasoned name
struct A {
    void* p0;           // +0
    uint32_t f8;        // +8
    char pad00c[4];
};

// Extra result/output pointers.  src: reasoned name
struct C {
    void** p0;          // +0
    uint8_t* p8;        // +8
};

// Output block.  src: reasoned name
struct Out {
    A* a;               // +0
    uint32_t* b;        // +8
    C* c;               // +0x10
};

// Form with a type byte at +0x1a and a sub-object at +0x50.  src: reasoned name
struct Form {
    char pad000[0x1a];
    uint8_t type;       // +0x1a
    char pad01b[0x35];
};

// Array with data at +0 and count at +0x10.  src: reasoned name
struct Arr {
    Elem* data;         // +0
    char pad008[8];
    uint32_t count;     // +0x10

    Elem* begin() const { return count == 0 ? 0 : data; }
    Elem* end() const { return count == 0 ? 0 : data + count; }
};

// Scans the array for the special form.  src: reasoned name
int BSTArray_ForEach_2(Arr* self, Out* out)
{
    Elem* first = self->begin();
    Elem* last = self->end();

    if (first != last) {
    int result = 1;
    for (Elem* it = first; it != last; ++it) {
        uint32_t b = 1;
        void* elemP0 = it->p0;
        out->a->p0 = elemP0;
        out->a->f8 = it->f8;

        void* special = DAT_1459dd780;
        A* pa = out->a;
        C* c = out->c;
        if (special && pa->p0 == special) {
            Form* form = (Form*)TESForm_GetFormByNumericID(pa->f8);
            if (form && form->type == 0x40) {
                void* sub = (char*)form + 0x50;
                void** vtbl = *(void***)sub;
                if (((bool (*)(void*, void*, int))vtbl[1])(sub, *c->p0, 0))
                    *c->p8 = 1;
            }
            b = 0;
        }

        *out->b = b;
        result = (int)*out->b;
        if (result != 1)
            break;
    }
    return result;
    }
    return 1;
}
}   // namespace f4m_140c29e60

// @f4 0x140c29f50
// BSTArray<TESQuestTarget::REF_DATA *,BSTArrayHeapAllocator>::ForEach<<lambda_c0c602dd18c66440fed55adf833614e5> >   bstarray.h:712
namespace f4m_140c29f60 {
struct Item;
struct Context;

uint32_t lambda_c0c602dd_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_3(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_c0c602dd_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140c29f60

// @f4 0x140c29fc0
// BSTArray<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator>::ForEach<<lambda_ed30ce91da14e802f8a9ace4e48996fe> >   bstarray.h:712
namespace f4m_140c29fd0 {
struct Entry {
    uint64_t first;
    uint32_t second;
};

struct EntryArray {
    Entry* entries;
    uint32_t pad8;
    uint32_t padc;
    uint32_t count;
};

struct Out {
    Entry* cur;
    int* result;
    void* target;
};

extern "C" int lambda_dce3c2e4_op_call(void* target, Entry* e);

int BSTArray_ForEach_4(EntryArray* arr, Out* holder)
{
    Entry* end = nullptr;
    Entry* it = nullptr;
    if (arr->count != 0) {
        it = arr->entries;
        end = it + arr->count;
    }
    int r = 1;
    while (it != end) {
        holder->cur->first = it->first;
        holder->cur->second = it->second;
        *holder->result = lambda_dce3c2e4_op_call(holder->target, holder->cur);
        r = *holder->result;
        if (r != 1)
            break;
        ++it;
    }
    return r;
}
}   // namespace f4m_140c29fd0

// @f4 0x140c2a050
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ForEach<PipboyMapData::AddTravelLocationFunctor>   bstarray.h:700
namespace f4m_140c2a060 {
// Predicate applied to one array element; returns 1 on success.
extern int PipboyMapData_AddTravelLocationFunctor_op_call(void* context, int32_t* item);

// The game's dynamic array: heap allocator block followed by the base count.
struct ItemArray
{
    BSTArrayHeapAllocator allocator;  // data @ 0x00, capacity @ 0x08
    BSTArrayBase base;                // size @ 0x10

    int32_t* begin() const { return base.size == 0 ? 0 : static_cast<int32_t*>(allocator.data); }
    int32_t* end() const { return base.size == 0 ? 0 : static_cast<int32_t*>(allocator.data) + base.size; }
};

// BSTArray_ForEach_5: walks the array until the predicate reports a failure.
int BSTArray_ForEach_5(ItemArray* items, void* context)
{
    int32_t* it = items->begin();
    int32_t* end = items->end();
    int result = 1;
    while (it != end && (result = PipboyMapData_AddTravelLocationFunctor_op_call(context, it)) == 1)
        ++it;
    return result;
}
}   // namespace f4m_140c2a060

// @f4 0x140c2a0c0
// GridCellArray::ForEachAttachedCell<PipboyMapData::AddDoorFunctor>   gridcell.h:91
namespace f4m_140c2a0d0 {
extern "C" void* GridCellArray_Get(void* self, uint32_t a, uint32_t b);
extern "C" void TESObjectCELL_BuildLocalMapDoorList(void* self, void* a);

struct Cls_140223c40 {
    uint8_t unk00[0x10];
    uint32_t count;
};

extern "C" int GridCellArray_ForEachAttachedCell(Cls_140223c40* self, void** a, void* b)
{
    uint32_t eax = self->count;
    uint32_t ebp = 0;
    if (eax != 0) {
        do {
            uint32_t ebx = 0;
            if (eax != 0) {
                do {
                    void* rax = GridCellArray_Get(self, ebp, ebx);
                    void* rcx = *static_cast<void**>(rax);
                    if (rcx != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x44) == 8) {
                        if (b != nullptr) {
                            if (b != rcx) {
                                goto next;
                            }
                            b = nullptr;
                        }
                        TESObjectCELL_BuildLocalMapDoorList(rcx, *a);
                    }
                next:
                    ++ebx;
                } while (ebx < self->count);
            }
            eax = self->count;
            ++ebp;
        } while (ebp < eax);
    }
    return 1;
}
}   // namespace f4m_140c2a0d0

// @f4 0x140c2a160
// BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MapMarkerData const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1505
namespace f4m_140c2a170 {
extern "C" uint32_t lambda_9253dbdd_op_call(void* visitor, uint64_t key, uint64_t val);

struct _140c2a170_Entry {
    uint64_t key;
    uint64_t val;
    _140c2a170_Entry* next;
};

struct _140c2a170_Iter {
    _140c2a170_Entry* cur;
    _140c2a170_Entry* end;

    _140c2a170_Iter(_140c2a170_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140c2a170_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _140c2a170_Entry* entries;

    _140c2a170_Iter Begin() const {
        return _140c2a170_Iter(entries, cap);
    }

    _140c2a170_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void _140c2a170_TraverseEntries(_140c2a170_Table* table, void* visitor) {
    _140c2a170_Iter it = table->Begin();
    _140c2a170_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_9253dbdd_op_call(visitor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_140c2a170

// @f4 0x140c2a240
// BGSLocation::ForEachSpecialRef<<lambda_ab494eda68996b2ee6fa153a8de869ea> >   bgslocation.h:362
namespace f4m_140c2a250 {
struct Item
{
    uint64_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
};

struct Pair
{
    uint64_t first;
    uint32_t second;
    uint32_t third;
};

struct ItemList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    Item& operator[](uint32_t index) const { return static_cast<Item*>(allocator.data)[index]; }
};

struct PairList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    Pair* begin() const { return base.size == 0 ? 0 : static_cast<Pair*>(allocator.data); }
    Pair* end() const { return base.size == 0 ? 0 : static_cast<Pair*>(allocator.data) + base.size; }
};

struct Container
{
    uint8_t gap0[0x80];
    ItemList items;
    uint8_t gap1[0x38];
    PairList pairs;
};

extern int lambda_ab494eda_op_call(void* context, const void* item);

// Passes every element of two lists to a callee, stopping at the first result that is not 1.
int BGSLocation_ForEachSpecialRef(Container* container, void* context)
{
    int result = 1;
    uint32_t count = container->items.base.size;
    for (uint32_t index = 0; index < count && result == 1; ++index) {
        Item* entries = static_cast<Item*>(container->items.allocator.data);
        result = lambda_ab494eda_op_call(context, entries + index);
    }
    if (result == 1) {
        Item item = { 0, 0, 0, 0x7fff7fff };
        for (Pair* pair = container->pairs.begin(), *end = container->pairs.end(); pair != end; ++pair) {
            item.first = pair->first;
            item.second = pair->second;
            result = lambda_ab494eda_op_call(context, &item);
            if (result != 1)
                break;
        }
    }
    return result;
}
}   // namespace f4m_140c2a250

// @f4 0x140c2a330
// BGSLocation::ForEachSpecialRef<<lambda_dce3c2e47ac3a8c08604a10971c43ac9> >   bgslocation.h:362
namespace f4m_140c2a340 {
struct Item
{
    uint64_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
};

struct Pair
{
    uint64_t first;
    uint32_t second;
    uint32_t third;
};

struct ItemList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    Item& operator[](uint32_t index) const { return static_cast<Item*>(allocator.data)[index]; }
};

struct PairList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    Pair* begin() const { return base.size == 0 ? 0 : static_cast<Pair*>(allocator.data); }
    Pair* end() const { return base.size == 0 ? 0 : static_cast<Pair*>(allocator.data) + base.size; }
};

struct Container
{
    uint8_t gap0[0x80];
    ItemList items;
    uint8_t gap1[0x38];
    PairList pairs;
};

extern int lambda_dce3c2e4_op_call(void* context, const void* item);

// Passes every element of two lists to a callee, stopping at the first result that is not 1.
int BGSLocation_ForEachSpecialRef_2(Container* container, void* context)
{
    int result = 1;
    uint32_t count = container->items.base.size;
    for (uint32_t index = 0; index < count && result == 1; ++index) {
        Item* entries = static_cast<Item*>(container->items.allocator.data);
        result = lambda_dce3c2e4_op_call(context, entries + index);
    }
    if (result == 1) {
        Item item = { 0, 0, 0, 0x7fff7fff };
        for (Pair* pair = container->pairs.begin(), *end = container->pairs.end(); pair != end; ++pair) {
            item.first = pair->first;
            item.second = pair->second;
            result = lambda_dce3c2e4_op_call(context, &item);
            if (result != 1)
                break;
        }
    }
    return result;
}
}   // namespace f4m_140c2a340

// @f4 0x140c2a420
// BGSLocation::ForEachSpecialRef<<lambda_f6114e888cdff5f161397da877388832> >   bgslocation.h:362
namespace f4m_140c2a430 {
struct HandlerInterface {
    virtual void Unk00();
    virtual bool Unk01(void* target, uint32_t flags);
};

struct FormStandIn {
    void* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    HandlerInterface handler;
};

struct Entry {
    void* key;
    uint32_t formID;
    uint32_t unk0C;
    int16_t minValue;
    int16_t maxValue;
    uint32_t unk14;
};

struct VisitContext {
    void** target;
    bool* found;
};

struct EntryVisitor {
    Entry* entry;
    uint32_t* result;
    VisitContext* context;
};

struct EntryList {
    void* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
};

extern void* DAT_1459dd780;
FormStandIn* TESForm_GetFormByNumericID(uint32_t formID);
void BSTArray_ForEach_2(EntryList* list, EntryVisitor* visitor);

static inline uint32_t VisitEntry(const Entry& entry, VisitContext* context)
{
    uint32_t result = 1;
    if (DAT_1459dd780 && entry.key == DAT_1459dd780) {
        FormStandIn* form = TESForm_GetFormByNumericID(entry.formID);
        if (form && form->formType == 0x40) {
            if (form->handler.Unk01(*context->target, 0)) {
                *context->found = true;
            }
        }
        result = 0;
    }
    return result;
}

struct Owner {
    void* vtable;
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
    Entry* entries;
    uint32_t entryCapacity;
    uint32_t pad8C;
    uint32_t entryCount;
    uint32_t pad94;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    EntryList list;

    uint32_t BGSLocation_ForEachSpecialRef_3(VisitContext* context);
};

uint32_t Owner::BGSLocation_ForEachSpecialRef_3(VisitContext* context)
{
    uint32_t result = 1;
    uint32_t count = entryCount;
    for (uint32_t i = 0; i < count && result == 1; ++i) {
        result = VisitEntry(entries[i], context);
    }
    if (result == 1) {
        Entry temp;
        temp.key = 0;
        temp.formID = 0;
        temp.unk0C = 0;
        temp.minValue = 0x7fff;
        temp.maxValue = 0x7fff;
        EntryVisitor visitor;
        visitor.entry = &temp;
        visitor.result = &result;
        visitor.context = context;
        BSTArray_ForEach_2(&list, &visitor);
    }
    return result;
}
}   // namespace f4m_140c2a430

// @f4 0x140c2a550
// BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MapMarkerData const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:342
namespace f4m_140c2a560 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_140c2a560

// @f4 0x140c2a5c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle   bstscattertable.h:342
namespace f4m_140c2a5d0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_2(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140c2a5d0

// @f4 0x140c2a630
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle   bstscattertable.h:342
namespace f4m_140c2a640 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_GetAt_3(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140c2a640

// @f4 0x140c2a750
// PipboyObject::GetMember<PipboyPrimitiveValue<float> >   pipboyobject.h:102
namespace f4m_140c2a760 {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140c2a760 { uint64_t key; void* value; ScatterEntry_140c2a760* next; };

struct ScatterTable_140c2a760 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140c2a760* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140c2a760* entries;

    __forceinline ScatterEntry_140c2a760* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        ScatterEntry_140c2a760* result = 0;
        if (entries) {
            ScatterEntry_140c2a760* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140c2a760 {
    uint8_t pad0[0x20];
    ScatterTable_140c2a760 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140c2a760(Owner_140c2a760* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140c2a760* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140c2a760

// @f4 0x140c2a7e0
// PipboyObject::GetMember<PipboyPrimitiveValue<BSStringT<char,-1,DynamicMemoryManagementPol> > >   pipboyobject.h:102
namespace f4m_140c2a7f0 {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140c2a7f0 { uint64_t key; void* value; ScatterEntry_140c2a7f0* next; };

struct ScatterTable_140c2a7f0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140c2a7f0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140c2a7f0* entries;

    __forceinline ScatterEntry_140c2a7f0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        ScatterEntry_140c2a7f0* result = 0;
        if (entries) {
            ScatterEntry_140c2a7f0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140c2a7f0 {
    uint8_t pad0[0x20];
    ScatterTable_140c2a7f0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140c2a7f0(Owner_140c2a7f0* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140c2a7f0* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140c2a7f0

// @f4 0x140c2a870
// PipboyObject::GetMember<PipboyObject>   pipboyobject.h:102
namespace f4m_140c2a880 {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140c2a880 { uint64_t key; void* value; ScatterEntry_140c2a880* next; };

struct ScatterTable_140c2a880 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140c2a880* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140c2a880* entries;

    __forceinline ScatterEntry_140c2a880* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        ScatterEntry_140c2a880* result = 0;
        if (entries) {
            ScatterEntry_140c2a880* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140c2a880 {
    uint8_t pad0[0x20];
    ScatterTable_140c2a880 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140c2a880(Owner_140c2a880* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140c2a880* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140c2a880

// @f4 0x140c2a900
// PipboyObject::GetPrimitiveMember<unsigned char>   pipboyobject.h:126
namespace f4m_140c2a910 {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140c2a910 { uint64_t key; void* value; ScatterEntry_140c2a910* next; };

struct ScatterTable_140c2a910 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140c2a910* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140c2a910* entries;

    __forceinline ScatterEntry_140c2a910* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        ScatterEntry_140c2a910* result = 0;
        if (entries) {
            ScatterEntry_140c2a910* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140c2a910 {
    uint8_t pad0[0x20];
    ScatterTable_140c2a910 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140c2a910(Owner_140c2a910* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140c2a910* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140c2a910

// @f4 0x140c2a990
// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerUpdateEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140c2a9a0 {
extern unsigned char DAT_145a697c0[];
extern void* DAT_145a697b0;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDM_InitSDM(void* apArg1)
{
    if (DAT_145a697b0 == 0)
    {
        DAT_145a697b0 = BSTGlobalEvent_EventSource_ctor(DAT_145a697c0, apArg1);
    }
}
}   // namespace f4m_140c2a9a0

// @f4 0x140c2a9c0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerUpdateEvent> > > >::InitSDM<BSTGlobalEvent::KillSDMEvent   bstsingleton.h:111
namespace f4m_140c2a9d0 {
extern unsigned char DAT_145a697c0[];
extern void* DAT_145a697b0;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM(void* apArg1)
{
    if (DAT_145a697b0 == 0)
    {
        DAT_145a697b0 = BSTGlobalEvent_EventSource_ctor(DAT_145a697c0, apArg1);
    }
}
}   // namespace f4m_140c2a9d0

// @f4 0x140c2a9f0
// IsInArray<BSTEventSink<BGSActorCellEvent> *,ArrayEqualFunctor<BSTEventSink<BGSActorCellEvent> *,BSTEventSink<BGSActorCellEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BGSActorCellEvent> *>   bstarrayalg.h:305
namespace f4m_140c2aa00 {
struct BSTEventSinkBGSActorCellEvent;  // BSTEventSink<BGSActorCellEvent>

// BSTArray<BSTEventSink<BGSActorCellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorCellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSActorCellEvent>*, BSTEventSink<BGSActorCellEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSActorCellEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSActorCellEvent* a, const BSTEventSinkBGSActorCellEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBGSActorCellEventPtrArray& array, BSTEventSinkBGSActorCellEvent*& key, BSTEventSinkBGSActorCellEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSActorCellEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c2aa00

// @f4 0x140c2aa50
// IsInArray<BSTEventSink<BGSActorCellEvent> *,BSTArrayHeapAllocator,BSTEventSink<BGSActorCellEvent> *>   bstarrayalg.h:310
namespace f4m_140c2aa60 {
struct BSTEventSinkBGSActorCellEvent;  // BSTEventSink<BGSActorCellEvent>

// BSTArray<BSTEventSink<BGSActorCellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorCellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBGSActorCellEventPtrArray& array, BSTEventSinkBGSActorCellEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSActorCellEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c2aa60

// @f4 0x140c2aab0
// IsInArray<BSTEventSink<PlayerUpdateEvent> *,ArrayEqualFunctor<BSTEventSink<PlayerUpdateEvent> *,BSTEventSink<PlayerUpdateEvent> *>,BSTArrayHeapAllocator,BSTEventSink<PlayerUpdateEvent> *>   bstarrayalg.h:305
namespace f4m_140c2aac0 {
struct BSTEventSinkPlayerUpdateEvent;  // BSTEventSink<PlayerUpdateEvent>

// BSTArray<BSTEventSink<PlayerUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PlayerUpdateEvent>*, BSTEventSink<PlayerUpdateEvent>*>: tells whether two items are the same.
struct BSTEventSinkPlayerUpdateEventEqualFunctor {
    bool operator()(const BSTEventSinkPlayerUpdateEvent* a, const BSTEventSinkPlayerUpdateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPlayerUpdateEventPtrArray& array, BSTEventSinkPlayerUpdateEvent*& key, BSTEventSinkPlayerUpdateEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPlayerUpdateEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c2aac0

// @f4 0x140c2ab10
// IsInArray<BSTEventSink<PlayerUpdateEvent> *,BSTArrayHeapAllocator,BSTEventSink<PlayerUpdateEvent> *>   bstarrayalg.h:310
namespace f4m_140c2ab20 {
struct BSTEventSinkPlayerUpdateEvent;  // BSTEventSink<PlayerUpdateEvent>

// BSTArray<BSTEventSink<PlayerUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPlayerUpdateEventPtrArray& array, BSTEventSinkPlayerUpdateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPlayerUpdateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c2ab20

// @f4 0x140c2ab70
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSetKeyValuePolicy,BSTScatterTable   bstscattertable.h:962
namespace f4m_140c2ab80 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140c2ab80

// @f4 0x140c2ac30
// BSTGlobalEvent::RegisterSink<PlayerUpdateEvent>   bstglobalevent.h:58
namespace f4m_140c2ac40 {
struct Manager140c2ac40 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140c2ac40 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140c2ac40* DAT_145a697b0;
extern Source140c2ac40* DAT_1458cec18;
extern char DAT_145a697c0[];
Manager140c2ac40* BSTGlobalEvent_EventSource_ctor(void* storage, void* source);
void BSTEventSource_RegisterSink(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_RegisterSink(void* item)
{
    Manager140c2ac40* manager = DAT_145a697b0;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor(DAT_145a697c0, DAT_1458cec18->data);
        DAT_145a697b0 = manager;
    }
    BSTEventSource_RegisterSink(manager->items, item);
}
}   // namespace f4m_140c2ac40

// @f4 0x140c2ac80
// BSBinarySerializer::Serialize<unsigned char>   bsbinaryserializer.h:46
namespace f4m_140c2ac90 {
void BSByteBuffer_Write(void* target, void* argument, uint32_t mode);

// src: reasoned name (passes the object held at offset 0 and its argument to BSByteBuffer_Write with mode 1, then answers 1).
uint32_t BSBinarySerializer_Serialize(void** holder, void* argument)
{
    BSByteBuffer_Write(*holder, argument, 1);
    return 1;
}
}   // namespace f4m_140c2ac90

// @f4 0x140c2aca0
// BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MapMarkerData const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:438
namespace f4m_140c2acb0 {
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
extern "C" void               BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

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
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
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
}   // namespace f4m_140c2acb0

// @f4 0x140c2ae10
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle   bstscattertable.h:438
namespace f4m_140c2ae20 {
struct ScatterEntry_140c2ae20 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_140c2ae20* next;

    ScatterEntry_140c2ae20(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry_140c2ae20* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140c2ae20;
extern ScatterEntry_140c2ae20* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_140c2ae20* table, ScatterEntry_140c2ae20* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140c2ae20 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140c2ae20* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_140c2ae20* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable_140c2ae20::InsertEntry(ScatterEntry_140c2ae20* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140c2ae20* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140c2ae20(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140c2ae20* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140c2ae20* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_140c2ae20* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140c2ae20(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140c2ae20), entry, sizeof(ScatterEntry_140c2ae20));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140c2ae20(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c2ae20

// @f4 0x140c2af80
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSetKeyValuePolicy,BSTScatterTab   bstscattertable.h:438
namespace f4m_140c2af90 {
struct HandleKey_140c2af90 {
    uint32_t raw;
    HandleKey_140c2af90() : raw(0) {}
    HandleKey_140c2af90(const HandleKey_140c2af90& o) : raw(o.raw) {}
};

struct ScatterEntry_140c2af90 {
    HandleKey_140c2af90 key;
    ScatterEntry_140c2af90* next;
    ScatterEntry_140c2af90(const HandleKey_140c2af90& newKey, ScatterEntry_140c2af90* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140c2af90;
extern ScatterEntry_140c2af90* BSTScatterTableKernel_GetNewEntry_3(ScatterTable_140c2af90* table, ScatterEntry_140c2af90* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140c2af90 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140c2af90* sentinel;
    bool SetAt(ScatterEntry_140c2af90* entries, uint32_t hash, const HandleKey_140c2af90* key);
};

// src: PC_PDB_2019 0x140c2af90
bool ScatterTable_140c2af90::SetAt(ScatterEntry_140c2af90* entries, uint32_t hash, const HandleKey_140c2af90* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_140c2af90* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140c2af90(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140c2af90* cur = entry;
            do {
                if (cur->key.raw == key->raw) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140c2af90* freeEntry = BSTScatterTableKernel_GetNewEntry_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.raw, 0);
                    ScatterEntry_140c2af90* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140c2af90(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140c2af90), entry, sizeof(ScatterEntry_140c2af90));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140c2af90(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c2af90

// @f4 0x140c2b0b0
// BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MapMarkerData const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1058
namespace f4m_140c2b0c0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_140c2b0c0

// @f4 0x140c2b140
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:1058
namespace f4m_140c2b150 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_2(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_2(object);
}
}   // namespace f4m_140c2b150

// @f4 0x140c2b1d0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSetKeyValuePolicy,BSTScatterTable   bstscattertable.h:1058
namespace f4m_140c2b1e0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_3(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_3(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_3(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_3(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_3(object);
}
}   // namespace f4m_140c2b1e0

// @f4 0x140c2b290
// BGSQuestObjective::VisitTargets<PipboyMapData::UpdateQuestTargetFunctor>   bgsquestobjective.h:77
namespace f4m_140c2b2a0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }
    private:
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Calls the functor on each item until it returns Stop.
    template <class F>
    void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            const BSContainer::ForEachResult eResult = arFunctor.lambda_c0c602dd_op_call(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
    }
};

// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

class TESObjectREFR;

// src: reasoned (a quest target: the references it currently points at in an array at 0x20)
class TESQuestTarget
{
public:
    char cData[0x20];
    BSTArray<TESObjectREFR*> kTargetRefs;   // 0x20
};

namespace PipboyMapData
{
    class UpdateQuestTargetFunctor;
}

// Passes each target reference on to the caller's functor.
template <class F>
struct QuestTargetRefVisitor
{
    explicit QuestTargetRefVisitor(F& arFunctor) : rFunctor(arFunctor) {}
    BSContainer::ForEachResult lambda_c0c602dd_op_call(TESObjectREFR* apRef) throw();   // calls the functor

    F& rFunctor;
};

// src: PC_PDB_2019 (BGSQuestObjective: its targets at 0x10, their count at 0x18)
class BGSQuestObjective
{
public:
    template <class F>
    void VisitTargets(F& arFunc);

    char cData[0x10];
    TESQuestTarget** ppTargets;   // 0x10
    unsigned int uiNumTargets;    // 0x18
};

// Calls the functor on every reference of every target, each target under the quest memory context.
// src: PC_PDB_2019 0x140c2b2a0
template <class F>
void BGSQuestObjective::VisitTargets(F& arFunc)
{
    unsigned int i = 0;
    if (i < uiNumTargets)
    {
        QuestTargetRefVisitor<F> kVisitor(arFunc);
        do
        {
            TESQuestTarget* pTarget = ppTargets[i];
            ScopedMemoryContext kContext(0x42);
            pTarget->kTargetRefs.ForEach(kVisitor);
            ++i;
        } while (i < uiNumTargets);
    }
}

template void BGSQuestObjective::VisitTargets<PipboyMapData::UpdateQuestTargetFunctor>(PipboyMapData::UpdateQuestTargetFunctor& arFunc);
}   // namespace f4m_140c2b2a0

// @f4 0x140c2b370
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_203712f3aa68aac3e863990ca400c297>,0>,std::allocator<std::_Func_class<bool,bool,bool,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,   xmemory0:22
namespace f4m_140c2b380 {
// std_Allocate: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140c2b380 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140c2b380(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140c2b380* std_Allocate(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140c2b380) < a_count ||
               (block = HeapAllocate_140c2b380(a_count * sizeof(Item_140c2b380))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140c2b380*>(block);
}
}   // namespace f4m_140c2b380

// @f4 0x140c2b3e0
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_b1f3e94a04102192b8a81cc79fdbb6e3>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,boo   xmemory0:22
namespace f4m_140c2b3f0 {
// std_Allocate_2: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140c2b3f0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140c2b3f0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140c2b3f0* std_Allocate_2(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140c2b3f0) < a_count ||
               (block = HeapAllocate_140c2b3f0(a_count * sizeof(Item_140c2b3f0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140c2b3f0*>(block);
}
}   // namespace f4m_140c2b3f0

// @f4 0x140c2b450
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_c0f98d04dfd33769154d1d2c08802bf4>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,boo   xmemory0:22
namespace f4m_140c2b460 {
// std_Allocate_3: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140c2b460 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140c2b460(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140c2b460* std_Allocate_3(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140c2b460) < a_count ||
               (block = HeapAllocate_140c2b460(a_count * sizeof(Item_140c2b460))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140c2b460*>(block);
}
}   // namespace f4m_140c2b460

// @f4 0x140c2b4c0
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_d254e71fa71d5b987fec9a73c37299ca>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,boo   xmemory0:22
namespace f4m_140c2b4d0 {
// std_Allocate_4: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140c2b4d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140c2b4d0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140c2b4d0* std_Allocate_4(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140c2b4d0) < a_count ||
               (block = HeapAllocate_140c2b4d0(a_count * sizeof(Item_140c2b4d0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140c2b4d0*>(block);
}
}   // namespace f4m_140c2b4d0

// @f4 0x140c2b530
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_ed11d247ed2a6d04fca7da0c6a8f81a7>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,boo   xmemory0:22
namespace f4m_140c2b540 {
// std_Allocate_5: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140c2b540 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140c2b540(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140c2b540* std_Allocate_5(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140c2b540) < a_count ||
               (block = HeapAllocate_140c2b540(a_count * sizeof(Item_140c2b540))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140c2b540*>(block);
}
}   // namespace f4m_140c2b540

// @f4 0x140c2ba60
// BSTArray<BSTEventSink<PlayerUpdateEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<PlayerUpdateEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140c2ba70 {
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
}   // namespace f4m_140c2ba70

// @f4 0x140c2bb50
// BSTEventSource<PlayerUpdateEvent>::BSTEventSource<PlayerUpdateEvent>   bstevent.h:126
namespace f4m_140c2bb60 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140C2BB60 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140C2BB60();
};

// Starts unlocked with empty lists.
LockedLists140C2BB60::LockedLists140C2BB60() : flag(false)
{
}
}   // namespace f4m_140c2bb60

// @f4 0x140c2c290
// PipboyPrimitiveValue<unsigned char>::PipboyPrimitiveValue<unsigned char>   pipboyprimitivevalue.h:72
namespace f4m_140c2c2a0 {
void PipboyValue_ctor(char*, void*);
extern char DAT_142d2b650[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_ctor(char* arg0, uint8_t arg1, void* arg2)
{
    PipboyValue_ctor(arg0, arg2);
    *reinterpret_cast<uint8_t*>((arg0 + 0x18)) = arg1;
    *reinterpret_cast<char**>(arg0) = DAT_142d2b650;
    return arg0;
}
}   // namespace f4m_140c2c2a0

// @f4 0x140c2c380
// PipboyPrimitiveValue<BGSLocalizedString>::PipboyPrimitiveValue<BGSLocalizedString>   pipboyprimitivevalue.h:72
namespace f4m_140c2c390 {
void PipboyValue_ctor(char*, void*);
void BSFixedStringCS_ctor_2(char*, void*);
void BSFixedStringCS_dtor(void*);
extern char DAT_142d2b618[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_ctor_2(char* arg0, void* arg1, void* arg2)
{
    PipboyValue_ctor(arg0, arg2);
    *reinterpret_cast<char**>(arg0) = DAT_142d2b618;
    BSFixedStringCS_ctor_2((arg0 + 0x18), arg1);
    BSFixedStringCS_dtor(arg1);
    return arg0;
}
}   // namespace f4m_140c2c390

// @f4 0x140c2c420
// PipboyThrottleSettings<float>::PipboyThrottleSettings<float>   pipboyprimitivethrottledvalue.h:44
namespace f4m_140c2c430 {
// src: PC_PDB_2019 0x140c2c430
// Game/Interface/PipboyMapData.cpp

template <class T>
struct PipboyThrottleSettings
{
	PipboyThrottleSettings() throw();

	float DelayMs;
	std::function<bool (T, T)> Predicate;
};

template <>
PipboyThrottleSettings<float>::PipboyThrottleSettings() throw()
{
	DelayMs = -1.0f;
	Predicate = nullptr;
}
}   // namespace f4m_140c2c430

// @f4 0x140c2c6c0
// std::function<bool __cdecl(unsigned char,unsigned char)>::function<bool __cdecl(unsigned char,unsigned char)>   functional:570
namespace f4m_140c2c6d0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* std_function_ctor(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x18));
    if (value1 == 0) {
        *reinterpret_cast<char**>((arg0 + 0x18)) = value1;
        return arg0;
    }
    char* value2 = *reinterpret_cast<char**>(value1);
    if (value1 == arg1) {
        char* result4 = (*reinterpret_cast<char* (***)(char*, char*)>(value1))[0](value1, arg0);
        *reinterpret_cast<char**>((arg0 + 0x18)) = result4;
        return arg0;
    }
    char* result3 = (*reinterpret_cast<char* (***)(char*, uint32_t)>(value1))[0](value1, 0);
    *reinterpret_cast<char**>((arg0 + 0x18)) = result3;
    return arg0;
}
}   // namespace f4m_140c2c6d0

// @f4 0x140c2c720
// std::function<bool __cdecl(float,float)>::function<bool __cdecl(float,float)>   functional:570
namespace f4m_140c2c730 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* std_function_ctor_2(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x18));
    if (value1 == 0) {
        *reinterpret_cast<char**>((arg0 + 0x18)) = value1;
        return arg0;
    }
    char* value2 = *reinterpret_cast<char**>(value1);
    if (value1 == arg1) {
        char* result4 = (*reinterpret_cast<char* (***)(char*, char*)>(value1))[0](value1, arg0);
        *reinterpret_cast<char**>((arg0 + 0x18)) = result4;
        return arg0;
    }
    char* result3 = (*reinterpret_cast<char* (***)(char*, uint32_t)>(value1))[0](value1, 0);
    *reinterpret_cast<char**>((arg0 + 0x18)) = result3;
    return arg0;
}
}   // namespace f4m_140c2c730

// @f4 0x140c2c780
// std::function<bool __cdecl(bool,bool)>::function<bool __cdecl(bool,bool)>   functional:570
namespace f4m_140c2c790 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* std_function_ctor_3(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x18));
    if (value1 == 0) {
        *reinterpret_cast<char**>((arg0 + 0x18)) = value1;
        return arg0;
    }
    char* value2 = *reinterpret_cast<char**>(value1);
    if (value1 == arg1) {
        char* result4 = (*reinterpret_cast<char* (***)(char*, char*)>(value1))[0](value1, arg0);
        *reinterpret_cast<char**>((arg0 + 0x18)) = result4;
        return arg0;
    }
    char* result3 = (*reinterpret_cast<char* (***)(char*, uint32_t)>(value1))[0](value1, 0);
    *reinterpret_cast<char**>((arg0 + 0x18)) = result3;
    return arg0;
}
}   // namespace f4m_140c2c790

// @f4 0x140c2c800
// BSScrapList<NiPointer<TESObjectREFR> >::~BSScrapList<NiPointer<TESObjectREFR> >
namespace f4m_140c2c810 {
extern "C" void BSTList_Clear(void* self);
extern "C" void MemoryManager_UpdateInitState(void* lock, void* owner);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void ScrapHeap_Deallocate(void* heap, void* ptr);
extern "C" int32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void BSScrapList_dtor(void* self)
{
    BSTList_Clear(self);
    void* ptr = *reinterpret_cast<void**>(self);
    if (ptr != nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
        ScrapHeap_Deallocate(heap, ptr);
        *reinterpret_cast<void**>(self) = nullptr;
    }
}
}   // namespace f4m_140c2c810

// @f4 0x140c2c860
// BSTArray<BSTEventSink<PlayerUpdateEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<PlayerUpdateEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140c2c870 {
struct BSTEventSinkPlayerUpdateEvent;  // BSTEventSink<PlayerUpdateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerUpdateEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140c2c870

// @f4 0x140c2c8a0
// BSTEventSource<PlayerUpdateEvent>::~BSTEventSource<PlayerUpdateEvent>
namespace f4m_140c2c8b0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140c2c8b0

// @f4 0x140c2c940
// BSTList<NiPointer<TESObjectREFR>,BSTListScrapAllocator>::~BSTList<NiPointer<TESObjectREFR>,BSTListScrapAllocator>   bstlist.inl:138
namespace f4m_140c2c950 {
// Global state and the manager object used by the free path.
extern "C" {
    extern int DAT_1438cce00;
    extern char DAT_1438cc980;
}

extern "C" void BSTList_Clear(void* a);
extern "C" void MemoryManager_UpdateInitState(void* a, int* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* a);
extern "C" void ScrapHeap_Deallocate(void* a, void* b);

struct Obj {
    void* ptr;
};

void BSTList_dtor(Obj* self)
{
    BSTList_Clear(self);
    void* p = self->ptr;
    if (p)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* mgr = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
        ScrapHeap_Deallocate(mgr, p);
        self->ptr = 0;
    }
}
}   // namespace f4m_140c2c950

// @f4 0x140c2c9d0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSetKeyValuePolicy,BSTScatterTable   bstscattertable.h:1024
namespace f4m_140c2c9e0 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_4(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_4(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_140c2c9e0

// @f4 0x140c2cb20
// BSTGlobalEvent::EventSource<PlayerUpdateEvent>::~EventSource<PlayerUpdateEvent>
namespace f4m_140c2cb30 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a697b0;

struct EventSource140c2cb30 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140c2cb30::BSTGlobalEvent_EventSource_dtor()
{
    BSTEventSource_dtor(source);
    vftable = DAT_142c4b900;
    DAT_145a697b0 = NULL;
}
}   // namespace f4m_140c2cb30

// @f4 0x140c2cb50
// PipboyPrimitiveThrottledValue<unsigned char>::~PipboyPrimitiveThrottledValue<unsigned char>   pipboyprimitivethrottledvalue.h:101
namespace f4m_140c2cb60 {
extern "C" void* DAT_142d2b9b8;
extern "C" void* DAT_142d2b9f0;
extern "C" void* DAT_142d2b650;
extern "C" uint32_t PipboyValue_GetId();
extern "C" void PipboyThrottleManager_Unregister(void* self, void* ptr, uint32_t value);
extern "C" void PipboyValue_dtor(void* self);

struct FUN_140c2cb60_Struct {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* vtable20;
    void* unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    void* unk68;
};

extern "C" void PipboyPrimitiveThrottledValue_dtor(FUN_140c2cb60_Struct* self)
{
    self->vtable = &DAT_142d2b9b8;
    self->vtable20 = &DAT_142d2b9f0;
    uint32_t value = PipboyValue_GetId();
    PipboyThrottleManager_Unregister(self->unk28, &self->vtable20, value);

    void* p = self->unk68;
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 0x50;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        uint8_t flag = (p != base) ? 1 : 0;
        typedef void (*Fn)(void*, uint8_t);
        reinterpret_cast<Fn>(vt[4])(p, flag);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }

    void* q = *reinterpret_cast<void**>(base + 0x18);
    if (q != nullptr) {
        void** vt = *reinterpret_cast<void***>(q);
        uint8_t flag = (q != base) ? 1 : 0;
        typedef void (*Fn)(void*, uint8_t);
        reinterpret_cast<Fn>(vt[4])(q, flag);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }

    self->vtable = &DAT_142d2b650;
    PipboyValue_dtor(self);
}
}   // namespace f4m_140c2cb60

// @f4 0x140c2cbf0
// PipboyPrimitiveThrottledValue<float>::~PipboyPrimitiveThrottledValue<float>   pipboyprimitivethrottledvalue.h:101
namespace f4m_140c2cc00 {
extern "C" void* DAT_142d2b970;
extern "C" void* DAT_142d2b9a8;
extern "C" void* DAT_142d2a6c0;
extern "C" uint32_t PipboyValue_GetId(void* self);
extern "C" void PipboyThrottleManager_Unregister(void* a, void* b, uint32_t c);
extern "C" void PipboyValue_dtor(void* self);

struct Cls_140c2cc00 {
    void* vtable;
    uint8_t unk08[0x18];
    void* vtable20;
    void* unk28;
    uint8_t unk30[0x20];
    void* unk50;
    uint8_t unk58[0x10];
    void* unk68;
};

extern "C" void PipboyPrimitiveThrottledValue_dtor_2(Cls_140c2cc00* self)
{
    self->vtable = &DAT_142d2b970;
    self->vtable20 = &DAT_142d2b9a8;
    uint32_t v = PipboyValue_GetId(self);
    PipboyThrottleManager_Unregister(self->unk28, &self->vtable20, v);
    void* p = self->unk68;
    void* base = &self->unk50;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        bool flag = (p != base);
        reinterpret_cast<void(*)(void*, bool)>(vt[4])(p, flag);
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(base) + 0x18) = nullptr;
    }
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(base) + 0x18);
    if (q != nullptr) {
        void** vt = *reinterpret_cast<void***>(q);
        bool flag = (q != base);
        reinterpret_cast<void(*)(void*, bool)>(vt[4])(q, flag);
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(base) + 0x18) = nullptr;
    }
    self->vtable = &DAT_142d2a6c0;
    PipboyValue_dtor(self);
}
}   // namespace f4m_140c2cc00

// @f4 0x140c2cc90
// PipboyPrimitiveThrottledValue<bool>::~PipboyPrimitiveThrottledValue<bool>   pipboyprimitivethrottledvalue.h:101
namespace f4m_140c2cca0 {
extern "C" void* DAT_142d2ba00;
extern "C" void* DAT_142d2ba38;
extern "C" void* DAT_142d2a618;
extern "C" void PipboyValue_dtor(void* self);
extern "C" uint32_t PipboyValue_GetId();
extern "C" void PipboyThrottleManager_Unregister(void* a, void* b, uint32_t c);

struct Cls_140c2cca0 {
    void* vtbl;
    uint8_t unk08[0x18];
    void* unk20;
    void* unk28;
    uint8_t unk30[0x20];
    uint8_t unk50[0x18];
    void* unk68;
};

extern "C" void PipboyPrimitiveThrottledValue_dtor_3(Cls_140c2cca0* self)
{
    self->vtbl = &DAT_142d2ba00;
    self->unk20 = &DAT_142d2ba38;
    uint32_t r = PipboyValue_GetId();
    PipboyThrottleManager_Unregister(self->unk28, &self->unk20, r);
    void* rcx = self->unk68;
    uint8_t* rbx = self->unk50;
    if (rcx != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rcx);
        bool dl = (rcx != rbx);
        reinterpret_cast<void(*)(void*, bool)>(vtbl[4])(rcx, dl);
        *reinterpret_cast<void**>(rbx + 0x18) = nullptr;
    }
    void* rcx2 = *reinterpret_cast<void**>(rbx + 0x18);
    if (rcx2 != nullptr) {
        void** vtbl2 = *reinterpret_cast<void***>(rcx2);
        bool dl2 = (rcx2 != rbx);
        reinterpret_cast<void(*)(void*, bool)>(vtbl2[4])(rcx2, dl2);
        *reinterpret_cast<void**>(rbx + 0x18) = nullptr;
    }
    self->vtbl = &DAT_142d2a618;
    PipboyValue_dtor(self);
}
}   // namespace f4m_140c2cca0

// @f4 0x140c2cd40
// PipboyPrimitiveValue<BSStringT<char,-1,DynamicMemoryManagementPol> >::~PipboyPrimitiveValue<BSStringT<char,-1,DynamicMemoryManagementPol> >   pipboyprimitivevalue.h:78
namespace f4m_140c2cd50 {
extern uint8_t DAT_142d2b5e0[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void PipboyValue_dtor(uint64_t);
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void PipboyPrimitiveValue_dtor(uint64_t *argument1)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142d2b5e0);
  value1 = argument1[3];
  if (value1 != 0) {
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
    }
    MemoryManager_Deallocate((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
    argument1[3] = 0;
  }
  PipboyValue_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140c2cd50

// @f4 0x140c2cdb0
// PipboyPrimitiveValue<BGSLocalizedString>::~PipboyPrimitiveValue<BGSLocalizedString>   pipboyprimitivevalue.h:78
namespace f4m_140c2cdc0 {
void PipboyValue_dtor(char*);
void BSFixedStringCS_dtor(void*);
extern char DAT_142d2b618[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyPrimitiveValue_dtor_2(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x18) - 0x18)) = DAT_142d2b618;
    BSFixedStringCS_dtor((arg0 + 0x18));
    PipboyValue_dtor(arg0);
}
}   // namespace f4m_140c2cdc0

// @f4 0x140c2cde0
// PipboyThrottleSettings<unsigned char>::~PipboyThrottleSettings<unsigned char>
namespace f4m_140c2cdf0 {
extern "C" void PipboyThrottleSettings_dtor(void* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 8;
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(p, p != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
    void* q = *reinterpret_cast<void**>(base + 0x18);
    if (q != nullptr) {
        void** vtable = *reinterpret_cast<void***>(q);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(q, q != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
}
}   // namespace f4m_140c2cdf0

// @f4 0x140c2ce30
// PipboyThrottleSettings<float>::~PipboyThrottleSettings<float>
namespace f4m_140c2ce40 {
extern "C" void PipboyThrottleSettings_dtor_2(void* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 8;
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(p, p != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
    void* q = *reinterpret_cast<void**>(base + 0x18);
    if (q != nullptr) {
        void** vtable = *reinterpret_cast<void***>(q);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(q, q != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
}
}   // namespace f4m_140c2ce40

// @f4 0x140c2ce80
// PipboyThrottleSettings<bool>::~PipboyThrottleSettings<bool>
namespace f4m_140c2ce90 {
extern "C" void PipboyThrottleSettings_dtor_3(void* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 8;
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(p, p != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
    void* q = *reinterpret_cast<void**>(base + 0x18);
    if (q != nullptr) {
        void** vtable = *reinterpret_cast<void***>(q);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(q, q != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
}
}   // namespace f4m_140c2ce90

// @f4 0x140c2cef0
// std::_Func_class<bool,unsigned char,unsigned char,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<bool,unsigned char,unsigned char,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>   functional:516
namespace f4m_140c2cf00 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140c2cf00

// @f4 0x140c2cf20
// std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>   functional:516
namespace f4m_140c2cf30 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140c2cf30

// @f4 0x140c2cf50
// std::_Func_class<bool,bool,bool,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<bool,bool,bool,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>   functional:516
namespace f4m_140c2cf60 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_3(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140c2cf60

// @f4 0x140c2cfd0
// std::function<bool __cdecl(unsigned char,unsigned char)>::~function<bool __cdecl(unsigned char,unsigned char)>   functional:637
namespace f4m_140c2cfe0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor();
};

void ObjectStub::std_function_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_140c2cfe0

// @f4 0x140c2d020
// std::function<bool __cdecl(float,float)>::~function<bool __cdecl(float,float)>   functional:637
namespace f4m_140c2d030 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_2();
};

void ObjectStub::std_function_dtor_2()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_140c2d030

// @f4 0x140c2d070
// std::function<bool __cdecl(bool,bool)>::~function<bool __cdecl(bool,bool)>   functional:637
namespace f4m_140c2d080 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_3();
};

void ObjectStub::std_function_dtor_3()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_140c2d080

// @f4 0x140c2d0d0
// PipboyMapData::UpdateQuestTargetFunctor::~UpdateQuestTargetFunctor
namespace f4m_140c2d0e0 {
typedef std::function<void()> Callback;

// Object holding four callbacks from +0x38.
class CallbackSet {
public:
    void PipboyMapData_UpdateQuestTargetFunctor_dtor();

    uint8_t unk00[0x38];
    Callback first;   // 38
    uint64_t unk58;
    Callback second;  // 60
    uint64_t unk80;
    Callback third;   // 88
    uint64_t unka8;
    Callback fourth;  // b0
};

// Destroys the four callbacks, last member first (the member-destruction part of the owner's destructor).
void CallbackSet::PipboyMapData_UpdateQuestTargetFunctor_dtor()
{
    fourth.~Callback();
    third.~Callback();
    second.~Callback();
    first.~Callback();
}
}   // namespace f4m_140c2d0e0

// @f4 0x140c2d200
// PipboyPrimitiveValue<unsigned char>::operator=   pipboyprimitivevalue.h:87
namespace f4m_140c2d210 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_op_assign(char* arg0, uint8_t arg1)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x18));
    if (value1 != arg1) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x18)) = arg1;
        (*reinterpret_cast<void (***)(char*)>(arg0))[5](arg0);
    }
    return arg0;
}
}   // namespace f4m_140c2d210

// @f4 0x140c2d220
// PipboyPrimitiveValue<BSStringT<char,-1,DynamicMemoryManagementPol> >::operator=   pipboyprimitivevalue.h:87
namespace f4m_140c2d230 {
// src: PC_PDB_2019 0x140c2d230 (Game/Interface/PipboyMapData.cpp)

extern char DAT_1438cc980[];           // MemoryManager singleton storage (cbuffer)
extern unsigned int DAT_1438cce00;     // its initialisation fence (uiinitFence)

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

template <class CharT, int N>
class DynamicMemoryManagementPol
{
};

// src: PC_PDB_2019 (BSStringT<char,-1,DynamicMemoryManagementPol>)
template <class CharT, int N, template <class, int> class Pol>
class BSStringT : public Pol<CharT, N>
{
public:
    ~BSStringT()
    {
        CharT* p = pString;
        if (p)
        {
            MemoryManager::GetSingleton().Deallocate(p, false);
            pString = 0;
        }
    }

    const CharT* c_str() const { return pString ? pString : ""; }

    bool Set(const CharT* apString, unsigned __int64 auiMaxLen) throw();

    BSStringT& operator=(const BSStringT& arString)
    {
        Set(arString.c_str(), 0);
        return *this;
    }

    bool operator!=(const BSStringT& arString) const
    {
        const CharT* pOther = arString.c_str();
        const CharT* pMine = c_str();
        if (pOther)
        {
            if (_stricmp(pMine, pOther) == 0)
                return false;
        }
        else if (!pString)
            return false;
        return true;
    }

    CharT* pString;            // 00
    unsigned short sLen;       // 08
    unsigned short sMaxLen;    // 0A
};

// src: RTTI (PipboyValue)
class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void SetDirty() throw();   // slot 5: marks the value changed for the next Pipboy update

    PipboyValue* pParent;      // 08
    unsigned int uiID;         // 10
};

// src: RTTI (PipboyPrimitiveValue<T>)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue& operator=(T aValue) throw();

    T Value;   // 18
};

template <>
PipboyPrimitiveValue<BSStringT<char, -1, DynamicMemoryManagementPol> >&
PipboyPrimitiveValue<BSStringT<char, -1, DynamicMemoryManagementPol> >::operator=(BSStringT<char, -1, DynamicMemoryManagementPol> aValue) throw()
{
    if (Value != aValue)
    {
        Value = aValue;
        SetDirty();
    }
    return *this;
}
}   // namespace f4m_140c2d230

// @f4 0x140c2d2f0
// std::function<bool __cdecl(unsigned char,unsigned char)>::operator=   functional:705
namespace f4m_140c2d300 {
// The real std::function type lets the library's own operator=(nullptr_t) supply the body.
typedef bool (*Pred)(float, float);

std::function<bool(float, float)>& std_function_op_assign_5(std::function<bool(float, float)>* self)
{
	return self->operator=(nullptr);
}
}   // namespace f4m_140c2d300

// @f4 0x140c2d320
// std::function<bool __cdecl(float,float)>::operator=   functional:705
namespace f4m_140c2d330 {
// The part of the held object's virtual table this routine reaches.  src: reasoned name
struct HeldVtbl
{
    char pad000[0x20];
    void (*m_pfn20)(void* aSelf, bool aFlag);  // 0x20
};

// The held object.  src: reasoned name
struct Held
{
    HeldVtbl* m_pVtbl;  // 0x00
};

// The object holding it.  src: reasoned name
struct Self : Held
{
    char pad008[0x10];
    Held* m_p18;  // 0x18
};

// Releases the held object and clears it.
// src: reasoned name
Self* std_function_op_assign_6(Self* self)
{
    if (self->m_p18 != NULL)
        self->m_p18->m_pVtbl->m_pfn20(self->m_p18, self->m_p18 != self);
    memset(&self->m_p18, 0, sizeof(self->m_p18));
    return self;
}
}   // namespace f4m_140c2d330

// @f4 0x140c2d350
// std::function<bool __cdecl(bool,bool)>::operator=   functional:705
namespace f4m_140c2d360 {
int64_t * std_function_op_assign_7(int64_t *argument1)
{
  std::function<bool(bool, bool)> *self;

  self = (std::function<bool(bool, bool)> *)argument1;
  *self = nullptr;
  return argument1;
}
}   // namespace f4m_140c2d360

// @f4 0x140c2d4a0
// std::_Func_class<bool,unsigned char,unsigned char,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:516
namespace f4m_140c2d4b0 {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}

struct Impl
{
    virtual void V0();
    virtual void V1();
    virtual void DoCall(char& a2, char& a3);
};

struct Func
{
    uint8_t m_auGap00[0x18];
    Impl*   m_pImpl;   // 0x18
};

void std_Func_class_op_call(Func* self, char a2, char a3)
{
    Impl* p = self->m_pImpl;
    if (!p)
        std::_Xbad_function_call();
    p->DoCall(a2, a3);
}
}   // namespace f4m_140c2d4b0

// @f4 0x140c2d4e0
// std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:516
namespace f4m_140c2d4f0 {
// The standard library's bad-call handler.  src: shared symbol map
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_function_call();
}

// The part of the callable's virtual table this routine reaches.  src: reasoned name
struct CallableVtbl
{
    char pad000[0x10];
    void (*m_pfn10)(void* aSelf, float* a1, float* a2);  // 0x10
};

// The callable object.  src: reasoned name
struct Callable
{
    CallableVtbl* m_pVtbl;  // 0x00
};

// The object that holds the callable.  src: reasoned name
struct Self
{
    char pad000[0x18];
    Callable* m_p18;  // 0x18
};

// Invokes the held callable with the two values.
// src: reasoned name
void std_Func_class_op_call_2(Self* self, float a1, float a2)
{
    Callable* callable = self->m_p18;
    if (callable == NULL)
        std::_Xbad_function_call();

    callable->m_pVtbl->m_pfn10(callable, &a1, &a2);
}
}   // namespace f4m_140c2d4f0

// @f4 0x140c2d520
// std::_Func_class<bool,bool,bool,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:516
namespace f4m_140c2d530 {
// A std::function-style holder keeps its inline words first and the target at 0x18.
// src: reasoned name — the layout and the bad_function_call check identify a stored callable.
struct ByteCallbackTarget {
    virtual void* Clone(void*) = 0;
    virtual void* Relocate(void*) = 0;
    virtual void Invoke(uint8_t&, uint8_t&) = 0;
};

class ByteEventCallback {
    void* inlineStorage[3];
    ByteCallbackTarget* target;

public:
    // src: reasoned name — forwards two byte values by reference to the stored target.
    void Dispatch(uint8_t first, uint8_t second) const;
};

void ByteEventCallback::Dispatch(uint8_t first, uint8_t second) const
{
    if (!target)
        std::_Xbad_function_call();
    target->Invoke(first, second);
}
}   // namespace f4m_140c2d530

// @f4 0x140c2d5d0
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_140c2d5e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c2d5e0

// @f4 0x140c2d620
// BSTGlobalEvent::EventSource<PlayerUpdateEvent>::`scalar deleting destructor'
namespace f4m_140c2d630 {
extern void* DAT_145a697b0;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfPlayerUpdateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfPlayerUpdateEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a697b0 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140c2d630

// @f4 0x140c2d690
// PipboyPrimitiveThrottledValue<unsigned char>::`scalar deleting destructor'
namespace f4m_140c2d6a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class T> class PipboyPrimitiveThrottledValue;

void PipboyPrimitiveThrottledValue_dtor(PipboyPrimitiveThrottledValue<unsigned char>* object);  // PipboyPrimitiveThrottledValue<unsigned char>'s destructor

// src: RTTI (slot 0 of PipboyPrimitiveThrottledValue<unsigned char>'s vtable, .?AV?$PipboyPrimitiveThrottledValue@E@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyPrimitiveThrottledValue<unsigned char>* object, unsigned int flags)
{
    PipboyPrimitiveThrottledValue_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c2d6a0

// @f4 0x140c2d6f0
// PipboyPrimitiveThrottledValue<float>::`scalar deleting destructor'
namespace f4m_140c2d700 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class T> class PipboyPrimitiveThrottledValue;

void PipboyPrimitiveThrottledValue_dtor_2(PipboyPrimitiveThrottledValue<float>* object);  // PipboyPrimitiveThrottledValue<float>'s destructor

// src: RTTI (slot 0 of PipboyPrimitiveThrottledValue<float>'s vtable, .?AV?$PipboyPrimitiveThrottledValue@M@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyPrimitiveThrottledValue<float>* object, unsigned int flags)
{
    PipboyPrimitiveThrottledValue_dtor_2(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c2d700

// @f4 0x140c2d750
// PipboyPrimitiveThrottledValue<bool>::`scalar deleting destructor'
namespace f4m_140c2d760 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class T> class PipboyPrimitiveThrottledValue;

void PipboyPrimitiveThrottledValue_dtor_3(PipboyPrimitiveThrottledValue<bool>* object);  // PipboyPrimitiveThrottledValue<bool>'s destructor

// src: RTTI (slot 0 of PipboyPrimitiveThrottledValue<bool>'s vtable, .?AV?$PipboyPrimitiveThrottledValue@_N@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyPrimitiveThrottledValue<bool>* object, unsigned int flags)
{
    PipboyPrimitiveThrottledValue_dtor_3(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c2d760

// @f4 0x140c2d7b0
// PipboyPrimitiveValue<unsigned char>::`scalar deleting destructor'
namespace f4m_140c2d7c0 {
extern const void* const DAT_142d2b650[];
void PipboyValue_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI PipboyPrimitiveValueUnsignedChar; REASONED destroys the object and conditionally releases its storage.
void* DeletePipboyPrimitiveValueUnsignedChar(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d2b650;
    PipboyValue_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140c2d7c0

// @f4 0x140c2d810
// PipboyPrimitiveValue<BSStringT<char,-1,DynamicMemoryManagementPol> >::`scalar deleting destructor'
namespace f4m_140c2d820 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class DynamicMemoryManagementPol;

template <class T0, int T1, class T2> class BSStringT;

template <class T> class PipboyPrimitiveValue;

void PipboyPrimitiveValue_dtor(PipboyPrimitiveValue<BSStringT<char, -1, DynamicMemoryManagementPol>>* object);  // PipboyPrimitiveValue<BSStringT<char, -1, DynamicMemoryManagementPol>>'s destructor

// src: RTTI (slot 0 of PipboyPrimitiveValue<BSStringT<char, -1, DynamicMemoryManagementPol>>'s vtable, .?AV?$PipboyPrimitiveValue@V?$BSStringT@D$0?0VDynamicMemoryManagementPol@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyPrimitiveValue<BSStringT<char, -1, DynamicMemoryManagementPol>>* object, unsigned int flags)
{
    PipboyPrimitiveValue_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c2d820

// @f4 0x140c2d870
// PipboyPrimitiveValue<BGSLocalizedString>::`scalar deleting destructor'
namespace f4m_140c2d880 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2b618[];
void BSFixedStringCS_dtor(void* ptr);
void PipboyValue_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* PipboyPrimitiveValue_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_142d2b618;
    BSFixedStringCS_dtor(reinterpret_cast<uint8_t*>(self) + 24);
    PipboyValue_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c2d880

// @f4 0x140c2d8e0
// std::_Func_base<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destructor'
namespace f4m_140c2d8f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2b8d8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_base_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142d2b8d8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c2d8f0

// @f4 0x140c2d930
// std::_Func_base<bool,bool,bool,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destructor'
namespace f4m_140c2d940 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2b918[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_base_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_142d2b918;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c2d940

// @f4 0x140c2d980
// std::_Func_impl<std::_Callable_obj<<lambda_203712f3aa68aac3e863990ca400c297>,0>,std::allocator<std::_Func_class<bool,bool,bool,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,bool,bool,std::
namespace f4m_140c2d990 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2b918[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142d2b918;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c2d990

// @f4 0x140c2d9d0
// std::_Func_impl<std::_Callable_obj<<lambda_b1f3e94a04102192b8a81cc79fdbb6e3>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s
namespace f4m_140c2d9e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2b8d8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_142d2b8d8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c2d9e0

// @f4 0x140c2da20
// std::_Func_impl<std::_Callable_obj<<lambda_c0f98d04dfd33769154d1d2c08802bf4>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s
namespace f4m_140c2da30 {
extern const unsigned char DAT_142d2b8d8[];
extern unsigned int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_UpdateInitState(char* bInitialized, unsigned int* uiinitFence);
void MemoryManager_Deallocate(unsigned char* buffer, void* pObject, bool freeMemory);

void* __fastcall std_Func_impl_scalar_deleting_destructor_3(void* arg_1, int a2)
{
    void** thisPtr = (void**)arg_1;
    *thisPtr = (void*)DAT_142d2b8d8;
    if (a2 & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState((char*)DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, arg_1, false);
    }
    return arg_1;
}
}   // namespace f4m_140c2da30

// @f4 0x140c2da70
// std::_Func_impl<std::_Callable_obj<<lambda_d254e71fa71d5b987fec9a73c37299ca>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s
namespace f4m_140c2da80 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2b8d8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_4(void** self, uint32_t flags) {
    *self = DAT_142d2b8d8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c2da80

// @f4 0x140c2dac0
// std::_Func_impl<std::_Callable_obj<<lambda_ed11d247ed2a6d04fca7da0c6a8f81a7>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s
namespace f4m_140c2dad0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2b8d8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_5(void** self, uint32_t flags) {
    *self = DAT_142d2b8d8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c2dad0

// @f4 0x140c2db10
// PipboyMapData::`scalar deleting destructor'
namespace f4m_140c2db20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class PipboyMapData;

void PipboyMapData_dtor(PipboyMapData* object);  // PipboyMapData's destructor

// src: RTTI (slot 0 of PipboyMapData's vtable, .?AVPipboyMapData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyMapData* object, unsigned int flags)
{
    PipboyMapData_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c2db20

// @f4 0x140c2db70
// BSTArray<BSTEventSink<BGSActorCellEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140c2db80 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140c2db80

// @f4 0x140c2dbd0
// BSTArray<BSTEventSink<PlayerUpdateEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140c2dbe0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140c2dbe0

// @f4 0x140c2dc30
// BSTArray<PipboyObject *,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140c2dc40 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Add_3(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_140c2dc40

// @f4 0x140c2dca0
// BSTArray<BSTEventSink<BGSActorCellEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140c2dcb0 {
struct BSTEventSinkBGSActorCellEvent;  // BSTEventSink<BGSActorCellEvent>

// BSTArray<BSTEventSink<BGSActorCellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorCellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSActorCellEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSActorCellEvent*));
}
}   // namespace f4m_140c2dcb0

// @f4 0x140c2dce0
// BSTArray<BSTEventSink<PlayerUpdateEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140c2dcf0 {
struct BSTEventSinkPlayerUpdateEvent;  // BSTEventSink<PlayerUpdateEvent>

// BSTArray<BSTEventSink<PlayerUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPlayerUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPlayerUpdateEvent*));
}
}   // namespace f4m_140c2dcf0

// @f4 0x140c2dd20
// BSTArray<PipboyObject *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140c2dd30 {
struct PipboyObject;  // PipboyObject

// BSTArray<PipboyObject*, BSTArrayHeapAllocator>
struct PipboyObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t PipboyObjectPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(PipboyObject*));
}
}   // namespace f4m_140c2dd30

// @f4 0x140c2dd60
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *,PipboyObject *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140c2dd70 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c2dd70

// @f4 0x140c2ddb0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyObject *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140c2ddc0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c2ddc0

// @f4 0x140c2de00
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSetKeyValuePolicy> >::All   bstscattertable.h:1665
namespace f4m_140c2de10 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_3(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c2de10

// @f4 0x140c2df00
// BSTArray<BSTEventSink<PlayerUpdateEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140c2df10 {
struct BSTEventSinkPlayerUpdateEvent;  // BSTEventSink<PlayerUpdateEvent>

// BSTArray<BSTEventSink<PlayerUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerUpdateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140c2df10

// @f4 0x140c2e090
// BSTListScrapAllocator<NiPointer<TESObjectREFR> >::Deallocate   bsscraplist.h:58
namespace f4m_140c2e0a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTListScrapAllocator_Deallocate(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_140c2e0a0

// @f4 0x140c2e0e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSetKeyValuePolicy> >::Dea   bstscattertable.h:1666
namespace f4m_140c2e0f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c2e0f0

// @f4 0x140c2e130
// BSTList<NiPointer<TESObjectREFR>,BSTListScrapAllocator>::DestroyList   bstlist.inl:1077
namespace f4m_140c2e140 {
extern "C" void MemoryManager_UpdateInitState(void* lock, void* name);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* memoryManager);
extern "C" void ScrapHeap_Deallocate(void* scrapHeap, void* ptr);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

extern "C" void BSTList_DestroyList(void** self)
{
    void* ptr = *self;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* scrapHeap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(scrapHeap, ptr);
    *self = nullptr;
}
}   // namespace f4m_140c2e140

// @f4 0x140c2e2e0
// BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MapMarkerData const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:301
namespace f4m_140c2e2f0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140c2e2f0

// @f4 0x140c2e340
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle   bstscattertable.h:301
namespace f4m_140c2e350 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_5(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_5(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140c2e350

// @f4 0x140c2e3f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSc   bstscattertable.h:1133
namespace f4m_140c2e400 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace f4m_140c2e400

// @f4 0x140c2e480
// BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MapMarkerData const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1133
namespace f4m_140c2e490 {
void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_140c2e490
{
    uint64_t key;
    uint64_t value;
    HashEntry_140c2e490* next;
};

struct HashMap_140c2e490
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_140c2e490* sentinel;
    uint64_t unk18;
    HashEntry_140c2e490* entries;
};

bool BSTScatterTableBase_GetAtImpl_2(HashMap_140c2e490* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    HashEntry_140c2e490* found = nullptr;
    if (map->entries) {
        HashEntry_140c2e490* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_140c2e490

// @f4 0x140c2e520
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:1133
namespace f4m_140c2e530 {
void BSCRC32_GenerateCRC(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140c2e530
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140c2e530* next;
};

struct HashMap_140c2e530
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140c2e530* sentinel;
    uint64_t unk18;
    HashMapEntry_140c2e530* entries;
};

bool BSTScatterTableBase_GetAtImpl_3(const HashMap_140c2e530* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a_key, 0);

    const HashMapEntry_140c2e530* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140c2e530* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_140c2e530

// @f4 0x140c2e5b0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSetKeyValuePolicy,BSTScatterTable   bstscattertable.h:1133
namespace f4m_140c2e5c0 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_4(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x0);
    }
    return ok;
}
}   // namespace f4m_140c2e5c0

// @f4 0x140c2e640
// BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::GetIsElement   bstset.h:68
namespace f4m_140c2e650 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_140c2e650 { uint32_t key; Entry_140c2e650* next; };

struct Table_140c2e650 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140c2e650* sentinel;
    uint8_t pad18[0x8];
    Entry_140c2e650* entries;

    __forceinline Entry_140c2e650* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_140c2e650* result = 0;
        if (entries) {
            Entry_140c2e650* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140c2e650 {
    uint8_t pad0[0x8];
    Table_140c2e650 table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains_140c2e650(Owner_140c2e650* table, const uint32_t& key)
{
    return table->table.find(key) ? true : false;
}
}   // namespace f4m_140c2e650

// @f4 0x140c2e6e0
// BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MapMarkerData const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:236
namespace f4m_140c2e6f0 {
// BSTScatterTableEntry<MapMarkerData*, PipboyObject*>: one slot of the hash table.
struct MapMarkerDataPipboyObjectEntry {
    void* key;
    void* value;
    MapMarkerDataPipboyObjectEntry* next;
};

// BSTScatterTableKernel for keys MapMarkerData* and values PipboyObject*: the counts of a hash table.
struct MapMarkerDataPipboyObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    MapMarkerDataPipboyObjectEntry* GetNewEntry(MapMarkerDataPipboyObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
MapMarkerDataPipboyObjectEntry* MapMarkerDataPipboyObjectEntryKernel::GetNewEntry(MapMarkerDataPipboyObjectEntry* entries)
{
    MapMarkerDataPipboyObjectEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140c2e6f0

// @f4 0x140c2e740
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle   bstscattertable.h:236
namespace f4m_140c2e750 {
// reasoned name: hands out the next free slot of a scatter (hash) table, scanning down from the free offset
struct ScatterEntry {
    void* key;
    void* value;
    ScatterEntry* next;
};

struct ScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t freeOffset;
};

ScatterEntry* BSTScatterTableKernel_GetNewEntry_2(ScatterTable* table, ScatterEntry* entries)
{
    ScatterEntry* entry = 0;
    if (table->free) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            ScatterEntry* candidate = &entries[table->freeOffset];
            if (!candidate->next) {
                entry = candidate;
            }
        } while (!entry);
        table->free--;
    }
    return entry;
}
}   // namespace f4m_140c2e750

// @f4 0x140c2e7a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSetKeyValuePolicy,BSTScatterTab   bstscattertable.h:236
namespace f4m_140c2e7b0 {
struct HashEntry_140c2e7b0
{
    uint64_t value;     // 00
    HashEntry_140c2e7b0* next;    // 08
};

struct HashTable_140c2e7b0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140c2e7b0* BSTScatterTableKernel_GetNewEntry_3(HashTable_140c2e7b0* table, HashEntry_140c2e7b0* entries)
{
    HashEntry_140c2e7b0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140c2e7b0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140c2e7b0

// @f4 0x140c2e7f0
// PipboyPrimitiveValue<unsigned char>::GetType   pipboyprimitivevalue.h:233
namespace f4m_140c2e800 {
unsigned char PipboyPrimitiveValue_GetType(void* self)
{
    return 2;
}
}   // namespace f4m_140c2e800

// @f4 0x140c2e800
// PipboyPrimitiveValue<BSStringT<char,-1,DynamicMemoryManagementPol> >::GetType   pipboyprimitivevalue.h:239
namespace f4m_140c2e810 {
// Returns the constant byte value.
uint8_t PipboyPrimitiveValue_GetType_2()
{
    return 6;
}
}   // namespace f4m_140c2e810

// @f4 0x140c2e810
// PipboyPrimitiveValue<BGSLocalizedString>::GetType   pipboyprimitivevalue.h:240
namespace f4m_140c2e820 {
// PipboyPrimitiveValue<BGSLocalizedString>, virtual function slot 4 (// src: RTTI):
// returns the primitive value type tag; a localized string value is type 6.

unsigned char PipboyPrimitiveValue_GetType_3()
{
    return 6;
}
}   // namespace f4m_140c2e820

// @f4 0x140c2e820
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyObject *,BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyOb   bsthashmap.h:394
namespace f4m_140c2e830 {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void BSTHashMapBase_GetValue(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace f4m_140c2e830

// @f4 0x140c2e840
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:1369
namespace f4m_140c2e850 {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void BSTScatterTableBase_GetValueImpl(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace f4m_140c2e850

// @f4 0x140c2e860
// BSTScatterTableDefaultHashPolicy<MapMarkerData const *>::Hash   bstscattertable.h:1634
namespace f4m_140c2e870 {
void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140c2e870

// @f4 0x140c2e9f0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerUpdateEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140c2ea00 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a697b0;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM() {
    if (DAT_145a697b0) {
        DAT_145a697b0->Destroy(false);
        DAT_145a697b0 = nullptr;
    }
}
}   // namespace f4m_140c2ea00

// @f4 0x140c2ea20
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerUpdateEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140c2ea30 {
// BSTGlobalEvent::EventSource<PlayerUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerUpdateEvent();
};

extern BSTGlobalEvent_EventSourcePlayerUpdateEvent* g_145a697b0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerUpdateEvent>>>>
struct BSTGlobalEvent_EventSourcePlayerUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerUpdateEventSDMBase::KillSDM()
{
    if (g_145a697b0) {
        g_145a697b0->~BSTGlobalEvent_EventSourcePlayerUpdateEvent();
        g_145a697b0 = nullptr;
    }
}
}   // namespace f4m_140c2ea30

// @f4 0x140c2ea50
// BSTArray<BSTEventSink<BGSActorCellEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140c2ea60 {
struct BSTEventSinkBGSActorCellEvent;  // BSTEventSink<BGSActorCellEvent>

// BSTArray<BSTEventSink<BGSActorCellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorCellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBGSActorCellEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBGSActorCellEvent*));
}
}   // namespace f4m_140c2ea60

// @f4 0x140c2ea80
// BSTArray<BSTEventSink<PlayerUpdateEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140c2ea90 {
struct BSTEventSinkPlayerUpdateEvent;  // BSTEventSink<PlayerUpdateEvent>

// BSTArray<BSTEventSink<PlayerUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPlayerUpdateEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPlayerUpdateEvent*));
}
}   // namespace f4m_140c2ea90

// @f4 0x140c2eab0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSetKeyValuePolicy,BSTScatterTab   bstscattertable.h:148
namespace f4m_140c2eac0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_140c2eac0

// @f4 0x140c2eac0
// PipboyPrimitiveThrottledValue<unsigned char>::OnValueChanged   pipboyprimitivethrottledvalue.h:131
namespace f4m_140c2ead0 {
void PipboyValue_SetDirtyToGame();

void PipboyPrimitiveThrottledValue_OnValueChanged(void)
{
    PipboyValue_SetDirtyToGame();
    return;
}
}   // namespace f4m_140c2ead0

// @f4 0x140c2ead0
// PipboyPrimitiveThrottledValue<float>::OnValueChanged   pipboyprimitivethrottledvalue.h:131
namespace f4m_140c2eae0 {
void PipboyValue_SetDirtyToGame();

void PipboyPrimitiveThrottledValue_OnValueChanged_2(void)
{
    PipboyValue_SetDirtyToGame();
    return;
}
}   // namespace f4m_140c2eae0

// @f4 0x140c2eae0
// PipboyPrimitiveThrottledValue<bool>::OnValueChanged   pipboyprimitivethrottledvalue.h:131
namespace f4m_140c2eaf0 {
void PipboyValue_SetDirtyToGame();

void PipboyPrimitiveThrottledValue_OnValueChanged_3(void)
{
    PipboyValue_SetDirtyToGame();
    return;
}
}   // namespace f4m_140c2eaf0

// @f4 0x140c2eaf0
// PipboyPrimitiveValue<unsigned char>::OnValueChanged   pipboyprimitivevalue.h:102
namespace f4m_140c2eb00 {
void PipboyValue_SetDirty();

void PipboyPrimitiveValue_OnValueChanged(void)
{
    PipboyValue_SetDirty();
    return;
}
}   // namespace f4m_140c2eb00

// @f4 0x140c2eb00
// PipboyPrimitiveValue<BSStringT<char,-1,DynamicMemoryManagementPol> >::OnValueChanged   pipboyprimitivevalue.h:102
namespace f4m_140c2eb10 {
void PipboyValue_SetDirty();

void PipboyPrimitiveValue_OnValueChanged_2(void)
{
    PipboyValue_SetDirty();
    return;
}
}   // namespace f4m_140c2eb10

// @f4 0x140c2eb10
// PipboyPrimitiveValue<BGSLocalizedString>::OnValueChanged   pipboyprimitivevalue.h:102
namespace f4m_140c2eb20 {
void PipboyValue_SetDirty();

void PipboyPrimitiveValue_OnValueChanged_3(void)
{
    PipboyValue_SetDirty();
    return;
}
}   // namespace f4m_140c2eb20

// @f4 0x140c2eb20
// BSTGlobalEvent::EventSource<PlayerUpdateEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140c2eb30 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct PlayerUpdateEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<PlayerUpdateEvent >* g_145a697b0;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<PlayerUpdateEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink(this);
    if (g_145a697b0) {
        g_145a697b0->~EventSource();
        g_145a697b0 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140c2eb30

// @f4 0x140c2eb80
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle   bstscattertable.h:360
namespace f4m_140c2eb90 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_QContainsKey(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140c2eb90

// @f4 0x140c2ebe0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:1138
namespace f4m_140c2ebf0 {
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, int unused);

struct HashEntry
{
    unsigned int key;     // 0x00
    void* value;          // 0x08
    HashEntry* next;      // 0x10
};

struct HashTable
{
    unsigned int pad;     // 0x00
    unsigned int capacity; // 0x04
    unsigned int free;    // 0x08
    unsigned int grow;    // 0x0C
    HashEntry* eol;       // 0x10
    void* allocator;      // 0x18
    HashEntry* entries;   // 0x20
};

bool BSTScatterTableBase_QContainsKeyImpl(HashTable* table, const unsigned int* key)
{
    unsigned int hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->eol);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140c2ebf0

// @f4 0x140c2ed50
// BSTEventSource<BGSActorCellEvent>::RegisterSink   bstevent.h:131
namespace f4m_140c2ed60 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_2(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_140c2ed60

// @f4 0x140c2ef00
// BSTEventSource<PlayerUpdateEvent>::RegisterSink   bstevent.h:131
namespace f4m_140c2ef10 {
// BSTEventSource<PlayerUpdateEvent>::RegisterSink  // src: PDB 1.10.155

void BSSpinLock_Lock(void* lock, void* param);  // BSSpinLock::Lock  // src: PDB 1.10.155

// BSTArray<BSTEventSink<PlayerUpdateEvent> *,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct PlayerUpdateSinkArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// BSSpinLock  // src: PDB 1.10.155
struct PlayerUpdateSpinLock {
    unsigned int OwningThread;
    volatile long uiLockCount;
};

// BSTEventSource<PlayerUpdateEvent>  // src: PDB 1.10.155
struct PlayerUpdateEventSource {
    PlayerUpdateSpinLock mLock;                  // +0x00
    PlayerUpdateSinkArray pSinksA;               // +0x08
    PlayerUpdateSinkArray pPendingRegistersA;    // +0x20
    PlayerUpdateSinkArray pPendingUnregistersA;  // +0x38
    unsigned char cNotifying;                    // +0x50
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct PlayerUpdateAllocatorFunctor {
    const void* vftable;
    BSTArrayHeapAllocator* pAllocator;
};

// `vftable' of BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];

void BSTEventSource_RegisterSink(PlayerUpdateEventSource* pThis, void* pSink)
{
    if (pSink == nullptr)
        return;

    BSSpinLock_Lock(&pThis->mLock, nullptr);

    PlayerUpdateSinkArray* pArray;
    if (pThis->cNotifying > 0) {
        pArray = &pThis->pPendingRegistersA;
        uint32_t index = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < pArray->size && index == 0xFFFFFFFFu; ++i) {
            if (((void**)pArray->data)[i] == pSink)
                index = i;
        }
        if (index == 0xFFFFFFFFu) {
            PlayerUpdateAllocatorFunctor functor;
            functor.pAllocator = pArray;
            functor.vftable = DAT_142c4a948;
            uint32_t newIndex = pArray->AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), pArray->capacity, 8u);
            if (newIndex != 0xFFFFFFFFu) {
                void** pSlot = &((void**)pArray->data)[newIndex];
                if (pSlot != nullptr)
                    *pSlot = pSink;
            }
        }
    } else {
        pArray = &pThis->pSinksA;
        uint32_t index = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < pArray->size && index == 0xFFFFFFFFu; ++i) {
            if (((void**)pArray->data)[i] == pSink)
                index = i;
        }
        if (index == 0xFFFFFFFFu) {
            PlayerUpdateAllocatorFunctor functor;
            functor.pAllocator = pArray;
            functor.vftable = DAT_142c4a948;
            uint32_t newIndex = pArray->AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), pArray->capacity, 8u);
            if (newIndex != 0xFFFFFFFFu) {
                void** pSlot = &((void**)pArray->data)[newIndex];
                if (pSlot != nullptr)
                    *pSlot = pSink;
            }
        }
    }

    uint32_t unregisterCount = pThis->pPendingUnregistersA.size;
    uint32_t unregisterIndex = 0xFFFFFFFFu;
    for (uint32_t i = 0; i < unregisterCount && unregisterIndex == 0xFFFFFFFFu; ++i) {
        if (((void**)pThis->pPendingUnregistersA.data)[i] == pSink)
            unregisterIndex = i;
    }
    if (unregisterIndex != 0xFFFFFFFFu) {
        uint32_t moveCount = unregisterCount - unregisterIndex - 1;
        moveCount = moveCount < 1 ? moveCount : 1;
        pThis->pPendingUnregistersA.MoveItems(pThis->pPendingUnregistersA.data, unregisterIndex,
            unregisterCount - moveCount, moveCount, 8u);
        --pThis->pPendingUnregistersA.size;
    }

    long lockCount = pThis->mLock.uiLockCount;
    if (lockCount - 1 == 0) {
        pThis->mLock.OwningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&pThis->mLock.uiLockCount, 0, lockCount);
    } else {
        _InterlockedDecrement(&pThis->mLock.uiLockCount);
    }
}
}   // namespace f4m_140c2ef10

// @f4 0x140c2f0b0
// BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MapMarkerData const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:916
namespace f4m_140c2f0c0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_4(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_4(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140c2f0c0

// @f4 0x140c2f1c0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:916
namespace f4m_140c2f1d0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140c2f1d0
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_140c2f1d0* next;
};

struct Table_FUN_140c2f1d0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140c2f1d0* entries;
};

void BSTScatterTableKernel_SetAt_5(Table_FUN_140c2f1d0* table, Entry_FUN_140c2f1d0* entries, unsigned int hash, Entry_FUN_140c2f1d0* source);

void BSTScatterTableBase_Rehash_2(Table_FUN_140c2f1d0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140c2f1d0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140c2f1d0* entries = (Entry_FUN_140c2f1d0*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140c2f1d0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140c2f1d0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_5(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140c2f1d0

// @f4 0x140c2f2d0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSetKeyValuePolicy,BSTScatterTable   bstscattertable.h:916
namespace f4m_140c2f2e0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140c2f2e0
{
    unsigned int key;
    unsigned int pad04;
    Entry_FUN_140c2f2e0* next;
};

struct Table_FUN_140c2f2e0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140c2f2e0* entries;
};

void BSTScatterTableKernel_SetAt_6(Table_FUN_140c2f2e0* table, Entry_FUN_140c2f2e0* entries, unsigned int hash, Entry_FUN_140c2f2e0* source);

void BSTScatterTableBase_Rehash_3(Table_FUN_140c2f2e0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140c2f2e0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140c2f2e0* entries = (Entry_FUN_140c2f2e0*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140c2f2e0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140c2f2e0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_6(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140c2f2e0

// @f4 0x140c2f3e0
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyObject *,BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyOb   bsthashmap.h:410
namespace f4m_140c2f3f0 {
void BSTScatterTableBase_RemoveAtImpl(void*, void*);

void* BSTHashMapBase_RemoveAt(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_140c2f3f0

// @f4 0x140c2f400
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:1442
namespace f4m_140c2f410 {
// One 0x18-byte entry of the table's bucket chains: key, value and chain link.
// src: reasoned name (same layout as the solved table helpers)
struct HashEntry {
    uint32_t key;        // +0x00
    uint32_t pad04;
    uint64_t value;      // +0x08
    HashEntry* next;     // +0x10
};

// The scatter table: bucket count at +0x04, free count at +0x08, chain end at
// +0x10 and the bucket array at +0x20.  src: reasoned name
struct HashTable {
    uint32_t pad000;
    uint32_t bucketCount;  // +0x04
    uint32_t freeCount;    // +0x08
    uint32_t pad00c;
    HashEntry* chainEnd;   // +0x10
    uint64_t pad018;
    HashEntry* buckets;    // +0x20
};

// A scatter-table iterator: the current entry and the end of the array.
// src: reasoned name
struct Iterator {
    HashEntry* node;   // +0x00
    HashEntry* end;    // +0x08
};

extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

// Erases the iterator's entry and returns the iterator to the next used slot.
// src: reasoned name
Iterator* BSTScatterTableBase_RemoveAtImpl(HashTable* self, Iterator* out, Iterator* in)
{
    HashEntry* entry = in->node;

    if (entry != NULL)
    {
        HashEntry* next = entry->next;
        if (next != NULL)
        {
            HashEntry* freed;
            if (next == self->chainEnd)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);

                HashEntry* home = &self->buckets[hash & (self->bucketCount - 1)];
                if (home != entry)
                {
                    HashEntry* prev = home;
                    while (prev->next != entry)
                        prev = prev->next;
                    prev->next = self->chainEnd;
                }

                freed = entry;
                ++entry;
            }
            else
            {
                entry->key = next->key;
                entry->value = next->value;
                entry->next = next->next;
                freed = next;
                if (next < entry)
                    ++entry;
            }

            freed->next = NULL;
            ++self->freeCount;
        }

        for (;;)
        {
            bool stop = entry >= in->end || entry->next != NULL;
            if (stop)
                break;
            ++entry;
        }
    }

    out->end = in->end;
    out->node = entry;
    return out;
}
}   // namespace f4m_140c2f410

// @f4 0x140c2f500
// BSTArray<BSTEventSink<BGSActorCellEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140c2f510 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140c2f510

// @f4 0x140c2f560
// BSTArray<BSTEventSink<PlayerUpdateEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140c2f570 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140c2f570

// @f4 0x140c2f610
// PipboyPrimitiveValue<BSStringT<char,-1,DynamicMemoryManagementPol> >::SerialiseString   pipboyprimitivevalue.h:159
namespace f4m_140c2f620 {
extern unsigned char DAT_142c4bb83[];

void* Json_Value_ctor(void* output, void** source);
void Json_Value_op_assign(void* object, void* value);

struct Holder
{
    uint8_t unknown000[0x18];
    void* value;
};

struct Output
{
    uint8_t unknown000[0x30];
};

void PipboyPrimitiveValue_SerialiseString(Holder* object, void* destination)
{
    Output output;
    void* source = object->value;
    void* chosen = DAT_142c4bb83;
    if (source != nullptr)
        chosen = source;
    void* value = Json_Value_ctor(&output, &chosen);
    Json_Value_op_assign(destination, value);
}
}   // namespace f4m_140c2f620

// @f4 0x140c2f650
// PipboyPrimitiveValue<BGSLocalizedString>::SerialiseString   pipboyprimitivevalue.h:216
namespace f4m_140c2f660 {
struct ObjectData {
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

uint32_t BGSLocalizedString_QLength(void* data);
void* BGSLocalizedString_QString(void* data);
void BSBinarySerializer_Serialize_2(void* source, void* data, uint32_t count);

void PipboyPrimitiveValue_SerialiseString_2(ObjectData* object, void* source)
{
    uint32_t count = BGSLocalizedString_QLength(&object->unknown018);
    void* data = BGSLocalizedString_QString(&object->unknown018);
    BSBinarySerializer_Serialize_2(source, data, count);
}
}   // namespace f4m_140c2f660

// @f4 0x140c2f6a0
// PipboyPrimitiveValue<BGSLocalizedString>::SerialiseString   pipboyprimitivevalue.h:159
namespace f4m_140c2f6b0 {
// Builds a value from the localized text of the owner's name string and hands it to the output.
namespace detail
{
    template <class CharT, bool CaseInsensitive>
    class BSFixedString
    {
    public:
        const CharT* data;
    };
}

const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char, true>& a_id);

struct TextValue
{
    const char* text;
    unsigned long long length;
    unsigned long long capacity;
    unsigned long long flags;
    unsigned long long owner;
    unsigned long long extra;
};

TextValue* Json_Value_ctor(TextValue* a_this, const char* const* a_text);
void Json_Value_op_assign(void* a_out, TextValue* a_value);

struct NamedEntry
{
    void* vtable;
    unsigned long long formFlags;
    unsigned long long formID;
    detail::BSFixedString<char, true> name;
};

void PipboyPrimitiveValue_SerialiseString_3(NamedEntry* a_this, void* a_out)
{
    const char* text = GetTextAfterLocalizationId_1401b2e10(a_this->name);
    TextValue value;
    Json_Value_op_assign(a_out, Json_Value_ctor(&value, &text));
}
}   // namespace f4m_140c2f6b0

// @f4 0x140c2f700
// PipboyPrimitiveValue<unsigned char>::Serialize   pipboyprimitivevalue.h:119
namespace f4m_140c2f710 {
struct Source
{
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

struct Local
{
    uint8_t unknown000[0x30];
};

void* Json_Value_ctor_2(void* destination, uint8_t value);
void Json_Value_op_assign(void* object, void* value);

void PipboyPrimitiveValue_Serialize(Source* source, void* object)
{
    Local local;
    void* value = Json_Value_ctor_2(&local, source->unknown018);
    Json_Value_op_assign(object, value);
}
}   // namespace f4m_140c2f710

// @f4 0x140c2f780
// PipboyPrimitiveValue<BSStringT<char,-1,DynamicMemoryManagementPol> >::Serialize   pipboyprimitivevalue.h:127
namespace f4m_140c2f790 {
extern unsigned char DAT_142c4bb83[];

void* Json_Value_ctor(void* output, void** source);
void Json_Value_op_assign(void* object, void* value);

struct Holder
{
    uint8_t unknown000[0x18];
    void* value;
};

struct Output
{
    uint8_t unknown000[0x30];
};

void PipboyPrimitiveValue_Serialize_2(Holder* object, void* destination)
{
    Output output;
    void* source = object->value;
    void* chosen = DAT_142c4bb83;
    if (source != nullptr)
        chosen = source;
    void* value = Json_Value_ctor(&output, &chosen);
    Json_Value_op_assign(destination, value);
}
}   // namespace f4m_140c2f790

// @f4 0x140c2f7c0
// PipboyPrimitiveValue<BGSLocalizedString>::Serialize   pipboyprimitivevalue.h:208
namespace f4m_140c2f7d0 {
struct ObjectData {
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

uint32_t BGSLocalizedString_QLength(void* data);
void* BGSLocalizedString_QString(void* data);
void BSBinarySerializer_Serialize_2(void* source, void* data, uint32_t count);

void PipboyPrimitiveValue_Serialize_3(ObjectData* object, void* source)
{
    uint32_t count = BGSLocalizedString_QLength(&object->unknown018);
    void* data = BGSLocalizedString_QString(&object->unknown018);
    BSBinarySerializer_Serialize_2(source, data, count);
}
}   // namespace f4m_140c2f7d0

// @f4 0x140c2f810
// PipboyPrimitiveValue<BGSLocalizedString>::Serialize   pipboyprimitivevalue.h:151
namespace f4m_140c2f820 {
// Builds a value from the localized text of the owner's name string and hands it to the output.
namespace detail
{
    template <class CharT, bool CaseInsensitive>
    class BSFixedString
    {
    public:
        const CharT* data;
    };
}

const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char, true>& a_id);

struct TextValue_140c2f820
{
    const char* text;
    unsigned long long length;
    unsigned long long capacity;
    unsigned long long flags;
    unsigned long long owner;
    unsigned long long extra;
};

TextValue_140c2f820* Json_Value_ctor(TextValue_140c2f820* a_this, const char* const* a_text);
void Json_Value_op_assign(void* a_out, TextValue_140c2f820* a_value);

struct NamedEntry
{
    void* vtable;
    unsigned long long formFlags;
    unsigned long long formID;
    detail::BSFixedString<char, true> name;
};

void PipboyPrimitiveValue_Serialize_4(NamedEntry* a_this, void* a_out)
{
    const char* text = GetTextAfterLocalizationId_1401b2e10(a_this->name);
    TextValue_140c2f820 value;
    Json_Value_op_assign(a_out, Json_Value_ctor(&value, &text));
}
}   // namespace f4m_140c2f820

// @f4 0x140c2f850
// PipboyPrimitiveValue<unsigned char>::SerializeChanges   pipboyprimitivevalue.h:167
namespace f4m_140c2f860 {
void PipboyValue_SerializeChanges(char*);
void BSByteBuffer_Write(void* target, void* argument, uint32_t mode);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyPrimitiveValue_SerializeChanges(char* arg0, char* arg1)
{
    PipboyValue_SerializeChanges(arg0);
    char* value2 = *reinterpret_cast<char**>(arg1);
    BSByteBuffer_Write(value2, (arg0 + 0x18), 1);
}
}   // namespace f4m_140c2f860

// @f4 0x140c2f890
// PipboyPrimitiveValue<BSStringT<char,-1,DynamicMemoryManagementPol> >::SerializeChanges   pipboyprimitivevalue.h:167
namespace f4m_140c2f8a0 {
extern uint8_t DAT_142c4bb83[];
extern void PipboyValue_SerializeChanges(void);
extern void BSBinarySerializer_Serialize_2(uint64_t, uint64_t, uint64_t);

void PipboyPrimitiveValue_SerializeChanges_2(int64_t argument1,uint64_t argument2)
{
  uint64_t value1;
  uint8_t *value2;

  PipboyValue_SerializeChanges();
  if (*(uint16_t *)(argument1 + 0x20) == 0xffff) {
    value1 = 0xffffffffffffffff;
    do {
      value1 = value1 + 1;
    } while (*(char *)(*(int64_t *)(argument1 + 0x18) + value1) != '\0');
  }
  else {
    value1 = (uint64_t)*(uint16_t *)(argument1 + 0x20);
  }
  value2 = (uint8_t *)DAT_142c4bb83;
  if (*(uint8_t **)(argument1 + 0x18) != (uint8_t *)0x0) {
    value2 = *(uint8_t **)(argument1 + 0x18);
  }
  BSBinarySerializer_Serialize_2((uint64_t)(argument2), (uint64_t)(value2), (uint64_t)(value1 & 0xffffffff));
  return;
}
}   // namespace f4m_140c2f8a0

// @f4 0x140c2f900
// PipboyPrimitiveValue<BGSLocalizedString>::SerializeChanges   pipboyprimitivevalue.h:167
namespace f4m_140c2f910 {
extern "C" void PipboyValue_SerializeChanges(void* self);
extern "C" uint32_t BGSLocalizedString_QLength(const void* str);
extern "C" const char* BGSLocalizedString_QString(const void* str);
extern "C" void BSBinarySerializer_Serialize_2(void* dst, const char* src, uint32_t len);

struct Cls_140c2f910 {
    uint8_t unk00[0x18];
    uint8_t str18[0x10];
};

extern "C" void PipboyPrimitiveValue_SerializeChanges_3(Cls_140c2f910* self, void* dst)
{
    PipboyValue_SerializeChanges(self);
    uint32_t len = BGSLocalizedString_QLength(self->str18);
    const char* text = BGSLocalizedString_QString(self->str18);
    BSBinarySerializer_Serialize_2(dst, text, len);
}
}   // namespace f4m_140c2f910

// @f4 0x140c2f980
// BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MapMarkerData const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:370
namespace f4m_140c2f990 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_4(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_4(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_2(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140c2f990

// @f4 0x140c2fad0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle   bstscattertable.h:370
namespace f4m_140c2fae0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_5(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140c2fae0

// @f4 0x140c2fc20
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSetKeyValuePolicy,BSTScatterTab   bstscattertable.h:370
namespace f4m_140c2fc30 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_6(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140c2fc30

// @f4 0x140c2fdb0
// BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<MapMarkerData const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1077
namespace f4m_140c2fdc0 {
struct HashMap_140c2fdc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140c2fdc0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140c2fdc0* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_140c2fdc0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140c2fdc0

// @f4 0x140c2fe40
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:1077
namespace f4m_140c2fe50 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140c2fe50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_140c2fe50* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_2(HashMap_140c2fe50* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_5(HashMap_140c2fe50* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_2(map);
    }
}
}   // namespace f4m_140c2fe50

// @f4 0x140c2fed0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSetKeyValuePolicy,BSTScatterTable   bstscattertable.h:1077
namespace f4m_140c2fee0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140c2fee0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_140c2fee0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_3(HashMap_140c2fee0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_6(HashMap_140c2fee0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_3(map);
    }
}
}   // namespace f4m_140c2fee0

// @f4 0x140c2fff0
// BSTEventSource<BGSActorCellEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140c30000 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_2(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_2(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140c30000

// @f4 0x140c30190
// BSTEventSource<PlayerUpdateEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140c301a0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_2(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_3(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_3(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_2(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140c301a0

// @f4 0x140c30580
// std::_Func_impl<std::_Callable_obj<<lambda_203712f3aa68aac3e863990ca400c297>,0>,std::allocator<std::_Func_class<bool,bool,bool,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,bool,bool,std::   functional:239
namespace f4m_140c30590 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* DAT_142d2bb48[];

Object* std_Func_impl_Copy(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142d2bb48;
	return pObject;
}
}   // namespace f4m_140c30590

// @f4 0x140c305e0
// std::_Func_impl<std::_Callable_obj<<lambda_b1f3e94a04102192b8a81cc79fdbb6e3>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s   functional:239
namespace f4m_140c305f0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* DAT_142d2ba88[];

Object* std_Func_impl_Copy_2(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142d2ba88;
	return pObject;
}
}   // namespace f4m_140c305f0

// @f4 0x140c30640
// std::_Func_impl<std::_Callable_obj<<lambda_c0f98d04dfd33769154d1d2c08802bf4>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s   functional:239
namespace f4m_140c30650 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
};
extern void* DAT_142d2ba48[];

Object* std_Func_impl_Copy_3(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142d2ba48;
	pObject->u8 = apThis->u8;
	return pObject;
}
}   // namespace f4m_140c30650

// @f4 0x140c306b0
// std::_Func_impl<std::_Callable_obj<<lambda_d254e71fa71d5b987fec9a73c37299ca>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s   functional:239
namespace f4m_140c306c0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* DAT_142d2bac8[];

Object* std_Func_impl_Copy_4(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142d2bac8;
	return pObject;
}
}   // namespace f4m_140c306c0

// @f4 0x140c30710
// std::_Func_impl<std::_Callable_obj<<lambda_ed11d247ed2a6d04fca7da0c6a8f81a7>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s   functional:239
namespace f4m_140c30720 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* DAT_142d2bb08[];

Object* std_Func_impl_Copy_5(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142d2bb08;
	return pObject;
}
}   // namespace f4m_140c30720

// @f4 0x140c30770
// std::_Func_impl<std::_Callable_obj<<lambda_203712f3aa68aac3e863990ca400c297>,0>,std::allocator<std::_Func_class<bool,bool,bool,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,bool,bool,std::   functional:239
namespace f4m_140c30780 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_203712f3...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambda203712f3FuncImpl
{
    virtual Lambda203712f3FuncImpl* _Copy(void* where) = 0;
    virtual Lambda203712f3FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda203712f3FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda203712f3FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140c30780

// @f4 0x140c307d0
// std::_Func_impl<std::_Callable_obj<<lambda_b1f3e94a04102192b8a81cc79fdbb6e3>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s   functional:239
namespace f4m_140c307e0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_b1f3e94a...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambdab1f3e94aFuncImpl
{
    virtual Lambdab1f3e94aFuncImpl* _Copy(void* where) = 0;
    virtual Lambdab1f3e94aFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdab1f3e94aFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdab1f3e94aFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140c307e0

// @f4 0x140c30830
// std::_Func_impl<std::_Callable_obj<<lambda_c0f98d04dfd33769154d1d2c08802bf4>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s   functional:239
namespace f4m_140c30840 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c0f98d04...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambdac0f98d04FuncImpl
{
    virtual Lambdac0f98d04FuncImpl* _Copy(void* where) = 0;
    virtual Lambdac0f98d04FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac0f98d04FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdac0f98d04FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140c30840

// @f4 0x140c30890
// std::_Func_impl<std::_Callable_obj<<lambda_d254e71fa71d5b987fec9a73c37299ca>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s   functional:239
namespace f4m_140c308a0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_d254e71f...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambdad254e71fFuncImpl
{
    virtual Lambdad254e71fFuncImpl* _Copy(void* where) = 0;
    virtual Lambdad254e71fFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdad254e71fFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdad254e71fFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140c308a0

// @f4 0x140c308f0
// std::_Func_impl<std::_Callable_obj<<lambda_ed11d247ed2a6d04fca7da0c6a8f81a7>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s   functional:239
namespace f4m_140c30900 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ed11d247...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambdaed11d247FuncImpl
{
    virtual Lambdaed11d247FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaed11d247FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaed11d247FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaed11d247FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_140c30900

// @f4 0x140c30950
// std::_Func_impl<std::_Callable_obj<<lambda_203712f3aa68aac3e863990ca400c297>,0>,std::allocator<std::_Func_class<bool,bool,bool,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,bool,bool,std::   functional:239
namespace f4m_140c30960 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool std_Func_impl_Do_call(char* arg0, char* arg1, char* arg2)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>(arg2);
    uint8_t value2 = *reinterpret_cast<uint8_t*>(arg1);
    bool value3 = value2 != value1;
    return value3;
}
}   // namespace f4m_140c30960

// @f4 0x140c309e0
// std::_Func_class<bool,unsigned char,unsigned char,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Empty   functional:516
namespace f4m_140c309f0 {
class NiRefObject {
public:
    bool std_Func_class_Empty();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty()
{
    return reference == 0;
}
}   // namespace f4m_140c309f0

// @f4 0x140c309f0
// std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Empty   functional:516
namespace f4m_140c30a00 {
class NiRefObject {
public:
    bool std_Func_class_Empty_2();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty_2()
{
    return reference == 0;
}
}   // namespace f4m_140c30a00

// @f4 0x140c30a00
// std::_Func_class<bool,bool,bool,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Empty   functional:516
namespace f4m_140c30a10 {
class NiRefObject {
public:
    bool std_Func_class_Empty_3();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty_3()
{
    return reference == 0;
}
}   // namespace f4m_140c30a10

// @f4 0x140c30a10
// std::_Callable_base<<lambda_203712f3aa68aac3e863990ca400c297>,0>::_Get   xrefwrap:326
namespace f4m_140c30a20 {
// Returns the object it was called on.
void* std_Callable_base_Get(void* self)
{
    return self;
}
}   // namespace f4m_140c30a20

// @f4 0x140c30a20
// std::_Callable_base<<lambda_203712f3aa68aac3e863990ca400c297>,0>::_Get   xrefwrap:321
namespace f4m_140c30a30 {
// Returns the object it was called on.
void* std_Callable_base_Get_2(void* self)
{
    return self;
}
}   // namespace f4m_140c30a30

// @f4 0x140c30a30
// std::_Callable_base<<lambda_b1f3e94a04102192b8a81cc79fdbb6e3>,0>::_Get   xrefwrap:326
namespace f4m_140c30a40 {
// Returns the object it was called on.
void* std_Callable_base_Get_3(void* self)
{
    return self;
}
}   // namespace f4m_140c30a40

// @f4 0x140c30a40
// std::_Callable_base<<lambda_b1f3e94a04102192b8a81cc79fdbb6e3>,0>::_Get   xrefwrap:321
namespace f4m_140c30a50 {
// Returns the object it was called on.
void* std_Callable_base_Get_4(void* self)
{
    return self;
}
}   // namespace f4m_140c30a50

// @f4 0x140c30a50
// std::_Callable_base<<lambda_c0f98d04dfd33769154d1d2c08802bf4>,0>::_Get   xrefwrap:326
namespace f4m_140c30a60 {
// Returns the object it was called on.
void* std_Callable_base_Get_5(void* self)
{
    return self;
}
}   // namespace f4m_140c30a60

// @f4 0x140c30a60
// std::_Callable_base<<lambda_c0f98d04dfd33769154d1d2c08802bf4>,0>::_Get   xrefwrap:321
namespace f4m_140c30a70 {
// Returns the object it was given; no other state is read.
void* std_Callable_base_Get_6(void* object)
{
    return object;
}
}   // namespace f4m_140c30a70

// @f4 0x140c30a70
// std::_Callable_base<<lambda_d254e71fa71d5b987fec9a73c37299ca>,0>::_Get   xrefwrap:326
namespace f4m_140c30a80 {
// Returns its argument unchanged.
void *std_Callable_base_Get_7(void *value)
{
    return value;
}
}   // namespace f4m_140c30a80

// @f4 0x140c30a80
// std::_Callable_base<<lambda_d254e71fa71d5b987fec9a73c37299ca>,0>::_Get   xrefwrap:321
namespace f4m_140c30a90 {
// Returns its argument unchanged.
void *std_Callable_base_Get_8(void *value)
{
    return value;
}
}   // namespace f4m_140c30a90

// @f4 0x140c30a90
// std::_Callable_base<<lambda_ed11d247ed2a6d04fca7da0c6a8f81a7>,0>::_Get   xrefwrap:326
namespace f4m_140c30aa0 {
// Returns its argument unchanged.
void *std_Callable_base_Get_9(void *value)
{
    return value;
}
}   // namespace f4m_140c30aa0

// @f4 0x140c30aa0
// std::_Callable_base<<lambda_ed11d247ed2a6d04fca7da0c6a8f81a7>,0>::_Get   xrefwrap:321
namespace f4m_140c30ab0 {
// Returns its argument unchanged.
void *std_Callable_base_Get_10(void *value)
{
    return value;
}
}   // namespace f4m_140c30ab0

// @f4 0x140c30ab0
// std::_Func_impl<std::_Callable_obj<<lambda_203712f3aa68aac3e863990ca400c297>,0>,std::allocator<std::_Func_class<bool,bool,bool,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,bool,bool,std::   functional:239
namespace f4m_140c30ac0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c30ac0

// @f4 0x140c30ac0
// std::_Func_impl<std::_Callable_obj<<lambda_b1f3e94a04102192b8a81cc79fdbb6e3>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s   functional:239
namespace f4m_140c30ad0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c30ad0

// @f4 0x140c30ad0
// std::_Func_impl<std::_Callable_obj<<lambda_c0f98d04dfd33769154d1d2c08802bf4>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s   functional:239
namespace f4m_140c30ae0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c30ae0

// @f4 0x140c30ae0
// std::_Func_impl<std::_Callable_obj<<lambda_d254e71fa71d5b987fec9a73c37299ca>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s   functional:239
namespace f4m_140c30af0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c30af0

// @f4 0x140c30af0
// std::_Func_impl<std::_Callable_obj<<lambda_ed11d247ed2a6d04fca7da0c6a8f81a7>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s   functional:239
namespace f4m_140c30b00 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c30b00

// @f4 0x140c30b00
// std::_Func_class<bool,unsigned char,unsigned char,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:516
namespace f4m_140c30b10 {
class NiPointer {
public:
    bool std_Func_class_Local();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local()
{
    return pointer == this;
}
}   // namespace f4m_140c30b10

// @f4 0x140c30b10
// std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:516
namespace f4m_140c30b20 {
class NiPointer {
public:
    bool std_Func_class_Local_2();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_2()
{
    return pointer == this;
}
}   // namespace f4m_140c30b20

// @f4 0x140c30b20
// std::_Func_class<bool,bool,bool,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:516
namespace f4m_140c30b30 {
class NiPointer {
public:
    bool std_Func_class_Local_3();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_3()
{
    return pointer == this;
}
}   // namespace f4m_140c30b30

// @f4 0x140c30b30
// std::_Func_impl<std::_Callable_obj<<lambda_203712f3aa68aac3e863990ca400c297>,0>,std::allocator<std::_Func_class<bool,bool,bool,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,bool,bool,std::   functional:239
namespace f4m_140c30b40 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* DAT_142d2bb48[];

Object* std_Func_impl_Move(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142d2bb48;
	return pObject;
}
}   // namespace f4m_140c30b40

// @f4 0x140c30b90
// std::_Func_impl<std::_Callable_obj<<lambda_b1f3e94a04102192b8a81cc79fdbb6e3>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s   functional:239
namespace f4m_140c30ba0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* DAT_142d2ba88[];

Object* std_Func_impl_Move_2(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142d2ba88;
	return pObject;
}
}   // namespace f4m_140c30ba0

// @f4 0x140c30bf0
// std::_Func_impl<std::_Callable_obj<<lambda_c0f98d04dfd33769154d1d2c08802bf4>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s   functional:239
namespace f4m_140c30c00 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
};
extern void* DAT_142d2ba48[];

Object* std_Func_impl_Move_3(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142d2ba48;
	pObject->u8 = apThis->u8;
	return pObject;
}
}   // namespace f4m_140c30c00

// @f4 0x140c30c60
// std::_Func_impl<std::_Callable_obj<<lambda_d254e71fa71d5b987fec9a73c37299ca>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s   functional:239
namespace f4m_140c30c70 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* DAT_142d2bac8[];

Object* std_Func_impl_Move_4(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142d2bac8;
	return pObject;
}
}   // namespace f4m_140c30c70

// @f4 0x140c30cc0
// std::_Func_impl<std::_Callable_obj<<lambda_ed11d247ed2a6d04fca7da0c6a8f81a7>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s   functional:239
namespace f4m_140c30cd0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* DAT_142d2bb08[];

Object* std_Func_impl_Move_5(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142d2bb08;
	return pObject;
}
}   // namespace f4m_140c30cd0

// @f4 0x140c30d20
// std::_Func_class<bool,unsigned char,unsigned char,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset   functional:516
namespace f4m_140c30d30 {
struct Node
{
    virtual Node* unknown000(Node* other) = 0;
    uint8_t unknown008[0x10];
    Node* unknown018;
};

void std_Func_class_Reset(Node* object, Node* source)
{
    Node* owner = source->unknown018;
    if (owner == NULL)
    {
        object->unknown018 = NULL;
        return;
    }
    if (owner == source)
        object->unknown018 = owner->unknown000(object);
    else
        object->unknown018 = owner->unknown000(NULL);
}
}   // namespace f4m_140c30d30

// @f4 0x140c30d80
// std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset   functional:516
namespace f4m_140c30d90 {
struct Node
{
    virtual Node* unknown000(Node* other) = 0;
    uint8_t unknown008[0x10];
    Node* unknown018;
};

void std_Func_class_Reset_2(Node* object, Node* source)
{
    Node* owner = source->unknown018;
    if (owner == NULL)
    {
        object->unknown018 = NULL;
        return;
    }
    if (owner == source)
        object->unknown018 = owner->unknown000(object);
    else
        object->unknown018 = owner->unknown000(NULL);
}
}   // namespace f4m_140c30d90

// @f4 0x140c30de0
// std::_Func_class<bool,bool,bool,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset   functional:516
namespace f4m_140c30df0 {
struct Node
{
    virtual Node* unknown000(Node* other) = 0;
    uint8_t unknown008[0x10];
    Node* unknown018;
};

void std_Func_class_Reset_3(Node* object, Node* source)
{
    Node* owner = source->unknown018;
    if (owner == NULL)
    {
        object->unknown018 = NULL;
        return;
    }
    if (owner == source)
        object->unknown018 = owner->unknown000(object);
    else
        object->unknown018 = owner->unknown000(NULL);
}
}   // namespace f4m_140c30df0

// @f4 0x140c30e70
// std::_Func_impl<std::_Callable_obj<<lambda_203712f3aa68aac3e863990ca400c297>,0>,std::allocator<std::_Func_class<bool,bool,bool,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,bool,bool,std::   functional:239
namespace f4m_140c30e80 {
// src: reasoned name

extern unsigned char DAT_143785020[];

void* std_Func_impl_Target_type()
{
    return DAT_143785020;
}
}   // namespace f4m_140c30e80

// @f4 0x140c30e80
// std::_Func_impl<std::_Callable_obj<<lambda_b1f3e94a04102192b8a81cc79fdbb6e3>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s   functional:239
namespace f4m_140c30e90 {
// src: reasoned name

extern unsigned char DAT_143784f60[];

void* std_Func_impl_Target_type_2()
{
    return DAT_143784f60;
}
}   // namespace f4m_140c30e90

// @f4 0x140c30e90
// std::_Func_impl<std::_Callable_obj<<lambda_c0f98d04dfd33769154d1d2c08802bf4>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s   functional:239
namespace f4m_140c30ea0 {
// src: reasoned name

extern unsigned char DAT_143784f20[];

void* std_Func_impl_Target_type_3()
{
    return DAT_143784f20;
}
}   // namespace f4m_140c30ea0

// @f4 0x140c30ea0
// std::_Func_impl<std::_Callable_obj<<lambda_d254e71fa71d5b987fec9a73c37299ca>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s   functional:239
namespace f4m_140c30eb0 {
// src: reasoned name

extern unsigned char DAT_143784fa0[];

void* std_Func_impl_Target_type_4()
{
    return DAT_143784fa0;
}
}   // namespace f4m_140c30eb0

// @f4 0x140c30eb0
// std::_Func_impl<std::_Callable_obj<<lambda_ed11d247ed2a6d04fca7da0c6a8f81a7>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,float,float,s   functional:239
namespace f4m_140c30ec0 {
// src: reasoned name

extern unsigned char DAT_143784fe0[];

void* std_Func_impl_Target_type_5()
{
    return DAT_143784fe0;
}
}   // namespace f4m_140c30ec0

// @f4 0x140c30ec0
// std::_Func_class<bool,unsigned char,unsigned char,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:516
namespace f4m_140c30ed0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140c30ed0

// @f4 0x140c30ef0
// std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:516
namespace f4m_140c30f00 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140c30f00

// @f4 0x140c30f20
// std::_Func_class<bool,bool,bool,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:516
namespace f4m_140c30f30 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_3(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140c30f30

// @f4 0x140c30f50
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_203712f3aa68aac3e863990ca400c297>,0>,std::allocator<std::_Func_class<bool,bool,bool,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,   xmemory0:590
namespace f4m_140c30f60 {
struct MemoryManager;

struct ArrayEntry
{
    void* key;
    void* value;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

inline ArrayEntry* AllocateEntries(size_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<ArrayEntry*>(MemoryManager_Allocate(&DAT_1438cc980, count * sizeof(ArrayEntry), 0, false));
}

ArrayEntry* std_allocator_allocate(void* allocator, size_t count)
{
    ArrayEntry* entries = 0;
    if (count) {
        if (count > SIZE_MAX / sizeof(ArrayEntry) || !(entries = AllocateEntries(count)))
            std::_Xbad_alloc();
    }
    return entries;
}
}   // namespace f4m_140c30f60

// @f4 0x140c30fc0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_b1f3e94a04102192b8a81cc79fdbb6e3>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,boo   xmemory0:590
namespace f4m_140c30fd0 {
// std_allocator_allocate_2: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140c30fd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140c30fd0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_140c30fd0 {
    Item_140c30fd0* std_allocator_allocate_2(size_t a_count);
};

Item_140c30fd0* Allocator_140c30fd0::std_allocator_allocate_2(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140c30fd0) < a_count ||
               (block = HeapAllocate_140c30fd0(a_count * sizeof(Item_140c30fd0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140c30fd0*>(block);
}
}   // namespace f4m_140c30fd0

// @f4 0x140c31030
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_c0f98d04dfd33769154d1d2c08802bf4>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,boo   xmemory0:590
namespace f4m_140c31040 {
// std_allocator_allocate_3: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140c31040 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140c31040(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_140c31040 {
    Item_140c31040* std_allocator_allocate_3(size_t a_count);
};

Item_140c31040* Allocator_140c31040::std_allocator_allocate_3(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140c31040) < a_count ||
               (block = HeapAllocate_140c31040(a_count * sizeof(Item_140c31040))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140c31040*>(block);
}
}   // namespace f4m_140c31040

// @f4 0x140c310a0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_d254e71fa71d5b987fec9a73c37299ca>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,boo   xmemory0:590
namespace f4m_140c310b0 {
// std_allocator_allocate_4: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140c310b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140c310b0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_140c310b0 {
    Item_140c310b0* std_allocator_allocate_4(size_t a_count);
};

Item_140c310b0* Allocator_140c310b0::std_allocator_allocate_4(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140c310b0) < a_count ||
               (block = HeapAllocate_140c310b0(a_count * sizeof(Item_140c310b0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140c310b0*>(block);
}
}   // namespace f4m_140c310b0

// @f4 0x140c31110
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_ed11d247ed2a6d04fca7da0c6a8f81a7>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,boo   xmemory0:590
namespace f4m_140c31120 {
// std_allocator_allocate_5: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140c31120 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140c31120(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_140c31120 {
    Item_140c31120* std_allocator_allocate_5(size_t a_count);
};

Item_140c31120* Allocator_140c31120::std_allocator_allocate_5(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140c31120) < a_count ||
               (block = HeapAllocate_140c31120(a_count * sizeof(Item_140c31120))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140c31120*>(block);
}
}   // namespace f4m_140c31120

// @f4 0x140c31180
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_203712f3aa68aac3e863990ca400c297>,0>,std::allocator<std::_Func_class<bool,bool,bool,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,bool,   xmemory0:585
namespace f4m_140c31190 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c31190

// @f4 0x140c311c0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_b1f3e94a04102192b8a81cc79fdbb6e3>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,boo   xmemory0:585
namespace f4m_140c311d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c311d0

// @f4 0x140c31200
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_c0f98d04dfd33769154d1d2c08802bf4>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,boo   xmemory0:585
namespace f4m_140c31210 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c31210

// @f4 0x140c31240
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_d254e71fa71d5b987fec9a73c37299ca>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,boo   xmemory0:585
namespace f4m_140c31250 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c31250

// @f4 0x140c31280
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_ed11d247ed2a6d04fca7da0c6a8f81a7>,0>,std::allocator<std::_Func_class<bool,float,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,boo   xmemory0:585
namespace f4m_140c31290 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_5(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c31290

// @f4 0x142a91460
// `dynamic initializer for 'PipboyMapData::CurrCellNameKeySC''   pipboymapdata.cpp:51
namespace f4m_142a91470 {
class BSFixedString;

extern BSFixedString PipboyMapData_CurrCellNameKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_CurrCellNameKeySC();

// src: The initializer's string literal supplies the name.
void InitializeCurrCellFixedString()
{
    BSFixedString_ctor(&PipboyMapData_CurrCellNameKeySC, "CurrCell");
    atexit_f(destroy_CurrCellNameKeySC);
}
}   // namespace f4m_142a91470

// @f4 0x142a91490
// `dynamic initializer for 'PipboyMapData::CurrWorldspaceNameKeySC''   pipboymapdata.cpp:50
namespace f4m_142a914a0 {
class BSFixedString;

extern BSFixedString PipboyMapData_CurrWorldspaceNameKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_CurrWorldspaceNameKeySC();

// src: The initializer's string literal supplies the name.
void InitializeCurrWorldspaceFixedString()
{
    BSFixedString_ctor(&PipboyMapData_CurrWorldspaceNameKeySC, "CurrWorldspace");
    atexit_f(destroy_CurrWorldspaceNameKeySC);
}
}   // namespace f4m_142a914a0

// @f4 0x142a914c0
// `dynamic initializer for 'PipboyMapData::CustomMarkerKeySC''   pipboymapdata.cpp:61
namespace f4m_142a914d0 {
class BSFixedString;

extern BSFixedString PipboyMapData_CustomMarkerKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_CustomMarkerKeySC();

// src: The initializer's string literal supplies the name.
void InitializeCustomFixedString()
{
    BSFixedString_ctor(&PipboyMapData_CustomMarkerKeySC, "Custom");
    atexit_f(destroy_CustomMarkerKeySC);
}
}   // namespace f4m_142a914d0

// @f4 0x142a914f0
// `dynamic initializer for 'PipboyMapData::DoorMarkersKeySC''   pipboymapdata.cpp:59
namespace f4m_142a91500 {
class BSFixedString;

extern BSFixedString PipboyMapData_DoorMarkersKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_DoorMarkersKeySC();

// src: The initializer's string literal supplies the name.
void InitializeDoorsFixedString()
{
    BSFixedString_ctor(&PipboyMapData_DoorMarkersKeySC, "Doors");
    atexit_f(destroy_DoorMarkersKeySC);
}
}   // namespace f4m_142a91500

// @f4 0x142a91520
// `dynamic initializer for 'PipboyMapData::DungeonClearedStatusSC''   pipboymapdata.cpp:77
namespace f4m_142a91530 {
class BSFixedString;

extern BSFixedString PipboyMapData_DungeonClearedStatusSC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_DungeonClearedStatusSC();

// src: The initializer's string literal supplies the name.
void InitializeClearedStatusFixedString()
{
    BSFixedString_ctor(&PipboyMapData_DungeonClearedStatusSC, "ClearedStatus");
    atexit_f(destroy_DungeonClearedStatusSC);
}
}   // namespace f4m_142a91530

// @f4 0x142a915e0
// `dynamic initializer for 'PipboyMapData::LocalMarkerKeySC''   pipboymapdata.cpp:54
namespace f4m_142a915f0 {
class BSFixedString;

extern BSFixedString PipboyMapData_LocalMarkerKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_LocalMarkerKeySC();

// src: The initializer's string literal supplies the name.
void InitializeLocalFixedString()
{
    BSFixedString_ctor(&PipboyMapData_LocalMarkerKeySC, "Local");
    atexit_f(destroy_LocalMarkerKeySC);
}
}   // namespace f4m_142a915f0

// @f4 0x142a91610
// `dynamic initializer for 'PipboyMapData::LocationDiscoveredFlagKeySC''   pipboymapdata.cpp:73
namespace f4m_142a91620 {
class BSFixedString;

extern BSFixedString PipboyMapData_LocationDiscoveredFlagKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_LocationDiscoveredFlagKeySC();

// src: The initializer's string literal supplies the name.
void InitializeDiscoveredFixedString()
{
    BSFixedString_ctor(&PipboyMapData_LocationDiscoveredFlagKeySC, "Discovered");
    atexit_f(destroy_LocationDiscoveredFlagKeySC);
}
}   // namespace f4m_142a91620

// @f4 0x142a91640
// `dynamic initializer for 'PipboyMapData::LocationFormIdKeySC''   pipboymapdata.cpp:71
namespace f4m_142a91650 {
class BSFixedString;

extern BSFixedString PipboyMapData_LocationFormIdKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_LocationFormIdKeySC();

// src: The initializer's string literal supplies the name.
void InitializeLocationFormIdFixedString()
{
    BSFixedString_ctor(&PipboyMapData_LocationFormIdKeySC, "LocationFormId");
    atexit_f(destroy_LocationFormIdKeySC);
}
}   // namespace f4m_142a91650

// @f4 0x142a91670
// `dynamic initializer for 'PipboyMapData::LocationMarkerFormIdKeySC''   pipboymapdata.cpp:72
namespace f4m_142a91680 {
class BSFixedString;

extern BSFixedString PipboyMapData_LocationMarkerFormIdKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_LocationMarkerFormIdKeySC();

// src: The initializer's string literal supplies the name.
void InitializeLocationMarkerFormIdFixedString()
{
    BSFixedString_ctor(&PipboyMapData_LocationMarkerFormIdKeySC, "LocationMarkerFormId");
    atexit_f(destroy_LocationMarkerFormIdKeySC);
}
}   // namespace f4m_142a91680

// @f4 0x142a916a0
// `dynamic initializer for 'PipboyMapData::MapExtentsKeySC''   pipboymapdata.cpp:83
namespace f4m_142a916b0 {
class BSFixedString;

extern BSFixedString PipboyMapData_MapExtentsKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_MapExtentsKeySC();

// src: The initializer's string literal supplies the name.
void InitializeExtentsFixedString()
{
    BSFixedString_ctor(&PipboyMapData_MapExtentsKeySC, "Extents");
    atexit_f(destroy_MapExtentsKeySC);
}
}   // namespace f4m_142a916b0

// @f4 0x142a916d0
// `dynamic initializer for 'PipboyMapData::MapExtentsNorthEastXKeySC''   pipboymapdata.cpp:86
namespace f4m_142a916e0 {
class BSFixedString;

extern BSFixedString PipboyMapData_MapExtentsNorthEastXKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_MapExtentsNorthEastXKeySC();

// src: The initializer's string literal supplies the name.
void InitializeNexFixedString()
{
    BSFixedString_ctor(&PipboyMapData_MapExtentsNorthEastXKeySC, "NEX");
    atexit_f(destroy_MapExtentsNorthEastXKeySC);
}
}   // namespace f4m_142a916e0

// @f4 0x142a91700
// `dynamic initializer for 'PipboyMapData::MapExtentsNorthEastYKeySC''   pipboymapdata.cpp:87
namespace f4m_142a91710 {
class BSFixedString;

extern BSFixedString PipboyMapData_MapExtentsNorthEastYKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_MapExtentsNorthEastYKeySC();

// src: The initializer's string literal supplies the name.
void InitializeNeyFixedString()
{
    BSFixedString_ctor(&PipboyMapData_MapExtentsNorthEastYKeySC, "NEY");
    atexit_f(destroy_MapExtentsNorthEastYKeySC);
}
}   // namespace f4m_142a91710

// @f4 0x142a91730
// `dynamic initializer for 'PipboyMapData::MapExtentsNorthWestXKeySC''   pipboymapdata.cpp:84
namespace f4m_142a91740 {
class BSFixedString;

extern BSFixedString PipboyMapData_MapExtentsNorthWestXKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_MapExtentsNorthWestXKeySC();

// src: The initializer's string literal supplies the name.
void InitializeNwxFixedString()
{
    BSFixedString_ctor(&PipboyMapData_MapExtentsNorthWestXKeySC, "NWX");
    atexit_f(destroy_MapExtentsNorthWestXKeySC);
}
}   // namespace f4m_142a91740

// @f4 0x142a91760
// `dynamic initializer for 'PipboyMapData::MapExtentsNorthWestYKeySC''   pipboymapdata.cpp:85
namespace f4m_142a91770 {
class BSFixedString;

extern BSFixedString PipboyMapData_MapExtentsNorthWestYKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_MapExtentsNorthWestYKeySC();

// src: The initializer's string literal supplies the name.
void InitializeNwyFixedString()
{
    BSFixedString_ctor(&PipboyMapData_MapExtentsNorthWestYKeySC, "NWY");
    atexit_f(destroy_MapExtentsNorthWestYKeySC);
}
}   // namespace f4m_142a91770

// @f4 0x142a91790
// `dynamic initializer for 'PipboyMapData::MapExtentsSouthWestXKeySC''   pipboymapdata.cpp:88
namespace f4m_142a917a0 {
class BSFixedString;

extern BSFixedString PipboyMapData_MapExtentsSouthWestXKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_MapExtentsSouthWestXKeySC();

// src: The initializer's string literal supplies the name.
void InitializeSwxFixedString()
{
    BSFixedString_ctor(&PipboyMapData_MapExtentsSouthWestXKeySC, "SWX");
    atexit_f(destroy_MapExtentsSouthWestXKeySC);
}
}   // namespace f4m_142a917a0

// @f4 0x142a917c0
// `dynamic initializer for 'PipboyMapData::MapExtentsSouthWestYKeySC''   pipboymapdata.cpp:89
namespace f4m_142a917d0 {
class BSFixedString;

extern BSFixedString PipboyMapData_MapExtentsSouthWestYKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_MapExtentsSouthWestYKeySC();

// src: The initializer's string literal supplies the name.
void InitializeSwyFixedString()
{
    BSFixedString_ctor(&PipboyMapData_MapExtentsSouthWestYKeySC, "SWY");
    atexit_f(destroy_MapExtentsSouthWestYKeySC);
}
}   // namespace f4m_142a917d0

// @f4 0x142a917f0
// `dynamic initializer for 'PipboyMapData::MarkerHeightStateKeySC''   pipboymapdata.cpp:68
namespace f4m_142a91800 {
class BSFixedString;

extern BSFixedString PipboyMapData_MarkerHeightStateKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_MarkerHeightStateKeySC();

// src: The initializer's string literal supplies the name.
void InitializeHeightFixedString()
{
    BSFixedString_ctor(&PipboyMapData_MarkerHeightStateKeySC, "Height");
    atexit_f(destroy_MarkerHeightStateKeySC);
}
}   // namespace f4m_142a91800

// @f4 0x142a91820
// `dynamic initializer for 'PipboyMapData::MarkerIconTypeKeySC''   pipboymapdata.cpp:65
namespace f4m_142a91830 {
class BSFixedString;

extern BSFixedString PipboyMapData_MarkerIconTypeKeySC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_MarkerIconTypeKeySC();
extern int atexit_f(void (*cleanup)());

void init_MarkerIconTypeKeySC()
{
    BSFixedString_ctor(&PipboyMapData_MarkerIconTypeKeySC, "Type");
    atexit_f(destroy_MarkerIconTypeKeySC);
}
}   // namespace f4m_142a91830

// @f4 0x142a91850
// `dynamic initializer for 'PipboyMapData::MarkerNameKeySC''   pipboymapdata.cpp:64
namespace f4m_142a91860 {
class BSFixedString;

extern BSFixedString PipboyMapData_MarkerNameKeySC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_MarkerNameKeySC();
extern int atexit_f(void (*cleanup)());

void init_MarkerNameKeySC()
{
    BSFixedString_ctor(&PipboyMapData_MarkerNameKeySC, "Name");
    atexit_f(destroy_MarkerNameKeySC);
}
}   // namespace f4m_142a91860

// @f4 0x142a91880
// `dynamic initializer for 'PipboyMapData::MarkerPositionXKeySC''   pipboymapdata.cpp:66
namespace f4m_142a91890 {
extern unsigned char PipboyMapData_MarkerPositionXKeySC[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void destroy_MarkerPositionXKeySC();

void init_MarkerPositionXKeySC()
{
    BSFixedString_ctor(PipboyMapData_MarkerPositionXKeySC, "X");
    atexit_f(destroy_MarkerPositionXKeySC);
}
}   // namespace f4m_142a91890

// @f4 0x142a918b0
// `dynamic initializer for 'PipboyMapData::MarkerPositionYKeySC''   pipboymapdata.cpp:67
namespace f4m_142a918c0 {
class BSFixedString;

extern BSFixedString PipboyMapData_MarkerPositionYKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_MarkerPositionYKeySC();

// src: The initializer's string literal supplies the name.
void InitializeYFixedString()
{
    BSFixedString_ctor(&PipboyMapData_MarkerPositionYKeySC, "Y");
    atexit_f(destroy_MarkerPositionYKeySC);
}
}   // namespace f4m_142a918c0

// @f4 0x142a918e0
// `dynamic initializer for 'PipboyMapData::MarkerRotationKeySC''   pipboymapdata.cpp:69
namespace f4m_142a918f0 {
class BSFixedString;

extern BSFixedString PipboyMapData_MarkerRotationKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_MarkerRotationKeySC();

// src: The initializer's string literal supplies the name.
void InitializeRotationFixedString()
{
    BSFixedString_ctor(&PipboyMapData_MarkerRotationKeySC, "Rotation");
    atexit_f(destroy_MarkerRotationKeySC);
}
}   // namespace f4m_142a918f0

// @f4 0x142a91910
// `dynamic initializer for 'PipboyMapData::MarkerVisibleKeySC''   pipboymapdata.cpp:70
namespace f4m_142a91920 {
class BSFixedString;

extern BSFixedString PipboyMapData_MarkerVisibleKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_MarkerVisibleKeySC();

// src: The initializer's string literal supplies the name.
void InitializeVisibleFixedString()
{
    BSFixedString_ctor(&PipboyMapData_MarkerVisibleKeySC, "Visible");
    atexit_f(destroy_MarkerVisibleKeySC);
}
}   // namespace f4m_142a91920

// @f4 0x142a91990
// `dynamic initializer for 'PipboyMapData::PlayerMarkerKeySC''   pipboymapdata.cpp:57
namespace f4m_142a919a0 {
class BSFixedString;

extern BSFixedString PipboyMapData_PlayerMarkerKeySC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_PlayerMarkerKeySC();
extern int atexit_f(void (*cleanup)());

void init_PlayerMarkerKeySC()
{
    BSFixedString_ctor(&PipboyMapData_PlayerMarkerKeySC, "Player");
    atexit_f(destroy_PlayerMarkerKeySC);
}
}   // namespace f4m_142a919a0

// @f4 0x142a919c0
// `dynamic initializer for 'PipboyMapData::PowerArmorMarkerKeySC''   pipboymapdata.cpp:62
namespace f4m_142a919d0 {
class BSFixedString;

extern BSFixedString PipboyMapData_PowerArmorMarkerKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_PowerArmorMarkerKeySC();

// src: The initializer's string literal supplies the name.
void InitializePowerArmorFixedString()
{
    BSFixedString_ctor(&PipboyMapData_PowerArmorMarkerKeySC, "PowerArmor");
    atexit_f(destroy_PowerArmorMarkerKeySC);
}
}   // namespace f4m_142a919d0

// @f4 0x142a919f0
// `dynamic initializer for 'PipboyMapData::QuestMarkerOnDoorFlagSC''   pipboymapdata.cpp:75
namespace f4m_142a91a00 {
class BSFixedString;

extern BSFixedString PipboyMapData_QuestMarkerOnDoorFlagSC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_QuestMarkerOnDoorFlagSC();

// src: The initializer's string literal supplies the name.
void InitializeOnDoorFixedString()
{
    BSFixedString_ctor(&PipboyMapData_QuestMarkerOnDoorFlagSC, "OnDoor");
    atexit_f(destroy_QuestMarkerOnDoorFlagSC);
}
}   // namespace f4m_142a91a00

// @f4 0x142a91a20
// `dynamic initializer for 'PipboyMapData::QuestMarkerQuestIdSC''   pipboymapdata.cpp:76
namespace f4m_142a91a30 {
class BSFixedString;

extern BSFixedString PipboyMapData_QuestMarkerQuestIdSC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_QuestMarkerQuestIdSC();

// src: The initializer's string literal supplies the name.
void InitializeQuestIdFixedString()
{
    BSFixedString_ctor(&PipboyMapData_QuestMarkerQuestIdSC, "QuestId");
    atexit_f(destroy_QuestMarkerQuestIdSC);
}
}   // namespace f4m_142a91a30

// @f4 0x142a91a50
// `dynamic initializer for 'PipboyMapData::QuestMarkerSharedFlagSC''   pipboymapdata.cpp:74
namespace f4m_142a91a60 {
class BSFixedString;

extern BSFixedString PipboyMapData_QuestMarkerSharedFlagSC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_QuestMarkerSharedFlagSC();

// src: The initializer's string literal supplies the name.
void InitializeSharedFixedString()
{
    BSFixedString_ctor(&PipboyMapData_QuestMarkerSharedFlagSC, "Shared");
    atexit_f(destroy_QuestMarkerSharedFlagSC);
}
}   // namespace f4m_142a91a60

// @f4 0x142a91a80
// `dynamic initializer for 'PipboyMapData::QuestMarkersKeySC''   pipboymapdata.cpp:60
namespace f4m_142a91a90 {
class BSFixedString;

extern BSFixedString PipboyMapData_QuestMarkersKeySC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_QuestMarkersKeySC();
extern int atexit_f(void (*cleanup)());

void init_QuestMarkersKeySC()
{
    BSFixedString_ctor(&PipboyMapData_QuestMarkersKeySC, "Quests");
    atexit_f(destroy_QuestMarkersKeySC);
}
}   // namespace f4m_142a91a90

// @f4 0x142a91ab0
// `dynamic initializer for 'PipboyMapData::TravelLocationMarkersKeySC''   pipboymapdata.cpp:58
namespace f4m_142a91ac0 {
class BSFixedString;

extern BSFixedString PipboyMapData_TravelLocationMarkersKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TravelLocationMarkersKeySC();

// src: The initializer's string literal supplies the name.
void InitializeLocationsFixedString()
{
    BSFixedString_ctor(&PipboyMapData_TravelLocationMarkersKeySC, "Locations");
    atexit_f(destroy_TravelLocationMarkersKeySC);
}
}   // namespace f4m_142a91ac0

// @f4 0x142a91ae0
// `dynamic initializer for 'PipboyMapData::WorkshopHappinessPctSC''   pipboymapdata.cpp:80
namespace f4m_142a91af0 {
class BSFixedString;

extern BSFixedString PipboyMapData_WorkshopHappinessPctSC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_WorkshopHappinessPctSC();

// src: The initializer's string literal supplies the name.
void InitializeWorkshopHappinessPctFixedString()
{
    BSFixedString_ctor(&PipboyMapData_WorkshopHappinessPctSC, "WorkshopHappinessPct");
    atexit_f(destroy_WorkshopHappinessPctSC);
}
}   // namespace f4m_142a91af0

// @f4 0x142a91b10
// `dynamic initializer for 'PipboyMapData::WorkshopLinkedLocationsSC''   pipboymapdata.cpp:81
namespace f4m_142a91b20 {
class BSFixedString;

extern BSFixedString PipboyMapData_WorkshopLinkedLocationsSC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_WorkshopLinkedLocationsSC();

// src: The initializer's string literal supplies the name.
void InitializeWorkshopLinkedLocationsFixedString()
{
    BSFixedString_ctor(&PipboyMapData_WorkshopLinkedLocationsSC, "WorkshopLinkedLocations");
    atexit_f(destroy_WorkshopLinkedLocationsSC);
}
}   // namespace f4m_142a91b20

// @f4 0x142a91b40
// `dynamic initializer for 'PipboyMapData::WorkshopOwnedSC''   pipboymapdata.cpp:78
namespace f4m_142a91b50 {
class BSFixedString;

extern BSFixedString PipboyMapData_WorkshopOwnedSC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_WorkshopOwnedSC();

// src: The initializer's string literal supplies the name.
void InitializeWorkshopOwnedFixedString()
{
    BSFixedString_ctor(&PipboyMapData_WorkshopOwnedSC, "WorkshopOwned");
    atexit_f(destroy_WorkshopOwnedSC);
}
}   // namespace f4m_142a91b50

// @f4 0x142a91b70
// `dynamic initializer for 'PipboyMapData::WorkshopPopulationSC''   pipboymapdata.cpp:79
namespace f4m_142a91b80 {
class BSFixedString;

extern BSFixedString PipboyMapData_WorkshopPopulationSC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_WorkshopPopulationSC();

// src: The initializer's string literal supplies the name.
void InitializeWorkshopPopulationFixedString()
{
    BSFixedString_ctor(&PipboyMapData_WorkshopPopulationSC, "WorkshopPopulation");
    atexit_f(destroy_WorkshopPopulationSC);
}
}   // namespace f4m_142a91b80

// @f4 0x142a91ba0
// `dynamic initializer for 'PipboyMapData::WorldMapTextureKeySC''   pipboymapdata.cpp:52
namespace f4m_142a91bb0 {
class BSFixedString;

extern BSFixedString PipboyMapData_WorldMapTextureKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_WorldMapTextureKeySC();

// src: The initializer's string literal supplies the name.
void InitializeWorldMapTextureFixedString()
{
    BSFixedString_ctor(&PipboyMapData_WorldMapTextureKeySC, "WorldMapTexture");
    atexit_f(destroy_WorldMapTextureKeySC);
}
}   // namespace f4m_142a91bb0

// @f4 0x142a91bd0
// `dynamic initializer for 'PipboyMapData::WorldMarkerKeySC''   pipboymapdata.cpp:55
namespace f4m_142a91be0 {
class BSFixedString;

extern BSFixedString PipboyMapData_WorldMarkerKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_WorldMarkerKeySC();

// src: The initializer's string literal supplies the name.
void InitializeWorldFixedString()
{
    BSFixedString_ctor(&PipboyMapData_WorldMarkerKeySC, "World");
    atexit_f(destroy_WorldMarkerKeySC);
}
}   // namespace f4m_142a91be0

// @f4 0x142a91c00
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a91c10 {
extern float DEG_1_f;
extern float DEG_15_f;

float init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
    return DEG_1_f * 15.0f;
}
}   // namespace f4m_142a91c10

// @f4 0x142a91c20
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a91c30 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a91c30

// @f4 0x142a91c40
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a91c50 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a91c50

// @f4 0x142a91c50
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a91c60 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a91c60

// @f4 0x142a91c70
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a91c80 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a91c80

// @f4 0x142a91c90
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a91ca0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a91ca0

// @f4 0x142a91cb0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a91cc0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a91cc0

// @f4 0x142a91cd0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a91ce0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a697a4;
extern float DAT_145a697a8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a697a4 = fBS2HkScaleSC_f;
	DAT_145a697a8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a91ce0

// @f4 0x142a91d00
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a91d10 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a69794;
extern float DAT_145a69798;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a69794 = fHk2BSScaleSC;
	DAT_145a69798 = fHk2BSScaleSC;
}
}   // namespace f4m_142a91d10

// @f4 0x142bd3820
// `dynamic atexit destructor for 'PipboyMapData::CurrCellNameKeySC''
namespace f4m_142bd3830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_CurrCellNameKeySC;
void BSFixedString_dtor(void *object);

void destroy_CurrCellNameKeySC() { BSFixedString_dtor(&PipboyMapData_CurrCellNameKeySC); }
}   // namespace f4m_142bd3830

// @f4 0x142bd3830
// `dynamic atexit destructor for 'PipboyMapData::CurrWorldspaceNameKeySC''
namespace f4m_142bd3840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_CurrWorldspaceNameKeySC;
void BSFixedString_dtor(void *object);

void destroy_CurrWorldspaceNameKeySC() { BSFixedString_dtor(&PipboyMapData_CurrWorldspaceNameKeySC); }
}   // namespace f4m_142bd3840

// @f4 0x142bd3840
// `dynamic atexit destructor for 'PipboyMapData::CustomMarkerKeySC''
namespace f4m_142bd3850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_CustomMarkerKeySC;
void BSFixedString_dtor(void *object);

void destroy_CustomMarkerKeySC() { BSFixedString_dtor(&PipboyMapData_CustomMarkerKeySC); }
}   // namespace f4m_142bd3850

// @f4 0x142bd3850
// `dynamic atexit destructor for 'PipboyMapData::DoorMarkersKeySC''
namespace f4m_142bd3860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_DoorMarkersKeySC;
void BSFixedString_dtor(void *object);

void destroy_DoorMarkersKeySC() { BSFixedString_dtor(&PipboyMapData_DoorMarkersKeySC); }
}   // namespace f4m_142bd3860

// @f4 0x142bd3860
// `dynamic atexit destructor for 'PipboyMapData::DungeonClearedStatusSC''
namespace f4m_142bd3870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_DungeonClearedStatusSC;
void BSFixedString_dtor(void *object);

void destroy_DungeonClearedStatusSC() { BSFixedString_dtor(&PipboyMapData_DungeonClearedStatusSC); }
}   // namespace f4m_142bd3870

// @f4 0x142bd3870
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd3880 {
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
}   // namespace f4m_142bd3880

// @f4 0x142bd38d0
// `dynamic atexit destructor for 'PipboyMapData::LocalMarkerKeySC''
namespace f4m_142bd38e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_LocalMarkerKeySC;
void BSFixedString_dtor(void *object);

void destroy_LocalMarkerKeySC() { BSFixedString_dtor(&PipboyMapData_LocalMarkerKeySC); }
}   // namespace f4m_142bd38e0

// @f4 0x142bd38e0
// `dynamic atexit destructor for 'PipboyMapData::LocationDiscoveredFlagKeySC''
namespace f4m_142bd38f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_LocationDiscoveredFlagKeySC;
void BSFixedString_dtor(void *object);

void destroy_LocationDiscoveredFlagKeySC() { BSFixedString_dtor(&PipboyMapData_LocationDiscoveredFlagKeySC); }
}   // namespace f4m_142bd38f0

// @f4 0x142bd38f0
// `dynamic atexit destructor for 'PipboyMapData::LocationFormIdKeySC''
namespace f4m_142bd3900 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_LocationFormIdKeySC;
void BSFixedString_dtor(void *object);

void destroy_LocationFormIdKeySC() { BSFixedString_dtor(&PipboyMapData_LocationFormIdKeySC); }
}   // namespace f4m_142bd3900

// @f4 0x142bd3900
// `dynamic atexit destructor for 'PipboyMapData::LocationMarkerFormIdKeySC''
namespace f4m_142bd3910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_LocationMarkerFormIdKeySC;
void BSFixedString_dtor(void *object);

void destroy_LocationMarkerFormIdKeySC() { BSFixedString_dtor(&PipboyMapData_LocationMarkerFormIdKeySC); }
}   // namespace f4m_142bd3910

// @f4 0x142bd3910
// `dynamic atexit destructor for 'PipboyMapData::MapExtentsKeySC''
namespace f4m_142bd3920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MapExtentsKeySC;
void BSFixedString_dtor(void *object);

void destroy_MapExtentsKeySC() { BSFixedString_dtor(&PipboyMapData_MapExtentsKeySC); }
}   // namespace f4m_142bd3920

// @f4 0x142bd3920
// `dynamic atexit destructor for 'PipboyMapData::MapExtentsNorthEastXKeySC''
namespace f4m_142bd3930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MapExtentsNorthEastXKeySC;
void BSFixedString_dtor(void *object);

void destroy_MapExtentsNorthEastXKeySC() { BSFixedString_dtor(&PipboyMapData_MapExtentsNorthEastXKeySC); }
}   // namespace f4m_142bd3930

// @f4 0x142bd3930
// `dynamic atexit destructor for 'PipboyMapData::MapExtentsNorthEastYKeySC''
namespace f4m_142bd3940 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MapExtentsNorthEastYKeySC;
void BSFixedString_dtor(void *object);

void destroy_MapExtentsNorthEastYKeySC() { BSFixedString_dtor(&PipboyMapData_MapExtentsNorthEastYKeySC); }
}   // namespace f4m_142bd3940

// @f4 0x142bd3940
// `dynamic atexit destructor for 'PipboyMapData::MapExtentsNorthWestXKeySC''
namespace f4m_142bd3950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MapExtentsNorthWestXKeySC;
void BSFixedString_dtor(void *object);

void destroy_MapExtentsNorthWestXKeySC() { BSFixedString_dtor(&PipboyMapData_MapExtentsNorthWestXKeySC); }
}   // namespace f4m_142bd3950

// @f4 0x142bd3950
// `dynamic atexit destructor for 'PipboyMapData::MapExtentsNorthWestYKeySC''
namespace f4m_142bd3960 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MapExtentsNorthWestYKeySC;
void BSFixedString_dtor(void *object);

void destroy_MapExtentsNorthWestYKeySC() { BSFixedString_dtor(&PipboyMapData_MapExtentsNorthWestYKeySC); }
}   // namespace f4m_142bd3960

// @f4 0x142bd3960
// `dynamic atexit destructor for 'PipboyMapData::MapExtentsSouthWestXKeySC''
namespace f4m_142bd3970 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MapExtentsSouthWestXKeySC;
void BSFixedString_dtor(void *object);

void destroy_MapExtentsSouthWestXKeySC() { BSFixedString_dtor(&PipboyMapData_MapExtentsSouthWestXKeySC); }
}   // namespace f4m_142bd3970

// @f4 0x142bd3970
// `dynamic atexit destructor for 'PipboyMapData::MapExtentsSouthWestYKeySC''
namespace f4m_142bd3980 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MapExtentsSouthWestYKeySC;
void BSFixedString_dtor(void *object);

void destroy_MapExtentsSouthWestYKeySC() { BSFixedString_dtor(&PipboyMapData_MapExtentsSouthWestYKeySC); }
}   // namespace f4m_142bd3980

// @f4 0x142bd3980
// `dynamic atexit destructor for 'PipboyMapData::MarkerHeightStateKeySC''
namespace f4m_142bd3990 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MarkerHeightStateKeySC;
void BSFixedString_dtor(void *object);

void destroy_MarkerHeightStateKeySC() { BSFixedString_dtor(&PipboyMapData_MarkerHeightStateKeySC); }
}   // namespace f4m_142bd3990

// @f4 0x142bd3990
// `dynamic atexit destructor for 'PipboyMapData::MarkerIconTypeKeySC''
namespace f4m_142bd39a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MarkerIconTypeKeySC;
void BSFixedString_dtor(void *object);

void destroy_MarkerIconTypeKeySC() { BSFixedString_dtor(&PipboyMapData_MarkerIconTypeKeySC); }
}   // namespace f4m_142bd39a0

// @f4 0x142bd39a0
// `dynamic atexit destructor for 'PipboyMapData::MarkerNameKeySC''
namespace f4m_142bd39b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MarkerNameKeySC;
void BSFixedString_dtor(void *object);

void destroy_MarkerNameKeySC() { BSFixedString_dtor(&PipboyMapData_MarkerNameKeySC); }
}   // namespace f4m_142bd39b0

// @f4 0x142bd39b0
// `dynamic atexit destructor for 'PipboyMapData::MarkerPositionXKeySC''
namespace f4m_142bd39c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MarkerPositionXKeySC;
void BSFixedString_dtor(void *object);

void destroy_MarkerPositionXKeySC() { BSFixedString_dtor(&PipboyMapData_MarkerPositionXKeySC); }
}   // namespace f4m_142bd39c0

// @f4 0x142bd39c0
// `dynamic atexit destructor for 'PipboyMapData::MarkerPositionYKeySC''
namespace f4m_142bd39d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MarkerPositionYKeySC;
void BSFixedString_dtor(void *object);

void destroy_MarkerPositionYKeySC() { BSFixedString_dtor(&PipboyMapData_MarkerPositionYKeySC); }
}   // namespace f4m_142bd39d0

// @f4 0x142bd39d0
// `dynamic atexit destructor for 'PipboyMapData::MarkerRotationKeySC''
namespace f4m_142bd39e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MarkerRotationKeySC;
void BSFixedString_dtor(void *object);

void destroy_MarkerRotationKeySC() { BSFixedString_dtor(&PipboyMapData_MarkerRotationKeySC); }
}   // namespace f4m_142bd39e0

// @f4 0x142bd39e0
// `dynamic atexit destructor for 'PipboyMapData::MarkerVisibleKeySC''
namespace f4m_142bd39f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_MarkerVisibleKeySC;
void BSFixedString_dtor(void *object);

void destroy_MarkerVisibleKeySC() { BSFixedString_dtor(&PipboyMapData_MarkerVisibleKeySC); }
}   // namespace f4m_142bd39f0

// @f4 0x142bd3a40
// `dynamic atexit destructor for 'PipboyMapData::PlayerMarkerKeySC''
namespace f4m_142bd3a50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_PlayerMarkerKeySC;
void BSFixedString_dtor(void *object);

void destroy_PlayerMarkerKeySC() { BSFixedString_dtor(&PipboyMapData_PlayerMarkerKeySC); }
}   // namespace f4m_142bd3a50

// @f4 0x142bd3a50
// `dynamic atexit destructor for 'PipboyMapData::PowerArmorMarkerKeySC''
namespace f4m_142bd3a60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_PowerArmorMarkerKeySC;
void BSFixedString_dtor(void *object);

void destroy_PowerArmorMarkerKeySC() { BSFixedString_dtor(&PipboyMapData_PowerArmorMarkerKeySC); }
}   // namespace f4m_142bd3a60

// @f4 0x142bd3a60
// `dynamic atexit destructor for 'PipboyMapData::QuestMarkerOnDoorFlagSC''
namespace f4m_142bd3a70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_QuestMarkerOnDoorFlagSC;
void BSFixedString_dtor(void *object);

void destroy_QuestMarkerOnDoorFlagSC() { BSFixedString_dtor(&PipboyMapData_QuestMarkerOnDoorFlagSC); }
}   // namespace f4m_142bd3a70

// @f4 0x142bd3a70
// `dynamic atexit destructor for 'PipboyMapData::QuestMarkerQuestIdSC''
namespace f4m_142bd3a80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_QuestMarkerQuestIdSC;
void BSFixedString_dtor(void *object);

void destroy_QuestMarkerQuestIdSC() { BSFixedString_dtor(&PipboyMapData_QuestMarkerQuestIdSC); }
}   // namespace f4m_142bd3a80

// @f4 0x142bd3a80
// `dynamic atexit destructor for 'PipboyMapData::QuestMarkerSharedFlagSC''
namespace f4m_142bd3a90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_QuestMarkerSharedFlagSC;
void BSFixedString_dtor(void *object);

void destroy_QuestMarkerSharedFlagSC() { BSFixedString_dtor(&PipboyMapData_QuestMarkerSharedFlagSC); }
}   // namespace f4m_142bd3a90

// @f4 0x142bd3a90
// `dynamic atexit destructor for 'PipboyMapData::QuestMarkersKeySC''
namespace f4m_142bd3aa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_QuestMarkersKeySC;
void BSFixedString_dtor(void *object);

void destroy_QuestMarkersKeySC() { BSFixedString_dtor(&PipboyMapData_QuestMarkersKeySC); }
}   // namespace f4m_142bd3aa0

// @f4 0x142bd3aa0
// `dynamic atexit destructor for 'PipboyMapData::TravelLocationMarkersKeySC''
namespace f4m_142bd3ab0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_TravelLocationMarkersKeySC;
void BSFixedString_dtor(void *object);

void destroy_TravelLocationMarkersKeySC() { BSFixedString_dtor(&PipboyMapData_TravelLocationMarkersKeySC); }
}   // namespace f4m_142bd3ab0

// @f4 0x142bd3ab0
// `dynamic atexit destructor for 'PipboyMapData::WorkshopHappinessPctSC''
namespace f4m_142bd3ac0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_WorkshopHappinessPctSC;
void BSFixedString_dtor(void *object);

void destroy_WorkshopHappinessPctSC() { BSFixedString_dtor(&PipboyMapData_WorkshopHappinessPctSC); }
}   // namespace f4m_142bd3ac0

// @f4 0x142bd3ac0
// `dynamic atexit destructor for 'PipboyMapData::WorkshopLinkedLocationsSC''
namespace f4m_142bd3ad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_WorkshopLinkedLocationsSC;
void BSFixedString_dtor(void *object);

void destroy_WorkshopLinkedLocationsSC() { BSFixedString_dtor(&PipboyMapData_WorkshopLinkedLocationsSC); }
}   // namespace f4m_142bd3ad0

// @f4 0x142bd3ad0
// `dynamic atexit destructor for 'PipboyMapData::WorkshopOwnedSC''
namespace f4m_142bd3ae0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_WorkshopOwnedSC;
void BSFixedString_dtor(void *object);

void destroy_WorkshopOwnedSC() { BSFixedString_dtor(&PipboyMapData_WorkshopOwnedSC); }
}   // namespace f4m_142bd3ae0

// @f4 0x142bd3ae0
// `dynamic atexit destructor for 'PipboyMapData::WorkshopPopulationSC''
namespace f4m_142bd3af0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_WorkshopPopulationSC;
void BSFixedString_dtor(void *object);

void destroy_WorkshopPopulationSC() { BSFixedString_dtor(&PipboyMapData_WorkshopPopulationSC); }
}   // namespace f4m_142bd3af0

// @f4 0x142bd3af0
// `dynamic atexit destructor for 'PipboyMapData::WorldMapTextureKeySC''
namespace f4m_142bd3b00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_WorldMapTextureKeySC;
void BSFixedString_dtor(void *object);

void destroy_WorldMapTextureKeySC() { BSFixedString_dtor(&PipboyMapData_WorldMapTextureKeySC); }
}   // namespace f4m_142bd3b00

// @f4 0x142bd3b00
// `dynamic atexit destructor for 'PipboyMapData::WorldMarkerKeySC''
namespace f4m_142bd3b10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMapData_WorldMarkerKeySC;
void BSFixedString_dtor(void *object);

void destroy_WorldMarkerKeySC() { BSFixedString_dtor(&PipboyMapData_WorldMarkerKeySC); }
}   // namespace f4m_142bd3b10
