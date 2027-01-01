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

// @f4 0x140c29880
// PipboyObject::CreateMember<unsigned char>   pipboyobject.h:178
namespace f4m_140c29890 {
extern int DAT_1438cce00;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Allocator DAT_1438cc980;struct Owner;struct Object{Object* PipboyPrimitiveThrottledValue_ctor_2(void*,unsigned char,Owner*,void*);};struct Owner{void PipboyObject_AddMember(void*,Object*);Object* PipboyObject_CreateMember_2(void*,const unsigned char&,void*,void*);};Object* Owner::PipboyObject_CreateMember_2(void* key,const unsigned char& kind,void* arg,void* last){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);Object* memory=(Object*)DAT_1438cc980.MemoryManager_Allocate(0x70,0,false);Object* result;if(memory)result=memory->PipboyPrimitiveThrottledValue_ctor_2(arg,kind,this,last);else result=0;PipboyObject_AddMember(key,result);return result;}
}   // namespace f4m_140c29890

// @f4 0x140c29b70
// PipboyObject::CreateMember<bool>   pipboyobject.h:178
namespace f4m_140c29b80 {
extern int DAT_1438cce00;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Allocator DAT_1438cc980;struct Owner;struct Object{Object* PipboyPrimitiveThrottledValue_ctor_3(void*,unsigned char,Owner*,void*);};struct Owner{void PipboyObject_AddMember(void*,Object*);Object* PipboyObject_CreateMember_4(void*,const unsigned char&,void*,void*);};Object* Owner::PipboyObject_CreateMember_4(void* key,const unsigned char& kind,void* arg,void* last){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);Object* memory=(Object*)DAT_1438cc980.MemoryManager_Allocate(0x70,0,false);Object* result;if(memory)result=memory->PipboyPrimitiveThrottledValue_ctor_3(arg,kind,this,last);else result=0;PipboyObject_AddMember(key,result);return result;}
}   // namespace f4m_140c29b80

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
