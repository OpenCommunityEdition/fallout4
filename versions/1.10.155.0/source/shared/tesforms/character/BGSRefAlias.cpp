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

// @f4 0x140579e70
// <lambda_3606ad33827c08d498874fab3083c44e>::operator()   bgsbasealias.h:166
namespace f4m_140579e80 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_3606ad33_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_140579e80

// @f4 0x140579ea0
// <lambda_3606ad33827c08d498874fab3083c44e>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140579eb0 {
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
int lambda_3606ad33(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140579eb0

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

// @f4 0x14057ec40
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<SpellItem *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTS   bstscattertable.h:606
namespace f4m_14057ec50 {
struct Entry
{
    const void* key;
    void* value;
    Entry* next;
};

struct LookupTable
{
    uint32_t hashSeed;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;

    bool BSTScatterTableKernel_ConditionalRemoveAt(Entry* entries, uint32_t hash, const void* const& key);
};

bool LookupTable::BSTScatterTableKernel_ConditionalRemoveAt(Entry* entries, uint32_t hash, const void* const& key)
{
    bool removed = false;
    if (entries)
    {
        const size_t bucket = size_t(capacity - 1) & size_t(hash);
        Entry* entry = entries + bucket;
        if (entry->next)
        {
            const void* searchKey = key;
            Entry* previous = 0;
            do
            {
                if (entry->key == searchKey)
                {
                    Entry* next = entry->next;
                    removed = true;
                    if (next == chainEnd)
                    {
                        if (previous)
                        {
                            previous->next = chainEnd;
                        }
                        entry->next = 0;
                    }
                    else
                    {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                        next->next = 0;
                    }
                    ++freeCount;
                }
                else
                {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != chainEnd);
        }
    }
    return removed;
}
}   // namespace f4m_14057ec50

// @f4 0x14057ed10
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESFaction *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BST   bstscattertable.h:606
namespace f4m_14057ed20 {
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
bool ScatterTable64_Remove_14057ed20(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_14057ed20

// @f4 0x14057ede0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESPackage *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BST   bstscattertable.h:606
namespace f4m_14057edf0 {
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
bool ScatterTable64_Remove_14057edf0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_14057edf0

// @f4 0x14057eeb0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<B   bstscattertable.h:606
namespace f4m_14057eec0 {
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
bool ScatterTable64_Remove_14057eec0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_14057eec0

// @f4 0x14057ef80
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:606
namespace f4m_14057ef90 {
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
bool ScatterTable64_Remove_14057ef90(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_14057ef90

// @f4 0x14057f050
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSMessage *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:606
namespace f4m_14057f060 {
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
bool ScatterTable64_Remove_14057f060(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_14057f060

// @f4 0x14057f120
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSOverridePackCollection *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAll   bstscattertable.h:606
namespace f4m_14057f130 {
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
bool ScatterTable64_Remove_14057f130(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_14057f130

// @f4 0x14057f1f0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSVoiceType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:606
namespace f4m_14057f200 {
// A hash table entry: key, value and the next entry of its chain (null while the slot is free).
struct ScatterEntry
{
    uint64_t key;
    void* value;
    ScatterEntry* next;
};

// Table bookkeeping: capacity is a power of two; the sentinel ends every chain.
struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterEntry* sentinel;
    bool BSTScatterTableKernel_ConditionalRemoveAt_2(ScatterEntry* entries, uint32_t hash, const uint64_t& key);
};

// Removes the entry for key from the chain that starts at its hash slot; returns whether one was removed.
bool ScatterTable::BSTScatterTableKernel_ConditionalRemoveAt_2(ScatterEntry* entries, uint32_t hash, const uint64_t& key)
{
    bool removed = false;
    if (entries)
    {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (entry->next)
        {
            ScatterEntry* prev = 0;
            do
            {
                if (entry->key == key)
                {
                    ScatterEntry* next = entry->next;
                    removed = true;
                    if (next == sentinel)
                    {
                        if (prev)
                            prev->next = sentinel;
                        entry->next = 0;
                    }
                    else
                    {
                        // The next entry of the chain moves into this slot and its own slot becomes free.
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++free;
                }
                else
                {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14057f200

// @f4 0x14057f2c0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:606
namespace f4m_14057f2d0 {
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
bool ScatterTable64_Remove_14057f2d0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_14057f2d0

// @f4 0x14057f390
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,TESLevItem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:606
namespace f4m_14057f3a0 {
struct PointerEntry
{
    const void* key;
    void* value;
    PointerEntry* next;
};

struct PointerTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    PointerEntry* chainEnd;

    bool BSTScatterTableKernel_ConditionalRemoveAt_3(PointerEntry* entries, uint32_t hash, const void* const& key);
};

bool PointerTable::BSTScatterTableKernel_ConditionalRemoveAt_3(PointerEntry* entries, uint32_t hash,
    const void* const& key)
{
    bool removed = false;
    if (entries)
    {
        PointerEntry* entry = &entries[(capacity - 1) & hash];
        if (entry->next)
        {
            PointerEntry* previous = 0;
            do
            {
                if (entry->key == key)
                {
                    PointerEntry* next = entry->next;
                    removed = true;
                    if (next == chainEnd)
                    {
                        if (previous)
                        {
                            previous->next = chainEnd;
                        }
                        entry->next = 0;
                    }
                    else
                    {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(PointerEntry), next, sizeof(PointerEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                }
                else
                {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != chainEnd);
        }
    }
    return removed;
}
}   // namespace f4m_14057f3a0

// @f4 0x14057f460
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<SpellItem *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTS   bstscattertable.h:342
namespace f4m_14057f470 {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool BSTScatterTableKernel_GetAt(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_14057f470

// @f4 0x14057f4d0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESFaction *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BST   bstscattertable.h:342
namespace f4m_14057f4e0 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt_2(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_14057f4e0

// @f4 0x14057f540
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<B   bstscattertable.h:342
namespace f4m_14057f550 {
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

    bool BSTScatterTableKernel_GetAt_3(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_3(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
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
}   // namespace f4m_14057f550

// @f4 0x14057f5b0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSVoiceType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:342
namespace f4m_14057f5c0 {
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

    bool BSTScatterTableKernel_GetAt_4(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_4(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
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
}   // namespace f4m_14057f5c0

// @f4 0x14057f620
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:342
namespace f4m_14057f630 {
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

    bool BSTScatterTableKernel_GetAt_5(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_5(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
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
}   // namespace f4m_14057f630

// @f4 0x14057f690
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,TESLevItem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:342
namespace f4m_14057f6a0 {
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

    bool BSTScatterTableKernel_GetAt_6(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_6(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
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
}   // namespace f4m_14057f6a0

// @f4 0x14057f710
// TESForm::InitItemTT<BGSVoiceType,TESForm::DefaultFormIDResolver<BGSVoiceType> >   tesform.h:1165
namespace f4m_14057f720 {

class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
};

class BGSVoiceType : public TESForm
{
public:
    virtual ~BGSVoiceType();
};

TESForm* TESForm_GetFormByNumericID(unsigned int aFormID);

bool TESForm_InitItemTT(BGSVoiceType** apSlot, unsigned int& aFormID, TESForm* apOwner)
{
    aFormID = *reinterpret_cast<unsigned int*>(apSlot);
    if (aFormID && apOwner) {
        TESForm::AddCompileIndex(aFormID, apOwner->GetFile(-1));
        TESForm* pForm = TESForm_GetFormByNumericID(aFormID);
        *apSlot = dynamic_cast<BGSVoiceType*>(pForm);
        return *apSlot ? true : false;
    }
    return true;
}
}   // namespace f4m_14057f720

// @f4 0x14057f790
// BSTScatterTableBase<BSTScatterTableTraits<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:962
namespace f4m_14057f7a0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// One 24-byte slot of the table: key, value, then the chain link (null while free).
struct MapEntry
{
    uint64_t key;
    uint64_t value;  // 0x08
    MapEntry* next;  // 0x10
};

// Scatter table on the game heap (BSTHashMap layout).
struct HeapHashMap
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint32_t freeCount;  // 0x08
    uint32_t freeIndex;  // 0x0c
    void* sentinel;      // 0x10
    uint64_t allocator;  // 0x18
    MapEntry* entries;   // 0x20

    void BSTScatterTableBase_KillTable_2(void (*destroy)(uint64_t* key, uint64_t* value), bool releaseStorage);
};


// Destroys every used slot with the given routine and empties the table, freeing the slot storage when asked to.
void HeapHashMap::BSTScatterTableBase_KillTable_2(void (*destroy)(uint64_t* key, uint64_t* value), bool releaseStorage)
{
    if (entries)
    {
        MapEntry* entry = entries;
        uint32_t remaining = capacity;
        while (remaining--)
        {
            if (entry->next)
            {
                destroy(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (releaseStorage)
        {
            GameHeapFree(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeIndex = capacity;
}
}   // namespace f4m_14057f7a0

// @f4 0x14057f850
// BSTScatterTableBase<BSTScatterTableTraits<BGSBaseAlias const *,BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>,B   bstscattertable.h:962
namespace f4m_14057f860 {
extern unsigned int DAT_1438cce00;
extern unsigned char DAT_1438cc980;
extern void MemoryManager_UpdateInitState(void*, unsigned int*);
extern void MemoryManager_Deallocate(void*, void*, bool);
struct HashCleanupSlot
{
    void* key;
    void* value;
    HashCleanupSlot* next;
};
typedef void (*DestroyHashEntry)(HashCleanupSlot*, void**);
// src: reasoned name; destroys occupied hash slots and optionally frees storage.
void ClearHashSlotStorage(void* table, DestroyHashEntry destroy, bool releaseStorage)
{
    char* state = static_cast<char*>(table);
    HashCleanupSlot* slot = *reinterpret_cast<HashCleanupSlot**>(state + 0x20);
    if (slot) {
        unsigned int remaining = *reinterpret_cast<unsigned int*>(state + 4);
        while (remaining) {
            --remaining;
            if (slot->next) {
                destroy(slot, &slot->value);
                slot->next = 0;
            }
            ++slot;
        }
        if (releaseStorage) {
            void* allocation = *reinterpret_cast<void**>(state + 0x20);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, allocation, false);
            *reinterpret_cast<unsigned int*>(state + 4) = 0;
            *reinterpret_cast<void**>(state + 0x20) = 0;
        }
    } else {
        *reinterpret_cast<unsigned int*>(state + 4) = 0;
    }
    unsigned int capacity = *reinterpret_cast<unsigned int*>(state + 4);
    *reinterpret_cast<unsigned int*>(state + 8) = capacity;
    *reinterpret_cast<unsigned int*>(state + 0xc) = capacity;
}
}   // namespace f4m_14057f860

// @f4 0x14057f910
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<SpellItem *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTSca   bstscattertable.h:962
namespace f4m_14057f920 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_3(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_14057f920

// @f4 0x14057f9d0
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESFaction *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTSc   bstscattertable.h:962
namespace f4m_14057f9e0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_4(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_14057f9e0

// @f4 0x14057fa90
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESPackage *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTSc   bstscattertable.h:962
namespace f4m_14057faa0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_5(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_14057faa0

// @f4 0x14057fb50
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGS   bstscattertable.h:962
namespace f4m_14057fb60 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_6(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_14057fb60

// @f4 0x14057fc10
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:962
namespace f4m_14057fc20 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_7(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_14057fc20

// @f4 0x14057fcd0
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSMessage *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:962
namespace f4m_14057fce0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_8(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_14057fce0

// @f4 0x14057fd90
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSOverridePackCollection *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAlloc   bstscattertable.h:962
namespace f4m_14057fda0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_9(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_14057fda0

// @f4 0x14057fe50
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSVoiceType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:962
namespace f4m_14057fe60 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_10(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_14057fe60

// @f4 0x14057ff10
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:962
namespace f4m_14057ff20 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_11(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_14057ff20

// @f4 0x14057ffd0
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,TESLevItem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:962
namespace f4m_14057ffe0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_12(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_14057ffe0

// @f4 0x140580090
// BSTScatterTableBase<BSTScatterTableTraits<BGSBaseAlias const *,BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>,B   bstscattertable.h:962
namespace f4m_1405800a0 {

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ArrayHolder {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TableEntry {
    uint64_t field_00;
    ArrayHolder* holder;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    TableEntry* entries;
};

// Releases the arrays owned by the table's entries and optionally the entry storage.
void BSTScatterTableBase_KillTable(Table* table, int unused, bool freeEntries) {
    TableEntry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            TableEntry* entry = entries;
            do {
                --remaining;
                if (entry->field_10) {
                    ArrayHolder* holder = entry->holder;
                    if (holder) {
                        if (holder->allocator.data) {
                            holder->allocator.Deallocate();
                            holder->base.size = 0;
                        }
                        BSTArrayBase_dtor(&holder->base);
                        BSTArrayHeapAllocator_dtor(&holder->allocator);
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        MemoryManager_Deallocate(&DAT_1438cc980, holder, false);
                    }
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeEntries) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1405800a0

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

// @f4 0x140581720
// BSTArray<SpellItem *,BSTArrayHeapAllocator>::BSTArray<SpellItem *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140581730 {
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
}   // namespace f4m_140581730

// @f4 0x140581740
// BSTArray<TESFaction *,BSTArrayHeapAllocator>::BSTArray<TESFaction *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140581750 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140581750

// @f4 0x140581760
// BSTArray<TESPackage *,BSTArrayHeapAllocator>::BSTArray<TESPackage *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140581770 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140581770

// @f4 0x140582400
// BSTArray<SpellItem *,BSTArrayHeapAllocator>::~BSTArray<SpellItem *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140582410 {
struct SpellItem;  // SpellItem
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<SpellItem*, BSTArrayHeapAllocator>
struct SpellItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void SpellItemPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140582410

// @f4 0x140582440
// BSTArray<TESFaction *,BSTArrayHeapAllocator>::~BSTArray<TESFaction *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140582450 {
struct TESFaction;  // TESFaction
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESFaction*, BSTArrayHeapAllocator>
struct TESFactionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESFactionPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140582450

// @f4 0x140582480
// BSTArray<TESPackage *,BSTArrayHeapAllocator>::~BSTArray<TESPackage *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140582490 {
struct TESPackage;  // TESPackage
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESPackage*, BSTArrayHeapAllocator>
struct TESPackagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESPackagePtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140582490

// @f4 0x1405827c0
// BSTScatterTableBase<BSTScatterTableTraits<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1024
namespace f4m_1405827d0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_9(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_9(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1405827d0

// @f4 0x140582880
// BSTScatterTableBase<BSTScatterTableTraits<BGSBaseAlias const *,BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>,B   bstscattertable.h:1024
namespace f4m_140582890 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_12(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_2(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_12(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140582890

// @f4 0x140582940
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<SpellItem *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTSca   bstscattertable.h:1024
namespace f4m_140582950 {

struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_3(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}

}   // namespace f4m_140582950

// @f4 0x140582a00
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESFaction *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTSc   bstscattertable.h:1024
namespace f4m_140582a10 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_3(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_4(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_3(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140582a10

// @f4 0x140582ac0
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESPackage *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTSc   bstscattertable.h:1024
namespace f4m_140582ad0 {
struct ResourceKey;
struct ResourceValue;
struct ResourceEntry
{
    ResourceKey* key;
    ResourceValue* value;
    void* occupancy;

    void Clear()
    {
        if (occupancy)
        {
            BSTScatterTableKernel_NoOpFunctor_4(key, value);
            occupancy = 0;
        }
    }

    static void BSTScatterTableKernel_NoOpFunctor_4(ResourceKey*& key, ResourceValue*& value);
};

struct ResourceTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t available;
    uint32_t nextFree;
    void* sentinel;
    void* allocator;
    ResourceEntry* entries;

    void ResetCounters()
    {
        capacity = 0;
        available = 0;
        nextFree = 0;
    }
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSTScatterTableBase_dtor_5(ResourceTable* table)
{
    ResourceEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        if (remaining)
        {
            do
            {
                --remaining;
                entry->Clear();
                ++entry;
            }
            while (remaining);
        }

        ResourceEntry* storage = table->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
        table->capacity = 0;
        table->available = 0;
        table->entries = 0;
        table->nextFree = 0;
    }
    else
    {
        table->ResetCounters();
    }
}
}   // namespace f4m_140582ad0

// @f4 0x140582b80
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGS   bstscattertable.h:1024
namespace f4m_140582b90 {

struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_8(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_6(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_8(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}

}   // namespace f4m_140582b90

// @f4 0x140582c40
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1024
namespace f4m_140582c50 {

struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_5(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_7(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_5(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}

}   // namespace f4m_140582c50

// @f4 0x140582d00
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSMessage *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1024
namespace f4m_140582d10 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initializationState);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct RegistryEntry
{
    const void* key;
    void* value;
    RegistryEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor_6(const void** key, void** value);

inline void ReleaseEntries(RegistryEntry* entries)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, entries, false);
}

struct PointerRegistry
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    RegistryEntry* chainEnd;
    void* allocator;
    RegistryEntry* entries;

    void BSTScatterTableBase_dtor_8();
};

void PointerRegistry::BSTScatterTableBase_dtor_8()
{
    RegistryEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining--)
        {
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_6(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        ReleaseEntries(entries);
        capacity = freeCount = 0;
        entries = 0;
        freeHint = 0;
    }
    else
    {
        capacity = freeCount = 0;
        freeHint = 0;
    }
}
}   // namespace f4m_140582d10

// @f4 0x140582dc0
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSOverridePackCollection *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAlloc   bstscattertable.h:1024
namespace f4m_140582dd0 {

struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_7(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_9(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_7(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}

}   // namespace f4m_140582dd0

// @f4 0x140582e80
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSVoiceType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1024
namespace f4m_140582e90 {

struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_11(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_10(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_11(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}

}   // namespace f4m_140582e90

// @f4 0x140582f40
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1024
namespace f4m_140582f50 {

struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_11(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}

}   // namespace f4m_140582f50

// @f4 0x140583000
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,TESLevItem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1024
namespace f4m_140583010 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_10(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_12(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_10(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140583010

// @f4 0x1405833b0
// TESForm::DefaultFormIDResolver<BGSVoiceType>::operator()   tesform.h:1147
namespace f4m_1405833c0 {
// src: RTTI
class BGSVoiceType : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSVoiceType.
BGSVoiceType* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSVoiceType*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_1405833c0

// @f4 0x1405833e0
// BSContainer::HashMapDeleter<BGSBaseAlias const *,BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator> *>::operator()   bsthashmaputils.h:36
namespace f4m_1405833f0 {
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Alloc_1403774c0 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
    uint32_t unk14;
};

extern "C" int BSContainer_HashMapDeleter_op_call(Alloc_1403774c0* self, void* unused, Alloc_1403774c0* obj)
{
    if (obj != nullptr) {
        if (obj->data != nullptr) {
            BSTArrayHeapAllocator_Deallocate(reinterpret_cast<BSTArrayHeapAllocator*>(obj));
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x10) = 0;
        }
        BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(obj) + 0x10);
        BSTArrayHeapAllocator_dtor(obj);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, obj, false);
    }
    return 1;
}
}   // namespace f4m_1405833f0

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

// @f4 0x140583670
// BSTScatterTableEntry<BGSRefAlias const *,BSTArray<SpellItem *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140583680 {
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
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140583680

// @f4 0x1405836c0
// BSTScatterTableEntry<BGSRefAlias const *,BSTArray<TESFaction *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1405836d0 {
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

void* BSTScatterTableEntry_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1405836d0

// @f4 0x140583710
// BSTScatterTableEntry<BGSRefAlias const *,BSTArray<TESPackage *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140583720 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor_3(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140583720

// @f4 0x140583760
// BSTScatterTableEntry<BGSRefAlias const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140583770 {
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

void* BSTScatterTableEntry_scalar_deleting_destructor_4(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140583770

// @f4 0x1405837b0
// BSTScatterTableEntry<BGSRefAlias const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1405837c0 {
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

void* BSTScatterTableEntry_scalar_deleting_destructor_5(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1405837c0

// @f4 0x140583800
// BSTScatterTableEntry<BGSRefAlias const *,BGSMessage *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140583810 {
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

void* BSTScatterTableEntry_scalar_deleting_destructor_6(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140583810

// @f4 0x140583850
// BSTScatterTableEntry<BGSRefAlias const *,BGSOverridePackCollection *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140583860 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object140583860 {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object140583860* BSTScatterTableEntry_scalar_deleting_destructor_7(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object140583860* Object140583860::BSTScatterTableEntry_scalar_deleting_destructor_7(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140583860

// @f4 0x1405838a0
// BSTScatterTableEntry<BGSRefAlias const *,BGSVoiceType *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1405838b0 {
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

void* BSTScatterTableEntry_scalar_deleting_destructor_8(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1405838b0

// @f4 0x1405838f0
// BSTScatterTableEntry<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140583900 {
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

void* BSTScatterTableEntry_scalar_deleting_destructor_9(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140583900

// @f4 0x140583940
// BSTScatterTableEntry<BGSRefAlias const *,TESLevItem *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140583950 {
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

void* BSTScatterTableEntry_scalar_deleting_destructor_10(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140583950

// @f4 0x140583990
// BGSRefAlias::`scalar deleting destructor'
namespace f4m_1405839a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSRefAlias_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSRefAlias_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSRefAlias_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405839a0

// @f4 0x1405839f0
// BSTArray<SpellItem *,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140583a00 {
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
}   // namespace f4m_140583a00

// @f4 0x140583a50
// BSTArray<TESFaction *,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140583a60 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray_140583a60
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Add_4(KeywordPointerArray_140583a60* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_140583a60

// @f4 0x140583ab0
// BSTArray<TESPackage *,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140583ac0 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray_140583ac0
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Add_5(KeywordPointerArray_140583ac0* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_140583ac0

// @f4 0x140583b10
// BSTArray<SpellItem *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140583b20 {
struct SpellItem;  // SpellItem

// BSTArray<SpellItem*, BSTArrayHeapAllocator>
struct SpellItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t SpellItemPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(SpellItem*));
}
}   // namespace f4m_140583b20

// @f4 0x140583b50
// BSTArray<TESFaction *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140583b60 {
struct TESFaction;  // TESFaction

// BSTArray<TESFaction*, BSTArrayHeapAllocator>
struct TESFactionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESFactionPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESFaction*));
}
}   // namespace f4m_140583b60

// @f4 0x140583b90
// BSTArray<TESPackage *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140583ba0 {
struct TESPackage;  // TESPackage

// BSTArray<TESPackage*, BSTArrayHeapAllocator>
struct TESPackagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESPackagePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESPackage*));
}
}   // namespace f4m_140583ba0

// @f4 0x140583bd0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *,BSTArray<SpellItem *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140583be0 {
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
}   // namespace f4m_140583be0

// @f4 0x140583c20
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *,BSTArray<TESFaction *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140583c30 {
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
}   // namespace f4m_140583c30

// @f4 0x140583c70
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *,BSTArray<TESPackage *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140583c80 {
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

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140583c80

// @f4 0x140583cc0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140583cd0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_4(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140583cd0

// @f4 0x140583d10
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140583d20 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_5(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140583d20

// @f4 0x140583d60
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *,BGSMessage *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140583d70 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_6(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140583d70

// @f4 0x140583db0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *,BGSOverridePackCollection *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140583dc0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_7(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140583dc0

// @f4 0x140583e00
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *,BGSVoiceType *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140583e10 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_8(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140583e10

// @f4 0x140583e50
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140583e60 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_9(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140583e60

// @f4 0x140583ea0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *,TESLevItem *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140583eb0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_10(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140583eb0

// @f4 0x140583ef0
// BSTArray<SpellItem *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140583f00 {
struct SpellItem;  // SpellItem

// BSTArray<SpellItem*, BSTArrayHeapAllocator>
struct SpellItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void SpellItemPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140583f00

// @f4 0x140583f20
// BSTArray<TESFaction *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140583f30 {
struct TESFaction;  // TESFaction

// BSTArray<TESFaction*, BSTArrayHeapAllocator>
struct TESFactionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESFactionPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140583f30

// @f4 0x140583f50
// BSTArray<TESPackage *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140583f60 {
struct TESPackage;  // TESPackage

// BSTArray<TESPackage*, BSTArrayHeapAllocator>
struct TESPackagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESPackagePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140583f60

// @f4 0x1405842d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSBaseAlias const *,BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1405842e0 {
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
}   // namespace f4m_1405842e0

// @f4 0x140584310
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *,BSTArray<SpellItem *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140584320 {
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
}   // namespace f4m_140584320

// @f4 0x140584350
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *,BSTArray<TESFaction *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140584360 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140584360

// @f4 0x140584390
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *,BSTArray<TESPackage *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1405843a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1405843a0

// @f4 0x1405843d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1405843e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_5(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1405843e0

// @f4 0x140584410
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140584420 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_6(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140584420

// @f4 0x140584450
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *,BGSMessage *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140584460 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_7(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140584460

// @f4 0x140584490
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *,BGSOverridePackCollection *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1405844a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_8(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1405844a0

// @f4 0x1405844d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *,BGSVoiceType *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1405844e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_9(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1405844e0

// @f4 0x140584510
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140584520 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_10(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140584520

// @f4 0x140584550
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const *,TESLevItem *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140584560 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_11(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140584560

// @f4 0x1405848c0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<SpellItem *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTS   bstscattertable.h:301
namespace f4m_1405848d0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_7(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1405848d0

// @f4 0x140584920
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESFaction *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BST   bstscattertable.h:301
namespace f4m_140584930 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_8(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140584930

// @f4 0x140584980
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<B   bstscattertable.h:301
namespace f4m_140584990 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_9(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140584990

// @f4 0x1405849e0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSVoiceType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:301
namespace f4m_1405849f0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_10(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1405849f0

// @f4 0x140584a40
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:301
namespace f4m_140584a50 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_11(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140584a50

// @f4 0x140584aa0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,TESLevItem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:301
namespace f4m_140584ab0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_12(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140584ab0

// @f4 0x140584d40
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<SpellItem *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTS   bstscattertable.h:236
namespace f4m_140584d50 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140584d50

// @f4 0x140584da0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESFaction *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BST   bstscattertable.h:236
namespace f4m_140584db0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_2(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140584db0

// @f4 0x140584e00
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESPackage *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BST   bstscattertable.h:236
namespace f4m_140584e10 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_3(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140584e10

// @f4 0x140584e60
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<B   bstscattertable.h:236
namespace f4m_140584e70 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_4(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140584e70

// @f4 0x140584ec0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:236
namespace f4m_140584ed0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_5(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140584ed0

// @f4 0x140584f20
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSMessage *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:236
namespace f4m_140584f30 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_6(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140584f30

// @f4 0x140584f80
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSOverridePackCollection *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAll   bstscattertable.h:236
namespace f4m_140584f90 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_7(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140584f90

// @f4 0x140584fe0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSVoiceType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:236
namespace f4m_140584ff0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_8(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140584ff0

// @f4 0x140585040
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:236
namespace f4m_140585050 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_9(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140585050

// @f4 0x1405850a0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,TESLevItem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:236
namespace f4m_1405850b0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_10(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1405850b0

// @f4 0x1405854c0
// BSTArray<SpellItem *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1405854d0 {
struct SpellItem;  // SpellItem

// BSTArray<SpellItem*, BSTArrayHeapAllocator>
struct SpellItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void SpellItemPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(SpellItem*));
}
}   // namespace f4m_1405854d0

// @f4 0x1405854f0
// BSTArray<TESFaction *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140585500 {
struct TESFaction;  // TESFaction

// BSTArray<TESFaction*, BSTArrayHeapAllocator>
struct TESFactionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESFactionPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESFaction*));
}
}   // namespace f4m_140585500

// @f4 0x140585520
// BSTArray<TESPackage *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140585530 {
struct TESPackage;  // TESPackage

// BSTArray<TESPackage*, BSTArrayHeapAllocator>
struct TESPackagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESPackagePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESPackage*));
}
}   // namespace f4m_140585530

// @f4 0x140585550
// BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:148
namespace f4m_140585560 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_9()
{
}
}   // namespace f4m_140585560

// @f4 0x140585560
// BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *,BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>   bstscattertable.h:148
namespace f4m_140585570 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_12()
{
}
}   // namespace f4m_140585570

// @f4 0x140585570
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<SpellItem *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTS   bstscattertable.h:148
namespace f4m_140585580 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_140585580

// @f4 0x140585580
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESFaction *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BST   bstscattertable.h:148
namespace f4m_140585590 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_140585590

// @f4 0x140585590
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESPackage *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BST   bstscattertable.h:148
namespace f4m_1405855a0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_1405855a0

// @f4 0x1405855a0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<B   bstscattertable.h:148
namespace f4m_1405855b0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_8()
{
}
}   // namespace f4m_1405855b0

// @f4 0x1405855b0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:148
namespace f4m_1405855c0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_5()
{
}
}   // namespace f4m_1405855c0

// @f4 0x1405855c0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSMessage *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:148
namespace f4m_1405855d0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_6()
{
}
}   // namespace f4m_1405855d0

// @f4 0x1405855d0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSOverridePackCollection *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAll   bstscattertable.h:148
namespace f4m_1405855e0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_7()
{
}
}   // namespace f4m_1405855e0

// @f4 0x1405855e0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSVoiceType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:148
namespace f4m_1405855f0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_11()
{
}
}   // namespace f4m_1405855f0

// @f4 0x1405855f0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:148
namespace f4m_140585600 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140585600

// @f4 0x140585600
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,TESLevItem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:148
namespace f4m_140585610 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_10()
{
}
}   // namespace f4m_140585610

// @f4 0x140585610
// BGSRefAlias::QConditionalFillData   bgsrefalias.h:461
namespace f4m_140585620 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals0(uint16_t* fields) {
    if (fields[16] == 0x0) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace f4m_140585620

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

// @f4 0x140585660
// BGSRefAlias::QCreatedFillData   bgsrefalias.h:421
namespace f4m_140585670 {
struct Node_140585670
{
    char pad00[0x20];
    uint16_t type;          // 0x20
    char pad22[6];
    char payload[8];        // 0x28

    void* BGSRefAlias_QCreatedFillData();
};

void* Node_140585670::BGSRefAlias_QCreatedFillData()
{
    if (type == 4)
        return payload;
    return 0;
}
}   // namespace f4m_140585670

// @f4 0x140585670
// BGSRefAlias::QCreatedFillData   bgsrefalias.h:425
namespace f4m_140585680 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals4(uint16_t* fields) {
    if (fields[16] == 0x4) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace f4m_140585680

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

// @f4 0x140585690
// BGSRefAlias::QForcedFillData   bgsrefalias.h:358
namespace f4m_1405856a0 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals1(uint16_t* fields) {
    if (fields[16] == 0x1) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace f4m_1405856a0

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

// @f4 0x1405856c0
// BGSRefAlias::QFromAliasFillData   bgsrefalias.h:372
namespace f4m_1405856d0 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals2(uint16_t* fields) {
    if (fields[16] == 0x2) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace f4m_1405856d0

// @f4 0x1405856d0
// BGSRefAlias::QFromAliasFillData   bgsrefalias.h:376
namespace f4m_1405856e0 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals2_1405856e0(uint16_t* fields) {
    if (fields[16] == 0x2) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace f4m_1405856e0

// @f4 0x1405856e0
// BGSRefAlias::QFromEventFillData   bgsrefalias.h:406
namespace f4m_1405856f0 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals3(uint16_t* fields) {
    if (fields[16] == 0x3) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace f4m_1405856f0

// @f4 0x1405856f0
// BGSRefAlias::QFromEventFillData   bgsrefalias.h:410
namespace f4m_140585700 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals3_140585700(uint16_t* fields) {
    if (fields[16] == 0x3) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace f4m_140585700

// @f4 0x140585700
// BSTScatterTableDefaultKVStorage<BGSRefAlias const *,BSTArray<SpellItem *,BSTArrayHeapAllocator> *>::QKey   bstscattertable.h:1615
namespace f4m_140585710 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey(void* self) { return self; }
}   // namespace f4m_140585710

// @f4 0x140585710
// BSTScatterTableDefaultKVStorage<BGSRefAlias const *,BSTArray<TESFaction *,BSTArrayHeapAllocator> *>::QKey   bstscattertable.h:1615
namespace f4m_140585720 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_2(void* self) { return self; }
}   // namespace f4m_140585720

// @f4 0x140585720
// BSTScatterTableDefaultKVStorage<BGSRefAlias const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *>::QKey   bstscattertable.h:1615
namespace f4m_140585730 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_3(void* self) { return self; }
}   // namespace f4m_140585730

// @f4 0x140585730
// BSTScatterTableDefaultKVStorage<BGSRefAlias const *,BGSVoiceType *>::QKey   bstscattertable.h:1615
namespace f4m_140585740 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_4(void* self) { return self; }
}   // namespace f4m_140585740

// @f4 0x140585740
// BSTScatterTableDefaultKVStorage<BGSRefAlias const *,TESContainer *>::QKey   bstscattertable.h:1615
namespace f4m_140585750 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_5(void* self) { return self; }
}   // namespace f4m_140585750

// @f4 0x140585750
// BSTScatterTableDefaultKVStorage<BGSRefAlias const *,TESLevItem *>::QKey   bstscattertable.h:1615
namespace f4m_140585760 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_6(void* self) { return self; }
}   // namespace f4m_140585760

// @f4 0x140585760
// BSTScatterTableEntry<BGSRefAlias const *,BSTArray<SpellItem *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140585770 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_140585770

// @f4 0x140585770
// BSTScatterTableEntry<BGSRefAlias const *,BSTArray<TESFaction *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140585780 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_2(void* self) { return self; }
}   // namespace f4m_140585780

// @f4 0x140585780
// BSTScatterTableEntry<BGSRefAlias const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140585790 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_3(void* self) { return self; }
}   // namespace f4m_140585790

// @f4 0x140585790
// BSTScatterTableEntry<BGSRefAlias const *,BGSVoiceType *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1405857a0 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_4(void* self) { return self; }
}   // namespace f4m_1405857a0

// @f4 0x1405857a0
// BSTScatterTableEntry<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1405857b0 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_5(void* self) { return self; }
}   // namespace f4m_1405857b0

// @f4 0x1405857b0
// BSTScatterTableEntry<BGSRefAlias const *,TESLevItem *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1405857c0 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_6(void* self) { return self; }
}   // namespace f4m_1405857c0

// @f4 0x1405857c0
// BGSRefAlias::QLinkedAliasArray   bgsrefalias.h:286
namespace f4m_1405857d0 {
// Anonymous-namespace hash map lookup: opens with a bucket scan.
// src: string in the executable (staging neighbours) + verified twin 0x1400dabf0

struct HashEntry_1405857d0
{
    unsigned long long key;
    unsigned long long value;
    HashEntry_1405857d0* next;
};

struct HashMap_1405857d0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    HashEntry_1405857d0* eolPtr;
    unsigned long long unk20;
    HashEntry_1405857d0* entries;

    HashEntry_1405857d0* Find(unsigned long long key)
    {
        if (!entries)
            return 0;
        HashEntry_1405857d0* entry = &entries[(unsigned int)(key >> 3) & (capacity - 1)];
        if (!entry || !entry->next)
            return 0;
        HashEntry_1405857d0* result = 0;
        do
        {
            if (entry->key == key)
            {
                result = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != eolPtr);
        return result;
    }

    bool GetAt(unsigned long long key, unsigned long long& value)
    {
        HashEntry_1405857d0* entry = Find(key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }
};

extern HashMap_1405857d0 BGSRefAlias_AllLinkedAliasAMap;

unsigned long long BGSRefAlias_QLinkedAliasArray(unsigned long long key)
{
    unsigned long long value = 0;
    BGSRefAlias_AllLinkedAliasAMap.GetAt(key, value);
    return value;
}
}   // namespace f4m_1405857d0

// @f4 0x140585820
// BGSRefAlias::QNearAliasFillData   bgsrefalias.h:392
namespace f4m_140585830 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals7(uint16_t* fields) {
    if (fields[16] == 0x7) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace f4m_140585830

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

// @f4 0x140585860
// BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:163
namespace f4m_140585870 {
extern void* DAT_1437143a8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143a8.
void* BSTScatterTableKernel_QTerminatorAddr()
{
    return &DAT_1437143a8;
}
}   // namespace f4m_140585870

// @f4 0x140585870
// BSTScatterTableKernel<BSTScatterTableTraits<BGSBaseAlias const *,BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSBaseAlias const *>   bstscattertable.h:163
namespace f4m_140585880 {
extern void* DAT_1437143ac;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143ac.
void* BSTScatterTableKernel_QTerminatorAddr_2()
{
    return &DAT_1437143ac;
}
}   // namespace f4m_140585880

// @f4 0x140585880
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<SpellItem *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTS   bstscattertable.h:163
namespace f4m_140585890 {
extern void* DAT_1437143b4;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143b4.
void* BSTScatterTableKernel_QTerminatorAddr_3()
{
    return &DAT_1437143b4;
}
}   // namespace f4m_140585890

// @f4 0x140585890
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESFaction *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BST   bstscattertable.h:163
namespace f4m_1405858a0 {
extern void* DAT_1437143b8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143b8.
void* BSTScatterTableKernel_QTerminatorAddr_4()
{
    return &DAT_1437143b8;
}
}   // namespace f4m_1405858a0

// @f4 0x1405858a0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESPackage *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BST   bstscattertable.h:163
namespace f4m_1405858b0 {
extern void* DAT_1437143bc;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143bc.
void* BSTScatterTableKernel_QTerminatorAddr_5()
{
    return &DAT_1437143bc;
}
}   // namespace f4m_1405858b0

// @f4 0x1405858b0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<B   bstscattertable.h:163
namespace f4m_1405858c0 {
extern void* DAT_1437143cc;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143cc.
void* BSTScatterTableKernel_QTerminatorAddr_6()
{
    return &DAT_1437143cc;
}
}   // namespace f4m_1405858c0

// @f4 0x1405858c0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:163
namespace f4m_1405858d0 {
extern void* DAT_1437143c0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143c0.
void* BSTScatterTableKernel_QTerminatorAddr_7()
{
    return &DAT_1437143c0;
}
}   // namespace f4m_1405858d0

// @f4 0x1405858d0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSMessage *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:163
namespace f4m_1405858e0 {
extern void* DAT_1437143c4;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143c4.
void* BSTScatterTableKernel_QTerminatorAddr_8()
{
    return &DAT_1437143c4;
}
}   // namespace f4m_1405858e0

// @f4 0x1405858e0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSOverridePackCollection *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAll   bstscattertable.h:163
namespace f4m_1405858f0 {
extern void* DAT_1437143c8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143c8.
void* BSTScatterTableKernel_QTerminatorAddr_9()
{
    return &DAT_1437143c8;
}
}   // namespace f4m_1405858f0

// @f4 0x1405858f0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSVoiceType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:163
namespace f4m_140585900 {
extern void* DAT_1437143d4;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143d4.
void* BSTScatterTableKernel_QTerminatorAddr_10()
{
    return &DAT_1437143d4;
}
}   // namespace f4m_140585900

// @f4 0x140585900
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:163
namespace f4m_140585910 {
extern void* DAT_1437143b0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143b0.
void* BSTScatterTableKernel_QTerminatorAddr_11()
{
    return &DAT_1437143b0;
}
}   // namespace f4m_140585910

// @f4 0x140585910
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,TESLevItem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:163
namespace f4m_140585920 {
extern void* DAT_1437143d0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143d0.
void* BSTScatterTableKernel_QTerminatorAddr_12()
{
    return &DAT_1437143d0;
}
}   // namespace f4m_140585920

// @f4 0x140585920
// BGSRefAlias::QType   bgsrefalias.h:234
namespace f4m_140585930 {
class BSFixedString;
class BGSRefAlias;
extern const BSFixedString BGSRefAlias_Type;

// src: RTTI identifies BGSRefAlias at BGSRefAlias_QType_f. The public BGSBaseAlias declaration names slot 3.
const BSFixedString& BGSRefAlias_QType(const BGSRefAlias*)
{
    return BGSRefAlias_Type;
}
}   // namespace f4m_140585930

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

// @f4 0x140585940
// BGSRefAlias::QUniqueActorFillData   bgsrefalias.h:448
namespace f4m_140585950 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals6(uint16_t* fields) {
    if (fields[16] == 0x6) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace f4m_140585950

// @f4 0x140585950
// BGSRefAlias::QUniqueActorFillData   bgsrefalias.h:452
namespace f4m_140585960 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals6_140585960(uint16_t* fields) {
    if (fields[16] == 0x6) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace f4m_140585960

// @f4 0x140585960
// BGSBaseAlias::QUsesNames   bgsbasealias.h:92
namespace f4m_140585970 {
struct Object_140585970
{
    uint32_t BGSBaseAlias_QUsesNames() const;

    uint8_t unk00[0x1C];
    uint32_t unkBits : 14; // 0x1C
    uint32_t flag : 1;    // bit 14
};

// Returns flag bit 14.
uint32_t Object_140585970::BGSBaseAlias_QUsesNames() const
{
    return flag;
}
}   // namespace f4m_140585970

// @f4 0x140585970
// BSTScatterTableDefaultKVStorage<BGSRefAlias const *,BSTArray<SpellItem *,BSTArrayHeapAllocator> *>::QValue   bstscattertable.h:1616
namespace f4m_140585980 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140585980

// @f4 0x140585980
// BSTScatterTableDefaultKVStorage<BGSRefAlias const *,BSTArray<TESFaction *,BSTArrayHeapAllocator> *>::QValue   bstscattertable.h:1616
namespace f4m_140585990 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140585990

// @f4 0x140585990
// BSTScatterTableDefaultKVStorage<BGSRefAlias const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *>::QValue   bstscattertable.h:1616
namespace f4m_1405859a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405859a0

// @f4 0x1405859a0
// BSTScatterTableDefaultKVStorage<BGSRefAlias const *,BGSVoiceType *>::QValue   bstscattertable.h:1616
namespace f4m_1405859b0 {
struct EmbeddedState;
struct StateOwner {
    const void* methods;
    unsigned char state;

    EmbeddedState* BSTScatterTableDefaultKVStorage_QValue_4();
};

EmbeddedState* StateOwner::BSTScatterTableDefaultKVStorage_QValue_4()
{
    return reinterpret_cast<EmbeddedState*>(&state);
}
}   // namespace f4m_1405859b0

// @f4 0x1405859b0
// BSTScatterTableDefaultKVStorage<BGSRefAlias const *,TESContainer *>::QValue   bstscattertable.h:1616
namespace f4m_1405859c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405859c0

// @f4 0x1405859c0
// BSTScatterTableDefaultKVStorage<BGSRefAlias const *,TESLevItem *>::QValue   bstscattertable.h:1616
namespace f4m_1405859d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405859d0

// @f4 0x1405859d0
// BSTScatterTableEntry<BGSRefAlias const *,BSTArray<SpellItem *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1405859e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405859e0

// @f4 0x1405859e0
// BSTScatterTableEntry<BGSRefAlias const *,BSTArray<TESFaction *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1405859f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405859f0

// @f4 0x1405859f0
// BSTScatterTableEntry<BGSRefAlias const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140585a00 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140585a00

// @f4 0x140585a00
// BSTScatterTableEntry<BGSRefAlias const *,BGSVoiceType *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140585a10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140585a10

// @f4 0x140585a10
// BSTScatterTableEntry<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140585a20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140585a20

// @f4 0x140585a20
// BSTScatterTableEntry<BGSRefAlias const *,TESLevItem *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140585a30 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140585a30

// @f4 0x140585a30
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<SpellItem *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTSca   bstscattertable.h:916
namespace f4m_140585a40 {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct Entry_FUN_140585a40
{
	uintptr_t key;
	void* value;
	Entry_FUN_140585a40* next;
};

struct Table_FUN_140585a40
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_FUN_140585a40* entries;

	void BSTScatterTableKernel_SetAt_11(Entry_FUN_140585a40* a_entries, uintptr_t a_index, Entry_FUN_140585a40* a_entry);
	void BSTScatterTableBase_Rehash_4();
};

void Table_FUN_140585a40::BSTScatterTableBase_Rehash_4()
{
	uint32_t oldCapacity = capacity;
	Entry_FUN_140585a40* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	Entry_FUN_140585a40* block = (Entry_FUN_140585a40*)MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(Entry_FUN_140585a40), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_FUN_140585a40* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				BSTScatterTableKernel_SetAt_11(entries, entry->key >> 3, entry);
			++entry;
		}
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
	}
}
}   // namespace f4m_140585a40

// @f4 0x140585b40
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESFaction *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTSc   bstscattertable.h:916
namespace f4m_140585b50 {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct Entry_FUN_140585b50
{
	uintptr_t key;
	void* value;
	Entry_FUN_140585b50* next;
};

struct Table_FUN_140585b50
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_FUN_140585b50* entries;

	void BSTScatterTableKernel_SetAt_12(Entry_FUN_140585b50* a_entries, uintptr_t a_index, Entry_FUN_140585b50* a_entry);
	void BSTScatterTableBase_Rehash_5();
};

void Table_FUN_140585b50::BSTScatterTableBase_Rehash_5()
{
	uint32_t oldCapacity = capacity;
	Entry_FUN_140585b50* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	Entry_FUN_140585b50* block = (Entry_FUN_140585b50*)MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(Entry_FUN_140585b50), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_FUN_140585b50* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				BSTScatterTableKernel_SetAt_12(entries, entry->key >> 3, entry);
			++entry;
		}
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
	}
}
}   // namespace f4m_140585b50

// @f4 0x140585c50
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESPackage *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTSc   bstscattertable.h:916
namespace f4m_140585c60 {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct Entry_FUN_140585c60
{
	uintptr_t key;
	void* value;
	Entry_FUN_140585c60* next;
};

struct Table_FUN_140585c60
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_FUN_140585c60* entries;

	void BSTScatterTableKernel_SetAt_13(Entry_FUN_140585c60* a_entries, uintptr_t a_index, Entry_FUN_140585c60* a_entry);
	void BSTScatterTableBase_Rehash_6();
};

void Table_FUN_140585c60::BSTScatterTableBase_Rehash_6()
{
	uint32_t oldCapacity = capacity;
	Entry_FUN_140585c60* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	Entry_FUN_140585c60* block = (Entry_FUN_140585c60*)MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(Entry_FUN_140585c60), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_FUN_140585c60* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				BSTScatterTableKernel_SetAt_13(entries, entry->key >> 3, entry);
			++entry;
		}
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
	}
}
}   // namespace f4m_140585c60

// @f4 0x140585d60
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGS   bstscattertable.h:916
namespace f4m_140585d70 {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct Entry_FUN_140585d70
{
	uintptr_t key;
	void* value;
	Entry_FUN_140585d70* next;
};

struct Table_FUN_140585d70
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_FUN_140585d70* entries;

	void BSTScatterTableKernel_SetAt_14(Entry_FUN_140585d70* a_entries, uintptr_t a_index, Entry_FUN_140585d70* a_entry);
	void BSTScatterTableBase_Rehash_7();
};

void Table_FUN_140585d70::BSTScatterTableBase_Rehash_7()
{
	uint32_t oldCapacity = capacity;
	Entry_FUN_140585d70* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	Entry_FUN_140585d70* block = (Entry_FUN_140585d70*)MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(Entry_FUN_140585d70), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_FUN_140585d70* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				BSTScatterTableKernel_SetAt_14(entries, entry->key >> 3, entry);
			++entry;
		}
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
	}
}
}   // namespace f4m_140585d70

// @f4 0x140585e70
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:916
namespace f4m_140585e80 {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct Entry_FUN_140585e80
{
	uintptr_t key;
	void* value;
	Entry_FUN_140585e80* next;
};

struct Table_FUN_140585e80
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_FUN_140585e80* entries;

	void BSTScatterTableKernel_SetAt_15(Entry_FUN_140585e80* a_entries, uintptr_t a_index, Entry_FUN_140585e80* a_entry);
	void BSTScatterTableBase_Rehash_8();
};

void Table_FUN_140585e80::BSTScatterTableBase_Rehash_8()
{
	uint32_t oldCapacity = capacity;
	Entry_FUN_140585e80* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	Entry_FUN_140585e80* block = (Entry_FUN_140585e80*)MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(Entry_FUN_140585e80), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_FUN_140585e80* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				BSTScatterTableKernel_SetAt_15(entries, entry->key >> 3, entry);
			++entry;
		}
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
	}
}
}   // namespace f4m_140585e80

// @f4 0x140585f80
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSMessage *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:916
namespace f4m_140585f90 {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct Entry_FUN_140585f90
{
	uintptr_t key;
	void* value;
	Entry_FUN_140585f90* next;
};

struct Table_FUN_140585f90
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_FUN_140585f90* entries;

	void BSTScatterTableKernel_SetAt_16(Entry_FUN_140585f90* a_entries, uintptr_t a_index, Entry_FUN_140585f90* a_entry);
	void BSTScatterTableBase_Rehash();
};

void Table_FUN_140585f90::BSTScatterTableBase_Rehash()
{
	uint32_t oldCapacity = capacity;
	Entry_FUN_140585f90* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	Entry_FUN_140585f90* block = (Entry_FUN_140585f90*)MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(Entry_FUN_140585f90), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_FUN_140585f90* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				BSTScatterTableKernel_SetAt_16(entries, entry->key >> 3, entry);
			++entry;
		}
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
	}
}
}   // namespace f4m_140585f90

// @f4 0x140586090
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSOverridePackCollection *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAlloc   bstscattertable.h:916
namespace f4m_1405860a0 {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct Entry_FUN_1405860a0
{
	uintptr_t key;
	void* value;
	Entry_FUN_1405860a0* next;
};

struct Table_FUN_1405860a0
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_FUN_1405860a0* entries;

	void BSTScatterTableKernel_SetAt_17(Entry_FUN_1405860a0* a_entries, uintptr_t a_index, Entry_FUN_1405860a0* a_entry);
	void BSTScatterTableBase_Rehash_9();
};

void Table_FUN_1405860a0::BSTScatterTableBase_Rehash_9()
{
	uint32_t oldCapacity = capacity;
	Entry_FUN_1405860a0* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	Entry_FUN_1405860a0* block = (Entry_FUN_1405860a0*)MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(Entry_FUN_1405860a0), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_FUN_1405860a0* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				BSTScatterTableKernel_SetAt_17(entries, entry->key >> 3, entry);
			++entry;
		}
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
	}
}
}   // namespace f4m_1405860a0

// @f4 0x1405861a0
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSVoiceType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:916
namespace f4m_1405861b0 {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct Entry_FUN_1405861b0
{
	uintptr_t key;
	void* value;
	Entry_FUN_1405861b0* next;
};

struct Table_FUN_1405861b0
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_FUN_1405861b0* entries;

	void BSTScatterTableKernel_SetAt_18(Entry_FUN_1405861b0* a_entries, uintptr_t a_index, Entry_FUN_1405861b0* a_entry);
	void BSTScatterTableBase_Rehash_3();
};

void Table_FUN_1405861b0::BSTScatterTableBase_Rehash_3()
{
	uint32_t oldCapacity = capacity;
	Entry_FUN_1405861b0* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	Entry_FUN_1405861b0* block = (Entry_FUN_1405861b0*)MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(Entry_FUN_1405861b0), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_FUN_1405861b0* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				BSTScatterTableKernel_SetAt_18(entries, entry->key >> 3, entry);
			++entry;
		}
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
	}
}
}   // namespace f4m_1405861b0

// @f4 0x1405862b0
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:916
namespace f4m_1405862c0 {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct Entry_FUN_1405862c0
{
	uintptr_t key;
	void* value;
	Entry_FUN_1405862c0* next;
};

struct Table_FUN_1405862c0
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_FUN_1405862c0* entries;

	void BSTScatterTableKernel_SetAt_19(Entry_FUN_1405862c0* a_entries, uintptr_t a_index, Entry_FUN_1405862c0* a_entry);
	void BSTScatterTableBase_Rehash_10();
};

void Table_FUN_1405862c0::BSTScatterTableBase_Rehash_10()
{
	uint32_t oldCapacity = capacity;
	Entry_FUN_1405862c0* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	Entry_FUN_1405862c0* block = (Entry_FUN_1405862c0*)MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(Entry_FUN_1405862c0), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_FUN_1405862c0* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				BSTScatterTableKernel_SetAt_19(entries, entry->key >> 3, entry);
			++entry;
		}
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
	}
}
}   // namespace f4m_1405862c0

// @f4 0x1405863c0
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,TESLevItem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:916
namespace f4m_1405863d0 {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct Entry_FUN_1405863d0
{
	uintptr_t key;
	void* value;
	Entry_FUN_1405863d0* next;
};

struct Table_FUN_1405863d0
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_FUN_1405863d0* entries;

	void BSTScatterTableKernel_SetAt_20(Entry_FUN_1405863d0* a_entries, uintptr_t a_index, Entry_FUN_1405863d0* a_entry);
	void BSTScatterTableBase_Rehash_2();
};

void Table_FUN_1405863d0::BSTScatterTableBase_Rehash_2()
{
	uint32_t oldCapacity = capacity;
	Entry_FUN_1405863d0* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	Entry_FUN_1405863d0* block = (Entry_FUN_1405863d0*)MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(Entry_FUN_1405863d0), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_FUN_1405863d0* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				BSTScatterTableKernel_SetAt_20(entries, entry->key >> 3, entry);
			++entry;
		}
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
	}
}
}   // namespace f4m_1405863d0

// @f4 0x1405864d0
// BSTArray<SpellItem *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1405864e0 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1405864e0

// @f4 0x140586530
// BSTArray<TESFaction *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140586540 {
void BSTArray_Remove_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140586540

// @f4 0x140586590
// BSTArray<TESPackage *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1405865a0 {
void BSTArray_Remove_3(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1405865a0

// @f4 0x1405865f0
// BSTHashMapBase<BSTHashMapTraits<BGSRefAlias const *,BSTArray<SpellItem *,BSTArrayHeapAllocator> *,BSTDefaultScatterTable<BGSRefAlias const *,BSTArray<SpellItem *,BSTArrayHeapAllocator> *> > >::Remove   bsthashmap.h:238
namespace f4m_140586600 {
void BSTScatterTableKernel_ConditionalRemoveAt(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTHashMapBase_Remove(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	BSTScatterTableKernel_ConditionalRemoveAt(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586600

// @f4 0x140586620
// BSTHashMapBase<BSTHashMapTraits<BGSRefAlias const *,BSTArray<TESFaction *,BSTArrayHeapAllocator> *,BSTDefaultScatterTable<BGSRefAlias const *,BSTArray<TESFaction *,BSTArrayHeapAllocator> *> > >::Remov   bsthashmap.h:238
namespace f4m_140586630 {
struct Inner_140586630
{
    char pad[0x20];
    void* table;                // 0x20

    void BSTScatterTableKernel_ConditionalRemoveAt_4(void* table, uint32_t index, uint64_t* key, void** out);
};

struct Outer_140586630
{
    uint64_t pad00;
    Inner_140586630 inner;      // 0x08

    void BSTHashMapBase_Remove_2(uint64_t* key);
};

void Outer_140586630::BSTHashMapBase_Remove_2(uint64_t* key)
{
    void* out;
    Inner_140586630* p = &inner;
    p->BSTScatterTableKernel_ConditionalRemoveAt_4(p->table, (uint32_t)(*key >> 3), key, &out);
}
}   // namespace f4m_140586630

// @f4 0x140586650
// BSTHashMapBase<BSTHashMapTraits<BGSRefAlias const *,BSTArray<TESPackage *,BSTArrayHeapAllocator> *,BSTDefaultScatterTable<BGSRefAlias const *,BSTArray<TESPackage *,BSTArrayHeapAllocator> *> > >::Remov   bsthashmap.h:238
namespace f4m_140586660 {
void BSTScatterTableKernel_ConditionalRemoveAt_5(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTHashMapBase_Remove_3(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	BSTScatterTableKernel_ConditionalRemoveAt_5(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586660

// @f4 0x140586680
// BSTHashMapBase<BSTHashMapTraits<BGSRefAlias const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTDefaultScatterTable<BGSRefAlias const *,BSTArray<BSTTuple<BGSKeyword *,unsi   bsthashmap.h:238
namespace f4m_140586690 {
void BSTScatterTableKernel_ConditionalRemoveAt_6(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTHashMapBase_Remove_4(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	BSTScatterTableKernel_ConditionalRemoveAt_6(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586690

// @f4 0x1405866b0
// BSTHashMapBase<BSTHashMapTraits<BGSRefAlias const *,BGSKeywordForm *,BSTDefaultScatterTable<BGSRefAlias const *,BGSKeywordForm *> > >::Remove   bsthashmap.h:238
namespace f4m_1405866c0 {
void BSTScatterTableKernel_ConditionalRemoveAt_7(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTHashMapBase_Remove_5(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	BSTScatterTableKernel_ConditionalRemoveAt_7(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_1405866c0

// @f4 0x1405866e0
// BSTHashMapBase<BSTHashMapTraits<BGSRefAlias const *,BGSMessage *,BSTDefaultScatterTable<BGSRefAlias const *,BGSMessage *> > >::Remove   bsthashmap.h:238
namespace f4m_1405866f0 {
// The engine's scatter hash table: bucket heads are entries themselves; a chain ends at the table's sentinel entry.
struct ScatterTableEntry {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable {
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t count;
    uint32_t unknown0C;
    ScatterTableEntry* sentinel;
    void* unknown18;
    ScatterTableEntry* entries;
};

struct TableOwner {
    void* unknown0;
    ScatterTable table;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_8(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint64_t* key, uint64_t* value);

// Erases the entry stored under a key and returns its value through `value`.
void BSTHashMapBase_Remove_6(TableOwner* owner, const uint64_t* key)
{
    ScatterTable& table = owner->table;
    uint64_t value;
    BSTScatterTableKernel_ConditionalRemoveAt_8(&table, table.entries, (uint32_t)(*key >> 3), key, &value);
}
}   // namespace f4m_1405866f0

// @f4 0x140586710
// BSTHashMapBase<BSTHashMapTraits<BGSRefAlias const *,BGSOverridePackCollection *,BSTDefaultScatterTable<BGSRefAlias const *,BGSOverridePackCollection *> > >::Remove   bsthashmap.h:238
namespace f4m_140586720 {
void BSTScatterTableKernel_ConditionalRemoveAt_9(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTHashMapBase_Remove_7(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	BSTScatterTableKernel_ConditionalRemoveAt_9(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586720

// @f4 0x140586740
// BSTHashMapBase<BSTHashMapTraits<BGSRefAlias const *,BGSVoiceType *,BSTDefaultScatterTable<BGSRefAlias const *,BGSVoiceType *> > >::Remove   bsthashmap.h:238
namespace f4m_140586750 {
void BSTScatterTableKernel_ConditionalRemoveAt_2(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTHashMapBase_Remove_8(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	BSTScatterTableKernel_ConditionalRemoveAt_2(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586750

// @f4 0x140586770
// BSTHashMapBase<BSTHashMapTraits<BGSRefAlias const *,TESContainer *,BSTDefaultScatterTable<BGSRefAlias const *,TESContainer *> > >::Remove   bsthashmap.h:238
namespace f4m_140586780 {
void BSTScatterTableKernel_ConditionalRemoveAt_10(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTHashMapBase_Remove_9(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	BSTScatterTableKernel_ConditionalRemoveAt_10(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586780

// @f4 0x1405867a0
// BSTHashMapBase<BSTHashMapTraits<BGSRefAlias const *,TESLevItem *,BSTDefaultScatterTable<BGSRefAlias const *,TESLevItem *> > >::Remove   bsthashmap.h:238
namespace f4m_1405867b0 {
void BSTScatterTableKernel_ConditionalRemoveAt_3(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTHashMapBase_Remove_10(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	BSTScatterTableKernel_ConditionalRemoveAt_3(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_1405867b0

// @f4 0x1405867d0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<SpellItem *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTS   bstscattertable.h:691
namespace f4m_1405867e0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_1405867e0

// @f4 0x1405867f0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESFaction *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BST   bstscattertable.h:691
namespace f4m_140586800 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_4(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_2(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_4(self, a, b, c, scratch);
}
}   // namespace f4m_140586800

// @f4 0x140586810
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESPackage *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BST   bstscattertable.h:691
namespace f4m_140586820 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_5(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_3(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_5(self, a, b, c, scratch);
}
}   // namespace f4m_140586820

// @f4 0x140586830
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<B   bstscattertable.h:691
namespace f4m_140586840 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_6(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_4(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_6(self, a, b, c, scratch);
}
}   // namespace f4m_140586840

// @f4 0x140586850
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:691
namespace f4m_140586860 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_7(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_5(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_7(self, a, b, c, scratch);
}
}   // namespace f4m_140586860

// @f4 0x140586870
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSMessage *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:691
namespace f4m_140586880 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_8(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_6(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_8(self, a, b, c, scratch);
}
}   // namespace f4m_140586880

// @f4 0x140586890
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSOverridePackCollection *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAll   bstscattertable.h:691
namespace f4m_1405868a0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_9(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_7(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_9(self, a, b, c, scratch);
}
}   // namespace f4m_1405868a0

// @f4 0x1405868b0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSVoiceType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:691
namespace f4m_1405868c0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_8(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_2(self, a, b, c, scratch);
}
}   // namespace f4m_1405868c0

// @f4 0x1405868d0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:691
namespace f4m_1405868e0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_10(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_9(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_10(self, a, b, c, scratch);
}
}   // namespace f4m_1405868e0

// @f4 0x1405868f0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,TESLevItem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:691
namespace f4m_140586900 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_3(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_10(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_3(self, a, b, c, scratch);
}
}   // namespace f4m_140586900

// @f4 0x140586910
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<SpellItem *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTSca   bstscattertable.h:1159
namespace f4m_140586920 {
void BSTScatterTableKernel_ConditionalRemoveAt(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTScatterTableBase_RemoveImpl(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	BSTScatterTableKernel_ConditionalRemoveAt(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586920

// @f4 0x140586940
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESFaction *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTSc   bstscattertable.h:1159
namespace f4m_140586950 {
void BSTScatterTableKernel_ConditionalRemoveAt_4(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTScatterTableBase_RemoveImpl_2(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	BSTScatterTableKernel_ConditionalRemoveAt_4(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586950

// @f4 0x140586970
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESPackage *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTSc   bstscattertable.h:1159
namespace f4m_140586980 {
void BSTScatterTableKernel_ConditionalRemoveAt_5(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTScatterTableBase_RemoveImpl_3(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	BSTScatterTableKernel_ConditionalRemoveAt_5(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586980

// @f4 0x1405869a0
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGS   bstscattertable.h:1159
namespace f4m_1405869b0 {
void BSTScatterTableKernel_ConditionalRemoveAt_6(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTScatterTableBase_RemoveImpl_4(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	BSTScatterTableKernel_ConditionalRemoveAt_6(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_1405869b0

// @f4 0x1405869d0
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1159
namespace f4m_1405869e0 {
void BSTScatterTableKernel_ConditionalRemoveAt_7(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTScatterTableBase_RemoveImpl_5(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	BSTScatterTableKernel_ConditionalRemoveAt_7(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_1405869e0

// @f4 0x140586a00
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSMessage *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1159
namespace f4m_140586a10 {
void BSTScatterTableKernel_ConditionalRemoveAt_8(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTScatterTableBase_RemoveImpl_6(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	BSTScatterTableKernel_ConditionalRemoveAt_8(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586a10

// @f4 0x140586a30
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSOverridePackCollection *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAlloc   bstscattertable.h:1159
namespace f4m_140586a40 {
void BSTScatterTableKernel_ConditionalRemoveAt_9(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTScatterTableBase_RemoveImpl_7(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	BSTScatterTableKernel_ConditionalRemoveAt_9(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586a40

// @f4 0x140586a60
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSVoiceType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1159
namespace f4m_140586a70 {
void BSTScatterTableKernel_ConditionalRemoveAt_2(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTScatterTableBase_RemoveImpl_8(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	BSTScatterTableKernel_ConditionalRemoveAt_2(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586a70

// @f4 0x140586a90
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1159
namespace f4m_140586aa0 {
void BSTScatterTableKernel_ConditionalRemoveAt_10(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTScatterTableBase_RemoveImpl_9(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	BSTScatterTableKernel_ConditionalRemoveAt_10(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586aa0

// @f4 0x140586ac0
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,TESLevItem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1159
namespace f4m_140586ad0 {
void BSTScatterTableKernel_ConditionalRemoveAt_3(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTScatterTableBase_RemoveImpl_10(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	BSTScatterTableKernel_ConditionalRemoveAt_3(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586ad0

// @f4 0x140586af0
// BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140586b00 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_140586b00

// @f4 0x140586c00
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<SpellItem *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTS   bstscattertable.h:370
namespace f4m_140586c10 {
struct Item_140586c10 {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry_140586c10 {
    uint64_t key;
    uint64_t val;
    Entry_140586c10* next;
};

extern "C" {
    Entry_140586c10* BSTScatterTableKernel_GetNewEntry(void* table, Entry_140586c10* entries);
}

struct Table_140586c10 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry_140586c10* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert_140586c10(Entry_140586c10* entries, uint32_t hash, const Item_140586c10& item);
};

bool Table_140586c10::Insert_140586c10(Entry_140586c10* entries, uint32_t hash, const Item_140586c10& item) {
    bool inserted = false;
    if (entries) {
        Entry_140586c10* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry_140586c10), &item, sizeof(Item_140586c10));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry_140586c10* spare = BSTScatterTableKernel_GetNewEntry(this, entries);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry_140586c10* home = &entries[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry_140586c10), &item, sizeof(Item_140586c10));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry_140586c10* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry_140586c10), slot, sizeof(Entry_140586c10));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry_140586c10), &item, sizeof(Item_140586c10));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140586c10

// @f4 0x140586d50
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESFaction *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BST   bstscattertable.h:370
namespace f4m_140586d60 {
struct Item_140586d60 {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry_140586d60 {
    uint64_t key;
    uint64_t val;
    Entry_140586d60* next;
};

extern "C" {
    Entry_140586d60* BSTScatterTableKernel_GetNewEntry_2(void* table, Entry_140586d60* entries);
}

struct Table_140586d60 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry_140586d60* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert_140586d60(Entry_140586d60* entries, uint32_t hash, const Item_140586d60& item);
};

bool Table_140586d60::Insert_140586d60(Entry_140586d60* entries, uint32_t hash, const Item_140586d60& item) {
    bool inserted = false;
    if (entries) {
        Entry_140586d60* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry_140586d60), &item, sizeof(Item_140586d60));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry_140586d60* spare = BSTScatterTableKernel_GetNewEntry_2(this, entries);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry_140586d60* home = &entries[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry_140586d60), &item, sizeof(Item_140586d60));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry_140586d60* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry_140586d60), slot, sizeof(Entry_140586d60));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry_140586d60), &item, sizeof(Item_140586d60));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140586d60

// @f4 0x140586ea0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESPackage *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BST   bstscattertable.h:370
namespace f4m_140586eb0 {
struct Item_140586eb0 {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry_140586eb0 {
    uint64_t key;
    uint64_t val;
    Entry_140586eb0* next;
};

extern "C" {
    Entry_140586eb0* BSTScatterTableKernel_GetNewEntry_3(void* table, Entry_140586eb0* entries);
}

struct Table_140586eb0 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry_140586eb0* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert_140586eb0(Entry_140586eb0* entries, uint32_t hash, const Item_140586eb0& item);
};

bool Table_140586eb0::Insert_140586eb0(Entry_140586eb0* entries, uint32_t hash, const Item_140586eb0& item) {
    bool inserted = false;
    if (entries) {
        Entry_140586eb0* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry_140586eb0), &item, sizeof(Item_140586eb0));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry_140586eb0* spare = BSTScatterTableKernel_GetNewEntry_3(this, entries);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry_140586eb0* home = &entries[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry_140586eb0), &item, sizeof(Item_140586eb0));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry_140586eb0* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry_140586eb0), slot, sizeof(Entry_140586eb0));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry_140586eb0), &item, sizeof(Item_140586eb0));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140586eb0

// @f4 0x140586ff0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<B   bstscattertable.h:370
namespace f4m_140587000 {
struct Item_140587000 {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry_140587000 {
    uint64_t key;
    uint64_t val;
    Entry_140587000* next;
};

extern "C" {
    Entry_140587000* BSTScatterTableKernel_GetNewEntry_4(void* table, Entry_140587000* entries);
}

struct Table_140587000 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry_140587000* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert_140587000(Entry_140587000* entries, uint32_t hash, const Item_140587000& item);
};

bool Table_140587000::Insert_140587000(Entry_140587000* entries, uint32_t hash, const Item_140587000& item) {
    bool inserted = false;
    if (entries) {
        Entry_140587000* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry_140587000), &item, sizeof(Item_140587000));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry_140587000* spare = BSTScatterTableKernel_GetNewEntry_4(this, entries);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry_140587000* home = &entries[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry_140587000), &item, sizeof(Item_140587000));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry_140587000* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry_140587000), slot, sizeof(Entry_140587000));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry_140587000), &item, sizeof(Item_140587000));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140587000

// @f4 0x140587140
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:370
namespace f4m_140587150 {
struct Item_140587150 {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry_140587150 {
    uint64_t key;
    uint64_t val;
    Entry_140587150* next;
};

extern "C" {
    Entry_140587150* BSTScatterTableKernel_GetNewEntry_5(void* table, Entry_140587150* entries);
}

struct Table_140587150 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry_140587150* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert_140587150(Entry_140587150* entries, uint32_t hash, const Item_140587150& item);
};

bool Table_140587150::Insert_140587150(Entry_140587150* entries, uint32_t hash, const Item_140587150& item) {
    bool inserted = false;
    if (entries) {
        Entry_140587150* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry_140587150), &item, sizeof(Item_140587150));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry_140587150* spare = BSTScatterTableKernel_GetNewEntry_5(this, entries);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry_140587150* home = &entries[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry_140587150), &item, sizeof(Item_140587150));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry_140587150* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry_140587150), slot, sizeof(Entry_140587150));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry_140587150), &item, sizeof(Item_140587150));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140587150

// @f4 0x140587290
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSMessage *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:370
namespace f4m_1405872a0 {
struct Item_1405872a0 {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry_1405872a0 {
    uint64_t key;
    uint64_t val;
    Entry_1405872a0* next;
};

extern "C" {
    Entry_1405872a0* BSTScatterTableKernel_GetNewEntry_6(void* table, Entry_1405872a0* entries);
}

struct Table_1405872a0 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry_1405872a0* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert_1405872a0(Entry_1405872a0* entries, uint32_t hash, const Item_1405872a0& item);
};

bool Table_1405872a0::Insert_1405872a0(Entry_1405872a0* entries, uint32_t hash, const Item_1405872a0& item) {
    bool inserted = false;
    if (entries) {
        Entry_1405872a0* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry_1405872a0), &item, sizeof(Item_1405872a0));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry_1405872a0* spare = BSTScatterTableKernel_GetNewEntry_6(this, entries);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry_1405872a0* home = &entries[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry_1405872a0), &item, sizeof(Item_1405872a0));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry_1405872a0* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry_1405872a0), slot, sizeof(Entry_1405872a0));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry_1405872a0), &item, sizeof(Item_1405872a0));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1405872a0

// @f4 0x1405873e0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSOverridePackCollection *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAll   bstscattertable.h:370
namespace f4m_1405873f0 {
struct Item_1405873f0 {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry_1405873f0 {
    uint64_t key;
    uint64_t val;
    Entry_1405873f0* next;
};

extern "C" {
    Entry_1405873f0* BSTScatterTableKernel_GetNewEntry_7(void* table, Entry_1405873f0* entries);
}

struct Table_1405873f0 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry_1405873f0* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert_1405873f0(Entry_1405873f0* entries, uint32_t hash, const Item_1405873f0& item);
};

bool Table_1405873f0::Insert_1405873f0(Entry_1405873f0* entries, uint32_t hash, const Item_1405873f0& item) {
    bool inserted = false;
    if (entries) {
        Entry_1405873f0* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry_1405873f0), &item, sizeof(Item_1405873f0));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry_1405873f0* spare = BSTScatterTableKernel_GetNewEntry_7(this, entries);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry_1405873f0* home = &entries[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry_1405873f0), &item, sizeof(Item_1405873f0));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry_1405873f0* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry_1405873f0), slot, sizeof(Entry_1405873f0));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry_1405873f0), &item, sizeof(Item_1405873f0));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1405873f0

// @f4 0x140587530
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSVoiceType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:370
namespace f4m_140587540 {
struct Item_140587540 {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry_140587540 {
    uint64_t key;
    uint64_t val;
    Entry_140587540* next;
};

extern "C" {
    Entry_140587540* BSTScatterTableKernel_GetNewEntry_8(void* table, Entry_140587540* entries);
}

struct Table_140587540 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry_140587540* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert_140587540(Entry_140587540* entries, uint32_t hash, const Item_140587540& item);
};

bool Table_140587540::Insert_140587540(Entry_140587540* entries, uint32_t hash, const Item_140587540& item) {
    bool inserted = false;
    if (entries) {
        Entry_140587540* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry_140587540), &item, sizeof(Item_140587540));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry_140587540* spare = BSTScatterTableKernel_GetNewEntry_8(this, entries);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry_140587540* home = &entries[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry_140587540), &item, sizeof(Item_140587540));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry_140587540* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry_140587540), slot, sizeof(Entry_140587540));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry_140587540), &item, sizeof(Item_140587540));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140587540

// @f4 0x140587680
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:370
namespace f4m_140587690 {
struct Item_140587690 {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry_140587690 {
    uint64_t key;
    uint64_t val;
    Entry_140587690* next;
};

extern "C" {
    Entry_140587690* BSTScatterTableKernel_GetNewEntry_9(void* table, Entry_140587690* entries);
}

struct Table_140587690 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry_140587690* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert_140587690(Entry_140587690* entries, uint32_t hash, const Item_140587690& item);
};

bool Table_140587690::Insert_140587690(Entry_140587690* entries, uint32_t hash, const Item_140587690& item) {
    bool inserted = false;
    if (entries) {
        Entry_140587690* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry_140587690), &item, sizeof(Item_140587690));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry_140587690* spare = BSTScatterTableKernel_GetNewEntry_9(this, entries);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry_140587690* home = &entries[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry_140587690), &item, sizeof(Item_140587690));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry_140587690* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry_140587690), slot, sizeof(Entry_140587690));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry_140587690), &item, sizeof(Item_140587690));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140587690

// @f4 0x1405877d0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,TESLevItem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:370
namespace f4m_1405877e0 {
struct Item_1405877e0 {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry_1405877e0 {
    uint64_t key;
    uint64_t val;
    Entry_1405877e0* next;
};

extern "C" {
    Entry_1405877e0* BSTScatterTableKernel_GetNewEntry_10(void* table, Entry_1405877e0* entries);
}

struct Table_1405877e0 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry_1405877e0* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert_1405877e0(Entry_1405877e0* entries, uint32_t hash, const Item_1405877e0& item);
};

bool Table_1405877e0::Insert_1405877e0(Entry_1405877e0* entries, uint32_t hash, const Item_1405877e0& item) {
    bool inserted = false;
    if (entries) {
        Entry_1405877e0* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry_1405877e0), &item, sizeof(Item_1405877e0));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry_1405877e0* spare = BSTScatterTableKernel_GetNewEntry_10(this, entries);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry_1405877e0* home = &entries[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry_1405877e0), &item, sizeof(Item_1405877e0));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry_1405877e0* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry_1405877e0), slot, sizeof(Entry_1405877e0));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry_1405877e0), &item, sizeof(Item_1405877e0));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1405877e0

// @f4 0x140587920
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<SpellItem *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTSca   bstscattertable.h:1077
namespace f4m_140587930 {
struct Table {
    char header[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void BSTScatterTableBase_Rehash_4(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_10(Table* table, const uint64_t* key, void* value)
{
    void* slot;
    uint32_t hash = (uint32_t)(*key >> 3);
    while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, key, value, &slot)) {
        BSTScatterTableBase_Rehash_4(table);
    }
}
}   // namespace f4m_140587930

// @f4 0x1405879b0
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESFaction *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTSc   bstscattertable.h:1077
namespace f4m_1405879c0 {
struct Table {
    char header[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_2(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void BSTScatterTableBase_Rehash_5(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_11(Table* table, const uint64_t* key, void* value)
{
    void* slot;
    uint32_t hash = (uint32_t)(*key >> 3);
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, hash, key, value, &slot)) {
        BSTScatterTableBase_Rehash_5(table);
    }
}
}   // namespace f4m_1405879c0

// @f4 0x140587a40
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<TESPackage *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTSc   bstscattertable.h:1077
namespace f4m_140587a50 {
struct Table {
    char header[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_3(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void BSTScatterTableBase_Rehash_6(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_12(Table* table, const uint64_t* key, void* value)
{
    void* slot;
    uint32_t hash = (uint32_t)(*key >> 3);
    while (!BSTScatterTableKernel_SetAt_3(table, table->entries, hash, key, value, &slot)) {
        BSTScatterTableBase_Rehash_6(table);
    }
}
}   // namespace f4m_140587a50

// @f4 0x140587ad0
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGS   bstscattertable.h:1077
namespace f4m_140587ae0 {
struct Table {
    char header[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_4(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void BSTScatterTableBase_Rehash_7(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_13(Table* table, const uint64_t* key, void* value)
{
    void* slot;
    uint32_t hash = (uint32_t)(*key >> 3);
    while (!BSTScatterTableKernel_SetAt_4(table, table->entries, hash, key, value, &slot)) {
        BSTScatterTableBase_Rehash_7(table);
    }
}
}   // namespace f4m_140587ae0

// @f4 0x140587b60
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1077
namespace f4m_140587b70 {
struct Table {
    char header[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_5(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void BSTScatterTableBase_Rehash_8(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_14(Table* table, const uint64_t* key, void* value)
{
    void* slot;
    uint32_t hash = (uint32_t)(*key >> 3);
    while (!BSTScatterTableKernel_SetAt_5(table, table->entries, hash, key, value, &slot)) {
        BSTScatterTableBase_Rehash_8(table);
    }
}
}   // namespace f4m_140587b70

// @f4 0x140587bf0
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSMessage *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1077
namespace f4m_140587c00 {
struct Table {
    char header[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_6(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void BSTScatterTableBase_Rehash(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_15(Table* table, const uint64_t* key, void* value)
{
    void* slot;
    uint32_t hash = (uint32_t)(*key >> 3);
    while (!BSTScatterTableKernel_SetAt_6(table, table->entries, hash, key, value, &slot)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_140587c00

// @f4 0x140587c80
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSOverridePackCollection *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAlloc   bstscattertable.h:1077
namespace f4m_140587c90 {
struct Table {
    char header[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_7(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void BSTScatterTableBase_Rehash_9(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_16(Table* table, const uint64_t* key, void* value)
{
    void* slot;
    uint32_t hash = (uint32_t)(*key >> 3);
    while (!BSTScatterTableKernel_SetAt_7(table, table->entries, hash, key, value, &slot)) {
        BSTScatterTableBase_Rehash_9(table);
    }
}
}   // namespace f4m_140587c90

// @f4 0x140587d10
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,BGSVoiceType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1077
namespace f4m_140587d20 {
struct Table {
    char header[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_8(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void BSTScatterTableBase_Rehash_3(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_17(Table* table, const uint64_t* key, void* value)
{
    void* slot;
    uint32_t hash = (uint32_t)(*key >> 3);
    while (!BSTScatterTableKernel_SetAt_8(table, table->entries, hash, key, value, &slot)) {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_140587d20

// @f4 0x140587da0
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,TESContainer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1077
namespace f4m_140587db0 {
struct Table {
    char header[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_9(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void BSTScatterTableBase_Rehash_10(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_18(Table* table, const uint64_t* key, void* value)
{
    void* slot;
    uint32_t hash = (uint32_t)(*key >> 3);
    while (!BSTScatterTableKernel_SetAt_9(table, table->entries, hash, key, value, &slot)) {
        BSTScatterTableBase_Rehash_10(table);
    }
}
}   // namespace f4m_140587db0

// @f4 0x140587e30
// BSTScatterTableBase<BSTScatterTableTraits<BGSRefAlias const *,TESLevItem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1077
namespace f4m_140587e40 {
struct Table {
    char header[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_10(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void BSTScatterTableBase_Rehash_2(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_19(Table* table, const uint64_t* key, void* value)
{
    void* slot;
    uint32_t hash = (uint32_t)(*key >> 3);
    while (!BSTScatterTableKernel_SetAt_10(table, table->entries, hash, key, value, &slot)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_140587e40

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

// @f4 0x1429d4820
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429d4830 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429d4830

// @f4 0x1429d4840
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429d4850 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429d4850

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
