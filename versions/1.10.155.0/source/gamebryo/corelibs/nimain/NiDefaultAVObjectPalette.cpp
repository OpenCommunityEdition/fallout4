#include "f4_common.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <stddef.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x141bbf9c0
// RecurseAndAddObjectsToPalette   nidefaultavobjectpalette.cpp:259
namespace f4m_141bbf9d0 {
class NiAVObject;
class NiDefaultAVObjectPalette;

class NiObjectNET
{
public:
    uint8_t pad00[0x10];
    uint8_t m_kName[0x10];
};

class NiAVObject : public NiObjectNET
{
public:
    uint8_t pad20[0x108];
    NiAVObject** m_ppkChildren;
    uint16_t pad130;
    uint16_t m_usNumChildren;
    uint8_t pad134[0x154];
};

class NiAVObjectPalette
{
public:
    virtual ~NiAVObjectPalette();
};

class NiDefaultAVObjectPalette : public NiAVObjectPalette
{
public:
    uint8_t pad08[8];
    uint8_t m_kHash[0x30];
    NiAVObject* m_pkScene;
};

extern "C" const char* BSFixedString_QString(void* name);
void RecurseAndAddObjectsToPalette_f(NiAVObject* apObj3D, NiDefaultAVObjectPalette* apPalette);

// src: PC_PDB_2019 0x141bbf9d0
void RecurseAndAddObjectsToPalette(NiAVObject* apObj3D, NiDefaultAVObjectPalette* apPalette)
{
    if (!apObj3D)
        return;
    if (!apPalette)
        return;

    if (BSFixedString_QString((uint8_t*)apObj3D + 0x10))
    {
        void** vtable = *(void***)apPalette;
        ((void (__fastcall *)(NiDefaultAVObjectPalette*, const char*, NiAVObject*))vtable[0x148 / 8])(
            apPalette, (const char*)((uint8_t*)apObj3D + 0x10), apObj3D);
    }

    void** objVtable = *(void***)apObj3D;
    NiAVObject* parent = ((NiAVObject* (__fastcall *)(NiAVObject*))objVtable[0x20 / 8])(apObj3D);
    if (parent)
    {
        uint32_t index = 0;
        uint32_t count = parent->m_usNumChildren;
        if (index < count)
        {
            do
            {
                RecurseAndAddObjectsToPalette_f(parent->m_ppkChildren[index], apPalette);
                ++index;
                count = parent->m_usNumChildren;
            } while (index < count);
        }
    }
}
}   // namespace f4m_141bbf9d0

// @f4 0x141bbfa60
// RecurseAndRemoveObjectsFromPalette   nidefaultavobjectpalette.cpp:275
namespace f4m_141bbfa70 {
struct NameString;
const char* BSFixedString_QString(NameString* name);

class NiNode;

class NameVisitor {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void VisitName(NameString* name, uint32_t flags);
};

class NiAVObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiNode* GetAsNiNode();

    uint64_t unk08;
    NameString* name;
};

class NiNode : public NiAVObject {
public:
    struct ChildArray {
        NiAVObject* GetAt(uint32_t index) const { return data[index]; }
        uint16_t GetSize() const { return size; }

        void* vtable;
        NiAVObject** data;
        uint16_t capacity;
        uint16_t size;
    };

    uint8_t unk018[0x108];
    ChildArray children;
};

// Visits the names of the object and its whole subtree.
void RecurseAndRemoveObjectsFromPalette_f(NiAVObject* object, NameVisitor* visitor) {
    if (object && visitor) {
        if (BSFixedString_QString(reinterpret_cast<NameString*>(&object->name))) {
            visitor->VisitName(reinterpret_cast<NameString*>(&object->name), 0);
        }
        NiNode* node = object->GetAsNiNode();
        if (node) {
            for (uint32_t i = 0; i < node->children.GetSize(); ++i) {
                RecurseAndRemoveObjectsFromPalette_f(node->children.GetAt(i), visitor);
            }
        }
    }
}
}   // namespace f4m_141bbfa70

// @f4 0x141bc02b0
// NiDefaultAVObjectPalette::RegisterStreamables   nidefaultavobjectpalette.cpp:152
namespace f4m_141bc02c0 {
void NiAVObjectPalette_RegisterStreamables();

void NiDefaultAVObjectPalette_RegisterStreamables(void)
{
    NiAVObjectPalette_RegisterStreamables();
    return;
}
}   // namespace f4m_141bc02c0

// @f4 0x141bc0510
// NiDefaultAVObjectPalette::CreateObject   nidefaultavobjectpalette.cpp:81
namespace f4m_141bc0520 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern char DAT_14384965c[];

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kDefaultAVObjectPalette = 0x3b
};

extern __declspec(thread) char DAT_tls_pad_0[0x400];
extern __declspec(thread) char DAT_tls_pad_1[0x400];
extern __declspec(thread) char DAT_tls_pad_2[0x1c0];
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    __forceinline explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    __forceinline ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

protected:
    NiObject();
};

class NiAVObject;
class NiDefaultAVObjectPalette;

extern "C" void NiDefaultAVObjectPalette_ResetAndFillFromScenegraph(NiDefaultAVObjectPalette* self);

struct ScatterEntry
{
    void* m_next;
    unsigned char m_pad[0x10];
};

struct ScatterKernel
{
    unsigned char m_traits;
    unsigned char m_hashPolicy;
    unsigned char m_pad02[2];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pTerminator;
};

struct ScatterBase
{
    ScatterKernel m_kernel;
    unsigned char m_heap[7];
    unsigned char m_pad1f;
    void* pTable;
};

class NiDefaultAVObjectPalette : public NiObject
{
public:
    static NiObject* CreateObject();
    virtual ~NiDefaultAVObjectPalette();

private:
    __declspec(nothrow) __forceinline NiDefaultAVObjectPalette()
    {
        void* table;
        unsigned int size = 1;
        int countdown = 0x1f;
        do
        {
            if (countdown-- == 0)
                break;
            size += size;
        } while (size < 0x25);

        m_table.m_kernel.uiSize = size;
        m_table.m_kernel.uiFree = size;
        m_table.m_kernel.pTerminator = DAT_14384965c;
        m_table.m_kernel.uiLastFree = size;

        table = MemoryManager::Instance().Allocate((size_t)size * 24, 0, false);
        m_table.pTable = table;
        if (table != nullptr && m_table.m_kernel.uiSize != 0)
        {
            ScatterEntry* entry = reinterpret_cast<ScatterEntry*>(
                reinterpret_cast<char*>(table) + 0x10);
            unsigned int i = m_table.m_kernel.uiSize;
            while (i-- != 0)
            {
                entry->m_next = nullptr;
                ++entry;
            }
        }

        m_pkScene = nullptr;
        NiDefaultAVObjectPalette_ResetAndFillFromScenegraph(this);
    }

    unsigned char m_hashTraits[8];
    ScatterBase m_table;
    NiAVObject* m_pkScene;
};

// src: PC_PDB_2019 0x141bc0520
NiObject* NiDefaultAVObjectPalette::CreateObject()
{
    AutoMemContext context(kDefaultAVObjectPalette);
    return new NiDefaultAVObjectPalette;
}
}   // namespace f4m_141bc0520

// @f4 0x141bc0890
// NiDefaultAVObjectPalette::ResetAndFillFromScenegraph   nidefaultavobjectpalette.cpp:291
namespace f4m_141bc08a0 {
struct Entry
{
    void* key;
    void* value;
    Entry* next;
};

struct EntryPool;
struct EntryTable
{
    void* owner;
    void* allocator;
    Entry* chainEnd;
    uint32_t allocationPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    void* keyPolicy;
    void* valuePolicy;
    Entry* entries;
    EntryPool* pool;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** value);
void BSFixedString_dtor(Entry* entry);
void RecurseAndAddObjectsToPalette_f(EntryPool* pool, EntryTable* table);

void NiDefaultAVObjectPalette_ResetAndFillFromScenegraph(EntryTable* table)
{
    if (table->pool)
    {
        Entry* entry = table->entries;
        if (entry)
        {
            uint32_t remaining = table->capacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                    entry->next = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            }
        }
        else
        {
            table->capacity = 0;
        }
        const uint32_t capacity = table->capacity;
        uint32_t& freeCount = table->freeCount;
        uint32_t& freeHint = table->freeHint;
        freeCount = capacity;
        freeHint = capacity;
        RecurseAndAddObjectsToPalette_f(table->pool, table);
    }
}
}   // namespace f4m_141bc08a0

// @f4 0x141bc0920
// NiDefaultAVObjectPalette::GetObjectCount   nidefaultavobjectpalette.cpp:305
namespace f4m_141bc0930 {
struct Obj {
    char m_pad_0x0[0x1c];
    int m_a;
    int m_b;
};
int NiDefaultAVObjectPalette_GetObjectCount(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141bc0930

// @f4 0x141bc0930
// CreateNS_NiDefaultAVObjectPalette::Create   nidefaultavobjectpalette.cpp:81
namespace f4m_141bc0940 {
void NiDefaultAVObjectPalette_CreateObject();

void CreateNS_NiDefaultAVObjectPalette_Create(void)
{
    NiDefaultAVObjectPalette_CreateObject();
    return;
}
}   // namespace f4m_141bc0940

// @f4 0x141bc0940
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:606
namespace f4m_141bc0950 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (dtor name)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry141bc0950
{
    BSFixedString key;
    uint64_t value;
    ScatterTableEntry141bc0950* next;
};

struct ScatterTable141bc0950
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141bc0950* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks and destroys the entry)
bool ScatterTable_Remove_141bc0950(ScatterTable141bc0950* table, ScatterTableEntry141bc0950* entries, uint32_t hash, const BSFixedString* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141bc0950* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141bc0950* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry141bc0950* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        entry->key.~BSFixedString();
                    } else {
                        entry->next = 0;
                        entry->key.~BSFixedString();
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141bc0950

// @f4 0x141bc0a50
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:342
namespace f4m_141bc0a60 {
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
}   // namespace f4m_141bc0a60

// @f4 0x141bc0ac0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:962
namespace f4m_141bc0ad0 {
struct MemoryManager;
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct ScatterTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    TableEntry* chainEnd;
    void* allocator;
    TableEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSFixedString_dtor(TableEntry* entry);

inline void FreeEntries(TableEntry* entries)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, entries, false);
}

void BSTScatterTableBase_KillTable(ScatterTable* table, void (*destroy)(void** key, void** value), bool releaseStorage)
{
    TableEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        if (remaining)
        {
            do
            {
                --remaining;
                if (entry->next)
                {
                    destroy(&entry->key, &entry->value);
                    entry->next = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining);
        }
        if (releaseStorage)
        {
            FreeEntries(table->entries);
            table->capacity = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }

    table->freeCount = table->capacity;
    table->freeHint = table->capacity;
}
}   // namespace f4m_141bc0ad0

// @f4 0x141bc0b80
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:962
namespace f4m_141bc0b90 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_2(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_141bc0b90

// @f4 0x141bc0c40
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:438
namespace f4m_141bc0c50 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_141bc0c50
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_141bc0c50* m_next;     // 10

	ScatterEntry_141bc0c50(const BSFixedString& a_key, void* const& a_value, ScatterEntry_141bc0c50* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_141bc0c50* a_entry, ScatterEntry_141bc0c50* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_141bc0c50
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_141bc0c50* m_eolPtr;   // 10

	ScatterEntry_141bc0c50* BSTScatterTableKernel_GetNewEntry(ScatterEntry_141bc0c50* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_141bc0c50* Find(ScatterEntry_141bc0c50* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_141bc0c50* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt(ScatterEntry_141bc0c50* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_141bc0c50::BSTScatterTableKernel_SetAt(ScatterEntry_141bc0c50* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_141bc0c50* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_141bc0c50(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_141bc0c50* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_141bc0c50* freeEntry = BSTScatterTableKernel_GetNewEntry(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_141bc0c50* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_141bc0c50* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_141bc0c50), entry, sizeof(ScatterEntry_141bc0c50));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_141bc0c50

// @f4 0x141bc0db0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:438
namespace f4m_141bc0dc0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_141bc0dc0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_141bc0dc0* m_next;     // 10

	ScatterEntry_141bc0dc0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_141bc0dc0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_2(ScatterEntry_141bc0dc0* a_entry, ScatterEntry_141bc0dc0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_141bc0dc0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_141bc0dc0* m_eolPtr;   // 10

	ScatterEntry_141bc0dc0* BSTScatterTableKernel_GetNewEntry_2(ScatterEntry_141bc0dc0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_141bc0dc0* Find(ScatterEntry_141bc0dc0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_141bc0dc0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_2(ScatterEntry_141bc0dc0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_141bc0dc0::BSTScatterTableKernel_SetAt_2(ScatterEntry_141bc0dc0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_141bc0dc0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_141bc0dc0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_141bc0dc0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_141bc0dc0* freeEntry = BSTScatterTableKernel_GetNewEntry_2(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_141bc0dc0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_2(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_141bc0dc0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_141bc0dc0), entry, sizeof(ScatterEntry_141bc0dc0));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_2(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_141bc0dc0

// @f4 0x141bc0f20
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1058
namespace f4m_141bc0f30 {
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
}   // namespace f4m_141bc0f30

// @f4 0x141bc0fb0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1058
namespace f4m_141bc0fc0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_141bc0fc0

// @f4 0x141bc1040
// BSTDefaultScatterTable<BSFixedString,NiAVObject *>::BSTDefaultScatterTable<BSFixedString,NiAVObject *>   bstscattertable.h:1679
namespace f4m_141bc1050 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_141bc1050

// @f4 0x141bc1080
// BSTHashMap<BSFixedString,NiAVObject *,BSTDefaultScatterTable>::BSTHashMap<BSFixedString,NiAVObject *,BSTDefaultScatterTable>   bsthashmap.h:455
namespace f4m_141bc1090 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMap_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_141bc1090

// @f4 0x141bc10c0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,NiAVObject *,BSTDefaultScatterTable<BSFixedString,NiAVObject *> > >::BSTHashMapBase<BSTHashMapTraits<BSFixedString,NiAVObject *,BSTDefaultScatterTable<BSF   bsthashmap.h:153
namespace f4m_141bc10d0 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMapBase_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_141bc10d0

// @f4 0x141bc1100
// BSTScatterTable<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8>::BSTScatterTable<BSFixedString,NiAVObject *,BSTScatterTableD   bstscattertable.h:1593
namespace f4m_141bc1110 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_141bc1110

// @f4 0x141bc1140
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1012
namespace f4m_141bc1150 {
extern char DAT_14384965c;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* BSTScatterTableBase_ctor(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &DAT_14384965c;
    Entry* entries;
    if (requested != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<Entry*>(MemoryManager_Allocate(&DAT_1438cc980, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace f4m_141bc1150

// @f4 0x141bc1240
// BSTScatterTableDefaultKVStorage<BSFixedString,char const *>::BSTScatterTableDefaultKVStorage<BSFixedString,char const *>   bstscattertable.h:1611
namespace f4m_141bc1250 {
void BSFixedString_ctor(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_141bc1250

// @f4 0x141bc1270
// BSTScatterTableEntry<BSFixedString,char const *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,char const *,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_141bc1280 {
extern "C" {
void BSFixedString_ctor(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_141bc1280

// @f4 0x141bc13d0
// NiAVObjectPalette::NiAVObjectPalette   niavobjectpalette.h:31
namespace f4m_141bc13e0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e17688[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiAVObjectPalette_ctor();
};
// Base class constructor.
void NiObject_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiAVObjectPalette_ctor()
{
    NiObject_ctor(this);
    vftable = DAT_142e17688;
    return this;
}
}   // namespace f4m_141bc13e0

// @f4 0x141bc1400
// NiDefaultAVObjectPalette::NiDefaultAVObjectPalette   nidefaultavobjectpalette.inl:18
namespace f4m_141bc1410 {
struct Object;

struct Member18_Object
{
	char data[0x28];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18_Object k18;
	unsigned __int64 u40;
};

extern void* DAT_142e177e8[];
void NiObject_ctor();
void BSTScatterTableBase_ctor(void*, unsigned int);
void NiDefaultAVObjectPalette_ResetAndFillFromScenegraph(Object*);

Object* NiDefaultAVObjectPalette_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	NiObject_ctor();
	apThis->pVtable = DAT_142e177e8;
	BSTScatterTableBase_ctor(&apThis->k18, (unsigned int)auiArg2);
	apThis->u40 = auiArg1;
	NiDefaultAVObjectPalette_ResetAndFillFromScenegraph(apThis);
	return apThis;
}
}   // namespace f4m_141bc1410

// @f4 0x141bc14e0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1024
namespace f4m_141bc14f0 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_141bc14f0

// @f4 0x141bc15b0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1024
namespace f4m_141bc15c0 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_2(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_2(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_141bc15c0

// @f4 0x141bc1810
// BSTScatterTableEntry<BSFixedString,char const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141bc1820 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141bc1820

// @f4 0x141bc1870
// NiAVObjectPalette::`scalar deleting destructor'
namespace f4m_141bc1880 {
extern volatile long NiRefObject_ms_uiObjects;
extern const void* const DAT_142c4cc38[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiAVObjectPalette; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiAVObjectPalette(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141bc1880

// @f4 0x141bc18d0
// NiDefaultAVObjectPalette::`scalar deleting destructor'
namespace f4m_141bc18e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};


extern int DAT_1438cce00;
extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142e177e8[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTScatterTableBase_dtor(void*, int);

void* NiDefaultAVObjectPalette_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e177e8;
    BSTScatterTableBase_dtor(&apArg1->m18, apArg2);
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141bc18e0

// @f4 0x141bc1950
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141bc1960 {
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
}   // namespace f4m_141bc1960

// @f4 0x141bc19a0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,char const *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141bc19b0 {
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
}   // namespace f4m_141bc19b0

// @f4 0x141bc1b20
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:209
namespace f4m_141bc1b30 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_141bc1b30

// @f4 0x141bc1b70
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:209
namespace f4m_141bc1b80 {
extern "C" void BSFixedString_ctor(void* self, const void* other);

struct BSFixedString_14060ee40 {
    void* data;
};

struct Target_14060ee40 {
    BSFixedString_14060ee40 str;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_2(Target_14060ee40* self, uint64_t a2, const void* a3, const uint64_t* a4)
{
    if (self == nullptr) {
        return;
    }
    BSFixedString_ctor(&self->str, a3);
    uint64_t v = *a4;
    self->unk10 = a2;
    self->unk08 = v;
}
}   // namespace f4m_141bc1b80

// @f4 0x141bc1bc0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141bc1bd0 {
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
}   // namespace f4m_141bc1bd0

// @f4 0x141bc1c00
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,char const *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141bc1c10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141bc1c10

// @f4 0x141bc1d20
// NiDefaultAVObjectPalette::GetAVObject   nidefaultavobjectpalette.inl:28
namespace f4m_141bc1d30 {
class NiAVObject;
namespace BSStringPool { struct Entry; }
namespace BSCRC32 { void GenerateCRC(uint32_t&, uint64_t, uint32_t); }

struct PaletteEntry
{
    BSFixedString key;
    NiAVObject* value;
    PaletteEntry* next;
};

struct PaletteMap
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    PaletteEntry* sentinel;
    uint64_t unk20;
    PaletteEntry* entries;

    const PaletteEntry* GetAt(const PaletteEntry* table, uint32_t hash, const BSFixedString& key) const
    {
        const PaletteEntry* result = 0;
        if (table) {
            const PaletteEntry* entry = &table[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
};

class NiAVObjectPalette : public NiRefObject {};
class NiDefaultAVObjectPalette : public NiAVObjectPalette
{
public:
    virtual NiAVObject* GetAVObject(const BSFixedString& arName);
    PaletteMap m_kHash;
    NiAVObject* m_pkScene;
};

// src: PC_PDB_2019 0x141bc1d30
NiAVObject* NiDefaultAVObjectPalette::GetAVObject(const BSFixedString& arName)
{
    NiAVObject* result = 0;
    if (arName.QString()) {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(arName.pData), 0);
        const PaletteEntry* entry = m_kHash.GetAt(m_kHash.entries, hash, arName);
        if (entry)
            result = entry->value;
    }
    return result;
}
}   // namespace f4m_141bc1d30

// @f4 0x141bc1dc0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,NiAVObject *,BSTDefaultScatterTable<BSFixedString,NiAVObject *> > >::GetAt   bsthashmap.h:388
namespace f4m_141bc1dd0 {
void BSFixedString_op_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTHashMapBase_GetAt(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        BSFixedString_op_assign(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_141bc1dd0

// @f4 0x141bc1e10
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,char const *,BSTDefaultScatterTable<BSFixedString,char const *> > >::GetAt   bsthashmap.h:388
namespace f4m_141bc1e20 {
void BSFixedString_op_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTHashMapBase_GetAt_2(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        BSFixedString_op_assign(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_141bc1e20

// @f4 0x141bc1e50
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:301
namespace f4m_141bc1e60 {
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

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_141bc1e60

// @f4 0x141bc1eb0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1406
namespace f4m_141bc1ec0 {
void BSFixedString_op_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTScatterTableBase_GetAtImpl(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        BSFixedString_op_assign(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_141bc1ec0

// @f4 0x141bc1ef0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1133
namespace f4m_141bc1f00 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_141bc1f00
{
    uint64_t key;
    uint64_t value;
    HashEntry_141bc1f00* next;
};

struct HashMap_141bc1f00
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_141bc1f00* sentinel;
    uint64_t unk18;
    HashEntry_141bc1f00* entries;
};

bool BSTScatterTableBase_GetAtImpl_2(HashMap_141bc1f00* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_141bc1f00* found = nullptr;
    if (map->entries) {
        HashEntry_141bc1f00* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_141bc1f00

// @f4 0x141bc1f90
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1406
namespace f4m_141bc1fa0 {
void BSFixedString_op_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTScatterTableBase_GetAtImpl_3(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        BSFixedString_op_assign(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_141bc1fa0

// @f4 0x141bc1fd0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:236
namespace f4m_141bc1fe0 {
// BSTScatterTableEntry<BSFixedString, NiAVObject*>: one slot of the hash table.
struct BSFixedStringNiAVObjectEntry {
    void* key;
    void* value;
    BSFixedStringNiAVObjectEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values NiAVObject*: the counts of a hash table.
struct BSFixedStringNiAVObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringNiAVObjectEntry* GetNewEntry(BSFixedStringNiAVObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringNiAVObjectEntry* BSFixedStringNiAVObjectEntryKernel::GetNewEntry(BSFixedStringNiAVObjectEntry* entries)
{
    BSFixedStringNiAVObjectEntry* entry = nullptr;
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
}   // namespace f4m_141bc1fe0

// @f4 0x141bc2030
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:236
namespace f4m_141bc2040 {
// BSTScatterTableEntry<BSFixedString, char*>: one slot of the hash table.
struct BSFixedStringCharEntry {
    void* key;
    void* value;
    BSFixedStringCharEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values char*: the counts of a hash table.
struct BSFixedStringCharEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringCharEntry* GetNewEntry(BSFixedStringCharEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringCharEntry* BSFixedStringCharEntryKernel::GetNewEntry(BSFixedStringCharEntry* entries)
{
    BSFixedStringCharEntry* entry = nullptr;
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
}   // namespace f4m_141bc2040

// @f4 0x141bc20d0
// NiAVObjectPalette::GetRTTI   niavobjectpalette.h:25
namespace f4m_141bc20e0 {
struct NiRTTI;
extern const NiRTTI NiAVObjectPalette_ms_RTTI;

class NiAVObjectPalette {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiAVObjectPalette::GetRTTI() const
{
    return &NiAVObjectPalette_ms_RTTI;
}
}   // namespace f4m_141bc20e0

// @f4 0x141bc20e0
// NiDefaultAVObjectPalette::GetRTTI   nidefaultavobjectpalette.h:42
namespace f4m_141bc20f0 {
struct NiRTTI;
extern const NiRTTI NiDefaultAVObjectPalette_ms_RTTI;

class NiDefaultAVObjectPalette {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiDefaultAVObjectPalette::GetRTTI() const
{
    return &NiDefaultAVObjectPalette_ms_RTTI;
}
}   // namespace f4m_141bc20f0

// @f4 0x141bc20f0
// NiDefaultAVObjectPalette::GetScene   nidefaultavobjectpalette.inl:56
namespace f4m_141bc2100 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* NiDefaultAVObjectPalette_GetScene(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_141bc2100

// @f4 0x141bc2100
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:217
namespace f4m_141bc2110 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_141bc2110

// @f4 0x141bc2120
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:215
namespace f4m_141bc2130 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_141bc2130

// @f4 0x141bc2140
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:217
namespace f4m_141bc2150 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_3(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_141bc2150

// @f4 0x141bc2160
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:213
namespace f4m_141bc2170 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_141bc2170

// @f4 0x141bc2170
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:213
namespace f4m_141bc2180 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_2(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_141bc2180

// @f4 0x141bc2180
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:701
namespace f4m_141bc2190 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void BSTScatterTableKernel_InitializeTable(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_141bc2190

// @f4 0x141bc21a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:701
namespace f4m_141bc21b0 {
// BSTScatterTableKernel_InitializeTable_2: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_141bc21b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_141bc21b0 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_2(Entry_141bc21b0* a_entries);
};

void Table_141bc21b0::BSTScatterTableKernel_InitializeTable_2(Entry_141bc21b0* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_141bc21b0

// @f4 0x141bc21c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:148
namespace f4m_141bc21d0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_141bc21d0

// @f4 0x141bc21d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:148
namespace f4m_141bc21e0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_141bc21e0

// @f4 0x141bc21e0
// BSTScatterTableDefaultKVStorage<BSFixedString,char const *>::QKey   bstscattertable.h:1615
namespace f4m_141bc21f0 {
// Returns its argument unchanged.
void* BSTScatterTableDefaultKVStorage_QKey(void* object)
{
    return object;
}
}   // namespace f4m_141bc21f0

// @f4 0x141bc21f0
// BSTScatterTableEntry<BSFixedString,char const *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_141bc2200 {
// Returns its argument unchanged.
void* BSTScatterTableEntry_QKey(void* object)
{
    return object;
}
}   // namespace f4m_141bc2200

// @f4 0x141bc2200
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,NiAVObject *,BSTDefaultScatterTable<BSFixedString,NiAVObject *> > >::QSize   bsthashmap.h:309
namespace f4m_141bc2210 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141bc2210

// @f4 0x141bc2210
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1243
namespace f4m_141bc2220 {
// A container header: a count at 0x04 and a capacity at 0x08.
struct ContainerHeader
{
    int unk00;
    int count;
    int capacity;
};

// src: reasoned name (how many slots are still free).
int BSTScatterTableBase_QSizeImpl(ContainerHeader* self)
{
    return self->count - self->capacity;
}
}   // namespace f4m_141bc2220

// @f4 0x141bc2220
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:163
namespace f4m_141bc2230 {
extern char DAT_14384965c;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_14384965c;
}
}   // namespace f4m_141bc2230

// @f4 0x141bc2230
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:163
namespace f4m_141bc2240 {
extern char DAT_143849660;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_2() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_2() const
{
    return &DAT_143849660;
}
}   // namespace f4m_141bc2240

// @f4 0x141bc2240
// BSTScatterTableDefaultKVStorage<BSFixedString,char const *>::QValue   bstscattertable.h:1616
namespace f4m_141bc2250 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141bc2250

// @f4 0x141bc2250
// BSTScatterTableEntry<BSFixedString,char const *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_141bc2260 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141bc2260

// @f4 0x141bc2260
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:916
namespace f4m_141bc2270 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_3(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141bc2270

// @f4 0x141bc2370
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:916
namespace f4m_141bc2380 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_2(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_4(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141bc2380

// @f4 0x141bc2480
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,NiAVObject *,BSTDefaultScatterTable<BSFixedString,NiAVObject *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_141bc2490 {
// BSTHashMapBase_RemoveAt: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141bc2490
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_141bc2490
{
	void*           vtbl;   // 00
	Table_141bc2490 table;  // 08

	void BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value);
};
void Owner_141bc2490::BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value)
{
	Table_141bc2490* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_141bc2490

// @f4 0x141bc24e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:681
namespace f4m_141bc24f0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_141bc24f0

// @f4 0x141bc2510
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1150
namespace f4m_141bc2520 {
// BSTScatterTableBase_RemoveAtImpl: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141bc2520
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value);
};

void Table_141bc2520::BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value)
{
	Table_141bc2520* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_141bc2520

// @f4 0x141bc2570
// NiAVObjectPalette::ResetAndFillFromScenegraph   niavobjectpalette.h:39
namespace f4m_141bc2580 {
class NiAVObjectPalette;

void NiAVObjectPalette_ResetAndFillFromScenegraph(NiAVObjectPalette*)
{
}
}   // namespace f4m_141bc2580

// @f4 0x141bc2580
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:151
namespace f4m_141bc2590 {
uint32_t BSTScatterTableKernel_RoundUp(uint32_t count)
{
    uint32_t result = 1;
    uint32_t attempts = result + 30;
    if (count > result)
    {
        while (attempts-- != 0 && (result += result) < count)
        {
        }
    }
    return result;
}
}   // namespace f4m_141bc2590

// @f4 0x141bc25b0
// NiDefaultAVObjectPalette::SetAVObject   nidefaultavobjectpalette.inl:39
namespace f4m_141bc25c0 {
class NiAVObject;

void BSCRC32_GenerateCRC(uint32_t& ruiCRC, uint64_t auiValue, uint32_t auiSeed);

struct ScatterTableEntry
{
    BSFixedString kKey;
    NiAVObject* pValue;
    ScatterTableEntry* pNext;
};

// Receives the value an erased entry held.
struct PreviousValueReceiver
{
    NiAVObject** ppPrevious;
};

struct NoOpPreviousValueFunctor
{
};

class ScatterTableKernel;

bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterTableKernel* apTable, ScatterTableEntry* apEntries, uint32_t auiHash, const BSFixedString& arKey,
                   PreviousValueReceiver& arPrevious);
bool BSTScatterTableKernel_SetAt(ScatterTableKernel* apTable, ScatterTableEntry* apEntries, uint32_t auiHash, const BSFixedString& arKey,
                   NiAVObject* const& arValue, NoOpPreviousValueFunctor& arPrevious);
void BSTScatterTableBase_Rehash(ScatterTableKernel* apTable);

class ScatterTableKernel
{
public:
    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterTableEntry* pSentinel;
    void* pAllocatorReserved;
    ScatterTableEntry* pEntries;

    static uint32_t CalculateHash(const BSFixedString& arKey)
    {
        uint32_t uiHash;
        BSCRC32_GenerateCRC(uiHash, reinterpret_cast<uint64_t>(arKey.pData), 0);
        return uiHash;
    }

    bool Remove(const BSFixedString& arKey, NiAVObject*& arPrevious)
    {
        uint32_t uiHash = CalculateHash(arKey);
        PreviousValueReceiver kReceiver = {&arPrevious};
        return BSTScatterTableKernel_ConditionalRemoveAt(this, pEntries, uiHash, arKey, kReceiver);
    }

    void SetAt(const BSFixedString& arKey, NiAVObject* const& arValue)
    {
        uint32_t uiHash = CalculateHash(arKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel_SetAt(this, pEntries, uiHash, arKey, arValue, kFunctor))
        {
            BSTScatterTableBase_Rehash(this);
        }
    }
};

class BSTHashMap
{
public:
    void* pVTable;
    ScatterTableKernel kTable;
};

class NiDefaultAVObjectPalette
{
public:
    virtual void SetAVObject(BSFixedString const& arName, NiAVObject* pkObj);

    void* pReserved08;
    BSTHashMap m_kHash;
    NiAVObject* m_pkScene;
};

// src: PC_PDB_2019 0x141bc25c0
void NiDefaultAVObjectPalette::SetAVObject(BSFixedString const& arName, NiAVObject* pkObj)
{
    if (!pkObj)
    {
        m_kHash.kTable.Remove(arName, pkObj);
    }
    else
    {
        ScatterTableKernel& rTable = m_kHash.kTable;
        uint32_t uiHash = ScatterTableKernel::CalculateHash(arName);
        NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel_SetAt(&rTable, rTable.pEntries, uiHash, arName, pkObj, kFunctor))
        {
            BSTScatterTableBase_Rehash(&rTable);
        }
    }
}
}   // namespace f4m_141bc25c0

// @f4 0x141bc26c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:370
namespace f4m_141bc26d0 {
struct ScatterEntry
{
    uint64_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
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
}   // namespace f4m_141bc26d0

// @f4 0x141bc2810
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:370
namespace f4m_141bc2820 {
struct ScatterEntry
{
    uint64_t key;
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
}   // namespace f4m_141bc2820

// @f4 0x141bc2960
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1077
namespace f4m_141bc2970 {
struct Entry
{
    const void* key;
    void* value;
    Entry* next;
};

void BSCRC32_GenerateCRC(uint32_t* hash, const void* key, uint32_t seed);

struct PointerTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool BSTScatterTableKernel_SetAt(Entry* storage, uint32_t hash, const void* const& key,
                       void* const& value, bool* inserted);
    void BSTScatterTableBase_Rehash();
    void BSTScatterTableBase_SetAtImpl_3(const void* const& key, void* const& value);
};

void PointerTable::BSTScatterTableBase_SetAtImpl_3(const void* const& key, void* const& value)
{
    uint32_t hashValue;
    BSCRC32_GenerateCRC(&hashValue, key, 0);
    const uint32_t hash = hashValue;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, &inserted))
        BSTScatterTableBase_Rehash();
}
}   // namespace f4m_141bc2970

// @f4 0x141bc29f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1077
namespace f4m_141bc2a00 {
struct HashMap_141bc2a00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_141bc2a00* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_141bc2a00* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_141bc2a00* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_141bc2a00

// @f4 0x141bc2a80
// NiDefaultAVObjectPalette::SetScene   nidefaultavobjectpalette.inl:51
namespace f4m_141bc2a90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void NiDefaultAVObjectPalette_SetScene(UnkObject* self, void* value) {
    self->unk40 = value;
}
}   // namespace f4m_141bc2a90

// @f4 0x141bc2a90
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:221
namespace f4m_141bc2aa0 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace f4m_141bc2aa0

// @f4 0x141bc2aa0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:221
namespace f4m_141bc2ab0 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_2(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace f4m_141bc2ab0

// @f4 0x141bc2ab0
// BSTScatterTableDefaultKVStorage<BSFixedString,char const *>::SetValue   bstscattertable.h:1617
namespace f4m_141bc2ac0 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void BSTScatterTableDefaultKVStorage_SetValue(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_141bc2ac0

// @f4 0x141bc2ac0
// BSTScatterTableEntry<BSFixedString,char const *,BSTScatterTableDefaultKVStorage>::SetValue   bstscattertable.h:79
namespace f4m_141bc2ad0 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void BSTScatterTableEntry_SetValue(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_141bc2ad0

// @f4 0x142aef490
// `dynamic initializer for 'NiDefaultAVObjectPalette::ms_RTTI''   nidefaultavobjectpalette.cpp:25
namespace f4m_142aef4a0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiDefaultAVObjectPalette_ms_RTTI;
extern TypeInfo NiAVObjectPalette_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiDefaultAVObjectPalette type by name.  src: STRING "NiDefaultAVObjectPalette"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiDefaultAVObjectPalette_ms_RTTI, "NiDefaultAVObjectPalette", &NiAVObjectPalette_ms_RTTI);
}
}   // namespace f4m_142aef4a0
