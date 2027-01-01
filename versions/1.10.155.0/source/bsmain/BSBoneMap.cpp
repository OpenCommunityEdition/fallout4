#include "f4_common.h"
#include "BSTArray.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "Setting.h"

// @f4 0x141cdd420
// BSBoneMap::CreateClone   bsbonemap.cpp:158
namespace f4m_141cdd430 {
extern int DAT_1438cce00;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Allocator DAT_1438cc980;
extern void* BSBoneMap_TagS[];extern void* DAT_142e32178[];extern void* DAT_14384965c[];struct Clone;struct Object{void* vtable;void* field08;void* field10;void* field18;unsigned field20;float x,y,z;void* field30;void* field38;void* field40;void NiExtraData_ctor(void*);void NiExtraData_CopyMembers(Object*,Clone*);Object* BSBoneMap_CreateClone(Clone&);};Object* Object::BSBoneMap_CreateClone(Clone& clone){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);Object* result=(Object*)DAT_1438cc980.MemoryManager_Allocate(0x48,0,false);if(result){result->NiExtraData_ctor(BSBoneMap_TagS);result->vtable=DAT_142e32178;result->x=0;result->y=0;result->z=0;result->field30=DAT_14384965c;result->field40=0;}else result=0;NiExtraData_CopyMembers(result,&clone);return result;}
}   // namespace f4m_141cdd430

// @f4 0x141cdd4e0
// BSBoneMap::LoadBinary   bsbonemap.cpp:182
namespace f4m_141cdd4f0 {
void NiExtraData_LoadBinary();

void BSBoneMap_LoadBinary(void)
{
    NiExtraData_LoadBinary();
    return;
}
}   // namespace f4m_141cdd4f0

// @f4 0x141cdd4f0
// BSBoneMap::LinkObject   bsbonemap.cpp:192
namespace f4m_141cdd500 {
void NiExtraData_LinkObject();

void BSBoneMap_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}
}   // namespace f4m_141cdd500

// @f4 0x141cdd500
// BSBoneMap::RegisterStreamables   bsbonemap.cpp:205
namespace f4m_141cdd510 {
void NiExtraData_RegisterStreamables();

void BSBoneMap_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace f4m_141cdd510

// @f4 0x141cdd510
// BSBoneMap::SaveBinary   bsbonemap.cpp:215
namespace f4m_141cdd520 {
void NiExtraData_SaveBinary();

void BSBoneMap_SaveBinary(void)
{
    NiExtraData_SaveBinary();
    return;
}
}   // namespace f4m_141cdd520

// @f4 0x141cdd520
// BSBoneMap::IsEqual   bsbonemap.cpp:257
namespace f4m_141cdd530 {
class NiAVObject;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class NiExtraData : public NiObject
{
public:
    virtual bool IsEqual(NiObject* apObject);

    BSFixedString m_kName;
};

template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key first;
    Value second;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    class ConstIterator
    {
    public:
        explicit ConstIterator(const BSTHashMap* apMap)
            : pEntry(0), pEnd(0)
        {
            if (apMap->pEntries)
            {
                pEntry = apMap->pEntries;
                pEnd = apMap->pEntries + apMap->uiCapacity;
                while (!Done())
                {
                    ++pEntry;
                }
            }
        }

        explicit ConstIterator(const Entry* apEntry)
            : pEntry(apEntry), pEnd(apEntry)
        {
        }

        bool Done() const { return pEntry >= pEnd || pEntry->pNext != 0; }
        const Entry* operator->() const { return pEntry; }

        ConstIterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }

        bool operator!=(const ConstIterator& arRhs) const { return pEntry != arRhs.pEntry; }

        const Entry* pEntry;
        const Entry* pEnd;
    };

    ConstIterator begin() const { return ConstIterator(this); }
    ConstIterator end() const { return ConstIterator(pEntries ? pEntries + uiCapacity : 0); }

    bool GetAt(const Key& arKey, Value& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        const Entry* pFound = 0;
        if (pEntries)
        {
            const Entry* pCurrent = &pEntries[uiHash & (uiCapacity - 1)];
            if (pCurrent && pCurrent->pNext)
            {
                do
                {
                    if (pCurrent->first.pData == arKey.pData)
                    {
                        pFound = pCurrent;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent && pCurrent != pSentinel);
            }
        }
        const bool bFound = pFound != 0;
        if (bFound)
        {
            arValue = pFound->second;
        }
        return bFound;
    }

    template <class Func>
    void ForEach(Func& arFunc) const
    {
        ConstIterator it = begin();
        ConstIterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
        {
            eResult = arFunc(it->first, it->second);
        }
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pSentinel;
    uint64_t unk20;
    Entry* pEntries;
};

namespace
{
    class BoneMapCompareFunc
    {
    public:
        explicit BoneMapCompareFunc(const BSTHashMap<BSFixedString, NiAVObject*>& arOther)
            : rOtherMap(arOther), bEqual(false)
        {
        }

        BSContainer::ForEachResult operator()(const BSFixedString& arName, NiAVObject* apObject)
        {
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            NiAVObject* pOtherObject;
            bEqual = rOtherMap.GetAt(arName, pOtherObject) && pOtherObject == apObject;
            if (!bEqual)
            {
                eResult = BSContainer::kStop;
            }
            return eResult;
        }

        const BSTHashMap<BSFixedString, NiAVObject*>& rOtherMap;
        bool bEqual;
    };
}

class BSBoneMap : public NiExtraData
{
public:
    virtual bool IsEqual(NiObject* apObject);

    BSTHashMap<BSFixedString, NiAVObject*> mBoneNames;
};

// src: PC_PDB_2019 0x141cdd530
bool BSBoneMap::IsEqual(NiObject* apObject)
{
    bool bEqual = NiExtraData::IsEqual(apObject);
    if (bEqual)
    {
        BoneMapCompareFunc kCompare(static_cast<BSBoneMap*>(apObject)->mBoneNames);
        mBoneNames.ForEach(kCompare);
        bEqual = kCompare.bEqual;
    }
    return bEqual;
}
}   // namespace f4m_141cdd530

// @f4 0x141cdd670
// BSBoneMap::CreateObject   bsbonemap.cpp:278
namespace f4m_141cdd680 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern const char DAT_14384965c[];

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

extern BSFixedString BSBoneMap_TagS;

class NiExtraData_FUN_141b96610
{
public:
    NiExtraData_FUN_141b96610(const BSFixedString& name) throw();
    virtual ~NiExtraData_FUN_141b96610() throw();

    char pad08[0x18 - 0x8];
};


// src: RTTI
class BSBoneMap : public NiExtraData_FUN_141b96610
{
public:
    BSBoneMap() throw() : NiExtraData_FUN_141b96610(BSBoneMap_TagS), traits(DAT_14384965c), count(0), count2(0), pad2c(0), tail(0) {}
    virtual ~BSBoneMap() throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }

    static NiObject* CreateObject();

    char pad18[0xc];
    uint32_t count;             // 0x24
    uint32_t count2;            // 0x28
    uint32_t pad2c;
    const char* traits;         // 0x30
    char pad38[8];
    void* tail;                 // 0x40
};

// src: PC_PDB_2019 0x141cdd680
NiObject* BSBoneMap::CreateObject()
{
    return (NiObject*)new BSBoneMap;
}
}   // namespace f4m_141cdd680

// @f4 0x141cdd700
// BSBoneMap::BSBoneMap   bsbonemap.cpp:25
namespace f4m_141cdd710 {
// vftable of BSBoneMap.  src: RTTI
extern const void* const DAT_142e32178[];
// The base class's type record and the shared empty bone list.
extern char BSBoneMap_TagS[];
extern char DAT_14384965c[];

// Stand-in for BSBoneMap.
struct BoneMap141cdd710 {
    const void* const* vftable;  // 00
    char pad08[0x1c];
    uint32_t boneCount;          // 24
    uint32_t mapped;             // 28
    uint32_t flags;              // 2C
    void* bones;                 // 30
    char pad38[8];
    void* skin;                  // 40

    BoneMap141cdd710* BSBoneMap_ctor();
};
// Base class constructor.
void NiExtraData_ctor(BoneMap141cdd710* object, void* type);

// src: RTTI - BSBoneMap constructor.
BoneMap141cdd710* BoneMap141cdd710::BSBoneMap_ctor()
{
    NiExtraData_ctor(this, BSBoneMap_TagS);
    vftable = DAT_142e32178;
    boneCount = 0;
    mapped = 0;
    bones = DAT_14384965c;
    flags = 0;
    skin = NULL;
    return this;
}
}   // namespace f4m_141cdd710

// @f4 0x141cdd750
// BSBoneMap::BSBoneMap   bsbonemap.cpp:31
namespace f4m_141cdd760 {
class NiAVObject;
class BSFixedString;

extern "C" {
    extern const BSFixedString BSBoneMap_TagS;
    extern char DAT_14384965c;
}

class NiExtraData {
public:
    virtual ~NiExtraData();
    NiExtraData(const BSFixedString& name);
    uint64_t m_pad08;
    uint64_t m_pad10;
};

struct BSTScatterTableBase {
    uint32_t pad0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    uint64_t padAlloc;
    void* pEntries;
    BSTScatterTableBase() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(&DAT_14384965c), pEntries(0) {}
};

struct MapType {
    void* pad00;
    BSTScatterTableBase table;
};

struct FillBoneMapFunctor {
    void* m_pMap;
    bool m_bFlag;
    FillBoneMapFunctor(void* map) : m_pMap(map), m_bFlag(false) {}
};

extern "C" void BSVisit_TraverseScenegraphAVObjects(NiAVObject* ap3D, FillBoneMapFunctor& functor);

class BSBoneMap : public NiExtraData {
public:
    virtual ~BSBoneMap();
    BSBoneMap(NiAVObject* ap3D);

    MapType mBoneNames;
};

// src: PC_PDB_2019 0x141cdd760
BSBoneMap::BSBoneMap(NiAVObject* ap3D) : NiExtraData(BSBoneMap_TagS) {
    FillBoneMapFunctor functor(&mBoneNames);
    BSVisit_TraverseScenegraphAVObjects(ap3D, functor);
}
}   // namespace f4m_141cdd760

// @f4 0x141cdd870
// BSBoneMap::GetBone   bsbonemap.cpp:136
namespace f4m_141cdd880 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void BSTScatterTableBase_GetAtImpl(void*);

void BSBoneMap_GetBone(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl(&apArg1->m20);
}
}   // namespace f4m_141cdd880

// @f4 0x141cdd880
// BSBoneMap::RemoveBone   bsbonemap.cpp:117
namespace f4m_141cdd890 {
struct BoneMap;
struct ScatterTable;
struct Name;

struct Name
{
    void* m0; // +0x0
};

struct ScatterTable
{
    uint8_t pad0[0x20]; // +0x0
    void* m20; // +0x20
};

struct BoneMap
{
    uint8_t pad0[0x20]; // +0x0
    ScatterTable m20; // +0x20
};

void BSCRC32_GenerateCRC(void*, void*, int);
bool BSTScatterTableKernel_ConditionalRemoveAt(void*, void*, int, void*, void*);

bool BSBoneMap_RemoveBone(BoneMap* apArg1, Name* apArg2)
{
    uint64_t tmp;
    ScatterTable* table = &apArg1->m20;
    BSCRC32_GenerateCRC((uint32_t*)((uint8_t*)&tmp + 0x10), apArg2->m0, 0);
    bool result = BSTScatterTableKernel_ConditionalRemoveAt(table, table->m20, *(uint32_t*)((uint8_t*)&tmp + 0x10), apArg2, &tmp);
    return result;
}
}   // namespace f4m_141cdd890

// @f4 0x141cdd8d0
// BSBoneMap::AddBone   bsbonemap.cpp:124
namespace f4m_141cdd8e0 {
struct ChildSet;

// What the visitor collects into, and whether it should recurse.
struct ChildCollector {
    ChildSet* children;
    bool recursive;
};

class SceneNode;
void BSVisit_TraverseScenegraphAVObjects(SceneNode* node, ChildCollector* collector);

struct ChildOwner {
    uint8_t unk00[0x18];
    uint8_t children[8];
};

// Collects node's children (recursively) into the owner's set.
void BSBoneMap_AddBone(ChildOwner* owner, SceneNode* node) {
    ChildCollector collector = { reinterpret_cast<ChildSet*>(owner->children), true };
    BSVisit_TraverseScenegraphAVObjects(node, &collector);
}
}   // namespace f4m_141cdd8e0

// @f4 0x141cdd900
// BSBoneMap::RefreshMap   bsbonemap.cpp:145
namespace f4m_141cdd910 {
struct TableEntry_141cdd910 {
    void* key;       
    void* value;     
    void* next;      
};

struct Table_141cdd910 {
    uint8_t unk00[0x18];
    uint32_t unk18;         
    uint32_t unk1c;         
    uint32_t unk20;         
    uint32_t count;         
    uint32_t unk28;         
    uint32_t unk2c;         
    uint8_t unk30[0x10];    
    TableEntry_141cdd910* buckets; 
};

struct IterState_141cdd910 {
    Table_141cdd910* table;  
    uint8_t done;            
};

void BSTScatterTableKernel_NoOpFunctor(TableEntry_141cdd910* entry, void** value);
void BSFixedString_dtor(TableEntry_141cdd910* entry);
void BSVisit_TraverseScenegraphAVObjects(void* out, IterState_141cdd910* state);

void BSBoneMap_RefreshMap(Table_141cdd910* table, void* out)
{
    TableEntry_141cdd910* entry = table->buckets;
    uint32_t remaining;
    if (entry != 0) {
        remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                    entry->next = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
    } else {
        remaining = 0;
        table->count = 0;
    }
    table->unk28 = table->count;
    table->unk2c = table->count;

    IterState_141cdd910 state;
    state.table = (Table_141cdd910*)&table->unk18;
    state.done = 0;
    BSVisit_TraverseScenegraphAVObjects(out, &state);
}
}   // namespace f4m_141cdd910

// @f4 0x141cdd9b0
// BSBoneMap::Create   bsbonemap.cpp:95
namespace f4m_141cdd9c0 {
extern "C" void* NiObjectNET_GetExtraData(void* self, void* name);
extern "C" void MemoryManager_UpdateInitState(void* owner, void* lock);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t flags, bool a4);
extern "C" void* BSBoneMap_ctor_2(void* entry, void* self);
extern "C" bool NiObjectNET_AddExtraData(void* self, void* name, void* entry);
extern "C" void BSBoneMap_RefreshMap(void* entry, void* self);

extern "C" uint8_t BSBoneMap_TagS[];
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

// src: reasoned name — adds the object to the named table, creating the entry on demand.
void BSBoneMap_Create(void* self)
{
    if (!self)
        return;

    void* entry = NiObjectNET_GetExtraData(self, BSBoneMap_TagS);
    if (entry)
    {
        BSBoneMap_RefreshMap(entry, self);
        return;
    }

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    void* created = MemoryManager_Allocate(DAT_1438cc980, 0x48, 0, false);
    if (created)
        created = BSBoneMap_ctor_2(created, self);

    NiObjectNET_AddExtraData(self, BSBoneMap_TagS, created);
}
}   // namespace f4m_141cdd9c0

// @f4 0x141cdda50
// BSBoneMap::CreateBoneMap   bsbonemap.cpp:83
namespace f4m_141cdda60 {
// Registers the sink for the owner.  src: reasoned name
extern "C" void BSVisit_TraverseScenegraphAVObjects(void* aOwner, void* aSink);

// The sink record passed to the call.  src: reasoned name
struct SinkRecord
{
    void* m_pOwner;        // 0x00
    unsigned char m_bEnd;  // 0x08
};

// Registers a sink that points at the owner's sub-object.
// src: reasoned name
void BSBoneMap_CreateBoneMap(void* self, void* a2)
{
    SinkRecord record;
    record.m_pOwner = (char*)self + 0x18;
    record.m_bEnd = 0;
    BSVisit_TraverseScenegraphAVObjects(a2, &record);
}
}   // namespace f4m_141cdda60

// @f4 0x141cdda80
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:606
namespace f4m_141cdda90 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/dtor names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry141cdda90
{
    BSFixedString key;
    uint64_t value;
    ScatterTableEntry141cdda90* next;
};

struct ScatterTable141cdda90
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141cdda90* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by BSFixedString: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_141cdda90(ScatterTable141cdda90* table, ScatterTableEntry141cdda90* entries, uint32_t hash, const BSFixedString* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141cdda90* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141cdda90* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry141cdda90* next = entry->next;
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
}   // namespace f4m_141cdda90

// @f4 0x141cddb90
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1520
namespace f4m_141cddba0 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int BoneMapCompareFunc_op_call(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void BSTScatterTableBase_ForEachImpl(Table* table, void* visitor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = BoneMapCompareFunc_op_call(visitor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace f4m_141cddba0

// @f4 0x141cddc30
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:342
namespace f4m_141cddc40 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_141cddc40
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt(HashTableHeader_141cddc40* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_141cddc40

// @f4 0x141cddca0
// BSVisit::TraverseScenegraphAVObjects<`anonymous namespace'::FillBoneMapFunctor>   bsnodevisitation.h:394
namespace f4m_141cddcb0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FillBoneMapFunctor_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FillBoneMapFunctor_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141cddcb0

// @f4 0x141cdde60
// `anonymous namespace'::BoneMapCompareFunc::operator()   bsbonemap.cpp:231
namespace f4m_141cdde70 {
struct HashEntry_141cdde70
{
    uint64_t key;
    uint64_t value;
    HashEntry_141cdde70* next;
};

struct HashTable_141cdde70
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t pad0c;
    HashEntry_141cdde70* sentinel;
    uint64_t pad18;
    HashEntry_141cdde70* entries;
};

extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

inline HashEntry_141cdde70* Find_141cdde70(HashTable_141cdde70* table, HashEntry_141cdde70* entries, uint32_t hash, const uint64_t* key)
{
    HashEntry_141cdde70* result = 0;
    if (entries)
    {
        HashEntry_141cdde70* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

struct Map_141cdde70
{
    uint64_t pad00;
    HashTable_141cdde70 table;
};

// src: PC_PDB_2019 0x141cdde70
struct BoneMapCompareFunc
{
    Map_141cdde70* rmBoneNames;
    bool bIsEqual;

    int operator()(const uint64_t& arObjName, uint64_t apObj);
};

int BoneMapCompareFunc::operator()(const uint64_t& arObjName, uint64_t apObj)
{
    HashTable_141cdde70* table = &rmBoneNames->table;
    int result = 1;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, arObjName, 0);
    HashEntry_141cdde70* found = Find_141cdde70(table, table->entries, hash, &arObjName);
    bool ok = found != 0;
    uint64_t v = 0;
    if (ok)
        v = found->value;
    bIsEqual = ok && v == apObj;
    if (!bIsEqual)
        result = 0;
    return result;
}
}   // namespace f4m_141cdde70

// @f4 0x141cddf20
// `anonymous namespace'::FillBoneMapFunctor::operator()   bsbonemap.cpp:59
namespace f4m_141cddf30 {
void BSCRC32_GenerateCRC(__int64, __int64, int);
unsigned char BSTScatterTableKernel_SetAt(__int64, __int64, int, __int64, __int64, __int64);
void BSTScatterTableBase_Rehash(__int64);
unsigned char BSTScatterTableBase_QContainsKeyImpl(__int64, __int64);

int FillBoneMapFunctor_op_call(__int64 a0, __int64 a1)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1012;
    __int64 v1021;
    __int64 v1022;
    __int64 v1023;
    unsigned char v1028;
    __int64 v1037;
    __int64 v1038;
    __int64 v1039;
    __int64 v1040;
    unsigned int v1041;
    __int64 v1042;
    unsigned int v1056;
    int v_lh3;
    __int64 v1057;
    __int64 v1058;
    __int64 v1059;
    __int64 v1060;
    unsigned int v1061;
    __int64 v1062;
    unsigned char v1067;
    __int64 v1076;
    __int64 v1090;
    __int64 v1091;
    __int64 v1092;
    __int64 v1093;
    unsigned int v1094;
    __int64 v1095;
    unsigned char v1100;
    unsigned int v1110;
    __int64 v_lh2;
    v1004 = (__int64)((__int64)(a1));
    v1005 = (__int64)((__int64)(a0));
    if ((__int64)(a1) != (__int64)0) {
        v1006 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
        v1007 = (__int64)((__int64)(a1));
        v1012 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1006) + 64)))((__int64)(v1007));
        if (v1012 == (__int64)0) {
            if ((unsigned char)*(unsigned char*)((char*)(v1005) + 8) != (unsigned char)(v1012)) {
                v1021 = (__int64)(*(__int64*)((char*)(v1005)));
                v1022 = (__int64)(v1004 + (__int64)16);
                v1023 = (__int64)(v1021 + (__int64)8);
                v1028 = (unsigned char)BSTScatterTableBase_QContainsKeyImpl((__int64)(v1023), (__int64)(v1022));
                if (v1028 != (unsigned char)0) goto L141cddfff;
            }
            v1037 = (__int64)(*(__int64*)((char*)(v1004) + 16));
            v1038 = (__int64)(v1004 + (__int64)16);
            v1039 = (__int64)(*(__int64*)((char*)(v1005)));
            v1040 = (__int64)((__int64)((char*)&v_lh3 + 0x18));
            v1041 = (unsigned int)((unsigned int)0);
            v1042 = (__int64)(v1039 + (__int64)8);
            BSCRC32_GenerateCRC((__int64)(v1040), (__int64)(v1037), (int)((int)(v1041)));
            v1056 = *(unsigned int*)((char*)&v_lh3 + 0x18);
            v1057 = (__int64)(*(__int64*)((char*)(v1042) + 32));
            v1058 = (__int64)((__int64)&v_lh2);
            v1059 = (__int64)(v1038);
            v1060 = (__int64)((__int64)&a1);
            v1061 = (unsigned int)(v1056);
            v1062 = (__int64)(v1042);
            v1067 = (unsigned char)BSTScatterTableKernel_SetAt((__int64)(v1062), (__int64)(v1057), (int)((int)(v1061)), (__int64)(v1059), (__int64)(v1060), (__int64)(v1058));
            if (v1067 == (unsigned char)0) {
                do {
                    v1076 = (__int64)(v1042);
                    BSTScatterTableBase_Rehash((__int64)(v1076));
                    v1090 = (__int64)(*(__int64*)((char*)(v1042) + 32));
                    v1091 = (__int64)((__int64)&v_lh2);
                    v1092 = (__int64)((__int64)&a1);
                    v1093 = (__int64)(v1038);
                    v1094 = (unsigned int)(v1056);
                    v1095 = (__int64)(v1042);
                    v1100 = (unsigned char)BSTScatterTableKernel_SetAt((__int64)(v1095), (__int64)(v1090), (int)((int)(v1094)), (__int64)(v1093), (__int64)(v1092), (__int64)(v1091));
                } while (v1100 == (unsigned char)0);
            }
        }
    }
    L141cddfff:;
    v1110 = (unsigned int)((unsigned int)0);
    return (int)((int)(v1110));
}
}   // namespace f4m_141cddf30

// @f4 0x141cde000
// BSBoneMap::`scalar deleting destructor'
namespace f4m_141cde010 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSBoneMap_dtor(void*, int);

void* BSBoneMap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSBoneMap_dtor(apArg1, apArg2);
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
}   // namespace f4m_141cde010

// @f4 0x141cde0d0
// BSBoneMap::GetRTTI   bsbonemap.h:39
namespace f4m_141cde0e0 {
class NiRTTI;
class BSBoneMap;
extern const NiRTTI BSBoneMap_ms_RTTI;

// src: RTTI identifies the receiver of BSBoneMap_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSBoneMap_GetRTTI(const BSBoneMap*)
{
    return &BSBoneMap_ms_RTTI;
}
}   // namespace f4m_141cde0e0

// @f4 0x141cde0e0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,NiAVObject *,BSTDefaultScatterTable<BSFixedString,NiAVObject *> > >::QContainsKey   bsthashmap.h:216
namespace f4m_141cde0f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl(void*);

void BSTHashMapBase_QContainsKey(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl(&apArg1->m8);
}
}   // namespace f4m_141cde0f0

// @f4 0x141cde0f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:360
namespace f4m_141cde100 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_141cde100
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey(HashTableHeader_141cde100* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_141cde100

// @f4 0x141cde160
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1138
namespace f4m_141cde170 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_141cde170 { uint64_t key; void* value; ScatterEntry_141cde170* next; };

struct ScatterTable_141cde170 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_141cde170* sentinel;
    uint8_t pad18[8];
    ScatterEntry_141cde170* entries;

    __forceinline ScatterEntry_141cde170* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_141cde170* result = 0;
        if (entries) {
            ScatterEntry_141cde170* e = &entries[hash & (capacity - 1)];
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

// src: reasoned name (hash-table membership test)
bool ScatterTableContains_141cde170(ScatterTable_141cde170* table, const uint64_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace f4m_141cde170

// @f4 0x141cde200
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,NiAVObject *,BSTDefaultScatterTable<BSFixedString,NiAVObject *> > >::Remove   bsthashmap.h:238
namespace f4m_141cde210 {
struct UnkTable_141cde210
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141cde210
{
    uint64_t unk00;
    UnkTable_141cde210 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_141cde210* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_141cde210* owner, uint64_t* key)
{
    UnkTable_141cde210* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141cde210

// @f4 0x141cde250
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:691
namespace f4m_141cde260 {
class BSFixedString;
class StringScatterTable;
class StringScatterBucket;

struct StringScatterPosition {
    StringScatterBucket* current;
    StringScatterBucket* end;
};

bool BSTScatterTableKernel_ConditionalRemoveAt(StringScatterTable* table, StringScatterBucket* buckets, uint32_t hash,
                   const BSFixedString& key, StringScatterPosition* position);

// src: reasoned name from removing the hashed fixed-string key and ignoring its iterator output.
bool RemoveHashedStringKey(StringScatterTable* table, StringScatterBucket* buckets, uint32_t hash,
                          const BSFixedString& key)
{
    StringScatterPosition position;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, buckets, hash, key, &position);
}
}   // namespace f4m_141cde260

// @f4 0x141cde270
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1159
namespace f4m_141cde280 {
struct HashMap_141cde280
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashMap_141cde280* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_141cde280* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141cde280

// @f4 0x142af4ef0
// `dynamic initializer for 'BSBoneMap::TagS''   bsbonemap.cpp:19
namespace f4m_142af4f00 {
class BSFixedString;

extern BSFixedString BSBoneMap_TagS;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TagS();

// src: The initializer's string literal supplies the name.
void InitializeBOMFixedString()
{
    BSFixedString_ctor(&BSBoneMap_TagS, "BOM");
    atexit_f(destroy_TagS);
}
}   // namespace f4m_142af4f00

// @f4 0x142af4f20
// `dynamic initializer for 'BSBoneMap::ms_RTTI''   bsbonemap.cpp:14
namespace f4m_142af4f30 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSBoneMap_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBoneMap type by name.  src: STRING "BSBoneMap"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSBoneMap_ms_RTTI, "BSBoneMap", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142af4f30

// @f4 0x142bfe7c0
// `dynamic atexit destructor for 'BSBoneMap::TagS''
namespace f4m_142bfe7d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSBoneMap_TagS;
void BSFixedString_dtor(void *object);

void destroy_TagS() { BSFixedString_dtor(&BSBoneMap_TagS); }
}   // namespace f4m_142bfe7d0
