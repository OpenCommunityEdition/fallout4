#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <intrin.h>
#include <windows.h>
#include <atomic>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x140001060
// BGSAIWorldLocation::~BGSAIWorldLocation   bgsaiworldlocation.cpp:31
namespace f4m_140001060 {
// The class vftable: IAIWorldLocation's virtual table.
extern void* const DAT_142c489e8[];

struct IAIWorldLocation
{
    void* vfptr;
};

// Sets the object's vftable to the IAIWorldLocation one.
void BGSAIWorldLocation_dtor(IAIWorldLocation* self)
{
    self->vfptr = (void*)DAT_142c489e8;
}
}   // namespace f4m_140001060

// @f4 0x140001080
// BGSAIWorldLocation::RecycleChildren   bgsaiworldlocation.cpp:34
namespace f4m_140001080 {
// BGSAIWorldLocation is a small interface wrapper; only the target member is needed here.
class BGSAIWorldLocation
{
public:
    virtual void RecycleChildren() const;
};

// src: PC_PDB_2019 0x140001080
void BGSAIWorldLocation::RecycleChildren() const
{
}
}   // namespace f4m_140001080

// @f4 0x140001090
// BGSAIWorldLocation::IsInSameSpaceAs   bgsaiworldlocation.cpp:40
namespace f4m_140001090 {
class BGSAIWorldLocation;

// World reference reached through the location getters; only the flag bit at
// offset 0x40 is inspected by this comparison.
struct WorldRef
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t  flags40;
};

void* TESObjectREFR_GetWorldSpace(const BGSAIWorldLocation* location);

class BGSAIWorldLocation
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual WorldRef* GetWorldRef();
    virtual void* GetWorldArea();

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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    WorldRef* worldRefB8;

    bool BGSAIWorldLocation_IsInSameSpaceAs(BGSAIWorldLocation* other);
};

// src: RTTI, BGSAIWorldLocation virtual function slot 3 (comparison of two
// world locations through their world references).
bool BGSAIWorldLocation::BGSAIWorldLocation_IsInSameSpaceAs(BGSAIWorldLocation* other)
{
    WorldRef* mine = GetWorldRef();
    if (mine != nullptr && (mine->flags40 & 1) == 0)
        mine = nullptr;

    WorldRef* theirs = other->worldRefB8;
    if (theirs != nullptr && (theirs->flags40 & 1) == 0)
        theirs = nullptr;

    if (theirs != nullptr || mine != nullptr)
        return theirs == mine ? true : false;

    return TESObjectREFR_GetWorldSpace(other) == GetWorldArea() ? true : false;
}
}   // namespace f4m_140001090

// @f4 0x140001110
// BGSAIWorldLocation::IsSpherical   bgsaiworldlocation.cpp:78
namespace f4m_140001110 {
// Returns a fixed byte-sized constant.
unsigned char BGSAIWorldLocation_IsSpherical() { return 1; }
}   // namespace f4m_140001110

// @f4 0x140001120
// BGSAIWorldLocation::GetAsRef   bgsaiworldlocation.cpp:72
namespace f4m_140001120 {
// The engine-wide value the accessor copies out.
extern uint32_t BSUntypedPointerHandle_hNull;

// Copies the current location id into the caller's slot and hands the slot back.  src: RTTI
// (class key, BGSAIWorldLocation virtual function slot 18)
uint32_t& BGSAIWorldLocation_GetAsRef(void* location, uint32_t& id)
{
    id = BSUntypedPointerHandle_hNull;
    return id;
}
}   // namespace f4m_140001120

// @f4 0x140001140
// BGSAIWorldLocation::IsValid   bgsaiworldlocation.cpp:84
namespace f4m_140001140 {
// Interface with two lookups that report whether the object found a location.
struct LocationProvider
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual void* GetOwner();   // +0x40
    virtual void* GetCell();    // +0x48
};

// True when either lookup finds a location.
bool BGSAIWorldLocation_IsValid(LocationProvider* self)
{
    if (self->GetCell() || self->GetOwner())
        return true;
    return false;
}
}   // namespace f4m_140001140

// @f4 0x140001180
// BGSAIWorldLocation::GetOuterBoundRadius   bgsaiworldlocation.cpp:90
namespace f4m_140001180 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
};


void BGSAIWorldLocation_GetOuterBoundRadius(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s11();
    return;
}
}   // namespace f4m_140001180

// @f4 0x140001190
// BGSAIWorldLocation::IsAirborne   bgsaiworldlocation.cpp:96
namespace f4m_140001190 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool BGSAIWorldLocation_IsAirborne()
{
    return false;
}
}   // namespace f4m_140001190

// @f4 0x1400011a0
// BGSAIWorldLocation::GetHeight   bgsaiworldlocation.cpp:102
namespace f4m_1400011a0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
};


void BGSAIWorldLocation_GetHeight(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s11();
    return;
}
}   // namespace f4m_1400011a0

// @f4 0x1400011b0
// BGSAIWorldLocation::SaveLocation   bgsaiworldlocation.cpp:110
namespace f4m_1400011b0 {
// src: PC_PDB_2019 0x1400011b0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here and
// SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other size to
// SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do (SaveData for
// bool 0x140006c00; SaveSimpleData<bool> 0x140002410)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }
    void SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg);

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (the virtual destructor, slots 1 to 22, QType and SaveGame in slots 23 and 24)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual const BSFixedString& QType() const = 0;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const = 0;
};

// src: PDB 1.10.155 (base, the static SaveLocation)
class BGSAIWorldLocation : public IAIWorldLocation
{
public:
    static void SaveLocation(const IAIWorldLocation* apLocation, BGSSaveFormBuffer* apSaveGameBuffer);
};

// Saves whether there is a location and, when there is, its type's name and then the location itself. The metadata
// argument is unused by these writes and the game's code shows no value for it: written 0.
void BGSAIWorldLocation::SaveLocation(const IAIWorldLocation* apLocation, BGSSaveFormBuffer* apSaveGameBuffer)
{
    bool bhasLocation = apLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, sizeof(bhasLocation), 0);
    if (bhasLocation)
    {
        apSaveGameBuffer->SaveString(apLocation->QType().QString(), 0);
        apLocation->SaveGame(apSaveGameBuffer);
    }
}
}   // namespace f4m_1400011b0

// @f4 0x140001250
// BGSAIWorldLocation::LoadLocation   bgsaiworldlocation.cpp:122
namespace f4m_140001250 {
// BGSAIWorldLocation::LoadLocation: reads the saved location's factory name,
// creates the location through the IAIWorldLocation factory and lets it load itself.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }

    const char* data;
};

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int seed);
}

// src: PC_PDB_2019 (BGSLoadGameBuffer, reduced)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiCount);
};

// BGSLoadGameBuffer::LoadString (src: PC_PDB_2019)
void BGSLoadGameBuffer_LoadStringA(BGSLoadGameBuffer* apBuffer, BSFixedString& arString);

class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

class BGSSaveFormBuffer;
class TESObjectREFR;
class TESWorldSpace;
class BGSWorldLocation;

// src: PC_PDB_2019 (IAIWorldLocation; slot names from the BGSAIWorldLocationRefRadius vtable)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();                                         // 00
    virtual IAIWorldLocation* Clone() const = 0;                         // 01
    virtual void RecycleChildren() const = 0;                            // 02
    virtual void Unk_03() = 0;                                           // 03
    virtual void Unk_04() = 0;                                           // 04
    virtual bool IsRefAt(TESObjectREFR* apRef) const = 0;                // 05
    virtual void Unk_06() = 0;                                           // 06
    virtual void Unk_07() = 0;                                           // 07
    virtual void Unk_08() = 0;                                           // 08
    virtual TESWorldSpace* GetWorldSpace() const = 0;                    // 09
    virtual float GetOuterBoundRadius() const = 0;                       // 0a
    virtual void Unk_0B() = 0;                                           // 0b
    virtual bool IsMobile() const = 0;                                   // 0c
    virtual bool GetPathingShouldOrientAtEnd() const = 0;                // 0d
    virtual void Unk_0E() = 0;                                           // 0e
    virtual void Unk_0F() = 0;                                           // 0f
    virtual bool GetWorldLocation(BGSWorldLocation& arLocation) const = 0;   // 10
    virtual void Unk_11() = 0;                                           // 11
    virtual void Unk_12() = 0;                                           // 12
    virtual bool IsValid() const = 0;                                    // 13
    virtual void Unk_14() = 0;                                           // 14
    virtual float GetHeight() const = 0;                                 // 15
    virtual void Unk_16();                                               // 16
    virtual void Unk_17() = 0;                                           // 17
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const = 0;    // 18
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer) = 0;      // 19
};

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<BSFixedString, const IBSTCreator<T>*>)
template <class T>
struct CreatorMapEntry
{
    BSFixedString key;                  // 00
    const IBSTCreator<T>* value;        // 08
    CreatorMapEntry* next;              // 10
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<BSFixedString, const IBSTCreator<T>*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef CreatorMapEntry<IAIWorldLocation> Entry;

    Entry* Find(const Key& akKey) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, (unsigned __int64)akKey.data, 0);
        if (!pEntries)
            return 0;
        Entry* pEntry = &pEntries[hash & (uiCapacity - 1)];
        if (!pEntry || !pEntry->next)
            return 0;
        Entry* pResult = 0;
        do {
            if (pEntry->key == akKey) {
                pResult = pEntry;
                break;
            }
            pEntry = pEntry->next;
        } while (pEntry && pEntry != pSentinel);
        return pResult;
    }

    IAIWorldLocation* Create(const Key& akKey) const
    {
        IAIWorldLocation* pResult = 0;
        Entry* pEntry = Find(akKey);
        if (pEntry && pEntry->value)
            pResult = pEntry->value->Create();
        return pResult;
    }

    char pad00[0xc];                    // 00
    unsigned int uiCapacity;            // 0c
    char pad10[0x8];                    // 10
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 1a0
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> IAIWorldLocationFactory;

// src: PC_PDB_2019 (BGSAIWorldLocation)
class BGSAIWorldLocation
{
public:
    static IAIWorldLocation* LoadLocation(BGSLoadFormBuffer* apLoadGameBuffer) throw();
};

// src: PC_PDB_2019 0x140001250
IAIWorldLocation* BGSAIWorldLocation::LoadLocation(BGSLoadFormBuffer* apLoadGameBuffer) throw()
{
    IAIWorldLocation* pLocation = 0;
    bool bhasLocation;
    apLoadGameBuffer->LoadDataEndian(&bhasLocation, 1, 1);
    if (bhasLocation) {
        BSFixedString string;
        BGSLoadGameBuffer_LoadStringA(apLoadGameBuffer, string);
        pLocation = BSTSingletonImplicit<IAIWorldLocationFactory>::QInstance().Create(string);
        pLocation->LoadGame(apLoadGameBuffer);
    }
    return pLocation;
}
}   // namespace f4m_140001250

// @f4 0x140001350
// <lambda_b3cfaebdfb2c886a4a5241af47883bff>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140001350 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_b3cfaebd_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140001350

// @f4 0x1400013d0
// <lambda_3d36114fba2af9365ead66be4c11bbf5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1400013d0 {
// Object whose first word keys the handle it owns.
struct HandleHolder
{
    uint32_t key;   // +0x00
};

// The global handle store; its entry table sits 0x200 bytes into the object.
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle the pointer to pointer holds, when it is set.
bool lambda_3d36114f_op_call(HandleHolder* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1400013d0

// @f4 0x1400014a0
// <lambda_bf49f8819af0b631852f6e2e123c343d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1400014a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bf49f881_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1400014a0

// @f4 0x1400014f0
// <lambda_bf49f8819af0b631852f6e2e123c343d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1400014f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bf49f881(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1400014f0

// @f4 0x140001570
// <lambda_04fd3e36ceefd2ed5bb6857edf86b47d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140001570 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_04fd3e36_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140001570

// @f4 0x140001590
// <lambda_04fd3e36ceefd2ed5bb6857edf86b47d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140001590 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_04fd3e36(void* item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140001590

// @f4 0x1400015e0
// BSCRC32::CRC<BSFixedString>   bscrc32.h:107
namespace f4m_1400015e0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1400015e0

// @f4 0x140001600
// BSCRC32::CRC<BSFixedString>   bscrc32.h:96
namespace f4m_140001600 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_140001600

// @f4 0x140001620
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAIWorldLocation> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSF   bstscattertable.h:342
namespace f4m_140001620 {
struct HashEntry
{
    const void* key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t minimumCapacity;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    HashEntry* chainEnd;
};

bool BSTScatterTableKernel_GetAt(const HashTable* table, HashEntry* entries, uint32_t hash,
                   const void* const* key, void** value)
{
    HashEntry* match = 0;
    if (entries)
    {
        HashEntry* entry = entries + ((table->capacity - 1) & hash);
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }

    bool found = match != 0;
    if (found)
        *value = match->value;
    return found;
}
}   // namespace f4m_140001620

// @f4 0x140001690
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSSta   bstintrusiverbtree.h:45
namespace f4m_140001690 {
struct TNode {
    void* reserved0;
    void* reserved8;
    TNode* left;
    TNode* right;
    void* reserved20;
    uintptr_t parent;
};

TNode* BSTIntrusiveRBTree_Iterate(TNode* self) {
    TNode* result = nullptr;
    if (self) {
        TNode* node = self->right;
        if (node) {
            TNode* child = node->left;
            if (child) {
                for (;;) {
                    TNode* last = child;
                    child = child->left;
                    if (!child) {
                        return last;
                    }
                }
            }
            return node;
        }
        uintptr_t link = self->parent & ~(uintptr_t)1;
        if (link) {
            node = (TNode*)link;
            do {
                if (result) {
                    break;
                }
                if (node->left == self) {
                    result = node;
                } else {
                    self = node;
                    node = (TNode*)(node->parent & ~(uintptr_t)1);
                }
            } while (node);
        }
    }
    return result;
}
}   // namespace f4m_140001690

// @f4 0x140001700
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::   bstintrusiverbtree.h:45
namespace f4m_140001700 {
struct TNode {
    void* reserved0;
    void* reserved8;
    TNode* left;
    TNode* right;
    void* reserved20;
    uintptr_t parent;
};

TNode* BSTIntrusiveRBTree_Iterate_2(TNode* self) {
    TNode* result = nullptr;
    if (self) {
        TNode* node = self->right;
        if (node) {
            TNode* child = node->left;
            if (child) {
                for (;;) {
                    TNode* last = child;
                    child = child->left;
                    if (!child) {
                        return last;
                    }
                }
            }
            return node;
        }
        uintptr_t link = self->parent & ~(uintptr_t)1;
        if (link) {
            node = (TNode*)link;
            do {
                if (result) {
                    break;
                }
                if (node->left == self) {
                    result = node;
                } else {
                    self = node;
                    node = (TNode*)(node->parent & ~(uintptr_t)1);
                }
            } while (node);
        }
    }
    return result;
}
}   // namespace f4m_140001700

// @f4 0x140001770
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAIWorldLocation> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFix   bstscattertable.h:962
namespace f4m_140001770 {
extern "C" void BSFixedString_dtor(void* entry);

typedef void (*EntryCallback)(void* entry, void* value);

void BSTScatterTableBase_KillTable(void* self, EntryCallback callback, bool reset)
{
    uint8_t* object = static_cast<uint8_t*>(self);
    uint8_t*& storage = *reinterpret_cast<uint8_t**>(object + 0x198);
    uint32_t& count = *reinterpret_cast<uint32_t*>(object + 0x04);
    uint8_t* entry = storage;

    if (entry) {
        for (uint32_t remaining = count; remaining != 0;) {
            --remaining;
            uint64_t& occupied = *reinterpret_cast<uint64_t*>(entry + 0x10);
            if (occupied != 0) {
                callback(entry, entry + 0x08);
                occupied = 0;
                BSFixedString_dtor(entry);
            }
            entry += 0x18;
        }

        if (reset) {
            count = 0;
            storage = 0;
        }
    } else {
        count = 0;
    }

    const uint32_t remaining = count;
    *reinterpret_cast<uint32_t*>(object + 0x08) = remaining;
    *reinterpret_cast<uint32_t*>(object + 0x0c) = remaining;
}
}   // namespace f4m_140001770

// @f4 0x140001810
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSSta   bstintrusiverbtree.h:547
namespace f4m_140001810 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_2(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_2(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_140001810

// @f4 0x140001950
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::   bstintrusiverbtree.h:547
namespace f4m_140001950 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_3(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_4(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_3(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_4(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_140001950

// @f4 0x140001a90
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSSta   bstintrusiverbtree.h:547
namespace f4m_140001a90 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_2(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_3(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_2(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_140001a90

// @f4 0x140001bd0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::   bstintrusiverbtree.h:547
namespace f4m_140001bd0 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_4(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_3(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_4(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_4(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate_3(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_140001bd0

// @f4 0x140001d10
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSSta   bstintrusiverbtree.h:491
namespace f4m_140001d10 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_140001d10

// @f4 0x140001e60
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::   bstintrusiverbtree.h:491
namespace f4m_140001e60 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_2(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_140001e60

// @f4 0x140001fb0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSSta   bstintrusiverbtree.h:491
namespace f4m_140001fb0 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_3(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_140001fb0

// @f4 0x140002100
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::   bstintrusiverbtree.h:491
namespace f4m_140002100 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_4(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_140002100

// @f4 0x140002250
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSSta   bstintrusiverbtree.h:436
namespace f4m_140002250 {
struct TreeNode
{
    uintptr_t key;
    uintptr_t value;
    TreeNode* left;
    TreeNode* right;
    uintptr_t subtreeData;
    uintptr_t parentAndColor;

    TreeNode* Parent() const
    {
        return reinterpret_cast<TreeNode*>(parentAndColor & ~uintptr_t(1));
    }

    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uintptr_t>(parent);
    }
};

struct Tree
{
    TreeNode* root;
};

void BSTIntrusiveRBTree_Rotate_2(Tree* tree, TreeNode* pivot)
{
    TreeNode* replacement = pivot->right;
    TreeNode* parent = pivot->Parent();
    TreeNode* transferred = replacement->left;

    replacement->left = pivot;
    pivot->SetParent(replacement);
    pivot->right = transferred;
    if (transferred)
        transferred->SetParent(pivot);

    if (!parent)
        tree->root = replacement;
    else if (parent->left == pivot)
        parent->left = replacement;
    else
        parent->right = replacement;

    replacement->SetParent(parent);
}
}   // namespace f4m_140002250

// @f4 0x1400022c0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::   bstintrusiverbtree.h:436
namespace f4m_1400022c0 {
struct TaggedTreeNode {
    uintptr_t unknown00;
    uintptr_t unknown08;
    TaggedTreeNode* left;
    TaggedTreeNode* right;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft(TaggedTreeNode*& root, TaggedTreeNode* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNode* pivot = node->right;
    TaggedTreeNode* parent = reinterpret_cast<TaggedTreeNode*>(node->parentAndColor & ~colorMask);
    TaggedTreeNode* middle = pivot->left;

    pivot->left = node;
    node->parentAndColor &= colorMask;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    node->right = middle;
    if (middle) {
        middle->parentAndColor &= colorMask;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    if (!parent) {
        root = pivot;
    } else if (parent->left == node) {
        parent->left = pivot;
    } else {
        parent->right = pivot;
    }

    pivot->parentAndColor &= colorMask;
    pivot->parentAndColor |= reinterpret_cast<uintptr_t>(parent);
}
}   // namespace f4m_1400022c0

// @f4 0x140002330
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSSta   bstintrusiverbtree.h:436
namespace f4m_140002330 {
struct TreeNode {
    uint64_t unknown00[2];
    TreeNode* left;
    TreeNode* right;
    uint64_t unknown20;
    uintptr_t parentAndColor;
};

void RotateRight(TreeNode** root, TreeNode* node) // src: right rotation with a tagged parent pointer
{
    TreeNode* pivot = node->left;
    uintptr_t parent = node->parentAndColor;
    TreeNode* middle = pivot->right;

    pivot->right = node;
    node->parentAndColor &= 1;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    parent &= ~uintptr_t(1);
    node->left = middle;

    if (middle) {
        middle->parentAndColor &= 1;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    if (!parent) {
        *root = pivot;
    } else {
        TreeNode* parentNode = reinterpret_cast<TreeNode*>(parent);
        if (parentNode->right == node) {
            parentNode->right = pivot;
        } else {
            parentNode->left = pivot;
        }
    }

    pivot->parentAndColor &= 1;
    pivot->parentAndColor |= parent;
}
}   // namespace f4m_140002330

// @f4 0x1400023a0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::   bstintrusiverbtree.h:436
namespace f4m_1400023a0 {
struct TreeNode {
    uint64_t payload[2];
    TreeNode* left;
    TreeNode* right;
    uint64_t reserved;
    uintptr_t parentAndColor;
};

// src: supplied Fallout 4 1.10.163 executable disassembly
void BSTIntrusiveRBTree_Rotate_3(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    uintptr_t parentAndColor = node->parentAndColor;
    TreeNode* transferred = pivot->right;

    pivot->right = node;
    node->parentAndColor &= 1;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);

    uintptr_t parentBits = parentAndColor & ~uintptr_t(1);
    node->left = transferred;
    if (transferred) {
        transferred->parentAndColor &= 1;
        transferred->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    TreeNode* parent = reinterpret_cast<TreeNode*>(parentBits);
    if (!parent) {
        *root = pivot;
    } else if (parent->right == node) {
        parent->right = pivot;
    } else {
        parent->left = pivot;
    }

    pivot->parentAndColor &= 1;
    pivot->parentAndColor |= parentBits;
}
}   // namespace f4m_1400023a0

// @f4 0x140002410
// BGSSaveGameBuffer::SaveSimpleData<bool>   bgssavegamebuffer.h:147
namespace f4m_140002410 {
class ByteWriter_140002410
{
public:
    void BGSSaveGameBuffer_SaveSimpleData(uint8_t value);

    char pad00[8];
    uint8_t* data;              // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14
};

void BGSSaveGameBuffer_ExpandBuffer(ByteWriter_140002410* writer, uint32_t newCapacity);

// Appends one byte, growing the buffer when it is full.
void ByteWriter_140002410::BGSSaveGameBuffer_SaveSimpleData(uint8_t value)
{
    uint32_t newSize = size + 1;
    if (newSize > capacity)
        BGSSaveGameBuffer_ExpandBuffer(this, newSize);
    data[size] = value;
    size = newSize;
}
}   // namespace f4m_140002410

// @f4 0x140002460
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs,B   bsresourceentrycache.h:646
namespace f4m_140002460 {
// src: PC_PDB_2019 0x140002460 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts)

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (member, CAS, AtomicSet)
template <class T>
class BSTAtomicValue
{
public:
    T CAS(T aNewValue, T aCompareValue)
    {
        return _InterlockedCompareExchange((long*)&Value, aNewValue, aCompareValue);
    }
    void AtomicSet(T aValue) { _InterlockedExchange((long*)&Value, aValue); }

    T Value;
};

// src: PDB 1.10.155 (member, the constructor, Sleep)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}
    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

extern unsigned char DAT_1436cb110[4];

namespace BSStaticTriShapeDB
{
    struct DBTraits;
    struct CpuBuffer;
}

namespace BSResource
{
    // src: PDB 1.10.155 (enumerators)
    enum ResourceState
    {
        RS_NON_EXISTENT = 0,
        RS_SEARCHING = 0x10000000,
        RS_LOADING = 0x20000000,
        RS_AVAILABLE = 0x30000000,
        RS_RELEASING = 0x40000000,
        RS_FAILED = 0x50000000,
        RS_NOT_SEEN = 0x60000000,
        RS_DESTROYING = 0x70000000,
        RS_MASK = 0x70000000
    };

    // src: PDB 1.10.155 (enumerators)
    enum EntryCacheTryReleaseResult
    {
        ECTRR_SUCCESS = 0,
        ECTRR_NO_LOCK = 1,
        ECTRR_NO_RELEASE = 2,
        ECTRR_NOT_FOUND = 3
    };

    // src: PDB 1.10.155 (members)
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    // src: PDB 1.10.155 (member)
    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    // src: PDB 1.10.155 (members, CASCtrl, QNameID)
    struct EntryBase
    {
        unsigned int CASCtrl(unsigned int auiNewValue, unsigned int auiCompareValue)
        {
            return Ctrl.CAS(auiNewValue, auiCompareValue);
        }
        const ID& QNameID() const { return NameID; }

        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;  // 0C
        uint8_t unknown010[0x8];
    };

    // src: PDB 1.10.155 (members, QData)
    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry* pNext;  // 18
        T Data;        // 20
        unsigned int UserFlags;
    };

    struct DAP;

    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class Args, class Policy, unsigned int Count>
    struct EntryCacheTraits;

    template <class Traits>
    class REntryCache;

    typedef Entry<BSStaticTriShapeDB::CpuBuffer*,
                  EntryDBTraits<BSStaticTriShapeDB::DBTraits, EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs>
        CpuBufferEntry;

    typedef EntryCacheTraits<BSStaticTriShapeDB::CpuBuffer*,
                             EntryDBTraits<BSStaticTriShapeDB::DBTraits, EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs,
                             DAP, 64>
        CpuBufferCacheTraits;

    // src: PDB 1.10.155 (WRITE_MARK, members, QTombstone, ReleaseWriteCtrl, TryRelease)
    template <>
    class REntryCache<CpuBufferCacheTraits>
    {
    public:
        static const unsigned int WRITE_MARK = 0x80000000;

        template <class IsReleasable>
        EntryCacheTryReleaseResult TryRelease(CpuBufferEntry* apEntry, IsReleasable& arIsReleasable, bool abWaitLock);

    private:
        static CpuBufferEntry* QTombstone()
        {
            // The function-local static deadbeef (four bytes, DE AD BE EF), read through its placeholder because the
            // checker cannot bind it. src: PDB 1.10.155 (the static's name)
            return reinterpret_cast<CpuBufferEntry*>(DAT_1436cb110);
        }
        void ReleaseWriteCtrl()
        {
            _mm_mfence();
            Ctrl.AtomicSet(0);
        }

        BSTAtomicValue<volatile unsigned int> Ctrl;
        CpuBufferEntry** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        uint8_t unknown024[0x5C];
    };

    typedef REntryCache<CpuBufferCacheTraits> CpuBufferCache;

    typedef bool CpuBufferIsReleasable(const ID& arID, BSStaticTriShapeDB::CpuBuffer* const& arData);
}

namespace BSResource
{
    // src: PC_PDB_2019 0x140002460
    template <>
    EntryCacheTryReleaseResult CpuBufferCache::TryRelease<CpuBufferIsReleasable>(CpuBufferEntry* apEntry,
                                                                                CpuBufferIsReleasable& arIsReleasable,
                                                                                bool abWaitLock)
    {
        EntryCacheTryReleaseResult result = ECTRR_NO_LOCK;
        BSSafeSleep sleeper;
        bool retry = abWaitLock;
        do
        {
            if (Ctrl.CAS(WRITE_MARK, 0) == 0)
            {
                _mm_mfence();
                result = ECTRR_NO_RELEASE;
                if (arIsReleasable(apEntry->QNameID(), apEntry->QData()) && apEntry->CASCtrl(RS_DESTROYING, RS_RELEASING) == RS_RELEASING)
                {
                unsigned int count = TableSize;
                unsigned int mask = TableSize - 1;
                unsigned int index = apEntry->QNameID().uiFile & mask;
                result = ECTRR_NOT_FOUND;
                do
                {
                    CpuBufferEntry* pEntry = ppTable[index];
                    if (pEntry == apEntry)
                    {
                        ppTable[index] = QTombstone();
                        ++TombstoneCount;
                        --Active;
                        result = ECTRR_SUCCESS;
                        break;
                    }
                    if (!pEntry)
                        count = 1;
                    else
                        index = (index * 5 + 1) & mask;
                } while (--count != 0);
                }
                ReleaseWriteCtrl();
                retry = false;
            }
            else if (retry)
            {
                sleeper.Sleep();
            }
        } while (retry);
        return result;
    }
}
}   // namespace f4m_140002460

// @f4 0x140002580
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>   bsresourceentrycache.h:646
namespace f4m_140002580 {
// src: PC_PDB_2019 0x140002580 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts)

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (member, CAS, AtomicSet)
template <class T>
class BSTAtomicValue
{
public:
    T CAS(T aNewValue, T aCompareValue)
    {
        return _InterlockedCompareExchange((long*)&Value, aNewValue, aCompareValue);
    }
    void AtomicSet(T aValue) { _InterlockedExchange((long*)&Value, aValue); }

    T Value;
};

// src: PDB 1.10.155 (member, the constructor, Sleep)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}
    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

extern unsigned char DAT_1436cb104[4];

class BGSTerrainVisibilityData;

namespace BGSTerrainVisibilityDataDB
{
    struct DBTraits;
}

namespace BSResource
{
    // src: PDB 1.10.155 (enumerators)
    enum ResourceState
    {
        RS_NON_EXISTENT = 0,
        RS_SEARCHING = 0x10000000,
        RS_LOADING = 0x20000000,
        RS_AVAILABLE = 0x30000000,
        RS_RELEASING = 0x40000000,
        RS_FAILED = 0x50000000,
        RS_NOT_SEEN = 0x60000000,
        RS_DESTROYING = 0x70000000,
        RS_MASK = 0x70000000
    };

    // src: PDB 1.10.155 (enumerators)
    enum EntryCacheTryReleaseResult
    {
        ECTRR_SUCCESS = 0,
        ECTRR_NO_LOCK = 1,
        ECTRR_NO_RELEASE = 2,
        ECTRR_NOT_FOUND = 3
    };

    // src: PDB 1.10.155 (members)
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    // src: PDB 1.10.155 (member)
    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    // src: PDB 1.10.155 (members, CASCtrl, QNameID)
    struct EntryBase
    {
        unsigned int CASCtrl(unsigned int auiNewValue, unsigned int auiCompareValue)
        {
            return Ctrl.CAS(auiNewValue, auiCompareValue);
        }
        const ID& QNameID() const { return NameID; }

        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;  // 0C
        uint8_t unknown010[0x8];
    };

    // src: PDB 1.10.155 (members, QData)
    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry* pNext;  // 18
        T Data;        // 20
        unsigned int UserFlags;
    };

    struct DAP;

    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class Args, class Policy, unsigned int Count>
    struct EntryCacheTraits;

    template <class Traits>
    class REntryCache;

    typedef Entry<BGSTerrainVisibilityData*,
                  EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs>
        TerrainVisibilityEntry;

    typedef EntryCacheTraits<BGSTerrainVisibilityData*,
                             EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs,
                             DAP, 64>
        TerrainVisibilityCacheTraits;

    // src: PDB 1.10.155 (WRITE_MARK, members, QTombstone, ReleaseWriteCtrl, TryRelease)
    template <>
    class REntryCache<TerrainVisibilityCacheTraits>
    {
    public:
        static const unsigned int WRITE_MARK = 0x80000000;

        template <class IsReleasable>
        EntryCacheTryReleaseResult TryRelease(TerrainVisibilityEntry* apEntry, IsReleasable& arIsReleasable, bool abWaitLock);

    private:
        static TerrainVisibilityEntry* QTombstone()
        {
            // The function-local static deadbeef (four bytes, DE AD BE EF), read through its placeholder because the
            // checker cannot bind it. src: PDB 1.10.155 (the static's name)
            return reinterpret_cast<TerrainVisibilityEntry*>(DAT_1436cb104);
        }
        void ReleaseWriteCtrl()
        {
            _mm_mfence();
            Ctrl.AtomicSet(0);
        }

        BSTAtomicValue<volatile unsigned int> Ctrl;
        TerrainVisibilityEntry** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        uint8_t unknown024[0x5C];
    };

    typedef REntryCache<TerrainVisibilityCacheTraits> TerrainVisibilityCache;

    typedef bool TerrainVisibilityIsReleasable(const ID& arID, BGSTerrainVisibilityData* const& arData);
}

namespace BSResource
{
    // src: PC_PDB_2019 0x140002580
    template <>
    EntryCacheTryReleaseResult TerrainVisibilityCache::TryRelease<TerrainVisibilityIsReleasable>(TerrainVisibilityEntry* apEntry,
                                                                                TerrainVisibilityIsReleasable& arIsReleasable,
                                                                                bool abWaitLock)
    {
        EntryCacheTryReleaseResult result = ECTRR_NO_LOCK;
        BSSafeSleep sleeper;
        bool retry = abWaitLock;
        do
        {
            if (Ctrl.CAS(WRITE_MARK, 0) == 0)
            {
                _mm_mfence();
                result = ECTRR_NO_RELEASE;
                if (arIsReleasable(apEntry->QNameID(), apEntry->QData()) && apEntry->CASCtrl(RS_DESTROYING, RS_RELEASING) == RS_RELEASING)
                {
                unsigned int count = TableSize;
                unsigned int mask = TableSize - 1;
                unsigned int index = apEntry->QNameID().uiFile & mask;
                result = ECTRR_NOT_FOUND;
                do
                {
                    TerrainVisibilityEntry* pEntry = ppTable[index];
                    if (pEntry == apEntry)
                    {
                        ppTable[index] = QTombstone();
                        ++TombstoneCount;
                        --Active;
                        result = ECTRR_SUCCESS;
                        break;
                    }
                    if (!pEntry)
                        count = 1;
                    else
                        index = (index * 5 + 1) & mask;
                } while (--count != 0);
                }
                ReleaseWriteCtrl();
                retry = false;
            }
            else if (retry)
            {
                sleeper.Sleep();
            }
        } while (retry);
        return result;
    }
}
}   // namespace f4m_140002580

// @f4 0x1400026a0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BS   bsresourceentrycache.h:646
namespace f4m_1400026a0 {
// src: PC_PDB_2019 0x1400026a0 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts)

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (member, CAS, AtomicSet)
template <class T>
class BSTAtomicValue
{
public:
    T CAS(T aNewValue, T aCompareValue)
    {
        return _InterlockedCompareExchange((long*)&Value, aNewValue, aCompareValue);
    }
    void AtomicSet(T aValue) { _InterlockedExchange((long*)&Value, aValue); }

    T Value;
};

// src: PDB 1.10.155 (member, the constructor, Sleep)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}
    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

extern unsigned char DAT_1436cb108[4];

namespace BSPrecomputedVisibility
{
    class CellVisibilityData;
    namespace BSVisDB { struct DBTraits; }
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy>
class BSTSmartPointer { T* pointer; };
typedef BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount> CellVisibilityPtr;

namespace BSResource
{
    // src: PDB 1.10.155 (enumerators)
    enum ResourceState
    {
        RS_NON_EXISTENT = 0,
        RS_SEARCHING = 0x10000000,
        RS_LOADING = 0x20000000,
        RS_AVAILABLE = 0x30000000,
        RS_RELEASING = 0x40000000,
        RS_FAILED = 0x50000000,
        RS_NOT_SEEN = 0x60000000,
        RS_DESTROYING = 0x70000000,
        RS_MASK = 0x70000000
    };

    // src: PDB 1.10.155 (enumerators)
    enum EntryCacheTryReleaseResult
    {
        ECTRR_SUCCESS = 0,
        ECTRR_NO_LOCK = 1,
        ECTRR_NO_RELEASE = 2,
        ECTRR_NOT_FOUND = 3
    };

    // src: PDB 1.10.155 (members)
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    // src: PDB 1.10.155 (member)
    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    // src: PDB 1.10.155 (members, CASCtrl, QNameID)
    struct EntryBase
    {
        unsigned int CASCtrl(unsigned int auiNewValue, unsigned int auiCompareValue)
        {
            return Ctrl.CAS(auiNewValue, auiCompareValue);
        }
        const ID& QNameID() const { return NameID; }

        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;  // 0C
        uint8_t unknown010[0x8];
    };

    // src: PDB 1.10.155 (members, QData)
    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry* pNext;  // 18
        T Data;        // 20
        unsigned int UserFlags;
    };

    struct DAP;

    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class Args, class Policy, unsigned int Count>
    struct EntryCacheTraits;

    template <class Traits>
    class REntryCache;

    typedef Entry<CellVisibilityPtr,
                  EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs>
        CellVisibilityEntry;

    typedef EntryCacheTraits<CellVisibilityPtr,
                             EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs,
                             DAP, 64>
        CellVisibilityCacheTraits;

    // src: PDB 1.10.155 (WRITE_MARK, members, QTombstone, ReleaseWriteCtrl, TryRelease)
    template <>
    class REntryCache<CellVisibilityCacheTraits>
    {
    public:
        static const unsigned int WRITE_MARK = 0x80000000;

        template <class IsReleasable>
        EntryCacheTryReleaseResult TryRelease(CellVisibilityEntry* apEntry, IsReleasable& arIsReleasable, bool abWaitLock);

    private:
        static CellVisibilityEntry* QTombstone()
        {
            // The function-local static deadbeef (four bytes, DE AD BE EF), read through its placeholder because the
            // checker cannot bind it. src: PDB 1.10.155 (the static's name)
            return reinterpret_cast<CellVisibilityEntry*>(DAT_1436cb108);
        }
        void ReleaseWriteCtrl()
        {
            _mm_mfence();
            Ctrl.AtomicSet(0);
        }

        BSTAtomicValue<volatile unsigned int> Ctrl;
        CellVisibilityEntry** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        uint8_t unknown024[0x5C];
    };

    typedef REntryCache<CellVisibilityCacheTraits> CellVisibilityCache;

    typedef bool CellVisibilityIsReleasable(const ID& arID, CellVisibilityPtr const& arData);
}

namespace BSResource
{
    // src: PC_PDB_2019 0x1400026a0
    template <>
    EntryCacheTryReleaseResult CellVisibilityCache::TryRelease<CellVisibilityIsReleasable>(CellVisibilityEntry* apEntry,
                                                                                CellVisibilityIsReleasable& arIsReleasable,
                                                                                bool abWaitLock)
    {
        EntryCacheTryReleaseResult result = ECTRR_NO_LOCK;
        BSSafeSleep sleeper;
        bool retry = abWaitLock;
        do
        {
            if (Ctrl.CAS(WRITE_MARK, 0) == 0)
            {
                _mm_mfence();
                result = ECTRR_NO_RELEASE;
                if (arIsReleasable(apEntry->QNameID(), apEntry->QData()) && apEntry->CASCtrl(RS_DESTROYING, RS_RELEASING) == RS_RELEASING)
                {
                unsigned int count = TableSize;
                unsigned int mask = TableSize - 1;
                unsigned int index = apEntry->QNameID().uiFile & mask;
                result = ECTRR_NOT_FOUND;
                do
                {
                    CellVisibilityEntry* pEntry = ppTable[index];
                    if (pEntry == apEntry)
                    {
                        ppTable[index] = QTombstone();
                        ++TombstoneCount;
                        --Active;
                        result = ECTRR_SUCCESS;
                        break;
                    }
                    if (!pEntry)
                        count = 1;
                    else
                        index = (index * 5 + 1) & mask;
                } while (--count != 0);
                }
                ReleaseWriteCtrl();
                retry = false;
            }
            else if (retry)
            {
                sleeper.Sleep();
            }
        } while (retry);
        return result;
    }
}
}   // namespace f4m_1400026a0

// @f4 0x1400027c0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs,BSResource::DAP,64> >::TryRel   bsresourceentrycache.h:646
namespace f4m_1400027c0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

template <class T>
class BSTAtomicValue
{
public:
    T CAS(T aNewValue, T aCompareValue)
    {
        return _InterlockedCompareExchange((long*)&Value, aNewValue, aCompareValue);
    }
    void AtomicSet(T aValue) { _InterlockedExchange((long*)&Value, aValue); }

    T Value;
};

class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}
    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

extern unsigned char DAT_1436cb10c[4];

namespace BGSCombinedCellGeometryDB
{
    struct DBTraits;
    struct Data;
}

namespace BSResource
{
    enum ResourceState
    {
        RS_NON_EXISTENT = 0,
        RS_SEARCHING = 0x10000000,
        RS_LOADING = 0x20000000,
        RS_AVAILABLE = 0x30000000,
        RS_RELEASING = 0x40000000,
        RS_FAILED = 0x50000000,
        RS_NOT_SEEN = 0x60000000,
        RS_DESTROYING = 0x70000000,
        RS_MASK = 0x70000000
    };

    enum EntryCacheTryReleaseResult
    {
        ECTRR_SUCCESS = 0,
        ECTRR_NO_LOCK = 1,
        ECTRR_NO_RELEASE = 2,
        ECTRR_NOT_FOUND = 3
    };

    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    struct EntryBase
    {
        unsigned int CASCtrl(unsigned int auiNewValue, unsigned int auiCompareValue)
        {
            return Ctrl.CAS(auiNewValue, auiCompareValue);
        }
        const ID& QNameID() const { return NameID; }

        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;
        uint8_t unknown010[0x8];
    };

    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry* pNext;
        T Data;
        unsigned int UserFlags;
    };

    struct DAP;

    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class Args, class Policy, unsigned int Count>
    struct EntryCacheTraits;

    template <class Traits>
    class REntryCache;

    typedef Entry<BGSCombinedCellGeometryDB::Data*,
                  EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>
        CombinedCellDataEntry;

    typedef EntryCacheTraits<BGSCombinedCellGeometryDB::Data*,
                             EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs,
                             DAP, 64>
        CombinedCellDataCacheTraits;

    template <>
    class REntryCache<CombinedCellDataCacheTraits>
    {
    public:
        static const unsigned int WRITE_MARK = 0x80000000;

        template <class IsReleasable>
        EntryCacheTryReleaseResult TryRelease(CombinedCellDataEntry* apEntry, IsReleasable& arIsReleasable, bool abWaitLock);

    private:
        static CombinedCellDataEntry* QTombstone()
        {
            return reinterpret_cast<CombinedCellDataEntry*>(DAT_1436cb10c);
        }
        void ReleaseWriteCtrl()
        {
            _mm_mfence();
            Ctrl.AtomicSet(0);
        }

        BSTAtomicValue<volatile unsigned int> Ctrl;
        CombinedCellDataEntry** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        uint8_t unknown024[0x5C];
    };

    typedef REntryCache<CombinedCellDataCacheTraits> CombinedCellDataCache;

    typedef bool CombinedCellDataIsReleasable(const ID& arID, BGSCombinedCellGeometryDB::Data* arData);
}

namespace BSResource
{
    template <>
    EntryCacheTryReleaseResult CombinedCellDataCache::TryRelease<CombinedCellDataIsReleasable>(CombinedCellDataEntry* apEntry,
                                                                                CombinedCellDataIsReleasable& arIsReleasable,
                                                                                bool abWaitLock)
    {
        EntryCacheTryReleaseResult result = ECTRR_NO_LOCK;
        BSSafeSleep sleeper;
        bool retry = abWaitLock;
        do
        {
            if (Ctrl.CAS(WRITE_MARK, 0) == 0)
            {
                _mm_mfence();
                result = ECTRR_NO_RELEASE;
                if (arIsReleasable(apEntry->QNameID(), apEntry->QData()) && apEntry->CASCtrl(RS_DESTROYING, RS_RELEASING) == RS_RELEASING)
                {
                unsigned int count = TableSize;
                unsigned int mask = TableSize - 1;
                unsigned int index = apEntry->QNameID().uiFile & mask;
                result = ECTRR_NOT_FOUND;
                do
                {
                    CombinedCellDataEntry* pEntry = ppTable[index];
                    if (pEntry == apEntry)
                    {
                        ppTable[index] = QTombstone();
                        ++TombstoneCount;
                        --Active;
                        result = ECTRR_SUCCESS;
                        break;
                    }
                    if (!pEntry)
                        count = 1;
                    else
                        index = (index * 5 + 1) & mask;
                } while (--count != 0);
                }
                ReleaseWriteCtrl();
                retry = false;
            }
            else if (retry)
            {
                sleeper.Sleep();
            }
        } while (retry);
        return result;
    }
}
}   // namespace f4m_1400027c0

// @f4 0x140002900
// BSAutoLock<BSNonReentrantSpinLock,BSAutoLockDefaultPolicy>::BSAutoLock<BSNonReentrantSpinLock,BSAutoLockDefaultPolicy>   bsautolock.h:99
namespace f4m_140002900 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// src: supplied disassembly
long** AcquireSleepLock(long** guard, long* lock)
{
    unsigned int attempts = 0;
    *guard = lock;

    while (_InterlockedCompareExchange(lock, 1, 0) != 0) {
        unsigned long delay;
        if (attempts < 10000) {
            ++attempts;
            delay = 0;
        } else {
            delay = 1;
        }
        Sleep(delay);
    }

    _mm_mfence();
    return guard;
}
}   // namespace f4m_140002900

// @f4 0x140002b00
// BShkbHkxDB::DBTraits::ArgsType::ArgsType   bshkbhkxdb.h:137
namespace f4m_140002b00 {
// Slot filled from a shared text body.
struct TextSlotBody
{
    void* data;   // +0x00
};

// Object whose text slot sits at +0x08.
struct TextSlotOwner
{
    void*       unk00;   // +0x00
    TextSlotBody text;   // +0x08
};

void* BShkbHkxDBUtils_QhkxDBDataName();
void BSFixedString_ctor(TextSlotBody* slot, void* source);

// Points the object's text slot at the shared body and hands the object back.
TextSlotOwner* DBTraits_ArgsType_ctor(TextSlotOwner* self)
{
    self->unk00 = 0;
    BSFixedString_ctor(&self->text, BShkbHkxDBUtils_QhkxDBDataName());
    return self;
}
}   // namespace f4m_140002b00

// @f4 0x140002b50
// BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:432
namespace f4m_140002b50 {
// Shared string body: the constructor points this at the interned text.
struct InternedText
{
    void* data;   // +0x00
};

// Object whose name is the shared text at +0x18.
struct NamedTextOwner
{
    void*        unk00;   // +0x00
    void*        unk08;   // +0x08
    void*        unk10;   // +0x10
    InternedText name;    // +0x18
};

void BSFixedString_ctor_2(InternedText* text, const char* source);

// Names the object with the given text and hands it back.
NamedTextOwner* EntryDBTraits_CArgs_ctor(NamedTextOwner* self, const char* name)
{
    BSFixedString_ctor_2(&self->name, name);
    return self;
}
}   // namespace f4m_140002b50

// @f4 0x140002b70
// BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:432
namespace f4m_140002b70 {
extern "C" {
void* BShkbHkxDBUtils_QhkxDBDataName(void* self);
void BSFixedString_ctor(void* member, void* value);
void BSFixedString_ctor_2(void* member);
}

void* FUN_Unknown(void* self)
{
    uint8_t* object = static_cast<uint8_t*>(self);
    *reinterpret_cast<uint64_t*>(object) = 0;
    void* value = BShkbHkxDBUtils_QhkxDBDataName(self);
    BSFixedString_ctor(object + 8, value);
    BSFixedString_ctor_2(object + 0x10);
    return self;
}
}   // namespace f4m_140002b70

// @f4 0x140002cb0
// BSAutoLock<BSNonReentrantSpinLock,BSAutoLockDefaultPolicy>::~BSAutoLock<BSNonReentrantSpinLock,BSAutoLockDefaultPolicy>   bsautolock.h:144
namespace f4m_140002cb0 {
struct ScopedFlag
{
    long* flag;
};

// Releases the held flag, if any: a full fence, then the flag is cleared atomically.
void BSAutoLock_dtor(ScopedFlag* scope)
{
    long* flag = scope->flag;
    if (flag)
    {
        _mm_mfence();
        _InterlockedExchange(flag, 0);
    }
}
}   // namespace f4m_140002cb0

// @f4 0x140002cd0
// BSAutoLockDefaultPolicy<BSNonReentrantSpinLock>::~BSAutoLockDefaultPolicy<BSNonReentrantSpinLock>   bsautolock.h:50
namespace f4m_140002cd0 {
// Empty function. // src: reasoned name

void __stdcall NoOp()
{
}
}   // namespace f4m_140002cd0

// @f4 0x140002ce0
// BSTFactoryManager<BSFixedString,IBSTCreator<IAIWorldLocation>,16,BSTSingletonImplicit>::~BSTFactoryManager<BSFixedString,IBSTCreator<IAIWorldLocation>,16,BSTSingletonImplicit>
namespace f4m_140002ce0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor(void*);

void BSTFactoryManager_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor(&apArg1->m8);
}
}   // namespace f4m_140002ce0

// @f4 0x140002cf0
// BSTHashMap<BSFixedString,IBSTCreator<IAIWorldLocation> const *,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IAIWorldLocation> const *,16,BSTScatterTableDefaultHashPolicy>::ScatterTableType>::~BSTHas   bsthashmap.h:460
namespace f4m_140002cf0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor(void*);

void BSTHashMap_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor(&apArg1->m8);
}
}   // namespace f4m_140002cf0

// @f4 0x140002d00
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,IBSTCreator<IAIWorldLocation> const *,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IAIWorldLocation> const *,16,BSTScatterTableDefaultHashPolicy>::Scatt   bsthashmap.h:163
namespace f4m_140002d00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor(void*);

void BSTHashMapBase_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor(&apArg1->m8);
}
}   // namespace f4m_140002d00

// @f4 0x140002d10
// BSTScatterTable<BSFixedString,IBSTCreator<IAIWorldLocation> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IAIWorldLocation> co
namespace f4m_140002d10 {
extern "C" void BSTScatterTableBase_dtor();

// src: PC_PDB_2019 0x140002d10
void BSTScatterTable_dtor()
{
    BSTScatterTableBase_dtor();
}
}   // namespace f4m_140002d10

// @f4 0x140002d20
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAIWorldLocation> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFix   bstscattertable.h:1024
namespace f4m_140002d20 {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

struct Entry_140002d20 {
    BSFixedString key;
    uint64_t unk08;
    void* ptr10;
};

extern "C" void BSTScatterTableKernel_NoOpFunctor(Entry_140002d20* entry, uint64_t* out);

struct Map_140002d20 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[49];
    Entry_140002d20* items;

    void BSTScatterTableBase_dtor();
};

void Map_140002d20::BSTScatterTableBase_dtor() {
    Entry_140002d20* cur = items;
    if (cur != nullptr) {
        uint32_t n = count;
        if (n != 0) {
            do {
                --n;
                if (cur->ptr10 != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor(cur, &cur->unk08);
                    cur->ptr10 = nullptr;
                    cur->key.~BSFixedString();
                }
                ++cur;
            } while (n != 0);
        }
        count = 0;
        unk08 = 0;
        items = nullptr;
        unk0c = 0;
    } else {
        count = 0;
        unk08 = 0;
        unk0c = 0;
    }
}
}   // namespace f4m_140002d20

// @f4 0x140002e10
// BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_140002e10 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void BSPrecomputedVisibility_CellVisibilityData_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BSPrecomputedVisibility_CellVisibilityData_dtor(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
}   // namespace f4m_140002e10

// @f4 0x140002ef0
// BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSResource::EntryDB   bsresourceentry.h:148
namespace f4m_140002ef0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Ref-counted block; its count word sits first and the rest is owned by the
// release helper of this unit.
struct RefCountedBlock;

// The count word itself.
struct RefCountRoot
{
    volatile long value;
};

// Object holding the block pointer at +0x20.
struct BlockHolder20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCountedBlock* block20;
};

void BSPrecomputedVisibility_CellVisibilityData_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);
void BSResource_EntryBase_dtor(void* object);

// Drops the held block, then runs the second half of the release.
void BSResource_Entry_dtor(BlockHolder20* holder)
{
    {
        RefCountedBlock* object = holder->block20;
        if (object != nullptr && _InterlockedDecrement(&((RefCountRoot*)object)->value) == 0)
        {
            BSPrecomputedVisibility_CellVisibilityData_dtor(object);

            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

            MemoryManager_Deallocate(&DAT_1438cc980, object, false);
        }
    }

    void* object = holder;
    BSResource_EntryBase_dtor(object);
}
}   // namespace f4m_140002ef0

// @f4 0x140002f60
// BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs>,BSResource:   bsresourceentrydb.h:351
namespace f4m_140002f60 {
namespace BSStaticTriShapeDB {
    struct CpuBuffer;
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

typedef BSResource::Entry<BSStaticTriShapeDB::CpuBuffer*, BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits, BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs> CpuBufferEntry;

namespace BSResource {
    template <> class EntryDB<BSStaticTriShapeDB::DBTraits> {
    public:
        uint8_t unk000[0x240700];
        EntryQueue<CpuBufferEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>* DAT_1438ccfd8;

// src: PC_PDB_2019 0x140002f60
template <>
BSResource::RHandleType<CpuBufferEntry, BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::~RHandleType() {
    CpuBufferEntry* pEntry = this->pEntry;
    if (pEntry) {
        BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>* pDB = DAT_1438ccfd8;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry)) {
            // The ring slot before the current one; kept as add/and like the shipped code.
            const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
            pDB->aQueues[ruiPrev & 511].Push(pEntry);
        }
    }
}
}   // namespace f4m_140002f60

// @f4 0x140002fc0
// BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::EntryDB<BShkbHkxDB::DBTrait   bsresourceentrydb.h:351
namespace f4m_140002fc0 {
// src: PC_PDB_2019 0x140002fc0

struct PendingQueue { uint8_t pad[0x18]; };
struct HandleEntry {
    uint8_t pad[0x22700];
    PendingQueue queues[0x20];
    volatile uint32_t counter;
};
extern HandleEntry* DAT_1438ccfd0;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);
void BSResource_EntryQueue_Push(PendingQueue* queue, void* entry);
struct BlockLink { void* block; };

void BSResource_RHandleType_dtor(BlockLink* link) {
    void* block = link->block;
    if (!block) return;
    HandleEntry* base = DAT_1438ccfd0;
    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(block)) {
        uint32_t idx = base->counter + 0x1f;
        idx &= 0x1f;
        BSResource_EntryQueue_Push(&base->queues[idx], block);
    }
}
}   // namespace f4m_140002fc0

// @f4 0x140003060
// BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs::~CArgs   bsresourceentrydb.h:442
namespace f4m_140003060 {
// Reference slot released by the shared ref-counted release routine.
struct RefSlot
{
    void* pointer;   // +0x00
};

// Object holding two released slots at +0x08 and +0x10.
struct RefSlotHolder
{
    void*   unk00;    // +0x00
    RefSlot first;    // +0x08
    RefSlot second;   // +0x10
};

void BSFixedString_dtor(RefSlot* slot);

// Releases both held references, the second one in tail position.
void EntryDBTraits_CArgs_dtor(RefSlotHolder* self)
{
    BSFixedString_dtor(&self->second);
    return BSFixedString_dtor(&self->first);
}
}   // namespace f4m_140003060

// @f4 0x1400030d0
// operator new   newoverloads.inl:111
namespace f4m_1400030d0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: initializes the memory manager and passes the requested byte count to its allocator.
void* AllocateDefaultAlignedBytes(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}
}   // namespace f4m_1400030d0

// @f4 0x140003110
// operator delete   newoverloads.inl:121
namespace f4m_140003110 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

// src: uses the global memory manager's deallocator with the aligned flag clear.
void FreeDefaultAlignedAllocation(void* allocation)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, allocation, false);
}
}   // namespace f4m_140003110

// @f4 0x140003180
// BShkbHkxDB::DBTraits::ArgsType::operator=   bshkbhkxdb.h:147
namespace f4m_140003180 {
// Reference-counted pointer member: its assignment operator keeps the count in
// the header ahead of the pointee.
struct RefPtr {
    void* pointee;
};

// Assigns the reference-counted pointer member at offset 8 from another object.
void BSFixedString_op_assign(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

// Copy assignment: copies the first member and assigns the counted pointer.
RefCountedHolder* DBTraits_ArgsType_op_assign(RefCountedHolder* self, const RefCountedHolder* rhs)
{
    self->unk00 = rhs->unk00;
    BSFixedString_op_assign(&self->unk08, &rhs->unk08);
    return self;
}
}   // namespace f4m_140003180

// @f4 0x1400031b0
// BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs::operator=   bsresourceentrydb.h:444
namespace f4m_1400031b0 {
// A counted pointer to a shared object; it is declared and defined in the unit.
struct RefPtr;

// The shape of the counted pointer's assignment routine.
typedef void RefAssignFn(RefPtr* self, const RefPtr* rhs);
extern RefAssignFn BSFixedString_op_assign;

// The payload of a shared record: a small POD head followed by a counted
// pointer to the shared body.
struct SharedRecord {
    int64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint8_t unk14;
    void* unk18;
};

// Copy assignment: the POD head is copied field by field and the counted
// pointer at 0x18 is assigned.
SharedRecord* EntryDBTraits_CArgs_op_assign(SharedRecord* self, const SharedRecord* rhs)
{
    self->unk00 = rhs->unk00;
    self->unk08 = rhs->unk08;
    self->unk0c = rhs->unk0c;
    self->unk10 = rhs->unk10;
    self->unk14 = rhs->unk14;
    BSFixedString_op_assign((RefPtr*)&self->unk18, (const RefPtr*)&rhs->unk18);
    return self;
}
}   // namespace f4m_1400031b0

// @f4 0x1400031f0
// BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs::operator=   bsresourceentrydb.h:444
namespace f4m_1400031f0 {
// A counted pointer to a shared object; it is declared and defined in the unit.
struct RefPtr;

// The shape of the counted pointer's assignment routine.
typedef void RefAssignFn(RefPtr* self, const RefPtr* rhs);
extern RefAssignFn BSFixedString_op_assign;

// A record with two counted pointers.
struct RefPair {
    int64_t unk00;
    void* unk08;
    void* unk10;
};

// Copy assignment: the leading word is copied and both counted pointers are
// assigned one after the other.
RefPair* EntryDBTraits_CArgs_op_assign_2(RefPair* self, const RefPair* rhs)
{
    self->unk00 = rhs->unk00;
    BSFixedString_op_assign((RefPtr*)&self->unk08, (const RefPtr*)&rhs->unk08);
    BSFixedString_op_assign((RefPtr*)&self->unk10, (const RefPtr*)&rhs->unk10);
    return self;
}
}   // namespace f4m_1400031f0

// @f4 0x140003270
// BSFixedString::operator char const *   bsfixedstring.h:85
namespace f4m_140003270 {
class BSFixedString;

const char* BSFixedString_QString(const BSFixedString* text);

// src: Reasoned from the node name passed to the MeatCuff_%s formatter.
const char* GetFixedStringData(const BSFixedString* text)
{
    return BSFixedString_QString(text);
}
}   // namespace f4m_140003270

// @f4 0x140003280
// BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>::operator->   bstsmartpointer.h:255
namespace f4m_140003280 {
// Returns the pointer stored in the first slot of the object.
void *BSTSmartPointer_op_arrow(void **ppValue)
{
    return *ppValue;
}
}   // namespace f4m_140003280

// @f4 0x140003290
// BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTr   bsresourcestreamer.h:106
namespace f4m_140003290 {
struct TEntry {
    uintptr_t first;
    uintptr_t second;
};

bool StreamerTraits_StreamRequestKey_op_less(TEntry** a, TEntry** b) {
    TEntry* y = *b;
    TEntry* x = *a;
    return ((x->second < y->second) & (x->first == y->first)) | (x->first < y->first);
}
}   // namespace f4m_140003290

// @f4 0x1400032c0
// BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::   bsresourcestreamer.h:106
namespace f4m_1400032c0 {
struct Range
{
    const void* first;
    const void* second;
};

bool StreamerTraits_StreamRequestKey_op_less_2(Range** a, Range** b)
{
    Range* y = *b;
    Range* x = *a;
    return ((x->second < y->second) & (x->first == y->first)) | (x->first < y->first);
}
}   // namespace f4m_1400032c0

// @f4 0x1400032f0
// BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTr   bsresourcestreamer.h:101
namespace f4m_1400032f0 {
struct Range
{
    const void* first;
    const void* second;
};

bool StreamerTraits_StreamRequestKey_op_greater(Range** a, Range** b)
{
    Range* y = *b;
    Range* x = *a;
    return ((x->second > y->second) & (x->first == y->first)) | (x->first > y->first);
}
}   // namespace f4m_1400032f0

// @f4 0x140003320
// BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::   bsresourcestreamer.h:101
namespace f4m_140003320 {
struct Range
{
    const void* first;
    const void* second;
};

bool StreamerTraits_StreamRequestKey_op_greater_2(Range** a, Range** b)
{
    Range* y = *b;
    Range* x = *a;
    return ((x->second > y->second) & (x->first == y->first)) | (x->first > y->first);
}
}   // namespace f4m_140003320

// @f4 0x140003350
// BSTScatterTableEntry<BSFixedString,IBSTCreator<IAIWorldLocation> const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140003350 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Reference slot released by the shared release routine; it sits at the start
// of the block freed below.
struct RefSlot;

typedef void RefReleaseFn(RefSlot* slot);
extern RefReleaseFn BSFixedString_dtor;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

// Head of the block being released: the slot first, then the field at +0x10
// that is cleared before the release.
struct ReleasedBlockHead
{
    void*    unk00;
    void*    unk08;
    uint64_t unk10;
};

// Clears the block pointer and releases the block through the default
// allocator when the low flag bit is set.
ReleasedBlockHead* BSTScatterTableEntry_scalar_deleting_destructor(ReleasedBlockHead* object, int flags)
{
    object->unk10 = 0;
    BSFixedString_dtor((RefSlot*)object);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }

    return object;
}
}   // namespace f4m_140003350

// @f4 0x1400033b0
// BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs>::`scalar deleting destructor'
namespace f4m_1400033b0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

// Releases a block through the default allocator when the low flag bit is set.
void* BSResource_Entry_scalar_deleting_destructor(void* object, int flags)
{
    BSResource_EntryBase_dtor(object);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }

    return object;
}
}   // namespace f4m_1400033b0

// @f4 0x140003410
// BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs>::`scalar deleting destru
namespace f4m_140003410 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

// Releases a block through the default allocator when the low flag bit is set.
void* BSResource_Entry_scalar_deleting_destructor_2(void* object, int flags)
{
    BSResource_EntryBase_dtor(object);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }

    return object;
}
}   // namespace f4m_140003410

// @f4 0x140003470
// BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>::`scalar deleting destructor'
namespace f4m_140003470 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

// Releases a block through the default allocator when the low flag bit is set.
void* BSResource_Entry_scalar_deleting_destructor_3(void* object, int flags)
{
    BSResource_EntryBase_dtor(object);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }

    return object;
}
}   // namespace f4m_140003470

// @f4 0x1400034d0
// BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSResource::EntryDB
namespace f4m_1400034d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSPrecomputedVisibility_CellVisibilityData_dtor(long* object);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* object, bool aligned);
void BSResource_EntryBase_dtor(void* self);
}

void* BSResource_Entry_scalar_deleting_destructor_4(void* self, uint32_t flags)
{
    long* object = *reinterpret_cast<long**>(static_cast<uint8_t*>(self) + 0x20);
    if (object && _InterlockedDecrement(object) == 0) {
        BSPrecomputedVisibility_CellVisibilityData_dtor(object);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }

    BSResource_EntryBase_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }

    return self;
}
}   // namespace f4m_1400034d0

// @f4 0x140003580
// BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs::`scalar deleting destructor'
namespace f4m_140003580 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void BSResource_EntryBase_dtor(void*);
void BSPrecomputedVisibility_CellVisibilityData_dtor(void*);
void BSFixedString_dtor(void*);
void BSFixedString_op_assign(void*, void*);

struct S { char pad[0x18]; uint64_t f18; };
void* EntryDBTraits_CArgs_scalar_deleting_destructor(S* self, uint32_t flags)
{
    BSFixedString_dtor(&self->f18);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140003580

// @f4 0x1400035e0
// BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs::`scalar deleting destructor'
namespace f4m_1400035e0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void BSResource_EntryBase_dtor(void*);
void BSPrecomputedVisibility_CellVisibilityData_dtor(void*);
void BSFixedString_dtor(void*);
void BSFixedString_op_assign(void*, void*);

struct S { char pad[8]; uint64_t f08; uint64_t f10; };
void* EntryDBTraits_CArgs_scalar_deleting_destructor_2(S* self, uint32_t flags)
{
    BSFixedString_dtor(&self->f10);
    BSFixedString_dtor(&self->f08);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1400035e0

// @f4 0x140003650
// BSPrecomputedVisibility::CellVisibilityData::`scalar deleting destructor'
namespace f4m_140003650 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSPrecomputedVisibility_CellVisibilityData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSPrecomputedVisibility_CellVisibilityData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSPrecomputedVisibility_CellVisibilityData_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140003650

// @f4 0x1400036b0
// IAIWorldLocation::`scalar deleting destructor'
namespace f4m_1400036b0 {
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation() {}

    IAIWorldLocation* IAIWorldLocation_scalar_deleting_destructor(uint32_t deleteFlags);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

IAIWorldLocation* IAIWorldLocation::IAIWorldLocation_scalar_deleting_destructor(uint32_t deleteFlags)
{
    IAIWorldLocation::~IAIWorldLocation();
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400036b0

// @f4 0x140003700
// `vector destructor iterator'
namespace f4m_140003700 {
typedef void (*ElementDestructor)(void* element);

void vector_destructor_iterator(void* elements, size_t elementSize, int32_t count, ElementDestructor destroy)
{
    char* end = static_cast<char*>(elements) + count * elementSize;
    while (--count >= 0)
    {
        end -= elementSize;
        destroy(end);
    }
}
}   // namespace f4m_140003700

// @f4 0x140003780
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>    bsresourcestreamer.h:365
namespace f4m_140003780 {
extern "C" void BSFixedString_op_assign(void* destination, const void* source);

void* BSResource_Streamer_AcquireEntry(uint8_t* base, uint8_t* entry, uint8_t* destination)
{
    void** slot = reinterpret_cast<void**>(entry + 0x38);
    void* value = *slot;

    const uint32_t index = static_cast<uint32_t>(((entry - base) - 0x40000) >> 6);
    const size_t offset = (static_cast<size_t>(index) + 0xe020) << 5;

    *reinterpret_cast<uint64_t*>(destination) =
        *reinterpret_cast<const uint64_t*>(base + offset);
    *reinterpret_cast<uint32_t*>(destination + 0x08) =
        *reinterpret_cast<const uint32_t*>(base + offset + 0x08);
    *reinterpret_cast<uint32_t*>(destination + 0x0c) =
        *reinterpret_cast<const uint32_t*>(base + offset + 0x0c);
    *reinterpret_cast<uint32_t*>(destination + 0x10) =
        *reinterpret_cast<const uint32_t*>(base + offset + 0x10);
    destination[0x14] = base[offset + 0x14];

    BSFixedString_op_assign(destination + 0x18, base + 0x18 + offset);
    *slot = 0;
    return value;
}
}   // namespace f4m_140003780

// @f4 0x140003800
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::EntryD   bsresourcestreamer.h:365
namespace f4m_140003800 {
void BSFixedString_op_assign(void* dst, const void* src);

unsigned __int64 BSResource_Streamer_AcquireEntry_2(char* base, char* elem, char* out) {
    unsigned __int64 old = *(unsigned __int64*)(elem + 0x38);
    unsigned __int64 idx = (unsigned int)(((elem - base - 0x4000) >> 6));
    char* rec = base + idx * 24;
    *(unsigned __int64*)out = *(unsigned __int64*)(rec + 0x1c400);
    BSFixedString_op_assign(out + 8, rec + 0x1c408);
    BSFixedString_op_assign(out + 0x10, rec + 0x1c410);
    *(unsigned __int64*)(elem + 0x38) = 0;
    return old;
}
}   // namespace f4m_140003800

// @f4 0x140003890
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResourc   bstlocklessqueue.h:218
namespace f4m_140003890 {
template <class T, uint32_t N>
class LockFreeRing
{
public:
	void BSTLocklessQueue_PtrMultiProdCons_Add(T* a_item);

	T*            slots[N];       // 00000
	uint8_t       pad0[0x80];     // 40000
	volatile long readIndex;      // 40080
	uint8_t       pad[0x7C];
	volatile long commitIndex;    // +0x100
	uint8_t       pad2[0x7C];
	volatile long writeIndex;     // +0x180
};

struct RingItem;

template <>
void LockFreeRing<RingItem, 0x8000>::BSTLocklessQueue_PtrMultiProdCons_Add(RingItem* a_item)
{
	long index = writeIndex;
	for (;;) {
		long next = index + 1;
		if (((readIndex ^ next) & 0x7FFF) == 0) {
			Sleep(0);
			index = writeIndex;
			continue;
		}
		if (_InterlockedCompareExchange(&writeIndex, next, index) == index)
			break;
		index = writeIndex;
	}
	slots[index & 0x7FFF] = a_item;
	long commit = commitIndex;
	while (slots[commit & 0x7FFF]) {
		if (commitIndex == writeIndex)
			break;
		if (_InterlockedCompareExchange(&commitIndex, commit + 1, commit) != commit)
			break;
		commit = commitIndex;
	}
}
}   // namespace f4m_140003890

// @f4 0x140003960
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxD   bstlocklessqueue.h:218
namespace f4m_140003960 {
// src: PC_PDB_2019 0x140003960

typedef struct
{
    void*    m_slots[2048];
    char     pad0[0x80];
    volatile long m_tail;
    char     pad1[0x7c];
    volatile long m_outHead;
    char     pad2[0x7c];
    volatile long m_head;
    char     pad3[0x80];
} AddQueue;

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_2(AddQueue* q, void* apElement)
{
    AddQueue& self = *q;
    long head = self.m_head;
    for (;;)
    {
        long next = head + 1;
        if (((self.m_tail ^ next) & 0x7ff) == 0)
        {
            Sleep(0);
            head = self.m_head;
            continue;
        }
        if (_InterlockedCompareExchange((long*)&self.m_head, next, head) == head)
            break;
        head = self.m_head;
    }
    self.m_slots[head & 0x7ff] = apElement;
    long outHead = self.m_outHead;
    while (self.m_slots[outHead & 0x7ff] != 0)
    {
        if (self.m_outHead == self.m_head)
            break;
        if (_InterlockedCompareExchange((long*)&self.m_outHead, outHead + 1, outHead) != outHead)
            break;
        outHead = self.m_outHead;
    }
}
}   // namespace f4m_140003960

// @f4 0x140003b00
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> > >::CallFactoryCreate   bsresourceentrydb.h:615
namespace f4m_140003b00 {
// The record whose member at +0x20 is handed on.
struct Record03b00
{
	void* unk00;     // 00
	void* unk08;     // 08
	void* unk10;     // 10
	void* unk18;     // 18
	void* m_member;  // 20
};

// The first argument: a handle passed by value, with a destructor; this callback does not use it.
struct Context03b00
{
	void* m_value;  // 00

	~Context03b00() {}
};

void BSStaticTriShapeDB_DBTraits_Create(void* a_first, void* a_second, void* a_third, void** a_member);

// A callback: drops its first argument, hands the next three on with the address of the record's member at +0x20.
void BSResource_EntryDBBase_CallFactoryCreate(Context03b00 a_context, void* a_first, void* a_second, void* a_third, Record03b00* a_record)
{
	BSStaticTriShapeDB_DBTraits_Create(a_first, a_second, a_third, &a_record->m_member);
}
}   // namespace f4m_140003b00

// @f4 0x140003b30
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> > >::CallFactoryCreate   bsresourceentrydb.h:620
namespace f4m_140003b30 {
// addr: 0x14000dcf0
// src: reasoned name

extern "C" void BShkbHkxDB_DBTraits_Create(void*, void*, void*, void*, void*);

void BSResource_EntryDBBase_CallFactoryCreate_2(void* a, void* b, void* c, void* d, char* e)
{
    BShkbHkxDB_DBTraits_Create(b, c, d, e + 0x20, e + 0x28);
    goto done;
done:;
}
}   // namespace f4m_140003b30

// @f4 0x140003e70
// BSTCreateFactoryManager<BSFixedString,IAIWorldLocation,16>::Create   bstcreatefactory.h:79
namespace f4m_140003e70 {
class BSFixedString;
class FactoryManager_140003e70;

class FactoryCreator_140003e70
{
public:
    virtual ~FactoryCreator_140003e70();
    virtual void* Create();
};

FactoryManager_140003e70* BSTSingletonImplicit_QInstance();
FactoryCreator_140003e70* BSTFactoryManager_GetFactory(FactoryManager_140003e70* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_140003e70(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_140003e70* creator = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_140003e70

// @f4 0x140003ec0
// MemoryManager::Deallocate   memorymanager.h:173
namespace f4m_140003ec0 {
class MemoryManager;

void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

// src: Reasoned from MemoryManager::Deallocate and its callers.
void FreeUnalignedMemory(MemoryManager* manager, void* allocation)
{
    MemoryManager_Deallocate(manager, allocation, false);
}
}   // namespace f4m_140003ec0

// @f4 0x140003ed0
// BSIntrusiveRefCounted::DecRef   bstsmartpointer.h:570
namespace f4m_140003ed0 {
// Drops the count by one and returns the value after the drop.
int BSIntrusiveRefCounted_DecRef(std::atomic<int> *pReferenceCount)
{
    return --*pReferenceCount;
}
}   // namespace f4m_140003ed0

// @f4 0x140003ee0
// BSResource::StreamBase::DecRef   bsresourcestreambase.h:69
namespace f4m_140003ee0 {
// Block whose word at offset 0x0C holds a reference count in its upper 20 bits.
struct RefCountedHandle
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile long refCountAndFlags;  // 0C
};

// Drops one reference and returns the remaining reference count.
int BSResource_StreamBase_DecRef(RefCountedHandle* handle)
{
    long current = handle->refCountAndFlags;
    long expected;
    long released;
    do {
        expected = current;
        released = expected - 0x1000;
        current = _InterlockedCompareExchange(&handle->refCountAndFlags, released, expected);
    } while (current != expected);
    return released & 0xfffff000;
}
}   // namespace f4m_140003ee0

// @f4 0x140003f10
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs,B   bsresourceentrycache.h:796
namespace f4m_140003f10 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void BSResource_REntryCache_Destroy(void* unused, void* object)
{
    if (object == nullptr)
        return;

    BSResource_EntryBase_dtor(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
}   // namespace f4m_140003f10

// @f4 0x140003f60
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>   bsresourceentrycache.h:796
namespace f4m_140003f60 {
struct MemoryManager;
struct EntryOwner;
struct OwnedEntry;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSResource_EntryBase_dtor(OwnedEntry* entry);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSResource_REntryCache_Destroy_2(EntryOwner* owner, OwnedEntry* entry)
{
    if (entry)
    {
        BSResource_EntryBase_dtor(entry);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, entry, false);
    }
}
}   // namespace f4m_140003f60

// @f4 0x140003fb0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Destro   bsresourceentrycache.h:796
namespace f4m_140003fb0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void BSResource_REntryCache_Destroy_3(void* unused, void* object)
{
    if (object == nullptr)
        return;

    BSResource_EntryBase_dtor(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
}   // namespace f4m_140003fb0

// @f4 0x140004050
// BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>::Force   bsresourceentrydb.h:1569
namespace f4m_140004050 {
// Handle whose state lives in the top three bits of its word at +0x0c.
struct PendingHandleWord
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t state0c;
};

// Result of the lookup: two pointers and a word.
struct LookupFound
{
    void*    pointer00;
    void*    pointer08;
    uint64_t unk10;
};

// Scoped text held while the handle is looked up.
struct LookupText
{
    void* data;
};

// Scratch space of one lookup: the found handle followed by its text.
struct LookupScratch
{
    LookupFound found;
    LookupText  text;
};

// Reference slot released by the shared release routine; it is declared and
// defined in this unit.
struct RefSlot;

typedef void RefReleaseFn(RefSlot* slot);
extern RefReleaseFn BSFixedString_dtor;

// Shape of the shared text constructor.
typedef void TextInitFn(LookupText* text, const char* source);
extern TextInitFn BSFixedString_ctor_2;

void* BSResource_Streamer_PopMatchingEntry(uint8_t* arena, PendingHandleWord* object, LookupFound* found);
void BSResource_EntryDBBase_LoadEntryFromQueue(uint8_t* arena, PendingHandleWord* object, LookupFound* found, bool flag);

// Moves the handle out of its pending state; non-zero when it ends up free.
uint32_t BSResource_EntryDB_Force(uint8_t* arena, PendingHandleWord** slot)
{
    PendingHandleWord* object = *slot;
    uint32_t result = 0;

    uint32_t state = object->state0c & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        uint8_t* handleArena = arena + 0x100;

        LookupScratch scratch;
        BSFixedString_ctor_2((LookupText*)&scratch.text, (const char*)slot);

        if (BSResource_Streamer_PopMatchingEntry(handleArena + 0x100, object, &scratch.found) != nullptr)
            BSResource_EntryDBBase_LoadEntryFromQueue(handleArena, object, &scratch.found, false);

        BSFixedString_dtor((RefSlot*)&scratch.text);

        state = object->state0c & 0x70000000;
        if (state != 0x30000000 && state != 0x40000000)
            result = 1;
    }

    return result;
}
}   // namespace f4m_140004050

// @f4 0x1400040f0
// BSResource::EntryDB<BShkbHkxDB::DBTraits>::Force   bsresourceentrydb.h:1569
namespace f4m_1400040f0 {
// Handle whose state lives in the top three bits of its word at +0x0c.
struct HandleStateWord
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t state0c;
};

void BSResource_EntryDBBase_ForceLoadEntry(void* arena, HandleStateWord* object);

// Moves the handle out of its pending state; non-zero when it ends up free.
uint32_t BSResource_EntryDB_Force_2(uint8_t* arena, HandleStateWord** slot)
{
    HandleStateWord* object = *slot;
    uint32_t result = 0;

    uint32_t state = object->state0c & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(arena + 0x100, object);

        state = object->state0c & 0x70000000;
        if (state != 0x30000000 && state != 0x40000000)
            result = 1;
    }

    return result;
}
}   // namespace f4m_1400040f0

// @f4 0x1400041b0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> > >::ForceLoadEntry   bsresourceentrydb.h:754
namespace f4m_1400041b0 {
extern "C" {
void* BShkbHkxDBUtils_QhkxDBDataName();
void BSFixedString_ctor(uint64_t* state, void* context);
void BSFixedString_ctor_2(uint64_t* state);
void* BSResource_Streamer_PopMatchingEntry_2(void* table, const void* key, void** result);
void BSResource_EntryDBBase_LoadEntryFromQueue_2(void* self, const void* key, void** result, uint32_t flags);
void BSFixedString_dtor(uint64_t* state);
}

void BSResource_EntryDBBase_ForceLoadEntry(void* self, const void* key)
{
    struct {
        void* result;
        uint64_t contextState;
        uint64_t state;
    } locals;

    locals.result = 0;
    BSFixedString_ctor(&locals.contextState, BShkbHkxDBUtils_QhkxDBDataName());
    BSFixedString_ctor_2(&locals.state);

    if (BSResource_Streamer_PopMatchingEntry_2(static_cast<uint8_t*>(self) + 0x100, key, &locals.result)) {
        BSResource_EntryDBBase_LoadEntryFromQueue_2(self, key, &locals.result, 0);
    }

    BSFixedString_dtor(&locals.state);
    BSFixedString_dtor(&locals.contextState);
}
}   // namespace f4m_1400041b0

// @f4 0x140004270
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAIWorldLocation> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSF   bstscattertable.h:301
namespace f4m_140004270 {
struct HashEntry {
    uint64_t key;
    void* value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_0;
    uint32_t bucketCount;
    uint64_t field_8;
    HashEntry* end;
};

// Walks the bucket chain selected by the hash and returns the entry whose key matches.
HashEntry* BSTScatterTableKernel_GetAt_2(HashTable* table, HashEntry* buckets, uint32_t hash, uint64_t* key)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            HashEntry* node = entry;
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end);
        }
    }
    return found;
}
}   // namespace f4m_140004270

// @f4 0x1400042d0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAIWorldLocation> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFix   bstscattertable.h:1133
namespace f4m_1400042d0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);

struct HashEntry140 {
    uint64_t key;
    uint64_t value;
    HashEntry140* next;
};

struct HashTable140 {
    uint32_t size;
    uint32_t capacity;
    uint64_t reserved;
    HashEntry140* sentinel;
    uint8_t storage[0x180];
    HashEntry140* buckets;
};

bool FUN_140(HashTable140* table, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry140* buckets = table->buckets;
    HashEntry140* match = 0;
    if (buckets) {
        HashEntry140* entry = buckets + ((table->capacity - 1) & hash);
        if (entry && entry->next) {
            const uint64_t searchKey = *key;
            do {
                if (entry->key == searchKey) {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    const bool found = match != 0;
    if (found)
        *value = match->value;
    return found;
}
}   // namespace f4m_1400042d0

// @f4 0x140004370
// BSTFactoryManager<BSFixedString,IBSTCreator<IAIWorldLocation>,16,BSTSingletonImplicit>::GetFactory   bstfactory.h:124
namespace f4m_140004370 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_140004370 { uint64_t key; void* value; Entry_140004370* next; };

struct Table_140004370 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140004370* sentinel;
    uint8_t pad18[0x180];
    Entry_140004370* entries;

    __forceinline Entry_140004370* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_140004370* result = 0;
        if (entries) {
            Entry_140004370* e = &entries[hash & (capacity - 1)];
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

struct Owner_140004370 {
    uint8_t pad0[0x8];
    Table_140004370 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140004370(Owner_140004370* table, const uint64_t& key)
{
    void* value = 0;
    Entry_140004370* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140004370

// @f4 0x140004470
// BSTScatterTableDefaultHashPolicy<BSFixedString>::Hash   bstscattertable.h:1634
namespace f4m_140004470 {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140004470

// @f4 0x1400044c0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSSta   bstintrusiverbtree.h:94
namespace f4m_1400044c0 {
namespace BSStaticTriShapeDB { struct CpuBuffer; struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BSStaticTriShapeDB::CpuBuffer*,
            BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits, BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >,
    16384> Traits_1400044c0;

extern "C" const Traits_1400044c0::StreamRequest BSResource_StreamerTraits_MaxKeyValue;

template <>
inline Traits_1400044c0::StreamRequestKey Traits_1400044c0::RBTNodeAccess::GetKey(const Traits_1400044c0::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x1400044c0
template <>
void BSTIntrusiveRBTree<
    Traits_1400044c0::StreamRequest,
    Traits_1400044c0::StreamRequestKey,
    Traits_1400044c0::RBTNodeAccess>::Insert(
    Traits_1400044c0::StreamRequest*& arpTreeRoot,
    Traits_1400044c0::StreamRequest* apInsertNode,
    Traits_1400044c0::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits_1400044c0::StreamRequest* pparent;
    Traits_1400044c0::StreamRequest* pcurrent = arpTreeRoot;
    const Traits_1400044c0::StreamRequestKey& insertKey = Traits_1400044c0::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits_1400044c0::StreamRequestKey& curKey = Traits_1400044c0::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits_1400044c0::StreamRequest* cur = apInsertNode;
        Traits_1400044c0::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits_1400044c0::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits_1400044c0::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits_1400044c0::StreamRequest* grandParent = Traits_1400044c0::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_1400044c0

// @f4 0x1400046b0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::   bstintrusiverbtree.h:94
namespace f4m_1400046b0 {
class BSAnimationDBData;
namespace BShkbHkxDB { struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BSAnimationDBData*,
            BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BShkbHkxDB::DBTraits> >,
    1024> Traits_1400046b0;

extern "C" const Traits_1400046b0::StreamRequest BSResource_StreamerTraits_MaxKeyValue_2;

template <>
inline Traits_1400046b0::StreamRequestKey Traits_1400046b0::RBTNodeAccess::GetKey(const Traits_1400046b0::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_2);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x1400046b0
template <>
void BSTIntrusiveRBTree<
    Traits_1400046b0::StreamRequest,
    Traits_1400046b0::StreamRequestKey,
    Traits_1400046b0::RBTNodeAccess>::Insert(
    Traits_1400046b0::StreamRequest*& arpTreeRoot,
    Traits_1400046b0::StreamRequest* apInsertNode,
    Traits_1400046b0::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits_1400046b0::StreamRequest* pparent;
    Traits_1400046b0::StreamRequest* pcurrent = arpTreeRoot;
    const Traits_1400046b0::StreamRequestKey& insertKey = Traits_1400046b0::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits_1400046b0::StreamRequestKey& curKey = Traits_1400046b0::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits_1400046b0::StreamRequest* cur = apInsertNode;
        Traits_1400046b0::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits_1400046b0::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits_1400046b0::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits_1400046b0::StreamRequest* grandParent = Traits_1400046b0::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_1400046b0

// @f4 0x1400048a0
// MemoryManager::Instance   memorymanager.h:561
namespace f4m_1400048a0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);

// Hands out the allocator instance, taking its lock first unless it is already set up.
void* MemoryManager_Instance()
{
    void* allocator = &DAT_1438cc980;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return allocator;
}
}   // namespace f4m_1400048a0

// @f4 0x140004c30
// BSAutoLockDefaultPolicy<BSNonReentrantSpinLock>::Lock   bsautolock.h:44
namespace f4m_140004c30 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct ResourceLock {
    volatile long lockWord;

    void BSAutoLockDefaultPolicy_Lock();
};

void ResourceLock::BSAutoLockDefaultPolicy_Lock()
{
    uint32_t attempts = 0;
    while (_InterlockedCompareExchange(&lockWord, 1, 0) != 0) {
        unsigned long milliseconds;
        if (attempts < 10000) {
            ++attempts;
            milliseconds = 0;
        } else {
            milliseconds = 1;
        }
        Sleep(milliseconds);
    }
    _mm_mfence();
}
}   // namespace f4m_140004c30

// @f4 0x140004c90
// BSNonReentrantSpinLock::Lock   bsnonreentrantspinlock.h:53
namespace f4m_140004c90 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Spins until the lock's owning-thread word is claimed, backing off through Sleep:
// yields while spinning, sleeps a millisecond once the spin budget is spent.
void BSNonReentrantSpinLock_Lock(BSSpinLock* lock)
{
    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange((long*)&lock->owningThread, 1, 0) != 0) {
        if (spinCount < 10000) {
            ++spinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
}
}   // namespace f4m_140004c90

// @f4 0x140004d30
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResourc   bstlocklessqueue.h:289
namespace f4m_140004d30 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue_140004d30 {
    void* slots[32768];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_140004d30(RingQueue_140004d30* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7fff);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7fff] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_140004d30

// @f4 0x140004df0
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxD   bstlocklessqueue.h:289
namespace f4m_140004df0 {
struct RingQueueCursor140004df0 {
    __declspec(align(128)) volatile long sequence;
};

struct PointerRingQueue140004df0 {
    static const uint32_t capacity = 2048;
    void* slots[capacity];
    RingQueueCursor140004df0 readClaimed;
    RingQueueCursor140004df0 readCompleted;
    RingQueueCursor140004df0 writeCompleted;
};

// src: reasoned name from claiming a readable ring slot and advancing the completed reads.
void* PopPointerRingQueue_140004df0(PointerRingQueue140004df0* queue)
{
    const uint32_t slotMask = PointerRingQueue140004df0::capacity - 1;
    long claimed = queue->readClaimed.sequence;
    while (claimed != queue->writeCompleted.sequence) {
        const long next = static_cast<long>(static_cast<uint32_t>(claimed) + 1);
        if (_InterlockedCompareExchange(&queue->readClaimed.sequence, next, claimed) == claimed) {
            const uint32_t index = static_cast<uint32_t>(claimed) & slotMask;
            void*& slot = queue->slots[index];
            void* item = slot;
            slot = nullptr;

            long completed = queue->readCompleted.sequence;
            while (!queue->slots[static_cast<uint32_t>(queue->readCompleted.sequence) & slotMask]) {
                if (queue->readCompleted.sequence == queue->readClaimed.sequence) {
                    break;
                }
                const long nextCompleted = static_cast<long>(static_cast<uint32_t>(completed) + 1);
                if (_InterlockedCompareExchange(&queue->readCompleted.sequence, nextCompleted, completed) != completed) {
                    break;
                }
                completed = queue->readCompleted.sequence;
            }
            return item;
        }
        claimed = queue->readClaimed.sequence;
    }

    return nullptr;
}
}   // namespace f4m_140004df0

// @f4 0x140004eb0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAIWorldLocation> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSF   bstscattertable.h:148
namespace f4m_140004eb0 {
// Empty function. // src: reasoned name

void __stdcall NoOp()
{
}
}   // namespace f4m_140004eb0

// @f4 0x140004ec0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>    bsresourcestreamer.h:653
namespace f4m_140004ec0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// One entry of the store: a tree node whose slot points back into the store's
// bucket array, and whose next pointer links the release list.
struct StoreEntry
{
    uint8_t unk00[0x10]; // 00
    StoreEntry* unk10;   // 10
    StoreEntry* next;    // 18
    uint8_t unk20[0x10]; // 20
    void** slot;         // 30
    uint64_t key;        // 38
};

// The store: open-addressed buckets, the lock and the bookkeeping behind it.
struct Store
{
    uint8_t unk00000[0x240400]; // 000000
    BSSpinLock lock;            // 240400
    uint8_t unk240408[0x88];    // 240408
    StoreEntry* reserved;       // 240490
    StoreEntry* empty;          // 240498
    uint32_t liveCount;         // 2404A0
};

void BSResource_Streamer_ConsumeToSchedule(Store* store, StoreEntry** released);
StoreEntry* BSResource_Streamer_TableFind(Store* store, uint64_t handle);
uint64_t BSResource_Streamer_AcquireEntry(Store* store, StoreEntry* entry, void* out);
StoreEntry* BSTIntrusiveRBTree_Iterate(StoreEntry* entry);
void BSTIntrusiveRBTree_Remove(StoreEntry* entry);
void BSResource_Streamer_ReleaseRequestList(Store* store, StoreEntry** released);

// Flushes the pending entries into the buckets, then retires the one entry that
// belongs to the given handle and hands it, with everything the flush could not
// place, to the release pass.
uint64_t BSResource_Streamer_PopMatchingEntry(Store* store, uint64_t handle, void* out)
{
    uint64_t key = 0;
    StoreEntry* released = 0;
    BSResource_Streamer_ConsumeToSchedule(store, &released);

    BSSpinLock* lock = &store->lock;
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(reinterpret_cast<long*>(&lock->owningThread), 1, 0) != 0)
    {
        if (spins < 10000)
        {
            ++spins;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    StoreEntry* entry = BSResource_Streamer_TableFind(store, handle);
    if (entry)
    {
        key = BSResource_Streamer_AcquireEntry(store, entry, out);
        if (entry == store->reserved)
            store->reserved = BSTIntrusiveRBTree_Iterate(entry);
        BSTIntrusiveRBTree_Remove(entry);
        *entry->slot = (&store->empty)[0];
        StoreEntry* previous = released;
        entry->slot = 0;
        --store->liveCount;
        released = entry;
        entry->next = previous;
    }

    if (lock)
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&lock->owningThread), 0);
    }

    BSResource_Streamer_ReleaseRequestList(store, &released);
    return key;
}
}   // namespace f4m_140004ec0

// @f4 0x140004fe0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::EntryD   bsresourcestreamer.h:653
namespace f4m_140004fe0 {
// Sleep is the Win32 one, reached through the import table.
extern "C" __declspec(dllimport) void Sleep(unsigned long milliseconds);

// One entry of the pool's hash index.
struct PoolNode {
    char pad00[0x10];
    PoolNode* left;        // 0x10
    PoolNode* right;       // 0x18
    char pad20[0x10];
    PoolNode** bucket;     // 0x30
    uint64_t key;          // 0x38
};

// The 24-byte payload stored for each entry.
struct PoolValue {
    uint64_t words[3];
};

extern "C" void BSResource_Streamer_ConsumeToSchedule_2(void* owner, PoolNode** removed);
extern "C" PoolNode* BSResource_Streamer_TableFind_2(void* owner, uint64_t key);
extern "C" uint64_t BSResource_Streamer_AcquireEntry_2(void* owner, PoolNode* node, PoolValue* value);
extern "C" PoolNode* BSTIntrusiveRBTree_Iterate_2(PoolNode* node);
extern "C" void BSTIntrusiveRBTree_Remove_2(PoolNode* node);
extern "C" void BSResource_Streamer_ReleaseRequestList_2(void* owner, PoolNode** removed);

// A fixed-size, keyed pool: a spin-locked open-addressed index over a pool of entries that are also threaded
// through an ordered tree.  src: reasoned name
class PoolMap {
public:
    uint64_t Remove(uint64_t key, PoolValue* value);

private:
    char pad00000[0x22400];
    BSSpinLock lock;       // 0x22400
    char pad22408[0x88];
    PoolNode* root;        // 0x22490
    PoolNode* sentinel;    // 0x22498
    uint32_t count;        // 0x224a0
};

uint64_t PoolMap::Remove(uint64_t key, PoolValue* value)
{
    uint64_t result = 0;
    PoolNode* removed = NULL;
    BSResource_Streamer_ConsumeToSchedule_2(this, &removed);

    BSSpinLock* lock = &this->lock;
    uint32_t spin = 0;
    if (_InterlockedCompareExchange((long*)&lock->owningThread, 1, 0) != 0) {
        do {
            if (spin < 10000) {
                ++spin;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } while (_InterlockedCompareExchange((long*)&lock->owningThread, 1, 0) != 0);
    }
    _mm_mfence();

    PoolNode* node = BSResource_Streamer_TableFind_2(this, key);
    if (node) {
        result = BSResource_Streamer_AcquireEntry_2(this, node, value);
        if (node == root)
            root = BSTIntrusiveRBTree_Iterate_2(node);
        BSTIntrusiveRBTree_Remove_2(node);

        // The index leaves a tombstone behind, the entry goes back through the pending list.
        PoolNode*& tombstone = sentinel;
        *node->bucket = tombstone;
        PoolNode* old = removed;
        node->bucket = NULL;
        --count;
        removed = node;
        node->right = old;
    }

    // Release the guard; a null lock is a no-op.
    if (lock) {
        _mm_mfence();
        _InterlockedExchange((long*)&lock->owningThread, 0);
    }

    BSResource_Streamer_ReleaseRequestList_2(this, &removed);
    return result;
}
}   // namespace f4m_140004fe0

// @f4 0x140005140
// BSResource::EntryQueue<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs> >::Push   bsresourceentryqueue.h:47
namespace f4m_140005140 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode_140005140 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode_140005140* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue_140005140 {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode_140005140* head;         // +0x08
    LinkNode_140005140** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_2(LinkQueue_140005140* queue, LinkNode_140005140* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace f4m_140005140

// @f4 0x1400051e0
// BSResource::EntryQueue<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs> >   bsresourceentryqueue.h:47
namespace f4m_1400051e0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode_1400051e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode_1400051e0* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue_1400051e0 {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode_1400051e0* head;         // +0x08
    LinkNode_1400051e0** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_3(LinkQueue_1400051e0* queue, LinkNode_1400051e0* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace f4m_1400051e0

// @f4 0x140005280
// BSResource::EntryQueue<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs> >::Push   bsresourceentryqueue.h:47
namespace f4m_140005280 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode_140005280 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode_140005280* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue_140005280 {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode_140005280* head;         // +0x08
    LinkNode_140005280** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push(LinkQueue_140005280* queue, LinkNode_140005280* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace f4m_140005280

// @f4 0x140005320
// BSResource::EntryQueue<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTra   bsresourceentryqueue.h:47
namespace f4m_140005320 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode_140005320 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode_140005320* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue_140005320 {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode_140005320* head;         // +0x08
    LinkNode_140005320** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_4(LinkQueue_140005320* queue, LinkNode_140005320* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace f4m_140005320

// @f4 0x140005480
// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IAIWorldLocation>,16,BSTSingletonImplicit> >::QInstance   bstsingleton.h:412
namespace f4m_140005480 {
// src: PC_PDB_2019 0x140005480
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IAIWorldLocation>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class IAIWorldLocation;
class BSFixedString { const char* m_data; };

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_1436cb100;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_1436cb100), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> WorldLocationFactory;

extern unsigned int DAT_1438cce10;
extern uint32_t DAT_1438ccfc8;
extern WorldLocationFactory DAT_1438cce20;
void QInstance_10_destroy_instance();

template <>
WorldLocationFactory& BSTSingletonImplicit<WorldLocationFactory>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_1438cce10;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_1438cce10, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_1438cce10;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_1438ccfc8 & 1))
    {
        DAT_1438ccfc8 |= 1;
        new (&DAT_1438cce20) WorldLocationFactory;
        atexit(QInstance_10_destroy_instance);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_1438cce10 = 2;
    }
    return DAT_1438cce20;
}
}   // namespace f4m_140005480

// @f4 0x1400058f0
// BSTSmartPointerIntrusiveRefCount<BSPrecomputedVisibility::CellVisibilityData>::Release   bstsmartpointer.h:428
namespace f4m_1400058f0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSPrecomputedVisibility_CellVisibilityData_dtor();
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);

void BSTSmartPointerIntrusiveRefCount_Release(uint32_t* self)
{
    if (!self) return;
    if (_InterlockedDecrement((long*)self) != 0) return;
    BSPrecomputedVisibility_CellVisibilityData_dtor();
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
}
}   // namespace f4m_1400058f0

// @f4 0x140005980
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> > >::Release   bsresourceentrydb.h:534
namespace f4m_140005980 {
// BSResource::EntryDBBase<...>::BSResource_EntryDBBase_Release
// src: PC_PDB_2019
//
// Pushes an entry onto the release queue: the bucket is chosen from the current queue
// count, so the queue fills as a ring. Buckets are 24 bytes and the live count follows
// the array.

struct Entry;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push_2(void *apBucket, Entry *apEntry);

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[512];         // +0x0000
    unsigned int m_uiCount;             // +0x3000
};

struct EntryDBBase
{
    char             m_pad00[0x240600];
    EntryBucketQueue ReleaseQueue;      // +0x240600

    void BSResource_EntryDBBase_Release(Entry *apEntry);
};

void EntryDBBase::BSResource_EntryDBBase_Release(Entry *apEntry)
{
    if (!BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry))
        return;

    EntryBucketQueue &queue = ReleaseQueue;

    unsigned int a[1];
    a[0] = queue.m_uiCount + 511;

    Bucket *bucket = &queue.m_Buckets[a[0] & 511];
    BSResource_EntryQueue_Push_2(bucket, apEntry);
}
}   // namespace f4m_140005980

// @f4 0x1400059d0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> > >::Release   bsresourceentrydb.h:534
namespace f4m_1400059d0 {
struct EntryNode_1400059d0 {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode_1400059d0* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_1400059d0* apEntry);

struct QueueSlot_1400059d0 {
    EntryNode_1400059d0* pHead;
    EntryNode_1400059d0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1400059d0* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_1400059d0 {
    QueueSlot_1400059d0 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1400059d0* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase_1400059d0 {
    uint64_t aHeader[17600];
    BucketQueue_1400059d0 ReleaseQueue;

    void Release(EntryNode_1400059d0* apEntry);
};

// src: PC_PDB_2019 0x1400059d0
void EntryDBBase_1400059d0::Release(EntryNode_1400059d0* apEntry) {
    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
        ReleaseQueue.Push(apEntry);
    }
}
}   // namespace f4m_1400059d0

// @f4 0x140005a20
// BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs>,BSResource:   bsresourceentrydb.h:315
namespace f4m_140005a20 {
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(const void *value);
extern uint8_t *DAT_1438ccfd8;

struct RingSlot_140005a20 {
  void BSResource_EntryQueue_Push_2(const void *value);
  BSTArrayHeapAllocator allocator;
  BSTArrayBase elements;
};

struct IdxBits_140005a20 {
  uint32_t idx : 9;
  uint32_t rest : 23;
};

// addr: 0x140005a20
// src: reasoned update of the previous occupied slot in a pointer ring.
void BSResource_RHandleType_Release(const void *value) {
  if (!value) return;
  uint8_t *data;
  data = DAT_1438ccfd8;
  if (!BSResource_EntryDBBaseUtil_ReleaseEntryAction(value)) return;
  unsigned int cur;
  cur = *(const uint32_t*)(0x243700 + data);
  uint64_t t = cur + 0x1ff;
  uint64_t idx;
  IdxBits_140005a20 *b = (IdxBits_140005a20*)&t;
  idx = b->idx;
  RingSlot_140005a20 *slot = (RingSlot_140005a20*)(((uint64_t*)(0x240700 + data)) + idx*3);
  slot->BSResource_EntryQueue_Push_2(value);
}
}   // namespace f4m_140005a20

// @f4 0x140005a80
// BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::EntryDB<BShkbHkxDB::DBTrait   bsresourceentrydb.h:315
namespace f4m_140005a80 {
struct EntryNode_140005a80 {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode_140005a80* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_140005a80* apEntry);

struct QueueSlot_140005a80 {
    EntryNode_140005a80* pHead;
    EntryNode_140005a80** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_140005a80* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_140005a80 {
    QueueSlot_140005a80 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_140005a80* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_140005a80 {
    uint64_t aHeader[17632];
    BucketQueue_140005a80 ReleaseQueue;
};

extern "C" EntryDBMgr_140005a80* DAT_1438ccfd0;

// src: PC_PDB_2019 0x140005a80
void ReleaseHandle_140005a80(EntryNode_140005a80* apEntry) {
    if (apEntry) {
        EntryDBMgr_140005a80* db = DAT_1438ccfd0;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace f4m_140005a80

// @f4 0x140005ae0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > >::ReleaseEntry   bsresourceentrydb.h:588
namespace f4m_140005ae0 {
extern "C" {
extern char FUN_1436cb104;
extern uint8_t FUN_1438cc980[];
extern uint32_t FUN_1438cce00;
bool __fastcall BGSTerrainVisibilityDataDB_DBTraits_IsReleasable(void* entry, void* data);
void __fastcall BGSTerrainVisibilityDataDB_DBTraits_Destroy(void* data);
void __fastcall BSResource_EntryBase_dtor(void* entry);
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void __fastcall MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);
void __fastcall BSResource_EntryQueue_Push_3(void* queue, void* entry);
}

namespace BSResource {

struct VolInt_140005ae0 {
    volatile long v;
    explicit VolInt_140005ae0(long x) : v(x) {}
};

struct Entry_140005ae0 {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt_140005ae0 uiState;
    uint8_t pad10[0x10];
    uint8_t kData[8];
};

struct Queue_140005ae0 {
    uint8_t pad00[0x18];
};

struct EntryDBBase_140005ae0 {
    uint8_t pad00[0x80];
    VolInt_140005ae0 kLock;
    uint32_t pad84;
    Entry_140005ae0** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x2564];
    Queue_140005ae0 aQueues[0x80];

    void ReleaseEntry(Entry_140005ae0* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x140005ae0
void EntryDBBase_140005ae0::ReleaseEntry(Entry_140005ae0* apEntry, uint32_t auiSlot) {
    VolInt_140005ae0 desired((long)0x80000000);
    VolInt_140005ae0 expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (BGSTerrainVisibilityDataDB_DBTraits_IsReleasable(apEntry, apEntry->kData)) {
            VolInt_140005ae0 des2((long)0x70000000);
            VolInt_140005ae0 exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry_140005ae0** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry_140005ae0* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry_140005ae0*>(&FUN_1436cb104);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt_140005ae0 zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        BGSTerrainVisibilityDataDB_DBTraits_Destroy(apEntry->kData);
        if (apEntry) {
            BSResource_EntryBase_dtor(apEntry);
            if (FUN_1438cce00 != 2) {
                MemoryManager_UpdateInitState(FUN_1438cc980, &FUN_1438cce00);
            }
            MemoryManager_Deallocate(FUN_1438cc980, apEntry, false);
        }
    } else {
        BSResource_EntryQueue_Push_3(&aQueues[(auiSlot - 1) & 0x7f], apEntry);
    }
}

} // namespace BSResource
}   // namespace f4m_140005ae0

// @f4 0x140005c60
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> > >::ReleaseEntry   bsresourceentrydb.h:588
namespace f4m_140005c60 {
extern "C" {
    extern char DAT_1436cb110;
    extern uint8_t DAT_1438cc980[];
    extern uint32_t DAT_1438cce00;
    bool __fastcall BSStaticTriShapeDB_DBTraits_IsReleasable(void* entry, void* data);
    void __fastcall BSStaticTriShapeDB_DBTraits_Destroy(void* data);
    void __fastcall BSResource_EntryBase_dtor(void* entry);
    void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void __fastcall MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);
    void __fastcall BSResource_EntryQueue_Push_2(void* queue, void* entry);
}

namespace BSResource {

struct VolInt_140005c60 {
    volatile long v;
    explicit VolInt_140005c60(long x) : v(x) {}
};

struct Entry_140005c60 {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt_140005c60 uiState;
    uint8_t pad10[0x10];
    uint8_t kData[8];
};

struct Queue_140005c60 {
    uint8_t pad00[0x18];
};

struct EntryDBBase_140005c60 {
    uint8_t pad00[0x80];
    VolInt_140005c60 kLock;
    uint32_t pad84;
    Entry_140005c60** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x240564];
    Queue_140005c60 aQueues[0x200];

    void ReleaseEntry(Entry_140005c60* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x140005c60
void EntryDBBase_140005c60::ReleaseEntry(Entry_140005c60* apEntry, uint32_t auiSlot) {
    VolInt_140005c60 desired((long)0x80000000);
    VolInt_140005c60 expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (BSStaticTriShapeDB_DBTraits_IsReleasable(apEntry, apEntry->kData)) {
            VolInt_140005c60 des2((long)0x70000000);
            VolInt_140005c60 exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry_140005c60** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry_140005c60* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry_140005c60*>(&DAT_1436cb110);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt_140005c60 zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        BSStaticTriShapeDB_DBTraits_Destroy(apEntry->kData);
        if (apEntry) {
            BSResource_EntryBase_dtor(apEntry);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, apEntry, false);
        }
    } else {
        BSResource_EntryQueue_Push_2(&aQueues[(auiSlot - 1) & 0x1ffu], apEntry);
    }
}

} // namespace BSResource
}   // namespace f4m_140005c60

// @f4 0x140005de0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > >::ReleaseEntry   bsresourceentrydb.h:588
namespace f4m_140005de0 {
extern "C" {
extern char FUN_1436cb108;
bool __fastcall BSVisDB_DBTraits_IsReleasable(void* entry, void* data);
void __fastcall BSVisDB_DBTraits_Destroy(void* data);
void* __fastcall BSResource_Entry_scalar_deleting_destructor_4(void* entry, uint32_t flags);
void __fastcall BSResource_EntryQueue_Push_4(void* queue, void* entry);
}

namespace BSResource {

struct VolInt_140005de0 {
    volatile long v;
    explicit VolInt_140005de0(long x) : v(x) {}
};

struct Entry_140005de0 {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt_140005de0 uiState;
    uint8_t pad10[0x10];
    uint8_t kData[8];
};

struct Queue_140005de0 {
    uint8_t pad00[0x18];
};

struct EntryDBBase_140005de0 {
    uint8_t pad00[0x80];
    VolInt_140005de0 kLock;
    uint32_t pad84;
    Entry_140005de0** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x2564];
    Queue_140005de0 aQueues[0x20];

    void ReleaseEntry(Entry_140005de0* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x140005de0
void EntryDBBase_140005de0::ReleaseEntry(Entry_140005de0* apEntry, uint32_t auiSlot) {
    VolInt_140005de0 desired((long)0x80000000);
    VolInt_140005de0 expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (BSVisDB_DBTraits_IsReleasable(apEntry, apEntry->kData)) {
            VolInt_140005de0 des2((long)0x70000000);
            VolInt_140005de0 exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry_140005de0** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry_140005de0* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry_140005de0*>(&FUN_1436cb108);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt_140005de0 zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        BSVisDB_DBTraits_Destroy(apEntry->kData);
        if (apEntry) {
            BSResource_Entry_scalar_deleting_destructor_4(apEntry, 1);
        }
    } else {
        BSResource_EntryQueue_Push_4(&aQueues[(auiSlot - 1) & 0x1f], apEntry);
    }
}

} // namespace BSResource
}   // namespace f4m_140005de0

// @f4 0x140005f30
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> > >::ReleaseEntry   bsresourceentrydb.h:588
namespace f4m_140005f30 {
extern "C" {
extern char FUN_1436cb10c;
extern uint8_t FUN_1438cc980[];
extern uint32_t FUN_1438cce00;
bool __fastcall BShkbHkxDB_DBTraits_IsReleasable(void* entry, void* data);
void __fastcall BShkbHkxDB_DBTraits_Destroy(void* data);
void __fastcall BSResource_EntryBase_dtor(void* entry);
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void __fastcall MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);
void __fastcall BSResource_EntryQueue_Push(void* queue, void* entry);
}

namespace BSResource {

struct VolInt_140005f30 {
    volatile long v;
    explicit VolInt_140005f30(long x) : v(x) {}
};



struct Entry_140005f30 {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt_140005f30 uiState;
    uint8_t pad10[0x10];
    void* kData;
};

struct Queue_140005f30 {
    uint8_t pad00[0x18];
};

struct EntryDBBase_140005f30 {
    uint8_t pad00[0x80];
    VolInt_140005f30 kLock;
    uint32_t pad84;
    Entry_140005f30** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x22564];
    Queue_140005f30 aQueues[0x20];

    void ReleaseEntry(Entry_140005f30* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or pushes it onto a release queue when locked.
// src: PC_PDB_2019 0x140005f30
void EntryDBBase_140005f30::ReleaseEntry(Entry_140005f30* apEntry, uint32_t auiSlot) {
    VolInt_140005f30 desired((long)0x80000000);
    VolInt_140005f30 expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (BShkbHkxDB_DBTraits_IsReleasable(apEntry, apEntry->kData)) {
            VolInt_140005f30 des2((long)0x70000000);
            VolInt_140005f30 exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry_140005f30** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry_140005f30* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry_140005f30*>(&FUN_1436cb10c);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt_140005f30 zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        BShkbHkxDB_DBTraits_Destroy(&apEntry->kData);
        if (apEntry) {
            BSResource_EntryBase_dtor(apEntry);
            if (FUN_1438cce00 != 2) {
                MemoryManager_UpdateInitState(FUN_1438cc980, &FUN_1438cce00);
            }
            MemoryManager_Deallocate(FUN_1438cc980, apEntry, false);
        }
    } else {
        BSResource_EntryQueue_Push(&aQueues[(auiSlot - 1) & 0x1f], apEntry);
    }
}

} // namespace BSResource
}   // namespace f4m_140005f30

// @f4 0x1400060a0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>    bsresourcestreamer.h:289
namespace f4m_1400060a0 {
// addr: 0x1400060a0
// src: PC_PDB_2019 0x1400060a0
// src: public symbol name, PC_PDB_2019 0x1400060a0

// BSFixedString
struct BSFixedString_1400060a0
{
    const char* pData;

    ~BSFixedString_1400060a0() { BSFixedString_dtor(); }

    // release
    void BSFixedString_dtor() throw();
};

// BSResource::EntryBase
struct EntryBase_1400060a0;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase_1400060a0* apEntry) throw();

// BSResource::EntryQueue
struct EntryQueue_1400060a0
{
    EntryBase_1400060a0* pHead;
    EntryBase_1400060a0* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void BSResource_EntryQueue_Push_2(EntryBase_1400060a0* apEntry) throw();
};

// BSResource::EntryDB for static tri shape buffers
struct EntryDB_1400060a0
{
    uint8_t pad00000[0x240700];
    EntryQueue_1400060a0 queues[512];
    uint32_t uiQueueIndex;
};

extern EntryDB_1400060a0* DAT_1438ccfd8;

// BSResource::RHandleType
struct RHandle_1400060a0
{
    EntryBase_1400060a0* pEntry;

    RHandle_1400060a0(EntryBase_1400060a0* apEntry) : pEntry(apEntry) {}

    ~RHandle_1400060a0()
    {
        EntryBase_1400060a0* pOld = pEntry;
        if (pOld)
        {
            EntryDB_1400060a0* pDB = DAT_1438ccfd8;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 511;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~511u);
                ((EntryQueue_1400060a0*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->BSResource_EntryQueue_Push_2(pOld);
            }
        }
    }
};

// BSResource::EntryDBTraits::CArgs
struct CArgs_1400060a0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
    uint64_t uiFlags;
    BSFixedString_1400060a0 name;
};

// BSResource::StreamerTraits::StreamRequest
struct StreamRequest_1400060a0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
    uint8_t pad10[0x28];
    EntryBase_1400060a0* pEntry;
};

// BSTLocklessQueue::PtrMultiProdCons
struct PtrMultiProdCons_1400060a0
{
    StreamRequest_1400060a0* cells[0x8000];
    uint8_t areas[0x200];

    // Add
    void BSTLocklessQueue_PtrMultiProdCons_Add(StreamRequest_1400060a0* apObject) throw();
};

// resource streamer with 16384 request slots
struct Streamer_1400060a0
{
    StreamRequest_1400060a0* pTable[0x8000];
    StreamRequest_1400060a0 objects[0x4000];
    PtrMultiProdCons_1400060a0 freeList;
    PtrMultiProdCons_1400060a0 queue;
    CArgs_1400060a0 cargs[0x4000];

    // ReleaseRequest
    void BSResource_Streamer_ReleaseRequest(StreamRequest_1400060a0* apReq);
};

void Streamer_1400060a0::BSResource_Streamer_ReleaseRequest(StreamRequest_1400060a0* apReq)
{
    RHandle_1400060a0 kHandle(apReq->pEntry);
    apReq->pEntry = 0;

    cargs[static_cast<uint32_t>(apReq - objects)].~CArgs_1400060a0();

    queue.BSTLocklessQueue_PtrMultiProdCons_Add(apReq);
}
}   // namespace f4m_1400060a0

// @f4 0x1400064a0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSSta   bstintrusiverbtree.h:204
namespace f4m_1400064a0 {
struct _1400064a0_Node;
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove(_1400064a0_Node** root, _1400064a0_Node** fixNode, _1400064a0_Node** fixParent);
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_3(_1400064a0_Node** root, _1400064a0_Node** fixNode, _1400064a0_Node** fixParent);

struct _1400064a0_Node {
    uint8_t pad_0[0x10];
    _1400064a0_Node* left;
    _1400064a0_Node* right;
    _1400064a0_Node** root;
    uintptr_t parentColor;
};

// Unlinks and rebalances a red-black tree node.
// src: reasoned name
void UnlinkRBNode_1400064a0(_1400064a0_Node* z) {
    bool isBlack = (z->parentColor & 1) != 0;
    _1400064a0_Node** rootPtr = z->root;
    _1400064a0_Node* leftNode = z->left;
    _1400064a0_Node* y = z;
    _1400064a0_Node* fixNode;
    _1400064a0_Node* fixParent;
    _1400064a0_Node* fn;
    _1400064a0_Node* fp;
    _1400064a0_Node* nRight;

    if (!leftNode) {
        fn = z->right;
        fixNode = fn;
    } else {
        nRight = z->right;
        if (!nRight) {
            fn = leftNode;
            fixNode = fn;
        } else {
            y = nRight;
            while (y->left) {
                y = y->left;
            }
            fn = y->right;
            fixNode = fn;
        }
    }

    if (y == z) {
        fp = (_1400064a0_Node*)(z->parentColor & ~(uintptr_t)1);
        fixParent = fp;
        if (fn) {
            fn->parentColor &= 1;
            fn->parentColor |= (uintptr_t)fp;
        }
        if (fp) {
            if (z == fp->left) {
                fp->left = fn;
            } else {
                fp->right = fn;
            }
        } else {
            *rootPtr = fn;
        }
    } else {
        leftNode->parentColor &= 1;
        leftNode->parentColor |= (uintptr_t)y;
        y->left = leftNode;
        if (nRight == y) {
            fp = y;
            fixParent = fp;
        } else {
            fp = (_1400064a0_Node*)(y->parentColor & ~(uintptr_t)1);
            fixParent = fp;
            if (fn) {
                fn->parentColor &= 1;
                fn->parentColor |= (uintptr_t)fp;
            }
            fp->left = fn;
            y->right = nRight;
            nRight->parentColor &= 1;
            nRight->parentColor |= (uintptr_t)y;
        }
        _1400064a0_Node* zParent = (_1400064a0_Node*)(z->parentColor & ~(uintptr_t)1);
        if (zParent) {
            if (z == zParent->left) {
                zParent->left = y;
            } else {
                zParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->parentColor &= 1;
        y->parentColor |= (uintptr_t)zParent;
        bool yBlack = (y->parentColor & 1) != 0;
        if (isBlack) y->parentColor |= 1;
        else y->parentColor &= ~(uintptr_t)1;
        isBlack = yBlack;
    }

    if (isBlack) {
        bool stop = false;
        while (!stop) {
            if (fn == *rootPtr) break;
            if (fn && (fn->parentColor & 1) == 0) break;
            if ((fn == fp->left)
                ? BSTIntrusiveRBTree_RebalanceAfterRemove(rootPtr, &fixNode, &fixParent)
                : BSTIntrusiveRBTree_RebalanceAfterRemove_3(rootPtr, &fixNode, &fixParent)) {
                fn = fixNode;
                break;
            }
            fn = fixNode;
            fp = fixParent;
        }
        if (fn) {
            fn->parentColor |= 1;
        }
    }
}
}   // namespace f4m_1400064a0

// @f4 0x140006640
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::   bstintrusiverbtree.h:204
namespace f4m_140006640 {
struct _140006640_Node;
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(_140006640_Node** root, _140006640_Node** fixNode, _140006640_Node** fixParent);
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_4(_140006640_Node** root, _140006640_Node** fixNode, _140006640_Node** fixParent);

struct _140006640_Node {
    uint8_t pad_0[0x10];
    _140006640_Node* left;
    _140006640_Node* right;
    _140006640_Node** root;
    uintptr_t parentColor;
};

// Unlinks and rebalances a red-black tree node.
// src: reasoned name
void UnlinkRBNode_140006640(_140006640_Node* z) {
    bool isBlack = (z->parentColor & 1) != 0;
    _140006640_Node** rootPtr = z->root;
    _140006640_Node* leftNode = z->left;
    _140006640_Node* y = z;
    _140006640_Node* fixNode;
    _140006640_Node* fixParent;
    _140006640_Node* fn;
    _140006640_Node* fp;
    _140006640_Node* nRight;

    if (!leftNode) {
        fn = z->right;
        fixNode = fn;
    } else {
        nRight = z->right;
        if (!nRight) {
            fn = leftNode;
            fixNode = fn;
        } else {
            y = nRight;
            while (y->left) {
                y = y->left;
            }
            fn = y->right;
            fixNode = fn;
        }
    }

    if (y == z) {
        fp = (_140006640_Node*)(z->parentColor & ~(uintptr_t)1);
        fixParent = fp;
        if (fn) {
            fn->parentColor &= 1;
            fn->parentColor |= (uintptr_t)fp;
        }
        if (fp) {
            if (z == fp->left) {
                fp->left = fn;
            } else {
                fp->right = fn;
            }
        } else {
            *rootPtr = fn;
        }
    } else {
        leftNode->parentColor &= 1;
        leftNode->parentColor |= (uintptr_t)y;
        y->left = leftNode;
        if (nRight == y) {
            fp = y;
            fixParent = fp;
        } else {
            fp = (_140006640_Node*)(y->parentColor & ~(uintptr_t)1);
            fixParent = fp;
            if (fn) {
                fn->parentColor &= 1;
                fn->parentColor |= (uintptr_t)fp;
            }
            fp->left = fn;
            y->right = nRight;
            nRight->parentColor &= 1;
            nRight->parentColor |= (uintptr_t)y;
        }
        _140006640_Node* zParent = (_140006640_Node*)(z->parentColor & ~(uintptr_t)1);
        if (zParent) {
            if (z == zParent->left) {
                zParent->left = y;
            } else {
                zParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->parentColor &= 1;
        y->parentColor |= (uintptr_t)zParent;
        bool yBlack = (y->parentColor & 1) != 0;
        if (isBlack) y->parentColor |= 1;
        else y->parentColor &= ~(uintptr_t)1;
        isBlack = yBlack;
    }

    if (isBlack) {
        bool stop = false;
        while (!stop) {
            if (fn == *rootPtr) break;
            if (fn && (fn->parentColor & 1) == 0) break;
            if ((fn == fp->left)
                ? BSTIntrusiveRBTree_RebalanceAfterRemove_2(rootPtr, &fixNode, &fixParent)
                : BSTIntrusiveRBTree_RebalanceAfterRemove_4(rootPtr, &fixNode, &fixParent)) {
                fn = fixNode;
                break;
            }
            fn = fixNode;
            fp = fixParent;
        }
        if (fn) {
            fn->parentColor |= 1;
        }
    }
}
}   // namespace f4m_140006640

// @f4 0x140006840
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>    bsresourcestreamer.h:540
namespace f4m_140006840 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_140006840 {
    uint32_t pad00[3];
    volatile uint32_t uiState;
};

inline bool IsPending_140006840(const Entry_140006840* e) {
    if (!e) {
        return false;
    }
    uint32_t s = e->uiState & 0x70000000;
    return s != 0x30000000 && s != 0x40000000 && s != 0x50000000;
}

struct StreamRequest_140006840 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_140006840* pNextDead;
    uint8_t pad20[0x18];
    Entry_140006840* pEntry;
};

struct LightLock_140006840 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_140006840 {
    LightLock_140006840* pLock;
    explicit AutoLightLock_140006840(LightLock_140006840& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_140006840() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern "C" {
BSResource::StreamRequest_140006840* __fastcall BSResource_Streamer_TableFind(void* streamer, const BSResource::Entry_140006840* entry);
BSResource::StreamRequest_140006840* __fastcall BSTIntrusiveRBTree_Iterate(BSResource::StreamRequest_140006840* node);
void __fastcall BSTIntrusiveRBTree_Remove(BSResource::StreamRequest_140006840* node);
void __fastcall BSResource_Streamer_ScheduleRequest(void* streamer, BSResource::StreamRequest_140006840* req);
BSResource::StreamRequest_140006840* __fastcall BSTLocklessQueue_PtrMultiProdCons_Next(void* queue);
void __fastcall BSResource_Streamer_TableInsert(void* streamer, BSResource::StreamRequest_140006840* req);
void __fastcall BSResource_Streamer_ReleaseRequestList(void* streamer, BSResource::StreamRequest_140006840*& deadHead);
}

namespace BSResource {

struct Streamer_140006840 {
    uint8_t pad0[0x140000];
    uint8_t kQueue[0x100400];
    LightLock_140006840 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_140006840* pCurrent;

    void RescheduleEntry(Entry_140006840* apEntry, uint32_t auiPriority);
};

// Reschedules a queued or active stream request to a higher priority.
// src: PC_PDB_2019 0x140006840
void Streamer_140006840::RescheduleEntry(Entry_140006840* apEntry, uint32_t auiPriority) {
    if (!apEntry) {
        return;
    }
    uint32_t state = apEntry->uiState & 0x70000000;
    if (state == 0x30000000 || state == 0x40000000 || state == 0x50000000) {
        return;
    }

    StreamRequest_140006840* pDeadHead = 0;
    {
        AutoLightLock_140006840 guard(kLock);
        StreamRequest_140006840* pReq = BSResource_Streamer_TableFind(this, apEntry);
        if (pReq) {
            if (static_cast<uint32_t>(pReq->uiKey >> 32) > auiPriority) {
                if (pReq == pCurrent) {
                    pCurrent = BSTIntrusiveRBTree_Iterate(pReq);
                }
                BSTIntrusiveRBTree_Remove(pReq);
                pReq->uiKey = (static_cast<uint64_t>(auiPriority) << 32) | static_cast<uint32_t>(pReq->uiKey);
                BSResource_Streamer_ScheduleRequest(this, pReq);
            }
        } else {
            for (StreamRequest_140006840* pQReq = BSTLocklessQueue_PtrMultiProdCons_Next(kQueue); pQReq != 0; pQReq = BSTLocklessQueue_PtrMultiProdCons_Next(kQueue)) {
                _mm_mfence();
                if (IsPending_140006840(pQReq->pEntry)) {
                    if (pQReq->pEntry == apEntry) {
                        pQReq->uiKey = (pQReq->uiKey & 0xFFFFFFFFULL) | (static_cast<uint64_t>(auiPriority) << 32);
                    }
                    BSResource_Streamer_ScheduleRequest(this, pQReq);
                    BSResource_Streamer_TableInsert(this, pQReq);
                    continue;
                }
                StreamRequest_140006840* pOld = pDeadHead;
                pDeadHead = pQReq;
                pQReq->pNextDead = pOld;
            }
        }
    }
    BSResource_Streamer_ReleaseRequestList(this, pDeadHead);
}

} // namespace BSResource
}   // namespace f4m_140006840

// @f4 0x140006a20
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::EntryD   bsresourcestreamer.h:540
namespace f4m_140006a20 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_140006a20 {
    uint32_t pad00[3];
    volatile uint32_t uiState;
};

inline bool IsPending_140006a20(const Entry_140006a20* e) {
    if (!e) {
        return false;
    }
    uint32_t s = e->uiState & 0x70000000;
    return s != 0x30000000 && s != 0x40000000 && s != 0x50000000;
}

struct StreamRequest_140006a20 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_140006a20* pNextDead;
    uint8_t pad20[0x18];
    Entry_140006a20* pEntry;
};

struct LightLock_140006a20 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_140006a20 {
    LightLock_140006a20* pLock;
    explicit AutoLightLock_140006a20(LightLock_140006a20& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_140006a20() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern "C" {
BSResource::StreamRequest_140006a20* __fastcall BSResource_Streamer_TableFind_2(void* streamer, const BSResource::Entry_140006a20* entry);
BSResource::StreamRequest_140006a20* __fastcall BSTIntrusiveRBTree_Iterate_2(BSResource::StreamRequest_140006a20* node);
void __fastcall BSTIntrusiveRBTree_Remove_2(BSResource::StreamRequest_140006a20* node);
void __fastcall BSResource_Streamer_ScheduleRequest_2(void* streamer, BSResource::StreamRequest_140006a20* req);
BSResource::StreamRequest_140006a20* __fastcall BSTLocklessQueue_PtrMultiProdCons_Next_2(void* queue);
void __fastcall BSResource_Streamer_TableInsert_2(void* streamer, BSResource::StreamRequest_140006a20* req);
void __fastcall BSResource_Streamer_ReleaseRequestList_2(void* streamer, BSResource::StreamRequest_140006a20*& deadHead);
}

namespace BSResource {

struct Streamer_140006a20 {
    uint8_t pad0[0x14000];
    uint8_t kQueue[0xe400];
    LightLock_140006a20 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_140006a20* pCurrent;

    void RescheduleEntry(Entry_140006a20* apEntry, uint32_t auiPriority);
};

// Reschedules a queued or active stream request to a higher priority.
// src: PC_PDB_2019 0x140006a20
void Streamer_140006a20::RescheduleEntry(Entry_140006a20* apEntry, uint32_t auiPriority) {
    if (!apEntry) {
        return;
    }
    uint32_t state = apEntry->uiState & 0x70000000;
    if (state == 0x30000000 || state == 0x40000000 || state == 0x50000000) {
        return;
    }

    StreamRequest_140006a20* pDeadHead = 0;
    {
        AutoLightLock_140006a20 guard(kLock);
        StreamRequest_140006a20* pReq = BSResource_Streamer_TableFind_2(this, apEntry);
        if (pReq) {
            if (static_cast<uint32_t>(pReq->uiKey >> 32) > auiPriority) {
                if (pReq == pCurrent) {
                    pCurrent = BSTIntrusiveRBTree_Iterate_2(pReq);
                }
                BSTIntrusiveRBTree_Remove_2(pReq);
                pReq->uiKey = (static_cast<uint64_t>(auiPriority) << 32) | static_cast<uint32_t>(pReq->uiKey);
                BSResource_Streamer_ScheduleRequest_2(this, pReq);
            }
        } else {
            for (StreamRequest_140006a20* pQReq = BSTLocklessQueue_PtrMultiProdCons_Next_2(kQueue); pQReq != 0; pQReq = BSTLocklessQueue_PtrMultiProdCons_Next_2(kQueue)) {
                _mm_mfence();
                if (IsPending_140006a20(pQReq->pEntry)) {
                    if (pQReq->pEntry == apEntry) {
                        pQReq->uiKey = (pQReq->uiKey & 0xFFFFFFFFULL) | (static_cast<uint64_t>(auiPriority) << 32);
                    }
                    BSResource_Streamer_ScheduleRequest_2(this, pQReq);
                    BSResource_Streamer_TableInsert_2(this, pQReq);
                    continue;
                }
                StreamRequest_140006a20* pOld = pDeadHead;
                pDeadHead = pQReq;
                pQReq->pNextDead = pOld;
            }
        }
    }
    BSResource_Streamer_ReleaseRequestList_2(this, pDeadHead);
}

} // namespace BSResource
}   // namespace f4m_140006a20

// @f4 0x140006c00
// BGSSaveGameBuffer::SaveData   bgssavegamebuffer.h:82
namespace f4m_140006c00 {
extern "C" {
void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t capacity);
void BGSSaveGameBuffer_SaveDataEndian(void* self, const uint8_t* source, uint32_t count,
                   uint32_t itemSize, uint32_t flags);
}

// src: Fallout 4 1.10.163 disassembly
void AppendBytes(void* self, const uint8_t* source, uint32_t count, uint32_t flags)
{
    if (count == 1) {
        uint8_t value = *source;
        uint8_t* object = static_cast<uint8_t*>(self);
        BSTArrayHeapAllocator* allocator =
            reinterpret_cast<BSTArrayHeapAllocator*>(object + 0x08);
        BSTArrayBase* array = reinterpret_cast<BSTArrayBase*>(object + 0x14);

        uint32_t newSize = array->size + 1;
        if (newSize > allocator->capacity)
            BGSSaveGameBuffer_ExpandBuffer(self, newSize);

        static_cast<uint8_t*>(allocator->data)[array->size] = value;
        array->size = newSize;
    } else {
        BGSSaveGameBuffer_SaveDataEndian(self, source, count, 1, flags);
    }
}
}   // namespace f4m_140006c00

// @f4 0x140006c70
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>    bsresourcestreamer.h:325
namespace f4m_140006c70 {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

struct StreamRequest_1400f31f0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
};

// request used as the key when a null request is compared
extern StreamRequest_1400f31f0 BSResource_StreamerTraits_MaxKeyValue;

// key wrapper built from a request pointer
struct StreamRequestKey_1400f31f0
{
    StreamRequest_1400f31f0* pReq;

    StreamRequestKey_1400f31f0(StreamRequest_1400f31f0* apReq) : pReq(apReq) {}

    bool operator<(const StreamRequestKey_1400f31f0& arRHS) const
    {
        return ((pReq->uiKeyLow < arRHS.pReq->uiKeyLow) & (pReq->uiKeyHigh == arRHS.pReq->uiKeyHigh)) | (pReq->uiKeyHigh < arRHS.pReq->uiKeyHigh);
    }
};

// BSTIntrusiveRBTree::Insert
void BSTIntrusiveRBTree_Insert(StreamRequest_1400f31f0*& aprRoot, StreamRequest_1400f31f0* apNode, StreamRequest_1400f31f0*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer_1400f31f0
{
    uint8_t pad00000[0x240488];
    StreamRequest_1400f31f0* pRoot;
    StreamRequest_1400f31f0* pFirst;

    static const StreamRequestKey_1400f31f0& GetKey(StreamRequest_1400f31f0* apReq)
    {
        const StreamRequestKey_1400f31f0& kKey = apReq ? StreamRequestKey_1400f31f0(apReq) : StreamRequestKey_1400f31f0(&BSResource_StreamerTraits_MaxKeyValue);
        const StreamRequestKey_1400f31f0* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void BSResource_Streamer_ScheduleRequest(StreamRequest_1400f31f0* apReq);
};

void Streamer_1400f31f0::BSResource_Streamer_ScheduleRequest(StreamRequest_1400f31f0* apReq)
{
    StreamRequest_1400f31f0* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    BSTIntrusiveRBTree_Insert(pRoot, apReq, pcurr);
}
}   // namespace f4m_140006c70

// @f4 0x140006d00
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::EntryD   bsresourcestreamer.h:325
namespace f4m_140006d00 {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

struct StreamRequest_1400f31f0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
};

// request used as the key when a null request is compared
extern StreamRequest_1400f31f0 BSResource_StreamerTraits_MaxKeyValue_2;

// key wrapper built from a request pointer
struct StreamRequestKey_1400f31f0
{
    StreamRequest_1400f31f0* pReq;

    StreamRequestKey_1400f31f0(StreamRequest_1400f31f0* apReq) : pReq(apReq) {}

    bool operator<(const StreamRequestKey_1400f31f0& arRHS) const
    {
        return ((pReq->uiKeyLow < arRHS.pReq->uiKeyLow) & (pReq->uiKeyHigh == arRHS.pReq->uiKeyHigh)) | (pReq->uiKeyHigh < arRHS.pReq->uiKeyHigh);
    }
};

// BSTIntrusiveRBTree::Insert
void BSTIntrusiveRBTree_Insert_2(StreamRequest_1400f31f0*& aprRoot, StreamRequest_1400f31f0* apNode, StreamRequest_1400f31f0*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer_1400f31f0
{
    uint8_t pad00000[0x22488];
    StreamRequest_1400f31f0* pRoot;
    StreamRequest_1400f31f0* pFirst;

    static const StreamRequestKey_1400f31f0& GetKey(StreamRequest_1400f31f0* apReq)
    {
        const StreamRequestKey_1400f31f0& kKey = apReq ? StreamRequestKey_1400f31f0(apReq) : StreamRequestKey_1400f31f0(&BSResource_StreamerTraits_MaxKeyValue_2);
        const StreamRequestKey_1400f31f0* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void BSResource_Streamer_ScheduleRequest_2(StreamRequest_1400f31f0* apReq);
};

void Streamer_1400f31f0::BSResource_Streamer_ScheduleRequest_2(StreamRequest_1400f31f0* apReq)
{
    StreamRequest_1400f31f0* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    BSTIntrusiveRBTree_Insert_2(pRoot, apReq, pcurr);
}
}   // namespace f4m_140006d00

// @f4 0x140006e70
// IAIWorldLocation::SetRadius   iaiworldlocation.h:70
namespace f4m_140006e70 {
class IAIWorldLocation {
public:
    virtual void IAIWorldLocation_SetRadius();
};

void IAIWorldLocation::IAIWorldLocation_SetRadius()
{
}
}   // namespace f4m_140006e70

// @f4 0x140006e80
// BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTr   bsresourcestreamer.h:133
namespace f4m_140006e80 {
// Private stand-in (Q5 debt): qword flag word behind a 0x28-byte header.
struct Flagged28 {
    char pad0000[0x28];
    unsigned long long flags;    // 0x28
};

// Clears or sets the low flag bit depending on the requested state.
void StreamerTraits_RBTNodeAccess_SetRed(Flagged28* self, bool on)
{
    if (on) {
        self->flags &= ~1ULL;
    } else {
        self->flags |= 1ULL;
    }
}
}   // namespace f4m_140006e80

// @f4 0x140006e90
// BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::   bsresourcestreamer.h:133
namespace f4m_140006e90 {
struct FlagHolder
{
    char     pad[0x28];
    uint64_t flags;
};

void StreamerTraits_RBTNodeAccess_SetRed_2(FlagHolder* self, bool set)
{
    if (set)
        self->flags &= ~uint64_t(1);
    else
        self->flags |= uint64_t(1);
}
}   // namespace f4m_140006e90

// @f4 0x140006ea0
// BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTr   bsresourcestreamer.h:149
namespace f4m_140006ea0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void StreamerTraits_RBTNodeAccess_SetRightChild(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_140006ea0

// @f4 0x140006eb0
// BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::   bsresourcestreamer.h:149
namespace f4m_140006eb0 {
struct REFR_Data_18
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    void *unk18;
};

// Stores the given pointer in the object's slot at offset 0x18.
void StreamerTraits_RBTNodeAccess_SetRightChild_2(REFR_Data_18 *pObject, void *pValue)
{
    pObject->unk18 = pValue;
}
}   // namespace f4m_140006eb0

// @f4 0x140006ec0
// BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTr   bsresourcestreamer.h:153
namespace f4m_140006ec0 {
struct REFR_Data_20
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    void *unk20;
};

// Stores the given pointer in the object's slot at offset 0x20.
void StreamerTraits_RBTNodeAccess_SetRootPtr(REFR_Data_20 *pObject, void *pValue)
{
    pObject->unk20 = pValue;
}
}   // namespace f4m_140006ec0

// @f4 0x140006ed0
// BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::   bsresourcestreamer.h:153
namespace f4m_140006ed0 {
struct REFR_Data_20B
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    void *unk20;
};

// Stores the given pointer in the object's slot at offset 0x20.
void StreamerTraits_RBTNodeAccess_SetRootPtr_2(REFR_Data_20B *pObject, void *pValue)
{
    pObject->unk20 = pValue;
}
}   // namespace f4m_140006ed0

// @f4 0x140006ee0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSSta   bstintrusiverbtree.h:29
namespace f4m_140006ee0 {
struct REFR_Data_10
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    void *unk10;
};

// Stores the given pointer in the object's slot at offset 0x10.
void BSTIntrusiveRBTree_LeftRight_SetThisSide(REFR_Data_10 *pObject, void *pValue)
{
    pObject->unk10 = pValue;
}
}   // namespace f4m_140006ee0

// @f4 0x140006ef0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::   bstintrusiverbtree.h:29
namespace f4m_140006ef0 {
struct Object_Slot10
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    void *unk10;
};

// Stores the given pointer in the object's slot at offset 0x10.
void BSTIntrusiveRBTree_LeftRight_SetThisSide_2(Object_Slot10 *pObject, void *pValue)
{
    pObject->unk10 = pValue;
}
}   // namespace f4m_140006ef0

// @f4 0x140006f00
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSSta   bstintrusiverbtree.h:37
namespace f4m_140006f00 {
struct Object_Slot18
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    void *unk18;
};

// Stores the given pointer in the object's slot at offset 0x18.
void BSTIntrusiveRBTree_RightLeft_SetThisSide(Object_Slot18 *pObject, void *pValue)
{
    pObject->unk18 = pValue;
}
}   // namespace f4m_140006f00

// @f4 0x140006f10
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::   bstintrusiverbtree.h:37
namespace f4m_140006f10 {
struct Object_Slot18B
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    void *unk18;
};

// Stores the given pointer in the object's slot at offset 0x18.
void BSTIntrusiveRBTree_RightLeft_SetThisSide_2(Object_Slot18B *pObject, void *pValue)
{
    pObject->unk18 = pValue;
}
}   // namespace f4m_140006f10

// @f4 0x140006f20
// BSSafeSleep::Sleep   bssafesleep.h:36
namespace f4m_140006f20 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Sleeps the current thread briefly for the first ten thousand yields and for a
// full millisecond after that.
void BSSafeSleep_Sleep(uint32_t* spinCount)
{
    if (*spinCount < 10000)
    {
        ++*spinCount;
        Sleep(0);
    }
    else
    {
        Sleep(1);
    }
}
}   // namespace f4m_140006f20

// @f4 0x140006f50
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResourc   bstlocklessqueue.h:215
namespace f4m_140006f50 {
// Empty stub: returns immediately without touching any state.
void BSTLocklessQueue_PtrMultiProdCons_Sync() {
}
}   // namespace f4m_140006f50

// @f4 0x140006f60
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxD   bstlocklessqueue.h:215
namespace f4m_140006f60 {
// Empty function: does nothing and returns.
void BSTLocklessQueue_PtrMultiProdCons_Sync_2()
{
}
}   // namespace f4m_140006f60

// @f4 0x140006f70
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>    bsresourcestreamer.h:222
namespace f4m_140006f70 {
void* BSResource_Streamer_TableFind(const void* self, uintptr_t key)
{
    const uint8_t* const base = static_cast<const uint8_t*>(self);
    uint32_t remaining = *reinterpret_cast<const uint32_t*>(base + 0x2404a0);
    void* result = 0;
    uint32_t probes = 0x8000;
    uint32_t index = static_cast<uint32_t>(key >> 4) & 0x7fff;

    while (remaining != 0 && probes != 0) {
        void* entry = reinterpret_cast<void* const*>(base)[index];
        if (entry == 0) {
            remaining = 0;
        } else if (entry != *reinterpret_cast<void* const*>(base + 0x240498)) {
            if (*reinterpret_cast<const uintptr_t*>(static_cast<const uint8_t*>(entry) + 0x38) == key) {
                result = entry;
                remaining = 0;
            } else {
                --remaining;
            }
        }

        index = (index * 5 + 1) & 0x7fff;
        --probes;
    }

    return result;
}
}   // namespace f4m_140006f70

// @f4 0x140006ff0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::EntryD   bsresourcestreamer.h:222
namespace f4m_140006ff0 {
void* BSResource_Streamer_TableFind_2(void* self, uintptr_t key)
{
    unsigned char* table = static_cast<unsigned char*>(self);
    uint32_t remaining = *reinterpret_cast<const uint32_t*>(table + 0x224a0);
    uint32_t index = static_cast<uint32_t>(key >> 4) & 0x7ff;
    void* result = 0;
    uint32_t probes = 0x800;

    while (remaining != 0) {
        if (probes == 0)
            break;

        void* entry = reinterpret_cast<void* const*>(table)[index];
        if (entry == 0) {
            remaining = 0;
        } else if (entry != *reinterpret_cast<void* const*>(table + 0x22498)) {
            if (*reinterpret_cast<const uintptr_t*>(
                    static_cast<const unsigned char*>(entry) + 0x38) == key) {
                result = entry;
                remaining = 0;
            } else {
                --remaining;
            }
        }

        index *= 5;
        --probes;
        ++index;
        index &= 0x7ff;
    }

    return result;
}
}   // namespace f4m_140006ff0

// @f4 0x140007070
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>    bsresourcestreamer.h:191
namespace f4m_140007070 {
struct BigItem {
    char pad00[0x30];
    void* link;
    uint64_t key;
};

struct BigTable {
    void* slots[0x8000];
    char pad40000[0x200498];
    void* sentinel;
    int count;
};

void BSResource_Streamer_TableInsert(BigTable* table, BigItem* item)
{
    uint32_t index = (uint32_t)((item->key >> 4) & 0x7fff);
    uint32_t found = 0x8000;
    uint32_t tries = 0x8000;
    while (found == 0x8000 && tries) {
        void* entry = table->slots[index];
        if (!entry || entry == table->sentinel)
            found = index;
        index = (index * 5 + 1) & 0x7fff;
        --tries;
    }
    void** slot = &table->slots[found];
    item->link = slot;
    *slot = item;
    ++table->count;
}
}   // namespace f4m_140007070

// @f4 0x1400070e0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::EntryD   bsresourcestreamer.h:191
namespace f4m_1400070e0 {
struct SmallItem {
    char pad00[0x30];
    void* link;
    uint64_t key;
};

struct SmallTable {
    void* slots[0x800];
    char pad4000[0x1e498];
    void* sentinel;
    int count;
};

void BSResource_Streamer_TableInsert_2(SmallTable* table, SmallItem* item)
{
    uint32_t index = (uint32_t)((item->key >> 4) & 0x7ff);
    uint32_t found = 0x800;
    uint32_t tries = 0x800;
    while (found == 0x800 && tries) {
        void* entry = table->slots[index];
        if (!entry || entry == table->sentinel)
            found = index;
        index = (index * 5 + 1) & 0x7ff;
        --tries;
    }
    void** slot = &table->slots[found];
    item->link = slot;
    *slot = item;
    ++table->count;
}
}   // namespace f4m_1400070e0

// @f4 0x140007150
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>    bsresourcestreamer.h:211
namespace f4m_140007150 {
// The engine-wide store: the pending value and the number of queued entries.
struct PendingStore
{
    uint8_t unk0000[0x240498];
    void* pending;    // 240498
    uint32_t queued;  // 2404A0
};

// Queue entry whose slot at 0x30 receives the store's pending value.
struct QueueSlot
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void** slot;   // 30
};

// Hands the store's pending value to the entry's slot, clears the slot and drops
// the store's queued count.
void BSResource_Streamer_TableRemove(PendingStore* store, QueueSlot* entry)
{
    *entry->slot = store->pending;
    entry->slot = 0;
    --store->queued;
}
}   // namespace f4m_140007150

// @f4 0x140007170
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::EntryD   bsresourcestreamer.h:211
namespace f4m_140007170 {
// The engine-wide store: the pending value and the number of queued entries.
struct PendingStoreSmall
{
    uint8_t unk0000[0x22498];
    void* pending;    // 22498
    uint32_t queued;  // 224A0
};

// Queue entry whose slot at 0x30 receives the store's pending value.
struct QueuedSlotEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void** slot;   // 30
};

// Hands the store's pending value to the entry's slot, clears the slot and drops
// the store's queued count.
void BSResource_Streamer_TableRemove_2(PendingStoreSmall* store, QueuedSlotEntry* entry)
{
    *entry->slot = store->pending;
    entry->slot = 0;
    --store->queued;
}
}   // namespace f4m_140007170

// @f4 0x140007190
// BSAutoLockDefaultPolicy<BSNonReentrantSpinLock>::Unlock   bsautolock.h:46
namespace f4m_140007190 {
// Publishes the null replacement across all threads: fence first, then the
// atomic swap that hands back the previous value.
long BSAutoLockDefaultPolicy_Unlock(long* target)
{
    _mm_mfence();
    return _InterlockedExchange(target, 0);
}
}   // namespace f4m_140007190

// @f4 0x1400071a0
// BSNonReentrantSpinLock::Unlock   bsnonreentrantspinlock.h:72
namespace f4m_1400071a0 {
// Releases the lock: the fence publishes earlier writes, then the owner slot is cleared
// and the previous owner is handed back.
int BSNonReentrantSpinLock_Unlock(int *pOwner)
{
    _mm_mfence();
    return (int)_InterlockedExchange((long *)pOwner, 0);
}
}   // namespace f4m_1400071a0

// @f4 0x1400071b0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>    bsresourcestreamer.h:352
namespace f4m_1400071b0 {
extern "C" {
void* BSTIntrusiveRBTree_Iterate(void* object);
void BSTIntrusiveRBTree_Remove(void* object);
}

void FUN_1400064a0_remove(void* self, void* object) // src: Fallout 4 1.10.163
{
    void*& current = *reinterpret_cast<void**>(
        static_cast<unsigned char*>(self) + 0x240490);
    if (object == current)
        current = BSTIntrusiveRBTree_Iterate(object);

    BSTIntrusiveRBTree_Remove(object);
}
}   // namespace f4m_1400071b0

// @f4 0x1400071f0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::EntryD   bsresourcestreamer.h:352
namespace f4m_1400071f0 {
extern "C" {
void* BSTIntrusiveRBTree_Iterate_2(void* item);
void BSTIntrusiveRBTree_Remove_2(void* item);
}

void BSResource_Streamer_UnscheduleRequest(void* self, void* item)
{
    void** current = reinterpret_cast<void**>(
        static_cast<unsigned char*>(self) + 0x22490);

    if (item == *current)
        *current = BSTIntrusiveRBTree_Iterate_2(item);

    BSTIntrusiveRBTree_Remove_2(item);
}
}   // namespace f4m_1400071f0

// @f4 0x140007230
// noop   bscoremessage.h:216
namespace f4m_140007230 {
void noop()
{
}
}   // namespace f4m_140007230

// @f4 0x14299fd90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_14299fda0 {
void destroy_MaxKeyValue();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_14299fda0

// @f4 0x14299fda0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_14299fdb0 {
void destroy_MaxKeyValue_2();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_2()
{
    return atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_14299fdb0

// @f4 0x14299fdb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_14299fdc0 {
void destroy_MaxKeyValue_3();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_3()
{
    return atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_14299fdc0

// @f4 0x14299fdc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_14299fdd0 {
void destroy_MaxKeyValue_4();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_4()
{
    return atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_14299fdd0

// @f4 0x14299fdd0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_14299fde0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char EmptyIdentifierSC_f[];

void SubgraphIdentifier_ctor(unsigned char* data, int flags);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
    SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_14299fde0

// @f4 0x142b51580
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b51590 {
// Does nothing (an empty override or callback).
void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142b51590

// @f4 0x142b51590
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b515a0 {
// Does nothing (an empty override or callback).
void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b515a0

// @f4 0x142b515a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b515b0 {
// Does nothing (an empty override or callback).
void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b515b0

// @f4 0x142b515b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b515c0 {
// Does nothing (an empty override or callback).
void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b515c0

// @f4 0x142b515c0
// `BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IAIWorldLocation>,16,BSTSingletonImplicit> >::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142b515d0 {
extern unsigned char DAT_1438cce28[];
void BSTScatterTableBase_dtor(void*);

void QInstance_10_destroy_instance()
{
    BSTScatterTableBase_dtor(DAT_1438cce28);
}
}   // namespace f4m_142b515d0
