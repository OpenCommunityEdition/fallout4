#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "TESForm.h"
#include <atomic>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140579dd0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140579de0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140579de0

// @f4 0x140579e20
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140579e30 {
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
}   // namespace f4m_140579e30

// @f4 0x140579ed0
// BGSRefAlias::BGSRefAlias   bgsrefalias.cpp:93
namespace f4m_140579ee0 {
class BSFixedString {
public:
    BSFixedString(const char* string);

    const char* data;
};

class BGSBaseAlias {
public:
    __forceinline BGSBaseAlias() : name(0) {}
    virtual ~BGSBaseAlias();

    BSFixedString name;
    struct Data {
        __forceinline Data() : owner(0), aliasID(0xffffffff), flags(0), fillType(0) {}

        void* owner;
        uint32_t aliasID;
        uint32_t flags;
        uint16_t fillType;
    } data;
};

class BGSRefAlias : public BGSBaseAlias {
public:
    __forceinline BGSRefAlias() {}
    virtual ~BGSRefAlias();

    BGSRefAlias* BGSRefAlias_ctor();

    struct Data {
        __forceinline Data() : unk00(0), unk08(0), unk10(0) {}

        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
    } refData;
    struct Tail {
        __forceinline Tail() : value(0) {}

        uint64_t value;
    } tail;
};

// Constructs the reference alias in place.
BGSRefAlias* BGSRefAlias::BGSRefAlias_ctor() {
    this->BGSRefAlias::BGSRefAlias();
    return this;
}
}   // namespace f4m_140579ee0

// @f4 0x140579f30
// BGSRefAlias::BGSRefAlias   bgsrefalias.cpp:121
namespace f4m_140579f40 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A string kept once in the engine's string table.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSFixedString {
public:
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& other);

    const char* data;
};

class TESQuest;

// What every quest alias has.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSBaseAlias {
public:
    BGSBaseAlias(TESQuest* quest, uint32_t aliasID) : name(static_cast<const char*>(0)), owningQuest(quest),
        aliasID(aliasID), flags(0), fillType(0) {}
    BGSBaseAlias(TESQuest* quest, uint32_t aliasID, BSFixedString& name) : name(name), owningQuest(quest),
        aliasID(aliasID), flags(0), fillType(0) {}
    virtual ~BGSBaseAlias();

    BSFixedString name;
    TESQuest* owningQuest;
    uint32_t aliasID;
    uint32_t flags;
    uint16_t fillType;
};

// A pointer that starts empty.  src: reasoned
template <class T>
struct EmptyPointer {
    EmptyPointer() : object(0) {}

    T* object;
};

// A quest alias that holds a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSRefAlias : public BGSBaseAlias {
public:
    BGSRefAlias(TESQuest* quest, uint32_t aliasID);

    ~BGSRefAlias();
    EmptyPointer<void> fillData0;
    EmptyPointer<void> fillData1;
    EmptyPointer<void> fillData2;
    EmptyPointer<void> conditions;
};

// src: modding community (Buffout 4 PDB)
BGSRefAlias::BGSRefAlias(TESQuest* quest, uint32_t aliasID) : BGSBaseAlias(quest, aliasID)
{
}
}   // namespace f4m_140579f40

// @f4 0x140579fa0
// BGSRefAlias::BGSRefAlias   bgsrefalias.cpp:149
namespace f4m_140579fb0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A string kept once in the engine's string table.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSFixedString {
public:
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& other);

    const char* data;
};

class TESQuest;

// What every quest alias has.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSBaseAlias {
public:
    BGSBaseAlias(TESQuest* quest, uint32_t aliasID) : name(static_cast<const char*>(0)), owningQuest(quest),
        aliasID(aliasID), flags(0), fillType(0) {}
    BGSBaseAlias(TESQuest* quest, uint32_t aliasID, BSFixedString& name) : name(name), owningQuest(quest),
        aliasID(aliasID), flags(0), fillType(0) {}
    virtual ~BGSBaseAlias();

    BSFixedString name;
    TESQuest* owningQuest;
    uint32_t aliasID;
    uint32_t flags;
    uint16_t fillType;
};

// A pointer that starts empty.  src: reasoned
template <class T>
struct EmptyPointer {
    EmptyPointer() : object(0) {}

    T* object;
};

// A quest alias that holds a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSRefAlias : public BGSBaseAlias {
public:
    BGSRefAlias(TESQuest* quest, uint32_t aliasID, BSFixedString& name);

    ~BGSRefAlias();
    EmptyPointer<void> fillData0;
    EmptyPointer<void> fillData1;
    EmptyPointer<void> fillData2;
    EmptyPointer<void> conditions;
};

// src: modding community (Buffout 4 PDB)
BGSRefAlias::BGSRefAlias(TESQuest* quest, uint32_t aliasID, BSFixedString& name) : BGSBaseAlias(quest, aliasID, name)
{
}
}   // namespace f4m_140579fb0

// @f4 0x14057aae0
// BGSRefAlias::KillSDM   bgsrefalias.cpp:232
namespace f4m_14057aaf0 {
struct HashEntry_14057aaf0
{
    void* key;
    void* value;
    HashEntry_14057aaf0* next;
};

struct HashTable_14057aaf0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk0c;
    HashEntry_14057aaf0* sentinel;
    uint64_t unk18;
    HashEntry_14057aaf0* entries;
    uint64_t unk28;
};

struct MemoryManager_14057aaf0;
extern MemoryManager_14057aaf0 DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager_14057aaf0* manager, int* state);
void MemoryManager_Deallocate(MemoryManager_14057aaf0* manager, void* memory, bool aligned);  // src: symbol map (MemoryManager::Deallocate)

void BSTScatterTableKernel_NoOpFunctor(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_2(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_3(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_4(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_5(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_6(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_7(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_8(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_9(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_10(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_11(void* key, void* value);
void BSTScatterTableBase_KillTable(HashTable_14057aaf0* table, void* unused, bool freeEntries);

extern HashTable_14057aaf0 DAT_143714138;
extern HashTable_14057aaf0 DAT_143714168;
extern HashTable_14057aaf0 DAT_143714198;
extern HashTable_14057aaf0 DAT_1437141c8;
extern HashTable_14057aaf0 DAT_1437141f8;
extern HashTable_14057aaf0 DAT_143714228;
extern HashTable_14057aaf0 DAT_143714258;
extern HashTable_14057aaf0 DAT_143714288;
extern HashTable_14057aaf0 DAT_1437142b8;
extern HashTable_14057aaf0 DAT_1437142e8;
extern HashTable_14057aaf0 DAT_143714350;
extern HashTable_14057aaf0 DAT_143714380;

template <void (*DestroyEntry)(void*, void*)>
__forceinline void Clear_14057aaf0(HashTable_14057aaf0* table)
{
    HashEntry_14057aaf0* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                DestroyEntry(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        entry = table->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, entry, false);
        table->capacity = 0;
        table->entries = 0;
    }
    else
    {
        table->capacity = 0;
    }
    table->freeCount = table->capacity;
    table->unk0c = table->capacity;
}

// Empties every lookup table of the set and frees their entry arrays.
void BGSRefAlias_KillSDM()
{
    Clear_14057aaf0<BSTScatterTableKernel_NoOpFunctor>(&DAT_143714198);
    Clear_14057aaf0<BSTScatterTableKernel_NoOpFunctor_2>(&DAT_1437141c8);
    Clear_14057aaf0<BSTScatterTableKernel_NoOpFunctor_3>(&DAT_1437141f8);
    Clear_14057aaf0<BSTScatterTableKernel_NoOpFunctor_4>(&DAT_143714228);
    Clear_14057aaf0<BSTScatterTableKernel_NoOpFunctor_5>(&DAT_143714258);
    Clear_14057aaf0<BSTScatterTableKernel_NoOpFunctor_6>(&DAT_143714288);
    Clear_14057aaf0<BSTScatterTableKernel_NoOpFunctor_7>(&DAT_1437142b8);
    Clear_14057aaf0<BSTScatterTableKernel_NoOpFunctor_8>(&DAT_1437142e8);
    Clear_14057aaf0<BSTScatterTableKernel_NoOpFunctor_9>(&DAT_143714138);
    uint32_t unused;
    BSTScatterTableBase_KillTable(&DAT_143714168, &unused, true);
    Clear_14057aaf0<BSTScatterTableKernel_NoOpFunctor_10>(&DAT_143714350);
    Clear_14057aaf0<BSTScatterTableKernel_NoOpFunctor_11>(&DAT_143714380);
}
}   // namespace f4m_14057aaf0

// @f4 0x14057b8c0
// BGSRefAlias::GetLinkedRef   bgsrefalias.cpp:426
namespace f4m_14057b8d0 {
class BGSKeyword;
class TESObjectREFR;
class TESQuest;
class BGSRefAlias;

template <uint32_t IndexBits, uint32_t GenerationBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(uint32_t auiBits) : iBits(auiBits) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    uint32_t iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() {}
    BSPointerHandle(uint32_t auiBits) : H(auiBits) {}
    BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct LinkedRefEntry
{
    BGSKeyword* pKeyword;
    uint32_t uiAliasID;
};

struct LinkedRefArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    int32_t FindKeyword(const BGSKeyword* const& arKeyword) const
    {
        int32_t iResult = -1;
        for (uint32_t i = 0; i < size && iResult == -1; ++i)
        {
            if (arKeyword == static_cast<LinkedRefEntry*>(data)[i].pKeyword)
                iResult = static_cast<int32_t>(i);
        }
        return iResult;
    }
};

struct AliasLinkedRefNode
{
    const BGSRefAlias* pKey;
    LinkedRefArray* pValue;
    AliasLinkedRefNode* pNext;
};

struct AliasLinkedRefMap
{
    uint32_t uiReserved00;
    uint32_t uiReserved04;
    uint32_t uiReserved08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    AliasLinkedRefNode* pTerminator;
    uint64_t uiReserved20;
    AliasLinkedRefNode* pEntries;

    static size_t CalcHash(const BGSRefAlias* const& arKey)
    {
        return static_cast<size_t>(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(arKey) >> 3));
    }

    AliasLinkedRefNode* FindEntry(const BGSRefAlias* const& arKey) const
    {
        if (!pEntries)
            return 0;

        AliasLinkedRefNode* pEntry = &pEntries[CalcHash(arKey) & static_cast<size_t>(uiCapacity - 1)];
        AliasLinkedRefNode* pResult = 0;
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->pKey == arKey)
                {
                    pResult = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry != 0 && pEntry != pTerminator);
        }
        return pResult;
    }

    bool GetAt(const BGSRefAlias* const& arKey, LinkedRefArray*& arValue) const
    {
        AliasLinkedRefNode* pEntry = FindEntry(arKey);
        if (pEntry)
        {
            arValue = pEntry->pValue;
            return true;
        }
        return false;
    }
};

class TESQuest
{
public:
    ObjectRefHandle GetAliasedRef(uint32_t auiAliasID) const;
};

class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    const char* pAliasName;
    TESQuest* pOwningQuest;
    uint32_t uiAliasID;
    uint32_t uiFlags;
};

class BGSRefAlias : public BGSBaseAlias
{
public:
    uint64_t uiFillTypeAndPad;
    uint64_t uiFillData0;
    uint64_t uiFillData1;
    uint64_t uiFillData2;
    void* pConditions;

    ObjectRefHandle GetLinkedRef(BGSKeyword* apKeyword) const;
};

extern uint32_t BSUntypedPointerHandle_hNull;
extern AliasLinkedRefMap BGSRefAlias_AllLinkedAliasAMap;

// src: PC_PDB_2019 0x14057b8d0
ObjectRefHandle BGSRefAlias::GetLinkedRef(BGSKeyword* apKeyword) const
{
    ObjectRefHandle hResult(BSUntypedPointerHandle_hNull);
    LinkedRefArray* pLinkedRefs = 0;
    if (BGSRefAlias_AllLinkedAliasAMap.GetAt(this, pLinkedRefs) && pLinkedRefs)
    {
        int32_t iFoundIndex = pLinkedRefs->FindKeyword(apKeyword);
        if (iFoundIndex != -1)
        {
            const LinkedRefEntry* pEntries = static_cast<const LinkedRefEntry*>(pLinkedRefs->data);
            TESQuest* pQuest = pOwningQuest;
            hResult = pQuest->GetAliasedRef(pEntries[static_cast<uint32_t>(iFoundIndex)].uiAliasID);
        }
    }
    return hResult;
}
}   // namespace f4m_14057b8d0

// @f4 0x14057d2e0
// BGSRefAlias::InitItem   bgsrefalias.cpp:898
namespace f4m_14057d2f0 {
class TESForm;
class TESQuest;
class BGSRefAlias;
struct BoundFormMethods {
    void *baseOperations[0x2e];
    bool (*IsBoundObject)(const TESForm *);
};
class TESForm {
  public:
    enum Type { Enchantment = 0x18, Package = 0x52 };
    virtual ~TESForm();
    const void *sourceFiles;
    unsigned flags, formID;
    bool isInitialized() const { return ((flags >> 3) & 1) != 0; }
    unsigned short changeFlags;
    unsigned char formType;
    bool isBoundObject() const {
        return (*reinterpret_cast<BoundFormMethods *const *>(this))->IsBoundObject(this);
    }
};
class TESQuest : public TESForm {};
class BGSLocationRefType : public TESForm {};
class TESBoundObject : public TESForm {};
class TESNPC : public TESForm {
  public:
    char actorData[0x70 - sizeof(TESForm)];
    unsigned actorFlags;
    bool isUnique() const { return ((actorFlags >> 5) & 1) != 0; }
};
class TESPackage : public TESForm {
  public:
    char packageData[0x70 - sizeof(TESForm)];
    TESQuest *ownerQuest;
    unsigned resolvedOwnerID();
};
class BGSMessage : public TESForm {};
class BGSKeyword : public TESForm {};
class SpellItem : public TESForm {};
class TESFaction : public TESForm {};
class TESLevItem : public TESForm {};
class BGSVoiceType : public TESForm {};

struct TESFile;
extern TESFile *TESForm_GetFile(TESForm *, int);
extern void TESForm_AddCompileIndex(unsigned &, TESFile *);
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern bool TESContainer_ContainerCanHoldType(unsigned);
inline unsigned TESPackage::resolvedOwnerID() {
    unsigned ownerID = static_cast<unsigned>(reinterpret_cast<uintptr_t>(ownerQuest));
    TESForm_AddCompileIndex(ownerID, TESForm_GetFile(this, -1));
    return ownerID;
}
struct TESCondition;
extern void TESCondition_InitItem(TESCondition *, TESQuest *);

template <class T> static inline void resolve(T *&value, TESForm *context, unsigned &id) {
    id = static_cast<unsigned>(reinterpret_cast<uintptr_t>(value));
    if (id && context) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(context, -1));
        value = dynamic_cast<T *>(TESForm_GetFormByNumericID(id));
    }
}
struct AliasComponent {
    void **vtable;
    void link(TESQuest *quest) {
        typedef void (*Link)(AliasComponent *, TESQuest *);
        reinterpret_cast<Link>(vtable[4])(this, quest);
    }
};
extern void BGSOverridePackCollection_ValidateDataForQuest(AliasComponent *, TESQuest *);
struct KeywordEntry {
    BGSKeyword *keyword;
    void *data;
};
template <class T> struct AliasArray : BSTArrayHeapAllocator, BSTArrayBase {
    T &at(unsigned index) const { return static_cast<T *>(data)[index]; }
};
template <class T> struct AliasMap {
    struct Entry {
        BGSRefAlias *key;
        T value;
        Entry *next;
        void assign(BGSRefAlias *source, T data, Entry *link) {
            key = source;
            value = data;
            next = link;
        }
    };
    unsigned metadata, capacity, freeCount, freeIndex;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    unsigned bucketMask() const { return capacity - 1; }
    Entry *bucketFromHash(unsigned hash, unsigned mask) const {
        return entries + (static_cast<size_t>(hash) & mask);
    }
    Entry *bucket(BGSRefAlias *key) const {
        unsigned hash = static_cast<unsigned>(reinterpret_cast<uintptr_t>(key) >> 3);
        return entries + (static_cast<size_t>(hash) & (capacity - 1));
    }
    Entry *find(BGSRefAlias *key) const {
        if (!entries)
            return 0;
        Entry *entry = bucket(key);
        if (!entry || !entry->next)
            return 0;
        while (entry) {
            if (entry->key == key)
                break;
            entry = entry->next;
            if (entry && entry == sentinel)
                return 0;
        }
        return entry;
    }
    bool updateExisting(Entry *entry, BGSRefAlias *key, T value) {
        do {
            if (entry->key == key) {
                entry->value = value;
                return true;
            }
            entry = entry->next;
        } while (entry != sentinel);
        return false;
    }
    T get(BGSRefAlias *key) const {
        T value = 0;
        Entry *entry = find(key);
        if (entry)
            value = entry->value;
        return value;
    }
};
extern void BSTScatterTableBase_Rehash(AliasMap<BGSMessage *> *);
extern AliasMap<BGSMessage *> DAT_143714288;
extern AliasMap<AliasComponent *> DAT_143714258, DAT_143714198, DAT_1437142b8;
extern AliasMap<AliasArray<KeywordEntry> *> DAT_1437142e8;
extern AliasMap<AliasArray<SpellItem *> *> DAT_1437141c8;
extern AliasMap<AliasArray<TESFaction *> *> DAT_1437141f8;
extern AliasMap<AliasArray<TESPackage *> *> DAT_143714228;
extern AliasMap<TESLevItem *> DAT_143714350;
extern AliasMap<BGSVoiceType *> DAT_143714380;
extern void BGSRefAlias_SetDeathItem(BGSRefAlias *, TESLevItem *);
extern void BGSRefAlias_SetForcedVoiceType(BGSRefAlias *, BGSVoiceType *);

class BGSRefAlias {
  public:
    virtual ~BGSRefAlias();
    virtual bool Load();
    // src: RTTI BGSRefAlias and BGSRefCollectionAlias, public BGSBaseAlias virtual slot 2.
    virtual void InitItem(TESQuest *quest);
    virtual const void *QType() const;
    virtual TESQuest *QExternalQuest() const;
    const char *aliasName;
    TESQuest *owningQuest;
    unsigned aliasID, flags;
    enum FillType { FromAlias = 2, Created = 4, External = 5, UniqueActor = 6 };
    unsigned short fillType;
    struct CreatedData {
        TESBoundObject *object;
        unsigned level;
    };
    union FillData {
        struct {
            uintptr_t alias;
            BGSLocationRefType *type;
        } fromAlias;
        CreatedData created;
        TESNPC *actor;
        TESQuest *quest;
        uintptr_t raw[3];
    } fill;
    TESCondition *conditions;
    CreatedData *created() { return fillType == Created ? &fill.created : 0; }
};
void BGSRefAlias::InitItem(TESQuest *quest) {
    if (conditions)
        TESCondition_InitItem(conditions, quest);
    unsigned id = 0;
    if (fillType == FromAlias && fill.fromAlias.type)
        resolve(fill.fromAlias.type, quest, id);
    if (fillType == Created && fill.created.object)
        resolve(fill.created.object, quest, id);
    if (fillType == Created && fill.created.object &&
        (!fill.created.object->isBoundObject() ||
         (fillType == Created ? fill.created.object : 0)->formType == TESForm::Enchantment))
        created()->object = 0;
    if (fillType == Created) {
        CreatedData &creation = *created();
        if (creation.level != ~0u && static_cast<int>(creation.level) < 0 && creation.object &&
            !TESContainer_ContainerCanHoldType(creation.object->formType))
            created()->object = 0;
    }
    if (fillType == UniqueActor && fill.actor)
        resolve(fill.actor, quest, id);
    if (fillType == UniqueActor && fill.actor && !fill.actor->isUnique())
        fill.actor = 0;
    if (QExternalQuest()) {
        TESQuest **external = fillType == External ? &fill.quest : 0;
        resolve(*external, quest, id);
    }
    BGSMessage *message = DAT_143714288.get(this);
    resolve(message, quest, id);
    AliasMap<BGSMessage *> &messages = DAT_143714288;
    typedef AliasMap<BGSMessage *>::Entry Entry;
    if (message) {
        const unsigned hash = static_cast<unsigned>(reinterpret_cast<uintptr_t>(this) >> 3);

        for (;;) {
            if (messages.entries) {
                const unsigned mask = messages.capacity - 1;
                Entry *entry = messages.bucketFromHash(hash, messages.bucketMask());
                if (!entry->next) {
                    entry->assign(this, message, messages.sentinel);
                    --messages.freeCount;
                    break;
                }
                if (messages.updateExisting(entry, this, message))
                    break;
                Entry *slot = 0;
                if (!messages.freeCount) {
                    goto growMessageMap;
                }
                do {
                    --messages.freeIndex;
                    messages.freeIndex &= mask;
                    if (!messages.entries[messages.freeIndex].next)
                        slot = messages.entries + messages.freeIndex;
                } while (!slot);
                --messages.freeCount;
                Entry *home = messages.bucket(entry->key);
                if (entry == home) {
                    slot->assign(this, message, entry->next);
                    entry->next = slot;
                } else {
                    while (home->next != entry)
                        home = home->next;
                    memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
                    home->next = slot;
                    entry->next = messages.sentinel;
                    entry->key = this;
                    entry->value = message;
                }

                break;
            }
        growMessageMap:
            BSTScatterTableBase_Rehash(&messages);
        }
    } else if (messages.entries) {

        Entry *entry = messages.bucket(this);
        if (entry->next) {
            Entry *previous = 0;
            do {
                if (entry->key == this) {
                    Entry *next = entry->next;
                    if (next == messages.sentinel) {
                        if (previous)
                            previous->next = messages.sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                        next->next = 0;
                    }
                    ++messages.freeCount;
                    break;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != messages.sentinel);
        }
    }
    AliasComponent *first = DAT_143714258.get(this);
    AliasComponent *second = DAT_143714198.get(this);
    AliasComponent *third = DAT_1437142b8.get(this);
    AliasArray<KeywordEntry> *keywords = DAT_1437142e8.get(this);
    AliasArray<SpellItem *> *spells = DAT_1437141c8.get(this);
    AliasArray<TESFaction *> *factions = DAT_1437141f8.get(this);
    AliasArray<TESPackage *> *packages = DAT_143714228.get(this);
    if (first)
        first->link(quest);
    if (second)
        second->link(quest);
    if (third) {
        third->link(quest);
        BGSOverridePackCollection_ValidateDataForQuest(third, quest);
    }
    if (keywords) {
        unsigned count = keywords->size;
        for (unsigned index = 0; index < count; ++index) {
            id = 0;
            KeywordEntry &entry = keywords->at(index);
            id = static_cast<unsigned>(reinterpret_cast<uintptr_t>(entry.keyword));
            if (id && quest) {
                TESForm_AddCompileIndex(id, TESForm_GetFile(quest, -1));
                entry.keyword = dynamic_cast<BGSKeyword *>(TESForm_GetFormByNumericID(id));
                if (!entry.keyword) {
                    if (keywords->size == 1) {
                        if (keywords->data)
                            keywords->size = 0;
                    } else {
                        keywords->MoveItems(keywords->data, index, index + 1, keywords->size - index - 1,
                                            sizeof(KeywordEntry));
                        --keywords->size;
                    }
                    --index;
                    --count;
                }
            }
        }
    }
    if (spells) {
        unsigned count = spells->size;
        for (unsigned index = 0; index < count; ++index) {
            SpellItem *item = spells->at(index);
            if (item) {
                resolve(item, quest, id);
                if (item)
                    spells->at(index) = item;
                else {
                    if (spells->size == 1) {
                        if (spells->data)
                            spells->size = 0;
                    } else {
                        spells->MoveItems(spells->data, index, index + 1, spells->size - index - 1,
                                          sizeof(SpellItem *));
                        --spells->size;
                    }
                    --index;
                    --count;
                }
            }
        }
    }
    if (factions) {
        unsigned count = factions->size;
        for (unsigned index = 0; index < count; ++index) {
            TESFaction *item = factions->at(index);
            if (item) {
                resolve(item, quest, id);
                if (item)
                    factions->at(index) = item;
                else {
                    if (factions->size == 1) {
                        if (factions->data)
                            factions->size = 0;
                    } else {
                        factions->MoveItems(factions->data, index, index + 1, factions->size - index - 1,
                                            sizeof(TESFaction *));
                        --factions->size;
                    }
                    --index;
                    --count;
                }
            }
        }
    }
    if (packages) {
        unsigned count = packages->size;
        for (unsigned index = 0; index < count; ++index) {
            unsigned packageID = static_cast<unsigned>(reinterpret_cast<uintptr_t>(packages->at(index)));
            if (!packageID)
                continue;
            TESForm_AddCompileIndex(packageID, TESForm_GetFile(quest, -1));
            TESForm *form = TESForm_GetFormByNumericID(packageID);
            TESPackage *package =
                form && form->formType == TESForm::Package ? static_cast<TESPackage *>(form) : 0;
            bool valid = true;
            if (package && package->ownerQuest && package->ownerQuest != quest) {
                if (package->isInitialized())
                    valid = false;
                else if (package->resolvedOwnerID() != quest->formID)
                    valid = false;
            }
            valid = package && valid;
            if (valid)
                packages->at(index) = package;
            else {
                if (packages->size == 1) {
                    if (packages->data)
                        packages->size = 0;
                } else {
                    packages->MoveItems(packages->data, index, index + 1, packages->size - index - 1,
                                        sizeof(TESPackage *));
                    --packages->size;
                }
                --index;
                --count;
            }
        }
    }
    TESLevItem *item = DAT_143714350.get(this);
    if (item) {
        resolve(item, quest, id);
        BGSRefAlias_SetDeathItem(this, item);
    }
    BGSVoiceType *voice = DAT_143714380.get(this);
    if (voice) {
        resolve(voice, quest, id);
        BGSRefAlias_SetForcedVoiceType(this, voice);
    }
}
}   // namespace f4m_14057d2f0

// @f4 0x14057e000
// BGSRefAlias::GetDeathItem   bgsrefalias.cpp:1192
namespace f4m_14057e010 {
struct Entry_14057e010
{
    uint64_t key;                     // 0x00
    void* value;                      // 0x08
    Entry_14057e010* next;            // 0x10: null when the slot is empty
};

struct Table_14057e010
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    uint32_t free;                    // 0x08
    uint32_t pad0c;
    Entry_14057e010* sentinel;        // 0x10
    uint64_t pad18;
    Entry_14057e010* entries;         // 0x20
};

extern Table_14057e010 DAT_143714350;

inline Entry_14057e010* Find_14057e010(Table_14057e010* table, Entry_14057e010* entries, uint32_t hash, const uint64_t* key)
{
    Entry_14057e010* result = 0;
    if (entries)
    {
        Entry_14057e010* entry = &entries[hash & (table->capacity - 1)];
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

inline bool Get_14057e010(Table_14057e010* table, const uint64_t& key, void*& out)
{
    uint32_t hash = (uint32_t)(key >> 3);
    Entry_14057e010* found = Find_14057e010(table, table->entries, hash, &key);
    if (found)
    {
        out = found->value;
        return true;
    }
    return false;
}

void* BGSRefAlias_GetDeathItem(uint64_t key)
{
    void* value = 0;
    Get_14057e010(&DAT_143714350, key, value);
    return value;
}
}   // namespace f4m_14057e010

// @f4 0x14057e070
// BGSRefAlias::GetForcedVoiceType   bgsrefalias.cpp:1209
namespace f4m_14057e080 {
struct PointerMapEntry
{
    const void* key;
    void* value;
    PointerMapEntry* next;
};

struct PointerMap
{
    uint32_t pad00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeOffset;
    uint32_t pad14;
    PointerMapEntry* sentinel;
    void* allocator;
    PointerMapEntry* entries;

    PointerMapEntry* Find(const void* key) const
    {
        PointerMapEntry* result = 0;
        if (entries) {
            PointerMapEntry* e = &entries[static_cast<uint32_t>(reinterpret_cast<uintptr_t>(key) >> 3) & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }

    bool Get(const void* const& key, void*& out) const
    {
        PointerMapEntry* result = Find(key);
        bool found = result != 0;
        if (found) {
            out = result->value;
        }
        return found;
    }
};

extern PointerMap DAT_143714378;

// Looks up the value stored for a pointer key in the global map.
void* BGSRefAlias_GetForcedVoiceType(const void* key)
{
    void* value = 0;
    DAT_143714378.Get(key, value);
    return value;
}
}   // namespace f4m_14057e080

// @f4 0x14057e0e0
// BGSRefAlias::UpdateFromExternalAlias   bgsrefalias.cpp:1239
namespace f4m_14057e0f0 {
// PC_PDB_2019: Shared/TESForms/Character/BGSRefAlias.cpp

class TESQuest;
class BGSRefAlias;
extern "C" unsigned int BSUntypedPointerHandle_hNull;

class TESObjectREFR {
public:
    struct RefObject { void** vtable; volatile long refCount; };
    void** vtable;
    char pad08[0x18];
    RefObject ref;
};

template <unsigned int I, unsigned int G> class BSUntypedPointerHandle { public: unsigned int value; };
template <class T, class U> class BSPointerHandle : public U {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

template <class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};

class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(RefHandle& h, NiPointer<T>& out) throw();
};

class TESQuest {
public:
    char pad00[0xf4];
    unsigned char flags;
    char padf5[0x1db];
    void* refState;
    RefHandle GetAliasedRef(unsigned int id) const throw();
    void ClearRefAlias(BGSRefAlias const* a) throw();
    void ForceRefIntoAlias(unsigned int id, TESObjectREFR* r) throw();
};

class BGSRefAlias {
    char pad08[8];
    TESQuest* pQuest;
    unsigned int aliasID;
    char pad1c[4];
    unsigned short aliasType;
    char pad22[0xe];
    unsigned int externalAliasID;
public:
    virtual void v0() const throw();
    virtual void v1() const throw();
    virtual void v2() const throw();
    virtual void v3() const throw();
    virtual TESQuest* GetOwningQuest() const throw();
    virtual void v5() const throw();
    virtual void UpdateFromExternalAlias() const throw();
};

static __forceinline void releaseRef(TESObjectREFR* p) throw() {
    TESObjectREFR::RefObject* rc = &p->ref;
    long previous = _InterlockedExchangeAdd(&rc->refCount, -1);
    if (((previous - 1) & 0x3ff) == 0)
        ((void (*)(TESObjectREFR::RefObject*))rc->vtable[1])(rc);
}

// src: PC_PDB_2019 0x14057e0f0
void BGSRefAlias::UpdateFromExternalAlias() const throw() {
    if (!pQuest || !(pQuest->flags & 1)) return;
    TESQuest* externalQuest = GetOwningQuest();
    if (!externalQuest) return;

    struct KeyBox { unsigned int key; } kb;
    RefHandle hnewref;

    if (externalQuest->flags & 1) {
        hnewref.value = BSUntypedPointerHandle_hNull;
        kb.key = hnewref.value;
        if (externalQuest->refState == 0) {
            unsigned int id = (aliasType == 5) ? externalAliasID : 0xffffffff;
            hnewref = externalQuest->GetAliasedRef(id);
            kb.key = hnewref.value;
        }
    } else {
        hnewref.value = BSUntypedPointerHandle_hNull;
        kb.key = hnewref.value;
    }

    RefHandle hcurrref = pQuest->GetAliasedRef(aliasID);
    if (hcurrref.value == kb.key) return;

    NiPointer<TESObjectREFR> spnew;
    TESObjectREFR* pObj;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hnewref, spnew);
    if (spnew.m_pObject) {
        pObj = spnew.m_pObject;
        pQuest->ForceRefIntoAlias(aliasID, pObj);
    } else {
        NiPointer<TESObjectREFR> spcurr;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hcurrref, spcurr);
        pObj = spcurr.m_pObject;
        if (!pObj) return;
        pQuest->ClearRefAlias(this);
    }
    releaseRef(pObj);
}
}   // namespace f4m_14057e0f0

// @f4 0x14057e200
// BGSRefAlias::GetLinkedAlias   bgsrefalias.cpp:1227
namespace f4m_14057e210 {
struct Target
{
	void TESQuest_GetAlias(int32_t a_index);
};

class Source
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual Target* GetTarget();  // 20

	void BGSRefAlias_GetLinkedAlias();

	uint8_t  unk08[0x18];
	uint16_t kind;   // 20
	uint8_t  unk22[0xE];
	int32_t  index;  // 30
};

void Source::BGSRefAlias_GetLinkedAlias()
{
	Target* target = GetTarget();
	if (target) {
		target->TESQuest_GetAlias(kind == 5 ? index : -1);
	}
}
}   // namespace f4m_14057e210

// @f4 0x14057e250
// BGSRefAlias::SetDeathItem   bgsrefalias.cpp:1200
namespace f4m_14057e260 {
struct BGSRefAlias;
struct TESLevItem;
template <class T> struct PointerMap {
  struct Payload {
    BGSRefAlias *key;
    T value;
  };
  struct Entry : Payload {
    Entry *next;
    Entry(BGSRefAlias *source, T data, Entry *link) : Payload(), next(link) {
      this->key = source;
      this->value = data;
    }
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  unsigned bucketMask() const { return capacity - 1; }
  Entry *bucketFromHash(unsigned hash, unsigned mask) const {
    return entries + (static_cast<size_t>(hash) & mask);
  }
  Entry *bucket(BGSRefAlias *key) const {
    unsigned hash =
        static_cast<unsigned>(reinterpret_cast<uintptr_t>(key) >> 3);
    return entries + (static_cast<size_t>(hash) & (capacity - 1));
  }
  bool updateExisting(Entry *entry, BGSRefAlias *key, T value) {
    do {
      if (entry->key == key) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
};
extern PointerMap<TESLevItem *> DAT_143714350;
extern void BSTScatterTableBase_Rehash_2(PointerMap<TESLevItem *> *);

void BGSRefAlias_SetDeathItem(BGSRefAlias *key, TESLevItem *value) {
  PointerMap<TESLevItem *> &table = DAT_143714350;
  typedef PointerMap<TESLevItem *>::Entry Entry;
  if (value) {
    const unsigned hash =
        static_cast<unsigned>(reinterpret_cast<uintptr_t>(key) >> 3);

    for (;;) {
      if (table.entries) {
        const unsigned mask = table.capacity - 1;
        Entry *entry = table.bucketFromHash(hash, table.bucketMask());
        if (!entry->next) {
          new (entry) Entry(key, value, table.sentinel);
          --table.freeCount;
          break;
        }
        if (table.updateExisting(entry, key, value))
          break;
        Entry *slot = 0;
        if (!table.freeCount) {
          goto growTable;
        }
        do {
          --table.freeIndex;
          table.freeIndex &= mask;
          if (!table.entries[table.freeIndex].next)
            slot = table.entries + table.freeIndex;
        } while (!slot);
        --table.freeCount;
        Entry *home = table.bucket(entry->key);
        if (entry == home) {
          new (slot) Entry(key, value, entry->next);
          entry->next = slot;
        } else {
          while (home->next != entry)
            home = home->next;
          memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
          home->next = slot;
          entry->next = table.sentinel;
          entry->key = key;
          entry->value = value;
        }

        break;
      }
    growTable:
      BSTScatterTableBase_Rehash_2(&table);
    }
  } else {
    if (table.entries) {

      Entry *entry = table.bucket(key);
      if (entry->next) {
        Entry *previous = 0;
        do {
          if (entry->key == key) {
            Entry *next = entry->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
              next->next = 0;
            }
            ++table.freeCount;
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != table.sentinel);
      }
    }
  }
}
}   // namespace f4m_14057e260

// @f4 0x14057e490
// BGSRefAlias::SetForcedVoiceType   bgsrefalias.cpp:1217
namespace f4m_14057e4a0 {
class BGSRefAlias;
class BGSVoiceType;
template <class T> struct AliasMap {
  struct Payload {
    BGSRefAlias *key;
    T value;
  };
  struct Entry : Payload {
    Entry *next;
    Entry(BGSRefAlias *source, T data, Entry *link) : Payload(), next(link) {
      this->key = source;
      this->value = data;
    }
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  unsigned bucketMask() const { return capacity - 1; }
  Entry *bucketFromHash(unsigned hash, unsigned mask) const {
    return entries + (static_cast<size_t>(hash) & mask);
  }
  Entry *bucket(BGSRefAlias *key) const {
    unsigned hash =
        static_cast<unsigned>(reinterpret_cast<uintptr_t>(key) >> 3);
    return entries + (static_cast<size_t>(hash) & (capacity - 1));
  }
  bool updateExisting(Entry *entry, BGSRefAlias *key, T value) {
    do {
      if (entry->key == key) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
};
extern AliasMap<BGSVoiceType *> DAT_143714380;
extern void BSTScatterTableBase_Rehash_3(AliasMap<BGSVoiceType *> *);

void BGSRefAlias_SetForcedVoiceType(BGSRefAlias *key, BGSVoiceType *value) {
  AliasMap<BGSVoiceType *> &table = DAT_143714380;
  typedef AliasMap<BGSVoiceType *>::Entry Entry;
  if (value) {
    const unsigned hash =
        static_cast<unsigned>(reinterpret_cast<uintptr_t>(key) >> 3);

    for (;;) {
      if (table.entries) {
        const unsigned mask = table.capacity - 1;
        Entry *entry = table.bucketFromHash(hash, table.bucketMask());
        if (!entry->next) {
          new (entry) Entry(key, value, table.sentinel);
          --table.freeCount;
          break;
        }
        if (table.updateExisting(entry, key, value))
          break;
        Entry *slot = 0;
        if (table.freeCount) {
          do {
            --table.freeIndex;
            table.freeIndex &= mask;
            if (!table.entries[table.freeIndex].next)
              slot = table.entries + table.freeIndex;
          } while (!slot);
          --table.freeCount;
          Entry *home = table.bucket(entry->key);
          if (entry == home) {
            new (slot) Entry(key, value, entry->next);
            entry->next = slot;
          } else {
            while (home->next != entry)
              home = home->next;
            memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
            home->next = slot;
            entry->next = table.sentinel;
            entry->key = key;
            entry->value = value;
          }

          break;
        }
      }
      BSTScatterTableBase_Rehash_3(&table);
    }
  } else {
    if (table.entries) {

      Entry *entry = table.bucket(key);
      if (entry->next) {
        Entry *previous = 0;
        do {
          if (entry->key == key) {
            Entry *next = entry->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
              next->next = 0;
            }
            ++table.freeCount;
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != table.sentinel);
      }
    }
  }
}
}   // namespace f4m_14057e4a0

// @f4 0x14057e710
// <lambda_2d9072750071b05cf2c582c11166da7c>::operator()   aiprocess.h:1380
namespace f4m_14057e720 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_2d907275_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_14057e720

// @f4 0x14057e740
// <lambda_7d53ac5473136f65e280508dd32c379b>::operator()   aiprocess.h:1395
namespace f4m_14057e750 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_7d53ac54_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_14057e750

// @f4 0x14057e770
// <lambda_4f7e8fc3b5b11e1e0d07cd31efe6eb28>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14057e780 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_4f7e8fc3_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14057e780

// @f4 0x14057e7f0
// <lambda_8a25ed20f6f86f7cbeb6b7a9ebd2ce0c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14057e800 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_8a25ed20_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14057e800

// @f4 0x14057e870
// <lambda_e7a2ef35a90b530b5345e63938fc7ed7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14057e880 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_e7a2ef35_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14057e880

// @f4 0x14057e900
// <lambda_592563e0c4b78e109425684772e57ecf>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14057e910 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_592563e0_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14057e910

// @f4 0x14057e920
// <lambda_592563e0c4b78e109425684772e57ecf>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14057e930 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_592563e0(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14057e930

// @f4 0x14057e970
// <lambda_40535f32d5880fa4a3bf55357c303aec>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14057e980 {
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

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_40535f32_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14057e980

// @f4 0x14057e9c0
// <lambda_40535f32d5880fa4a3bf55357c303aec>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14057e9d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_40535f32(ManagedObject* const& object)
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
}   // namespace f4m_14057e9d0

// @f4 0x14057ea80
// <lambda_5b1ac4fdc9f358129f78809c095fa68c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14057ea90 {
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

bool lambda_5b1ac4fd_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14057ea90

// @f4 0x14057ead0
// <lambda_5b1ac4fdc9f358129f78809c095fa68c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14057eae0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5b1ac4fd(ManagedObject* const& object)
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
}   // namespace f4m_14057eae0

// @f4 0x14057eb50
// <lambda_dfb4ff7c8cea9df3c6e1178d45851398>::operator()   aiprocess.h:1441
namespace f4m_14057eb60 {
class TESForm;
class FormEntryArray;

struct FormEntry14057eb60 {
    TESForm* form;
};

struct FormTypeCollector14057eb60 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry14057eb60* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_14057eb60(FormTypeCollector14057eb60* collector, const FormEntry14057eb60& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_14057eb60

// @f4 0x14057eb90
// <lambda_3fece20b5654c93bd2848ba2eb7d2205>::operator()   aiprocess.h:1453
namespace f4m_14057eba0 {
void BSTArray_Add_2(void* apArg1);

int lambda_3fece20b_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_14057eba0

// @f4 0x14057ebd0
// <lambda_112c61512ae52ad5f8fc9f733dea4d04>::operator()   aiprocess.h:1441
namespace f4m_14057ebe0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_112c6151_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_14057ebe0

// @f4 0x1405801b0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<SpellItem *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTS   bstscattertable.h:438
namespace f4m_1405801c0 {
struct HashEntry
{
    uint64_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);


inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* entry = bucket;
            bool found = false;
            do {
                if (entry->key == *key) {
                    entry->value = *value;
                    inserted = true;
                    found = true;
                } else {
                    entry = entry->next;
                }
            } while (!found && entry != table->chainEnd);
            if (!found) {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t homeIndex = uint32_t(bucket->key >> 3) & (table->capacity - 1);
                    HashEntry* home = &entries[homeIndex];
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
}   // namespace f4m_1405801c0

// @f4 0x140580330
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESFaction *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BST   bstscattertable.h:438
namespace f4m_140580340 {
struct HashEntry
{
    uint64_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);


inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* entry = bucket;
            bool found = false;
            do {
                if (entry->key == *key) {
                    entry->value = *value;
                    inserted = true;
                    found = true;
                } else {
                    entry = entry->next;
                }
            } while (!found && entry != table->chainEnd);
            if (!found) {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
                if (freeEntry) {
                    uint32_t homeIndex = uint32_t(bucket->key >> 3) & (table->capacity - 1);
                    HashEntry* home = &entries[homeIndex];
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
}   // namespace f4m_140580340

// @f4 0x1405804b0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESPackage *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BST   bstscattertable.h:438
namespace f4m_1405804c0 {
struct HashEntry
{
    uint64_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_3(HashTable* table, HashEntry* entries);


inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

bool BSTScatterTableKernel_SetAt_3(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* entry = bucket;
            bool found = false;
            do {
                if (entry->key == *key) {
                    entry->value = *value;
                    inserted = true;
                    found = true;
                } else {
                    entry = entry->next;
                }
            } while (!found && entry != table->chainEnd);
            if (!found) {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
                if (freeEntry) {
                    uint32_t homeIndex = uint32_t(bucket->key >> 3) & (table->capacity - 1);
                    HashEntry* home = &entries[homeIndex];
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
}   // namespace f4m_1405804c0

// @f4 0x140580630
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<B   bstscattertable.h:438
namespace f4m_140580640 {
struct HashEntry
{
    uint64_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_4(HashTable* table, HashEntry* entries);


inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

bool BSTScatterTableKernel_SetAt_4(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* entry = bucket;
            bool found = false;
            do {
                if (entry->key == *key) {
                    entry->value = *value;
                    inserted = true;
                    found = true;
                } else {
                    entry = entry->next;
                }
            } while (!found && entry != table->chainEnd);
            if (!found) {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_4(table, entries);
                if (freeEntry) {
                    uint32_t homeIndex = uint32_t(bucket->key >> 3) & (table->capacity - 1);
                    HashEntry* home = &entries[homeIndex];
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
}   // namespace f4m_140580640

// @f4 0x1405807b0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:438
namespace f4m_1405807c0 {
struct HashEntry
{
    uint64_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_5(HashTable* table, HashEntry* entries);


inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

bool BSTScatterTableKernel_SetAt_5(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* entry = bucket;
            bool found = false;
            do {
                if (entry->key == *key) {
                    entry->value = *value;
                    inserted = true;
                    found = true;
                } else {
                    entry = entry->next;
                }
            } while (!found && entry != table->chainEnd);
            if (!found) {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_5(table, entries);
                if (freeEntry) {
                    uint32_t homeIndex = uint32_t(bucket->key >> 3) & (table->capacity - 1);
                    HashEntry* home = &entries[homeIndex];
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
}   // namespace f4m_1405807c0

// @f4 0x140580930
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSMessage *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:438
namespace f4m_140580940 {
struct HashEntry
{
    uint64_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_6(HashTable* table, HashEntry* entries);


inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

bool BSTScatterTableKernel_SetAt_6(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* entry = bucket;
            bool found = false;
            do {
                if (entry->key == *key) {
                    entry->value = *value;
                    inserted = true;
                    found = true;
                } else {
                    entry = entry->next;
                }
            } while (!found && entry != table->chainEnd);
            if (!found) {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_6(table, entries);
                if (freeEntry) {
                    uint32_t homeIndex = uint32_t(bucket->key >> 3) & (table->capacity - 1);
                    HashEntry* home = &entries[homeIndex];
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
}   // namespace f4m_140580940

// @f4 0x140580ab0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSOverridePackCollection *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAll   bstscattertable.h:438
namespace f4m_140580ac0 {
struct HashEntry
{
    uint64_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_7(HashTable* table, HashEntry* entries);


inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

bool BSTScatterTableKernel_SetAt_7(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* entry = bucket;
            bool found = false;
            do {
                if (entry->key == *key) {
                    entry->value = *value;
                    inserted = true;
                    found = true;
                } else {
                    entry = entry->next;
                }
            } while (!found && entry != table->chainEnd);
            if (!found) {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_7(table, entries);
                if (freeEntry) {
                    uint32_t homeIndex = uint32_t(bucket->key >> 3) & (table->capacity - 1);
                    HashEntry* home = &entries[homeIndex];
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
}   // namespace f4m_140580ac0

// @f4 0x140580c30
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSVoiceType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:438
namespace f4m_140580c40 {
struct HashEntry
{
    uint64_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_8(HashTable* table, HashEntry* entries);


inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

bool BSTScatterTableKernel_SetAt_8(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* entry = bucket;
            bool found = false;
            do {
                if (entry->key == *key) {
                    entry->value = *value;
                    inserted = true;
                    found = true;
                } else {
                    entry = entry->next;
                }
            } while (!found && entry != table->chainEnd);
            if (!found) {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_8(table, entries);
                if (freeEntry) {
                    uint32_t homeIndex = uint32_t(bucket->key >> 3) & (table->capacity - 1);
                    HashEntry* home = &entries[homeIndex];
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
}   // namespace f4m_140580c40

// @f4 0x140580db0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:438
namespace f4m_140580dc0 {
struct HashEntry
{
    uint64_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_9(HashTable* table, HashEntry* entries);


inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

bool BSTScatterTableKernel_SetAt_9(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* entry = bucket;
            bool found = false;
            do {
                if (entry->key == *key) {
                    entry->value = *value;
                    inserted = true;
                    found = true;
                } else {
                    entry = entry->next;
                }
            } while (!found && entry != table->chainEnd);
            if (!found) {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_9(table, entries);
                if (freeEntry) {
                    uint32_t homeIndex = uint32_t(bucket->key >> 3) & (table->capacity - 1);
                    HashEntry* home = &entries[homeIndex];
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
}   // namespace f4m_140580dc0

// @f4 0x140580f30
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,TESLevItem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:438
namespace f4m_140580f40 {
struct HashEntry
{
    uint64_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_10(HashTable* table, HashEntry* entries);


inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

bool BSTScatterTableKernel_SetAt_10(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* entry = bucket;
            bool found = false;
            do {
                if (entry->key == *key) {
                    entry->value = *value;
                    inserted = true;
                    found = true;
                } else {
                    entry = entry->next;
                }
            } while (!found && entry != table->chainEnd);
            if (!found) {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_10(table, entries);
                if (freeEntry) {
                    uint32_t homeIndex = uint32_t(bucket->key >> 3) & (table->capacity - 1);
                    HashEntry* home = &entries[homeIndex];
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
}   // namespace f4m_140580f40

// @f4 0x1405810b0
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<SpellItem *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTSca   bstscattertable.h:1058
namespace f4m_1405810c0 {
struct Entry_1405810c0;

// A hash table keyed by pointers (hashed by address / 8).
struct Table_1405810c0
{
    bool BSTScatterTableKernel_SetAt(Entry_1405810c0* entries, uint32_t hash, void* const* key, void* value, void* extra); // tries to insert
    void BSTScatterTableBase_Rehash_4();                                                                                // grows the table
    void BSTScatterTableBase_SetAtImpl(void* const* key, void* value, void* extra);

    uint8_t          unk00[0x20];
    Entry_1405810c0* entries; // 0x20
};

// Inserts the key, growing the table until it fits.
void Table_1405810c0::BSTScatterTableBase_SetAtImpl(void* const* key, void* value, void* extra)
{
    uint32_t hash = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(*key) >> 3);
    while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, extra))
    {
        BSTScatterTableBase_Rehash_4();
    }
}
}   // namespace f4m_1405810c0

// @f4 0x140581150
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESFaction *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTSc   bstscattertable.h:1058
namespace f4m_140581160 {
extern "C" bool BSTScatterTableKernel_SetAt_2(void* map, void* table, uint32_t hash, void* entry, void* arg5, void* arg6);
extern "C" void BSTScatterTableBase_Rehash_5(void* map);

// A hash-map key: the stored hash lives in the high bits of its first word.
// src: reasoned name
struct HashKey
{
    uint64_t m_uiHashAndFlags;  // 0x00
};

// The open-addressed table used by the map: the bucket array sits at 0x20.
// src: reasoned name
struct HashTable
{
    uint8_t m_auGap00[0x20];    // 0x00
    void* m_pBuckets;           // 0x20
};

// src: reasoned name — inserts one key, growing the table when it is full.
void Hash_InsertEntry(HashTable* self, HashKey* key, void* arg3, void* arg4)
{
    uint32_t hash = (uint32_t)(key->m_uiHashAndFlags >> 3);

    while (!BSTScatterTableKernel_SetAt_2(self, self->m_pBuckets, hash, key, arg3, arg4))
        BSTScatterTableBase_Rehash_5(self);
}
}   // namespace f4m_140581160

// @f4 0x1405811f0
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESPackage *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTSc   bstscattertable.h:1058
namespace f4m_140581200 {
struct KeyObject;
struct MappedObject;

struct Entry
{
    KeyObject* key;
    MappedObject* value;
    Entry* next;
};

struct ScatterTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool BSTScatterTableBase_SetAtImpl_2(KeyObject* const& key, MappedObject* const& value, bool& inserted);
    bool BSTScatterTableKernel_SetAt_3(Entry* buckets, uint32_t hash, KeyObject* const& key,
                       MappedObject* const& value, bool& inserted);
    void BSTScatterTableBase_Rehash_6();
};

bool ScatterTable::BSTScatterTableBase_SetAtImpl_2(KeyObject* const& key, MappedObject* const& value, bool& inserted)
{
    const uint32_t hash = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(key) >> 3);
    bool success = BSTScatterTableKernel_SetAt_3(entries, hash, key, value, inserted);
    while (!success)
    {
        BSTScatterTableBase_Rehash_6();
        success = BSTScatterTableKernel_SetAt_3(entries, hash, key, value, inserted);
    }
    return success;
}
}   // namespace f4m_140581200

// @f4 0x140581290
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGS   bstscattertable.h:1058
namespace f4m_1405812a0 {
extern bool BSTScatterTableKernel_SetAt_4(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void BSTScatterTableBase_Rehash_7(void* table);

void BSTScatterTableBase_SetAtImpl_3(void* table, const uint64_t* key, void* v1, void* v2)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*key >> 3);
    while (!BSTScatterTableKernel_SetAt_4(table, *reinterpret_cast<void**>(base + 0x20), hash, key, v1, v2)) {
        BSTScatterTableBase_Rehash_7(table);
    }
}
}   // namespace f4m_1405812a0

// @f4 0x140581330
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1058
namespace f4m_140581340 {
extern bool BSTScatterTableKernel_SetAt_5(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void BSTScatterTableBase_Rehash_8(void* table);

void BSTScatterTableBase_SetAtImpl_4(void* table, const uint64_t* key, void* v1, void* v2)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*key >> 3);
    while (!BSTScatterTableKernel_SetAt_5(table, *reinterpret_cast<void**>(base + 0x20), hash, key, v1, v2)) {
        BSTScatterTableBase_Rehash_8(table);
    }
}
}   // namespace f4m_140581340

// @f4 0x1405813d0
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSMessage *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1058
namespace f4m_1405813e0 {
extern bool BSTScatterTableKernel_SetAt_6(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void BSTScatterTableBase_Rehash(void* table);

void BSTScatterTableBase_SetAtImpl_5(void* table, const uint64_t* key, void* v1, void* v2)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*key >> 3);
    while (!BSTScatterTableKernel_SetAt_6(table, *reinterpret_cast<void**>(base + 0x20), hash, key, v1, v2)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1405813e0

// @f4 0x140581470
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSOverridePackCollection *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAlloc   bstscattertable.h:1058
namespace f4m_140581480 {
extern bool BSTScatterTableKernel_SetAt_7(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void BSTScatterTableBase_Rehash_9(void* table);

void BSTScatterTableBase_SetAtImpl_6(void* table, const uint64_t* key, void* v1, void* v2)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*key >> 3);
    while (!BSTScatterTableKernel_SetAt_7(table, *reinterpret_cast<void**>(base + 0x20), hash, key, v1, v2)) {
        BSTScatterTableBase_Rehash_9(table);
    }
}
}   // namespace f4m_140581480

// @f4 0x140581510
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSVoiceType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1058
namespace f4m_140581520 {
extern bool BSTScatterTableKernel_SetAt_8(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void BSTScatterTableBase_Rehash_3(void* table);

void BSTScatterTableBase_SetAtImpl_7(void* table, const uint64_t* key, void* v1, void* v2)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*key >> 3);
    while (!BSTScatterTableKernel_SetAt_8(table, *reinterpret_cast<void**>(base + 0x20), hash, key, v1, v2)) {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_140581520

// @f4 0x1405815b0
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1058
namespace f4m_1405815c0 {
extern bool BSTScatterTableKernel_SetAt_9(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void BSTScatterTableBase_Rehash_10(void* table);

void BSTScatterTableBase_SetAtImpl_8(void* table, const uint64_t* key, void* v1, void* v2)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*key >> 3);
    while (!BSTScatterTableKernel_SetAt_9(table, *reinterpret_cast<void**>(base + 0x20), hash, key, v1, v2)) {
        BSTScatterTableBase_Rehash_10(table);
    }
}
}   // namespace f4m_1405815c0

// @f4 0x140581650
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,TESLevItem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1058
namespace f4m_140581660 {
extern bool BSTScatterTableKernel_SetAt_10(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void BSTScatterTableBase_Rehash_2(void* table);

void BSTScatterTableBase_SetAtImpl_9(void* table, const uint64_t* key, void* v1, void* v2)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*key >> 3);
    while (!BSTScatterTableKernel_SetAt_10(table, *reinterpret_cast<void**>(base + 0x20), hash, key, v1, v2)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_140581660

// @f4 0x1405834f0
// BSTArray<SpellItem *,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_140583500 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140583500

// @f4 0x140583570
// BSTArray<TESFaction *,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_140583580 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor_2(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140583580

// @f4 0x1405835f0
// BSTArray<TESPackage *,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_140583600 {
class OwnerObject;
struct MemoryManager;
struct InnerRecord
{
    uint32_t value;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void BSTArrayHeapAllocator_Deallocate(OwnerObject* owner);
void BSTArrayBase_dtor(InnerRecord* record);
void BSTArrayHeapAllocator_dtor(OwnerObject* owner);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

class OwnerObject
{
public:
    void* ownedBuffer;
    uint64_t unk08;
    InnerRecord inner;

    // Releases the owned buffer and the inner record, then the object's memory when the delete flag is set. Returns this.
    OwnerObject* BSTArray_scalar_deleting_destructor_3(uint32_t deleteFlags);
};

OwnerObject* OwnerObject::BSTArray_scalar_deleting_destructor_3(uint32_t deleteFlags)
{
    if (ownedBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(this);
        inner.value = 0;
    }
    BSTArrayBase_dtor(&inner);
    BSTArrayHeapAllocator_dtor(this);
    if (deleteFlags & 1)
    {
        ReleaseMemory(this);
    }
    return this;
}
}   // namespace f4m_140583600

// @f4 0x140585620
// BGSRefAlias::QCreateAtAliasRaw   bgsrefalias.h:190
namespace f4m_140585630 {
// Reasoned: a typed value (16-bit type at 0x20); the payload at 0x30 for type 4, else -1.
struct FUN_140585630_Value
{
    int32_t BGSRefAlias_QCreateAtAliasRaw() const;

    uint8_t  unk00[0x20];
    uint16_t type;  // 0x20
    uint8_t  unk22[0xe];
    int32_t  value; // 0x30
};

int32_t FUN_140585630_Value::BGSRefAlias_QCreateAtAliasRaw() const
{
    return type == 4 ? value : -1;
}
}   // namespace f4m_140585630

// @f4 0x140585630
// BGSRefAlias::QCreateInFlag   bgsrefalias.h:198
namespace f4m_140585640 {
// addr: 0x140585640
// src: reasoned name

struct Node140585640 {
    char pad[0x20];
    uint16_t field20;
    char pad2[0xe];
    int32_t field30;
};

bool BGSRefAlias_QCreateInFlag(Node140585640* node)
{
    if (node->field20 != 4) return false;
    switch (node->field30) { case -1: return false; default: break; }
    if (node->field30 >= 0) return false;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    return true;
}
}   // namespace f4m_140585640

// @f4 0x140585650
// BGSRefAlias::QCreateObject   bgsrefalias.h:186
namespace f4m_140585660 {
struct Obj {
    char m_pad_0x0[0x20];
    unsigned short m_type;
    char m_pad_0x22[0x6];
    void* m_value;
};

void* BGSRefAlias_QCreateObject(Obj* self) { return self->m_type == 4 ? self->m_value : 0; }
}   // namespace f4m_140585660

// @f4 0x140585680
// BGSRefAlias::QForcedEventData   bgsrefalias.h:178
namespace f4m_140585690 {
// Reasoned: a typed value (16-bit type at 0x20); the payload at 0x30 for type 3, else -1.
struct FUN_140585690_Value
{
    int32_t BGSRefAlias_QForcedEventData() const;

    uint8_t  unk00[0x20];
    uint16_t type;  // 0x20
    uint8_t  unk22[0xe];
    int32_t  value; // 0x30
};

int32_t FUN_140585690_Value::BGSRefAlias_QForcedEventData() const
{
    return type == 3 ? value : -1;
}
}   // namespace f4m_140585690

// @f4 0x1405856a0
// BGSRefAlias::QForcedFromEvent   bgsrefalias.h:162
namespace f4m_1405856b0 {
// Reasoned: a typed value (16-bit type at 0x20); the payload at 0x28 for type 3, else -1.
struct FUN_1405856b0_Value
{
    int32_t BGSRefAlias_QForcedFromEvent() const;

    uint8_t  unk00[0x20];
    uint16_t type;  // 0x20
    uint8_t  unk22[6];
    int32_t  value; // 0x28
};

int32_t FUN_1405856b0_Value::BGSRefAlias_QForcedFromEvent() const
{
    return type == 3 ? value : -1;
}
}   // namespace f4m_1405856b0

// @f4 0x1405856b0
// BGSRefAlias::QForcedRefType   bgsrefalias.h:158
namespace f4m_1405856c0 {
struct Obj {
    char m_pad_0x0[0x20];
    unsigned short m_type;
    char m_pad_0x22[0xe];
    void* m_value;
};

void* BGSRefAlias_QForcedRefType(Obj* self) { return self->m_type == 2 ? self->m_value : 0; }
}   // namespace f4m_1405856c0

// @f4 0x140585830
// BGSRefAlias::QRunOnAllEventRefs   bgsrefalias.h:182
namespace f4m_140585840 {
// Reasoned: whether the value (0x30, only for kind 3 at 0x20) is the unset marker 0x7fffffff.
struct FUN_140585840_Object
{
    bool BGSRefAlias_QRunOnAllEventRefs() const;
    int32_t GetValue() const { return kind == 3 ? value : -1; }

    uint8_t  unk00[0x20];
    uint16_t kind;  // 0x20
    uint8_t  unk22[0xe];
    int32_t  value; // 0x30
};

bool FUN_140585840_Object::BGSRefAlias_QRunOnAllEventRefs() const
{
    return GetValue() == 0x7fffffff;
}
}   // namespace f4m_140585840

// @f4 0x140585930
// BGSRefAlias::QUniqueActor   bgsrefalias.h:220
namespace f4m_140585940 {
struct Obj {
    char m_pad_0x0[0x20];
    unsigned short m_type;
    char m_pad_0x22[0x6];
    void* m_value;
};

void* BGSRefAlias_QUniqueActor(Obj* self) { return self->m_type == 6 ? self->m_value : 0; }
}   // namespace f4m_140585940

// @f4 0x1429d4690
// `dynamic initializer for 'BGSRefAlias::AllContainersMap''   bgsrefalias.cpp:58
namespace f4m_1429d46a0 {
extern uint8_t destroy_AllContainersMap;
void* atexit_f(void*);

void* init_AllContainersMap(void) {
    return atexit_f(&destroy_AllContainersMap);
}
}   // namespace f4m_1429d46a0

// @f4 0x1429d46a0
// `dynamic initializer for 'BGSRefAlias::AllDisplayNamesMap''   bgsrefalias.cpp:63
namespace f4m_1429d46b0 {
extern uint8_t destroy_AllDisplayNamesMap;
void* atexit_f(void*);

void* init_AllDisplayNamesMap(void) {
    return atexit_f(&destroy_AllDisplayNamesMap);
}
}   // namespace f4m_1429d46b0

// @f4 0x1429d46b0
// `dynamic initializer for 'BGSRefAlias::AllFactionArraysMap''   bgsrefalias.cpp:60
namespace f4m_1429d46c0 {
extern uint8_t destroy_AllFactionArraysMap;
void* atexit_f(void*);

void* init_AllFactionArraysMap(void) {
    return atexit_f(&destroy_AllFactionArraysMap);
}
}   // namespace f4m_1429d46c0

// @f4 0x1429d46c0
// `dynamic initializer for 'BGSBaseAlias::AllForceIntoMap''   bgsrefalias.cpp:69
namespace f4m_1429d46d0 {
extern uint8_t destroy_AllForceIntoMap;
void* atexit_f(void*);

void* init_AllForceIntoMap(void) {
    return atexit_f(&destroy_AllForceIntoMap);
}
}   // namespace f4m_1429d46d0

// @f4 0x1429d46d0
// `dynamic initializer for 'BGSRefAlias::AllKeywordDataMap''   bgsrefalias.cpp:62
namespace f4m_1429d46e0 {
extern uint8_t destroy_AllKeywordDataMap;
void* atexit_f(void*);

void* init_AllKeywordDataMap(void) {
    return atexit_f(&destroy_AllKeywordDataMap);
}
}   // namespace f4m_1429d46e0

// @f4 0x1429d46e0
// `dynamic initializer for 'BGSRefAlias::AllLinkedAliasAMap''   bgsrefalias.cpp:65
namespace f4m_1429d46f0 {
extern uint8_t destroy_AllLinkedAliasAMap;
void* atexit_f(void*);

void* init_AllLinkedAliasAMap(void) {
    return atexit_f(&destroy_AllLinkedAliasAMap);
}
}   // namespace f4m_1429d46f0

// @f4 0x1429d46f0
// `dynamic initializer for 'BGSBaseAlias::AllLinkedExternalMap''   bgsrefalias.cpp:66
namespace f4m_1429d4700 {
extern uint8_t destroy_AllLinkedExternalMap;
void* atexit_f(void*);

void* init_AllLinkedExternalMap(void) {
    return atexit_f(&destroy_AllLinkedExternalMap);
}
}   // namespace f4m_1429d4700

// @f4 0x1429d4700
// `dynamic initializer for 'BGSRefAlias::AllOverridePacksMap''   bgsrefalias.cpp:64
namespace f4m_1429d4710 {
extern uint8_t destroy_AllOverridePacksMap;
void* atexit_f(void*);

void* init_AllOverridePacksMap(void) {
    return atexit_f(&destroy_AllOverridePacksMap);
}
}   // namespace f4m_1429d4710

// @f4 0x1429d4710
// `dynamic initializer for 'BGSRefAlias::AllPackageArraysMap''   bgsrefalias.cpp:61
namespace f4m_1429d4720 {
extern uint8_t destroy_AllPackageArraysMap;
void* atexit_f(void*);

void* init_AllPackageArraysMap(void) {
    return atexit_f(&destroy_AllPackageArraysMap);
}
}   // namespace f4m_1429d4720

// @f4 0x1429d4720
// `dynamic initializer for 'BGSRefAlias::AllSpellArraysMap''   bgsrefalias.cpp:59
namespace f4m_1429d4730 {
extern uint8_t destroy_AllSpellArraysMap;
void* atexit_f(void*);

void* init_AllSpellArraysMap(void) {
    return atexit_f(&destroy_AllSpellArraysMap);
}
}   // namespace f4m_1429d4730

// @f4 0x1429d4730
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429d4740 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429d4740

// @f4 0x1429d4760
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429d4770 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429d4770

// @f4 0x1429d4770
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d4780 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429d4780

// @f4 0x1429d4780
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429d4790 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429d4790

// @f4 0x1429d4790
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429d47a0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429d47a0

// @f4 0x1429d47a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429d47b0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429d47b0

// @f4 0x1429d47b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429d47c0 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429d47c0

// @f4 0x1429d47c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429d47d0 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429d47d0

// @f4 0x1429d47d0
// `dynamic initializer for 'BGSRefAlias::Type''   bgsrefalias.cpp:55
namespace f4m_1429d47e0 {
extern unsigned char BGSRefAlias_Type[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void destroy_Type();

void init_Type()
{
    BSFixedString_ctor(BGSRefAlias_Type, "Ref");
    atexit_f(destroy_Type);
}
}   // namespace f4m_1429d47e0

// @f4 0x1429d4800
// `anonymous namespace'::`dynamic initializer for 'AllDeathItemMap''   bgsrefalias.cpp:73
namespace f4m_1429d4810 {
extern uint8_t destroy_AllDeathItemMap;
void* atexit_f(void*);

void* init_AllDeathItemMap(void) {
    return atexit_f(&destroy_AllDeathItemMap);
}
}   // namespace f4m_1429d4810

// @f4 0x1429d4810
// `anonymous namespace'::`dynamic initializer for 'AllForcedVoiceMap''   bgsrefalias.cpp:74
namespace f4m_1429d4820 {
extern uint8_t destroy_AllForcedVoiceMap;
void* atexit_f(void*);

void* init_AllForcedVoiceMap(void) {
    return atexit_f(&destroy_AllForcedVoiceMap);
}
}   // namespace f4m_1429d4820

// @f4 0x1429d4860
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d4870 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d4870

// @f4 0x1429d4870
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d4880 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d4880

// @f4 0x1429d4890
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d48a0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d48a0

// @f4 0x1429d48b0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429d48c0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429d48c0

// @f4 0x1429d48d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d48e0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d48e0

// @f4 0x1429d48f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d4900 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d4900

// @f4 0x1429d4910
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d4920 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459da854;
extern float DAT_1459da858;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459da854 = fBS2HkScaleSC_f;
	DAT_1459da858 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429d4920

// @f4 0x1429d4940
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d4950 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459da844;
extern float DAT_1459da848;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459da844 = fHk2BSScaleSC;
	DAT_1459da848 = fHk2BSScaleSC;
}
}   // namespace f4m_1429d4950

// @f4 0x142b6da50
// `dynamic atexit destructor for 'BGSRefAlias::AllContainersMap''
namespace f4m_142b6da60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714198;
void BSTScatterTableBase_dtor_11(void *object);

void destroy_AllContainersMap_2() { BSTScatterTableBase_dtor_11(&DAT_143714198); }
}   // namespace f4m_142b6da60

// @f4 0x142b6da60
// `dynamic atexit destructor for 'BGSRefAlias::AllDisplayNamesMap''
namespace f4m_142b6da70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714288;
void BSTScatterTableBase_dtor_8(void *object);

void destroy_AllDisplayNamesMap_2() { BSTScatterTableBase_dtor_8(&DAT_143714288); }
}   // namespace f4m_142b6da70

// @f4 0x142b6da70
// `dynamic atexit destructor for 'BGSRefAlias::AllFactionArraysMap''
namespace f4m_142b6da80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437141f8;
void BSTScatterTableBase_dtor_4(void *object);

void destroy_AllFactionArraysMap_2() { BSTScatterTableBase_dtor_4(&DAT_1437141f8); }
}   // namespace f4m_142b6da80

// @f4 0x142b6da80
// `dynamic atexit destructor for 'BGSBaseAlias::AllForceIntoMap''
namespace f4m_142b6da90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714138;
void BSTScatterTableBase_dtor(void *object);

void destroy_AllForceIntoMap_2() { BSTScatterTableBase_dtor(&DAT_143714138); }
}   // namespace f4m_142b6da90

// @f4 0x142b6da90
// `dynamic atexit destructor for 'BGSRefAlias::AllKeywordDataMap''
namespace f4m_142b6daa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714258;
void BSTScatterTableBase_dtor_7(void *object);

void destroy_AllKeywordDataMap_2() { BSTScatterTableBase_dtor_7(&DAT_143714258); }
}   // namespace f4m_142b6daa0

// @f4 0x142b6daa0
// `dynamic atexit destructor for 'BGSRefAlias::AllLinkedAliasAMap''
namespace f4m_142b6dab0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437142e8;
void BSTScatterTableBase_dtor_6(void *object);

void destroy_AllLinkedAliasAMap_2() { BSTScatterTableBase_dtor_6(&DAT_1437142e8); }
}   // namespace f4m_142b6dab0

// @f4 0x142b6dab0
// `dynamic atexit destructor for 'BGSBaseAlias::AllLinkedExternalMap''
namespace f4m_142b6dac0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714168;
void BSTScatterTableBase_dtor_2(void *object);

void destroy_AllLinkedExternalMap_2() { BSTScatterTableBase_dtor_2(&DAT_143714168); }
}   // namespace f4m_142b6dac0

// @f4 0x142b6dac0
// `dynamic atexit destructor for 'BGSRefAlias::AllOverridePacksMap''
namespace f4m_142b6dad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437142b8;
void BSTScatterTableBase_dtor_9(void *object);

void destroy_AllOverridePacksMap_2() { BSTScatterTableBase_dtor_9(&DAT_1437142b8); }
}   // namespace f4m_142b6dad0

// @f4 0x142b6dad0
// `dynamic atexit destructor for 'BGSRefAlias::AllPackageArraysMap''
namespace f4m_142b6dae0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714228;
void BSTScatterTableBase_dtor_5(void *object);

void destroy_AllPackageArraysMap_2() { BSTScatterTableBase_dtor_5(&DAT_143714228); }
}   // namespace f4m_142b6dae0

// @f4 0x142b6dae0
// `dynamic atexit destructor for 'BGSRefAlias::AllSpellArraysMap''
namespace f4m_142b6daf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437141c8;
void BSTScatterTableBase_dtor_3(void *object);

void destroy_AllSpellArraysMap_2() { BSTScatterTableBase_dtor_3(&DAT_1437141c8); }
}   // namespace f4m_142b6daf0

// @f4 0x142b6daf0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6db00 {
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
}   // namespace f4m_142b6db00

// @f4 0x142b6db50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b6db60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b6db60

// @f4 0x142b6db60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b6db70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b6db70

// @f4 0x142b6db70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b6db80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b6db80

// @f4 0x142b6db80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b6db90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b6db90

// @f4 0x142b6db90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b6dba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142b6dba0

// @f4 0x142b6dba0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b6dbb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142b6dbb0

// @f4 0x142b6dbb0
// `dynamic atexit destructor for 'BGSRefAlias::Type''
namespace f4m_142b6dbc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSRefAlias_Type;
void BSFixedString_dtor(void *object);

void destroy_Type() { BSFixedString_dtor(&BGSRefAlias_Type); }
}   // namespace f4m_142b6dbc0

// @f4 0x142b6dbc0
// `anonymous namespace'::`dynamic atexit destructor for 'AllDeathItemMap''
namespace f4m_142b6dbd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714350;
void BSTScatterTableBase_dtor_12(void *object);

void destroy_AllDeathItemMap_2() { BSTScatterTableBase_dtor_12(&DAT_143714350); }
}   // namespace f4m_142b6dbd0

// @f4 0x142b6dbd0
// `anonymous namespace'::`dynamic atexit destructor for 'AllForcedVoiceMap''
namespace f4m_142b6dbe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714380;
void BSTScatterTableBase_dtor_10(void *object);

void destroy_AllForcedVoiceMap_2() { BSTScatterTableBase_dtor_10(&DAT_143714380); }
}   // namespace f4m_142b6dbe0
