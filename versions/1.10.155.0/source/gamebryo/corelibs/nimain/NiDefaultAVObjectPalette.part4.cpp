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
