#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <stdlib.h>
#include <type_traits>
#include <string.h>
#include <stddef.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140074fe0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140074fe0 {
class ObjectStatusProcessor {
public:
    virtual ~ObjectStatusProcessor();
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual uint8_t ProcessFirst(const void* object) = 0;
    virtual uint8_t ProcessSecond(const void* object) = 0;
};

struct ObjectStatusAccumulator {
    uint8_t* result;
    ObjectStatusProcessor* processor;
};

// src: reasoned name; accumulates the corresponding processor status for each non-null object.
int AccumulateFirstFormStatus(ObjectStatusAccumulator* context, const void* key, const void* object)
{
    (void)key;
    if (object)
        *context->result &= context->processor->ProcessFirst(object);
    return 1;
}
}   // namespace f4m_140074fe0

// @f4 0x140075040
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140075040 {
class ObjectStatusProcessor {
public:
    virtual ~ObjectStatusProcessor();
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual uint8_t ProcessFirst(const void* object) = 0;
    virtual uint8_t ProcessSecond(const void* object) = 0;
};

struct ObjectStatusAccumulator {
    uint8_t* result;
    ObjectStatusProcessor* processor;
};

// src: reasoned name; accumulates the corresponding processor status for each non-null object.
int AccumulateSecondFormStatus(ObjectStatusAccumulator* context, const void* key, const void* object)
{
    (void)key;
    if (object)
        *context->result &= context->processor->ProcessSecond(object);
    return 1;
}
}   // namespace f4m_140075040

// @f4 0x140075080
// IngredientItem::IngredientItem   ingredientitem.cpp:61
#pragma push_macro("INGREDIENT_BASES")
namespace f4m_140075080 {
// addr: 0x140075080
// src: reasoned name -- IngredientItem constructor

extern "C" {
void MagicItem_ctor(void*);
void BGSModelMaterialSwap_ctor(void*);
void TESIcon_ctor(void*);
void TESWeightForm_ctor(void*);
void BGSEquipType_ctor(void*);
void BGSDestructibleObjectForm_ctor(void*);
void BGSPickupPutdownSounds_ctor(void*);
void TESValueForm_ctor(void*);
void MagicItem_InitializeData(void*);
}

struct __declspec(novtable) TESBoundObject {
    virtual void mf();
    char pad0[0x12];
    uint8_t formType;
    char pad1[0x4d];
    TESBoundObject() { MagicItem_ctor(this); }
};

struct __declspec(novtable) TESFullName { virtual void f1(); char pad[8]; };
struct __declspec(novtable) BaseFormComponent { virtual void f2(); };
struct __declspec(novtable) IKeywordFormBase { virtual void f3(); char pad[0x48]; };
struct __declspec(novtable) BGSModelMaterialSwap {
    virtual void f4(); char pad[0x38];
    BGSModelMaterialSwap() { BGSModelMaterialSwap_ctor(this); }
};
struct __declspec(novtable) TESIcon {
    virtual void f5(); char pad[8];
    TESIcon() { TESIcon_ctor(this); }
};
struct __declspec(novtable) TESWeightForm {
    virtual void f6(); char pad[8];
    TESWeightForm() { TESWeightForm_ctor(this); }
};
struct __declspec(novtable) BGSEquipType {
    virtual void f7(); char pad[8];
    BGSEquipType() { BGSEquipType_ctor(this); }
};
struct __declspec(novtable) BGSDestructibleObjectForm {
    virtual void f8(); char pad[8];
    BGSDestructibleObjectForm() { BGSDestructibleObjectForm_ctor(this); }
};
struct __declspec(novtable) BGSPickupPutdownSounds {
    virtual void f9(); char pad[0x10];
    BGSPickupPutdownSounds() { BGSPickupPutdownSounds_ctor(this); }
};
struct __declspec(novtable) TESValueForm {
    virtual void f10(); char pad[8];
    TESValueForm() { TESValueForm_ctor(this); }
};

typedef volatile uint8_t vbyte;
static inline vbyte* byteAt(void* p, uintptr_t off) { return (vbyte*)p + off; }

#define INGREDIENT_BASES TESBoundObject, TESFullName, BaseFormComponent, IKeywordFormBase, BGSModelMaterialSwap, TESIcon, TESWeightForm, BGSEquipType, BGSDestructibleObjectForm, BGSPickupPutdownSounds, TESValueForm

struct IngredientItem : INGREDIENT_BASES {
    IngredientItem();
    volatile uint32_t unk178;
    uint32_t unk17c;
    uint32_t unk180;
};

IngredientItem::IngredientItem()
{
    unk178 = 0xffffffffu;
    unk17c = 0;
    unk180 = 0;
    *byteAt(this, 0x1a) = 0x21;
    unk178 = 0xffffffffu;
    MagicItem_InitializeData(this);
}
}   // namespace f4m_140075080
#pragma pop_macro("INGREDIENT_BASES")

// @f4 0x140075330
// IngredientItem::InitializeData   ingredientitem.cpp:76
namespace f4m_140075330 {
extern "C" void MagicItem_InitializeData(void* self);

void IngredientItem_InitializeData(void* self) {
    *(int*)((char*)self + 0x178) = -1;
    *(int*)((char*)self + 0x17c) = 0;
    MagicItem_InitializeData(self);
}
}   // namespace f4m_140075330

// @f4 0x140075350
// IngredientItem::ClearData   ingredientitem.cpp:89
namespace f4m_140075350 {
void MagicItem_RemoveAllEffects(void*);
void TESForm_ClearData(void*);

void IngredientItem_ClearData(void* apArg1)
{
    MagicItem_RemoveAllEffects(apArg1);
    TESForm_ClearData(apArg1);
}
}   // namespace f4m_140075350

// @f4 0x140075380
// IngredientItem::InitItemImpl   ingredientitem.cpp:99
namespace f4m_140075380 {
extern "C" void MagicItem_InitItemImpl(void* self);

void IngredientItem_InitItemImpl(void* self) {
    uint8_t b = (uint8_t)((*(uint32_t*)((char*)self + 0x10)) >> 3);
    if (!(b & 1)) MagicItem_InitItemImpl(self);
}
}   // namespace f4m_140075380

// @f4 0x1400753a0
// IngredientItem::GetDefaultKeyword   ingredientitem.cpp:174
namespace f4m_1400753a0 {
struct GlobalData;

GlobalData* BSTSingletonImplicit_QInstance();

class IngredientItem
{
public:
    void* IngredientItem_GetDefaultKeyword();
};

// Returns the pointer held at +0x768 of the lazily created global singleton.
void* IngredientItem::IngredientItem_GetDefaultKeyword()
{
    GlobalData* data = BSTSingletonImplicit_QInstance();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(data) + 0x768);
}
}   // namespace f4m_1400753a0

// @f4 0x1400753c0
// IngredientItem::SetIngredientEffectLearned   ingredientitem.cpp:202
namespace f4m_1400753c0 {
typedef void (*Fn)(void*, int);

void IngredientItem_SetIngredientEffectLearned(void* self, int shift) {
    *(uint16_t*)((char*)self + 0x180) |= (uint16_t)(1u << (shift & 0xff));
    Fn fn = ((Fn*)*(void***)self)[13];
    fn(self, (int)0x80000000);
}
}   // namespace f4m_1400753c0

// @f4 0x1400753f0
// IngredientItem::LearnAllIngredientEffects   ingredientitem.cpp:212
namespace f4m_1400753f0 {
// A game object whose virtual entry at +0x68 takes a flag mask and whose 16-bit
// mask at +0x180 collects one bit per step.
class UnkFlagOwner
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68(uint32_t mask);

    uint64_t unk008; // 008
    uint64_t unk010; // 010
    uint64_t unk018; // 018
    uint64_t unk020; // 020
    uint64_t unk028; // 028
    uint64_t unk030; // 030
    uint64_t unk038; // 038
    uint64_t unk040; // 040
    uint64_t unk048; // 048
    uint64_t unk050; // 050
    uint64_t unk058; // 058
    uint64_t unk060; // 060
    uint64_t unk068; // 068
    uint64_t unk070; // 070
    uint64_t unk078; // 078
    uint64_t unk080; // 080
    uint64_t unk088; // 088
    uint64_t unk090; // 090
    uint64_t unk098; // 098
    uint64_t unk0A0; // 0A0
    uint64_t unk0A8; // 0A8
    uint64_t unk0B0; // 0B0
    uint64_t unk0B8; // 0B8
    uint64_t unk0C0; // 0C0
    uint64_t unk0C8; // 0C8
    uint64_t unk0D0; // 0D0
    uint64_t unk0D8; // 0D8
    uint64_t unk0E0; // 0E0
    uint64_t unk0E8; // 0E8
    uint64_t unk0F0; // 0F0
    uint64_t unk0F8; // 0F8
    uint64_t unk100; // 100
    uint64_t unk108; // 108
    uint64_t unk110; // 110
    uint64_t unk118; // 118
    uint64_t unk120; // 120
    uint64_t unk128; // 128
    uint64_t unk130; // 130
    uint64_t unk138; // 138
    uint64_t unk140; // 140
    uint64_t unk148; // 148
    uint64_t unk150; // 150
    uint64_t unk158; // 158
    uint64_t unk160; // 160
    uint64_t unk168; // 168
    uint64_t unk170; // 170
    uint64_t unk178; // 178

    uint16_t unk180; // 180
};

// Marks the owner's four steps one after another.
void IngredientItem_LearnAllIngredientEffects(UnkFlagOwner* owner)
{
    for (uint32_t index = 0; index < 4; ++index)
    {
        owner->unk180 |= (uint16_t)(1 << index);
        owner->unk68(0x80000000);
    }
}
}   // namespace f4m_1400753f0

// @f4 0x140075440
// IngredientItem::LearnNextIngredientEffect   ingredientitem.cpp:219
namespace f4m_140075440 {
class TESForm {
public:
    virtual ~TESForm();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent();
    virtual void CopyComponent2();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load();
    virtual bool LoadPartial();
    virtual bool LoadEdit();
    virtual TESForm* CreateDuplicateForm();
    virtual bool AddChange(unsigned int);
};

class IngredientItem : public TESForm {
    uint8_t magicItemData[0xc8];
    uint8_t modelMaterialSwap[0x40];
    uint8_t icon[0x10], weightForm[0x10], equipType[0x10], destructibleObject[0x10];
    uint8_t pickupPutdownSounds[0x18], valueForm[0x10];
    struct Data { int value; unsigned int flags; } data;
    struct GameData { uint16_t knownEffectFlags; } gamedata;

    bool IsEffectKnown(unsigned int index) const {
        return (gamedata.knownEffectFlags & (1u << index)) != 0;
    }

    void SetIngredientEffectLearned(unsigned int index) {
        gamedata.knownEffectFlags |= static_cast<uint16_t>(1u << index);
        AddChange(0x80000000u);
    }

public:
    unsigned int LearnNextIngredientEffect();
};

// src: PC_PDB_2019 0x140075440
unsigned int IngredientItem::LearnNextIngredientEffect() {
    unsigned int learned = ~0u;
    unsigned int index = 0;
    for (; index < 4; ++index) {
        if (!IsEffectKnown(index))
            break;
    }
    if (index < 4) {
        SetIngredientEffectLearned(index);
        learned = index;
    }
    return learned;
}
}   // namespace f4m_140075440

// @f4 0x1400754b0
// IngredientItem::AddIngredientUse   ingredientitem.cpp:236
namespace f4m_1400754b0 {
struct IngredientItem
{
    enum
    {
        kAddChangeSlot = 13,
        kEffectCount = 4
    };

    void** formDispatch;
    std::aligned_storage<0xC8, 8>::type magicItemData;
    std::aligned_storage<0x40, 8>::type modelMaterialSwap;
    std::aligned_storage<0x10, 8>::type icon;
    std::aligned_storage<0x10, 8>::type weight;
    std::aligned_storage<0x10, 8>::type equipType;
    std::aligned_storage<0x10, 8>::type destructibleObject;
    std::aligned_storage<0x18, 8>::type pickupPutdownSounds;
    std::aligned_storage<0x10, 8>::type value;
    int32_t ingredientValue;
    uint32_t ingredientFlags;
    uint16_t knownEffects;
    uint16_t consumptionProgress;

    void MarkEffectsChanged()
    {
        typedef void (*AddChange)(IngredientItem*, uint32_t);
        reinterpret_cast<AddChange>(formDispatch[kAddChangeSlot])(this, 0x80000000);
    }

    int IngredientItem_LearnNextIngredientEffect();
    int IngredientItem_AddIngredientUse(uint16_t consumed);
};

extern int32_t DAT_1436cfde0;

int IngredientItem::IngredientItem_AddIngredientUse(uint16_t consumed)
{
    int learnedEffect = -1;
    consumptionProgress += consumed;
    const int32_t remaining = consumptionProgress - DAT_1436cfde0;
    if (remaining >= 0)
    {
        learnedEffect = IngredientItem_LearnNextIngredientEffect();
        consumptionProgress = static_cast<uint16_t>(remaining);
    }
    MarkEffectsChanged();
    return learnedEffect;
}
}   // namespace f4m_1400754b0

// @f4 0x140075540
// IngredientItem::IsKnownFailure   ingredientitem.cpp:278
namespace f4m_140075540 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

extern uint32_t DAT_1436cfe34;
extern uint64_t DAT_1436cfe40;
extern uint64_t DAT_1436cfe50;

struct IngredientItem
{
    uint8_t pad0[0x14];
    uint32_t formID;

    static bool IsKnownFailure(const IngredientItem& arItem1, const IngredientItem& arItem2);
};

struct IngredientFailureEntry
{
    uint64_t key;
    IngredientFailureEntry* next;
};

// src: PC_PDB_2019 0x140075540
bool IngredientItem::IsKnownFailure(const IngredientItem& arItem1, const IngredientItem& arItem2)
{
    uint32_t high = arItem1.formID;
    uint32_t low = arItem2.formID;
    if (high < low) {
        uint32_t tmp = high;
        high = low;
        low = tmp;
    }
    uint64_t key = ((uint64_t)high << 32) | low;

    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);

    IngredientFailureEntry* result = nullptr;
    IngredientFailureEntry* table = (IngredientFailureEntry*)DAT_1436cfe50;
    if (table) {
        IngredientFailureEntry* entry = &table[hash & (DAT_1436cfe34 - 1)];
        if (entry && entry->next) {
            uint64_t end = DAT_1436cfe40;
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while ((uint64_t)entry != end);
        }
    }
    return result ? true : false;
}
}   // namespace f4m_140075540

// @f4 0x1400755f0
// IngredientItem::AddKnownFailure   ingredientitem.cpp:286
namespace f4m_1400755f0 {
struct _1400755f0_Form {
    uint8_t pad00[0x14];
    uint32_t formID;
};

struct _1400755f0_Entry {
    uint64_t key;
    _1400755f0_Entry* next;
    __forceinline _1400755f0_Entry(uint64_t k, _1400755f0_Entry* n) : key(k), next(n) {}
};

extern "C" {
    void BSCRC32_GenerateCRC(uint32_t* pOutHash, uint64_t ullKey, uint32_t uiSeed);
    void BSTScatterTableBase_Rehash(void* pBase);
    extern uint32_t DAT_1436cfe30;
    extern uint32_t DAT_1436cfe34;
    extern uint32_t DAT_1436cfe38;
    extern uint32_t DAT_1436cfe3c;
    extern _1400755f0_Entry* DAT_1436cfe40;
    extern _1400755f0_Entry* DAT_1436cfe50;
}

static __forceinline uint32_t Hash_1400755f0(uint64_t k) {
    uint32_t uiHash;
    BSCRC32_GenerateCRC(&uiHash, k, 0);
    return uiHash;
}

static __forceinline _1400755f0_Entry* GetFreeEntry_1400755f0(_1400755f0_Entry* pEntries) {
    _1400755f0_Entry* pSpare = 0;
    if (DAT_1436cfe38) {
        uint32_t uiMask = DAT_1436cfe34 - 1;
        do {
            DAT_1436cfe3c = (DAT_1436cfe3c - 1) & uiMask;
            _1400755f0_Entry* pCand = &pEntries[DAT_1436cfe3c];
            if (!pCand->next) {
                pSpare = pCand;
            }
        } while (!pSpare);
        --DAT_1436cfe38;
    }
    return pSpare;
}

static __forceinline int SetAtIfNotPresent_1400755f0(_1400755f0_Entry* pEntries, uint32_t uiHash, uint64_t k) {
    int result = 0;
    if (pEntries) {
        _1400755f0_Entry* pSlot = &pEntries[(DAT_1436cfe34 - 1) & uiHash];
        if (!pSlot->next) {
            new (pSlot) _1400755f0_Entry(k, DAT_1436cfe40);
            --DAT_1436cfe38;
            result = 1;
        } else {
            _1400755f0_Entry* pCur = pSlot;
            bool bFound = false;
            do {
                if (pCur->key == k) {
                    bFound = true;
                    break;
                }
                pCur = pCur->next;
            } while (pCur != DAT_1436cfe40);
            if (bFound) {
                result = -1;
            } else {
                _1400755f0_Entry* pSpare = GetFreeEntry_1400755f0(pEntries);
                if (pSpare) {
                    uint32_t uiHomeHash = Hash_1400755f0(pSlot->key);
                    _1400755f0_Entry* pHome = &pEntries[(DAT_1436cfe34 - 1) & uiHomeHash];
                    if (pSlot == pHome) {
                        new (pSpare) _1400755f0_Entry(k, pSlot->next);
                        pSlot->next = pSpare;
                    } else {
                        _1400755f0_Entry* pPrev = pHome;
                        while (pPrev->next != pSlot) {
                            pPrev = pPrev->next;
                        }
                        memcpy_s(pSpare, sizeof(_1400755f0_Entry), pSlot, sizeof(_1400755f0_Entry));
                        pPrev->next = pSpare;
                        new (pSlot) _1400755f0_Entry(k, DAT_1436cfe40);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}

// Records a known failed ingredient pair in the global failure scatter set.
// src: PC_PDB_2019 0x1400755f0
void AddKnownFailure_1400755f0(_1400755f0_Form* pA, _1400755f0_Form* pB) {
    uint32_t idA = pA->formID;
    uint32_t idB = pB->formID;
    if (idA < idB) {
        uint32_t tmp = idA;
        idA = idB;
        idB = tmp;
    }
    uint64_t key = (static_cast<uint64_t>(idA) << 32) | idB;
    uint32_t uiHash = Hash_1400755f0(key);
    while (!SetAtIfNotPresent_1400755f0(DAT_1436cfe50, uiHash, key)) {
        BSTScatterTableBase_Rehash(&DAT_1436cfe30);
    }
}
}   // namespace f4m_1400755f0

// @f4 0x140075790
// IngredientItem::SaveSharedData   ingredientitem.cpp:322
namespace f4m_140075790 {
class BGSSaveGameBuffer {
    virtual ~BGSSaveGameBuffer();
    char* Buffer;
    unsigned int iBufferSize, iBufferPosition;
protected:
    void ExpandBuffer(unsigned int);
public:
    void SaveDataEndian(const void*, unsigned int, unsigned int, unsigned int);
    void SaveData(const unsigned int* source, unsigned int size, unsigned int flags) {
        if (size == sizeof(*source)) {
            const unsigned int value = *source;
            const unsigned int end = iBufferPosition + sizeof(value);
            if (end > iBufferSize)
                ExpandBuffer(end);
            *reinterpret_cast<unsigned int*>(Buffer + iBufferPosition) = value;
            iBufferPosition = end;
        } else {
            SaveDataEndian(source, size, sizeof(*source), flags);
        }
    }
};

struct ItemPairSaver {
    BGSSaveGameBuffer* buffer;
};
struct SetForEachShimFunctor {
    ItemPairSaver& visitor;
};
struct IngredientPairSet {
    unsigned int unk00, capacity, freeCount;
};
extern IngredientPairSet DAT_1436cfe30;
void BSTScatterTableBase_ForEachImpl(IngredientPairSet* pairs, SetForEachShimFunctor* visitor);

class IngredientItem {
public:
    static void SaveSharedData(BGSSaveGameBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019 0x140075790
void IngredientItem::SaveSharedData(BGSSaveGameBuffer* apSaveGameBuffer) {
    unsigned int uisize = DAT_1436cfe30.capacity - DAT_1436cfe30.freeCount;
    apSaveGameBuffer->SaveData(&uisize, sizeof(uisize), 0);
    ItemPairSaver pairsaver = {apSaveGameBuffer};
    SetForEachShimFunctor shim = {pairsaver};
    BSTScatterTableBase_ForEachImpl(&DAT_1436cfe30, &shim);
}
}   // namespace f4m_140075790

// @f4 0x140075800
// IngredientItem::LoadSharedData   ingredientitem.cpp:333
namespace f4m_140075800 {
// src: PC_PDB_2019 0x140075800

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

class BGSLoadGameBuffer {
public:
    bool LoadFormID(unsigned int& arFormID);
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiEndianSize);
};

class IngredientItem {
public:
    static void LoadSharedData(BGSLoadGameBuffer* apLoadGameBuffer);
};

struct BSTSetKeyValuePolicy {
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return first; }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, BSTScatterTableEntry* nextEntry)
    {
        first = key;
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) { return table + (hash & (size - 1)); }

    Entry* Find(Entry* table, unsigned int hash, const Key& key)
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    Entry* GetNewEntry(Entry* table)
    {
Entry* found = 0;
 if (freeCount) {
 do {
 --lastFree;
 lastFree &= size - 1;
 Entry* entry = &table[lastFree];
 if (entry->IsEmpty())
 found = entry;
 } while (!found);
 --freeCount;
 }
 return found;
    }

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry(table);
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    void Insert(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K>
class BSTSet {
public:
    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> >, 8> > table;
};

extern BSTSet<uint64_t> DAT_1436cfe28;

void IngredientItem::LoadSharedData(BGSLoadGameBuffer* apLoadGameBuffer)
{
    unsigned int uisize = 0;
    apLoadGameBuffer->LoadDataEndian(&uisize, 4, 4);
    while (uisize) {
        --uisize;
        unsigned int iitem1 = 0;
        apLoadGameBuffer->LoadFormID(iitem1);
        unsigned int iitem2 = 0;
        apLoadGameBuffer->LoadFormID(iitem2);
        DAT_1436cfe28.table.Insert((static_cast<uint64_t>(iitem1) << 32) | iitem2);
    }
}
}   // namespace f4m_140075800

// @f4 0x140075a10
// IngredientItem::RevertSharedData   ingredientitem.cpp:350
namespace f4m_140075a10 {
struct BSTSetKeyValuePolicy;

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, Value, Policy>, set form: the key is the value)
template <class Key, class Value, class Policy>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    BSTScatterTableEntry* pNext;    // 08 null: the slot is free
};

// src: PC_PDB_2019 (BSTScatterTableHeapAllocator<Entry>)
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: PC_PDB_2019 (BSTScatterTableTraits<Key, Value, Policy, HashPolicy, Allocator, N>)
template <class Key, class Value, class Policy, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Policy> entry_type;
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>, reduced)
template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    static void NoOpFunctor(const key_type& arKey, const value_type& arValue);

    // Drops every entry; the table keeps its storage.
    void Clear()
    {
        if (pTable) {
            entry_type* pEntry = pTable;
            unsigned int uiCount = uiSize;
            while (uiCount) {
                --uiCount;
                if (pEntry->pNext) {
                    NoOpFunctor(pEntry->key, pEntry->key);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
        } else {
            uiSize = 0;
        }
        uiFree = uiSize;
        uiLastFree = uiSize;
    }

    char unk00[0xc];          // 00
    unsigned int uiSize;      // 0c capacity, a power of two
    unsigned int uiFree;      // 10
    unsigned int uiLastFree;  // 14
    entry_type* pTerminator;  // 18
    char unk20[8];            // 20
    entry_type* pTable;       // 28
};

typedef BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned __int64, BSTSetKeyValuePolicy,
                                                    BSTScatterTableDefaultHashPolicy<unsigned __int64>,
                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,
                                                                                                     unsigned __int64,
                                                                                                     BSTSetKeyValuePolicy> >,
                                                    8> >
    UInt64SetKernel;

class BGSLoadGameBuffer;

extern UInt64SetKernel DAT_1436cfe28;   // IngredientItem's shared set of 64-bit keys

// src: PC_PDB_2019 (IngredientItem, reduced)
class IngredientItem
{
public:
    static void RevertSharedData(BGSLoadGameBuffer* apBuffer);
};

// src: PC_PDB_2019 0x140075a10 (Shared/Magic/IngredientItem.cpp): on revert, forgets the shared data set.
void IngredientItem::RevertSharedData(BGSLoadGameBuffer* apBuffer)
{
    DAT_1436cfe28.Clear();
}
}   // namespace f4m_140075a10

// @f4 0x140075ac0
// IngredientItem::SaveGame   ingredientitem.cpp:357
namespace f4m_140075ac0 {
// IngredientItem virtual function slot 17 (src: RTTI). Serializes the ingredient's
// packed value into the caller's record when the record accepts embedded data.

// Record buffer written by the serialize helpers.  src: layout inferred from use.
#pragma pack(push, 1)
struct ItemSaveBuffer {
    char padding[0x1b];
    uint32_t flags;
};
#pragma pack(pop)

struct IngredientItem {
    char padding[0x180];
    uint32_t value;

    void IngredientItem_SaveGame(ItemSaveBuffer* buffer);
};

void TESForm_SaveGame(void* item, void* buffer);
void BGSSaveGameBuffer_SaveDataEndian(void* buffer, const void* source, uint32_t count, uint32_t flag,
                   uint32_t reserved);

void IngredientItem::IngredientItem_SaveGame(ItemSaveBuffer* buffer) {
    TESForm_SaveGame(this, buffer);
    if (buffer->flags & 0x80000000u) {
        BGSSaveGameBuffer_SaveDataEndian(buffer, &this->value, 4, 1, 0);
    }
}
}   // namespace f4m_140075ac0

// @f4 0x140075b10
// IngredientItem::LoadGame   ingredientitem.cpp:367
namespace f4m_140075b10 {
// Virtual slot 18: runs the base form handler on the buffer, then, when the buffer's change flags have bit 31 set,
// reads the 4-byte value at 0x180.

struct FormBuffer
{
	void BGSLoadGameBuffer_LoadDataEndian(void* a_out, uint32_t a_size, uint32_t a_count);

	uint64_t unk00;        // 00
	uint64_t unk08;        // 08
	uint64_t unk10;        // 10
	uint64_t unk18;        // 18
	uint64_t unk20;        // 20
	uint64_t unk28;        // 28
	uint64_t unk30;        // 30
	uint64_t unk38;        // 38
	uint32_t changeFlags;  // 40
};

class IngredientItem  // src: RTTI
{
public:
	void TESForm_LoadGame(FormBuffer* a_buffer);
	void IngredientItem_LoadGame(FormBuffer* a_buffer);

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint32_t unk180;  // 180
};

void IngredientItem::IngredientItem_LoadGame(FormBuffer* a_buffer)
{
	TESForm_LoadGame(a_buffer);
	if (a_buffer->changeFlags & 0x80000000)
		a_buffer->BGSLoadGameBuffer_LoadDataEndian(&unk180, 4, 1);
}
}   // namespace f4m_140075b10

// @f4 0x140075b60
// IngredientItem::Revert   ingredientitem.cpp:377
namespace f4m_140075b60 {
// Reverts the ingredient as any form; when the use change is reverted, no effect is known and the player has not used it.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSLoadFormBuffer); the two change-flag fields are named in our own words
class BGSLoadFormBuffer
{
public:
    unsigned char unknown000[0x40];
    uint32_t changeFlags;           // 040: the changes this load restores
    uint32_t revertedChangeFlags;   // 044: the changes a revert undoes
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    void TESForm_Revert(BGSLoadFormBuffer* buffer);   // TESForm's Revert (src: CommonLibF4 TESForms.h)

    unsigned char unknown008[0x18];
};

// src: RTTI (IngredientItem; bases MagicItem ... TESValueForm); gamedata and the change type after CommonLibF4
// MagicItems.h and TESForms.h
class IngredientItem : public TESForm
{
public:
    enum
    {
        kIngredientUse = 1u << 31   // CHANGE_TYPE
    };

    struct GameData
    {
        uint16_t knownEffectFlags;   // 0
        uint16_t playerUses;         // 2
    };

    void IngredientItem_Revert(BGSLoadFormBuffer* buffer);   // Revert

    unsigned char unknown020[0x160];
    GameData gamedata;   // 180
};

void IngredientItem::IngredientItem_Revert(BGSLoadFormBuffer* buffer)
{
    TESForm::TESForm_Revert(buffer);
    if (buffer->revertedChangeFlags & kIngredientUse)
    {
        gamedata.knownEffectFlags = 0;
        gamedata.playerUses = 0;
    }
}
}   // namespace f4m_140075b60

// @f4 0x140075c20
// IngredientItem::GetAssociatedSkill   ingredientitem.cpp:413
namespace f4m_140075c20 {
extern "C" void* BSTSingletonImplicit_QInstance_2();
void* IngredientItem_GetAssociatedSkill() { void* p = BSTSingletonImplicit_QInstance_2(); return *(void**)((char*)p + 0x28); }
}   // namespace f4m_140075c20

// @f4 0x140075c70
// IngredientItem::InitFromChunk   ingredientitem.cpp:401
namespace f4m_140075c70 {
extern "C" void TESFile_GetChunkData(void* destination, const void* data, uint32_t count);

// src: reasoned name
void CopyReportedData(void* source, void* destination)
{
    typedef uint64_t (*GetCount)(void*);
    typedef const void* (*GetData)(void*);

    const uint64_t count = reinterpret_cast<GetCount>(
        (*static_cast<void***>(source))[0x410 / sizeof(void*)])(source);
    const void* data = reinterpret_cast<GetData>(
        (*static_cast<void***>(source))[0x408 / sizeof(void*)])(source);
    TESFile_GetChunkData(destination, data, static_cast<uint32_t>(count));
}
}   // namespace f4m_140075c70

// @f4 0x140075cd0
// IngredientItem::LoadMagicItemChunk   ingredientitem.cpp:113
namespace f4m_140075cd0 {
struct TESFile;
struct BaseFormComponent {
  virtual ~BaseFormComponent();
};
struct MagicItem : BaseFormComponent {
  unsigned char magicItemState[0xc8];
};
struct BGSModelMaterialSwap : BaseFormComponent {
  void *modelData[5];
  void *materialSwap;
  float colorRemapping;
};
struct TESIcon : BaseFormComponent {
  void *textureName;
};
struct TESWeightForm : BaseFormComponent {
  float weight;
};
struct BGSEquipType : BaseFormComponent {
  virtual void componentMethod1();
  virtual void componentMethod2();
  virtual void componentMethod3();
  virtual void componentMethod4();
  virtual void componentMethod5();
  virtual void componentMethod6();
  virtual void componentMethod7();
  virtual void setSlot(unsigned);
  void *slot;
};
struct BGSDestructibleObjectForm : BaseFormComponent {
  void *destructionData;
};
struct BGSPickupPutdownSounds : BaseFormComponent {
  void *pickupSound, *dropSound;
};
struct IngredientItem : MagicItem,
                        BGSModelMaterialSwap,
                        TESIcon,
                        TESWeightForm,
                        BGSEquipType,
                        BGSDestructibleObjectForm,
                        BGSPickupPutdownSounds {};
extern void TESFile_GetChunkData(TESFile *, void *, unsigned);
extern void TESForm_LoadData(IngredientItem *, TESFile *, void *, unsigned short);
extern void TESModel_LoadModelChunk(BGSModelMaterialSwap *, TESFile *);
extern void TESTexture_LoadTextureChunk(TESIcon *, TESFile *);
extern void BGSDestructibleObjectForm_LoadChunk(BGSDestructibleObjectForm *, TESFile *);

// src: IngredientItem RTTI and record tags in its loading switch
void LoadIngredientChunk(IngredientItem *item, TESFile *file, int type) {
  // Record tags are stored with their first character in the low byte.
  switch (type) {
  case 'ATAD':
    TESForm_LoadData(item, file, 0, 0);
    break;
  case 'CDOM': {
    float color = 0.0f;
    TESFile_GetChunkData(file, &color, sizeof(color));
    static_cast<BGSModelMaterialSwap *>(item)->colorRemapping = color;
    break;
  }
  case 'CMAD':
  case 'DTSD':
  case 'TSED':
    BGSDestructibleObjectForm_LoadChunk(item, file);
    break;
  case 'DDOM':
  case 'DSOM':
  case 'LDOM':
  case 'TDOM':
    TESModel_LoadModelChunk(item, file);
    break;
  case 'MANY': {
    unsigned formID = 0;
    TESFile_GetChunkData(file, &formID, sizeof(formID));
    item->pickupSound =
        reinterpret_cast<void *>(static_cast<unsigned __int64>(formID));
    break;
  }
  case 'MANZ': {
    unsigned formID = 0;
    TESFile_GetChunkData(file, &formID, sizeof(formID));
    item->dropSound =
        reinterpret_cast<void *>(static_cast<unsigned __int64>(formID));
    break;
  }
  case 'NOCI':
    TESTexture_LoadTextureChunk(item, file);
    break;
  case 'PYTE': {
    unsigned formID = 0;
    TESFile_GetChunkData(file, &formID, sizeof(formID));
    item->setSlot(formID);
    break;
  }
  case 'SDOM': {
    unsigned formID = 0;
    TESFile_GetChunkData(file, &formID, sizeof(formID));
    static_cast<BGSModelMaterialSwap *>(item)->materialSwap =
        reinterpret_cast<void *>(static_cast<unsigned __int64>(formID));
    break;
  }
  }
}
}   // namespace f4m_140075cd0

// @f4 0x140075fd0
// IngredientItem::CopyMagicItemData   ingredientitem.cpp:155
namespace f4m_140075fd0 {
void IngredientItem_CopyMagicItemData(void* self, void* other) {
    if (!other) return;
    if (*(uint8_t*)((char*)other + 0x1a) != *(uint8_t*)((char*)self + 0x1a)) return;
    *(int*)((char*)self + 0x178) = *(int*)((char*)other + 0x178);
    *(int*)((char*)self + 0x17c) = *(int*)((char*)other + 0x17c);
}
}   // namespace f4m_140075fd0

// @f4 0x140076000
// <lambda_6d84c717ccb703e92bd0fd66bac2c537>::<lambda_6d84c717ccb703e92bd0fd66bac2c537>   bsqueuedresourcecollection.h:216
namespace f4m_140076000 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_6d84c717_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140076000

// @f4 0x140076010
// <lambda_6d84c717ccb703e92bd0fd66bac2c537>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140076010 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_6d84c717_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140076010

// @f4 0x140076090
// <lambda_715864e0944684ab382305b9b45375f6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140076090 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_715864e0_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140076090

// @f4 0x140076120
// <lambda_b2e6bb4fd518777620d5761177a8964f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140076120 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_b2e6bb4f_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140076120

// @f4 0x140076140
// <lambda_b2e6bb4fd518777620d5761177a8964f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140076140 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_b2e6bb4f(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140076140

// @f4 0x140076170
// <lambda_e72fb014959fcf6b6f592fc032b32f45>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140076170 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e72fb014_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140076170

// @f4 0x1400761c0
// <lambda_e72fb014959fcf6b6f592fc032b32f45>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1400761c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e72fb014(ManagedObject* const& object)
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
}   // namespace f4m_1400761c0

// @f4 0x140076220
// BSCRC32::CRC<unsigned __int64>   bscrc32.h:107
namespace f4m_140076220 {
void BSCRC32_GenerateCRC(void*, void*, uint32_t);

uint32_t BSCRC32_CRC(void** self, uint32_t v)
{
    uint32_t out;
    BSCRC32_GenerateCRC(&out, *self, v);
    return out;
}
}   // namespace f4m_140076220

// @f4 0x140076240
// BSCRC32::CRC<unsigned __int64>   bscrc32.h:96
namespace f4m_140076240 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_140076240

// @f4 0x140076260
// BSTSetBase<BSTSetTraits<unsigned __int64,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<`anonymous namespace'::ItemPairSaver>   bstset.h:95
namespace f4m_140076260 {
void BSTScatterTableBase_ForEachImpl(uint64_t* next, uint64_t* value);

void BSTSetBase_ForEach(uint64_t* object, uint64_t value)
{
    uint64_t copy = value;
    BSTScatterTableBase_ForEachImpl(object + 1, &copy);
}
}   // namespace f4m_140076260

// @f4 0x140076280
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,unsigned __int64,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1520
namespace f4m_140076280 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The buffer a save game is written to.  src: modding community (Buffout 4 PDB, name)
class BGSSaveGameBuffer {
public:
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void BGSSaveGameBuffer_SaveFormID(uint32_t formID, uint32_t flags);
};

// A hash table: a set of pairs of form ids.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ItemPairSet {
public:
    struct Entry {
        uint64_t key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<unsigned___int64,BSTScatterTableDefaultHashPolicy,BSTS  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Saves both form ids of each pair.  src: modding community (Buffout 4 PDB, name)
struct ItemPairSaver {
    void operator()(const uint64_t& pair)
    {
        uint64_t ids = pair;
        buffer->BGSSaveGameBuffer_SaveFormID(uint32_t(ids >> 32), 0);
        buffer->BGSSaveGameBuffer_SaveFormID(uint32_t(ids), 0);
    }

    BGSSaveGameBuffer* buffer;
};
}

// BSTSetBase<...>::SetForEachShimFunctor: calls a set functor that returns nothing.  src: modding community (Buffout 4
// PDB, name)
template <class F>
struct SetForEachShimFunctor {
    BSContainer::ForEachResult operator()(const uint64_t& key)
    {
        functor(key);
        return BSContainer::kContinue;
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void ItemPairSet::BSTScatterTableBase_ForEachImpl<SetForEachShimFunctor<ItemPairSaver>>(SetForEachShimFunctor<ItemPairSaver>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140076280

// @f4 0x1400763a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,unsigned __int64,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:962
namespace f4m_1400763a0 {
struct HashSlot
{
    uint64_t value;
    HashSlot* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashSlot* endOfChain;
    void* allocator;
    HashSlot* slots;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeSlots(HashSlot* slots)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, slots, false);
}

typedef void (*ClearSlot)(HashSlot* value, HashSlot* storage);

void BSTScatterTableBase_KillTable(HashTable* table, ClearSlot clear, bool releaseStorage)
{
    HashSlot* slot = table->slots;
    if (slot)
    {
        uint32_t remaining = table->capacity;
        while (remaining != 0)
        {
            --remaining;
            if (slot->next)
            {
                clear(slot, slot);
                slot->next = 0;
            }
            ++slot;
        }

        if (releaseStorage)
        {
            FreeSlots(table->slots);
            table->capacity = 0;
            table->slots = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }

    table->freeCount = table->capacity;
    table->nextFree = table->capacity;
}
}   // namespace f4m_1400763a0

// @f4 0x140076460
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,unsigned __int64,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:438
namespace f4m_140076460 {
struct ScatterEntry_140076460 {
    uint64_t key;
    ScatterEntry_140076460* next;

    ScatterEntry_140076460(const uint64_t& newKey, ScatterEntry_140076460* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140076460;
extern ScatterEntry_140076460* BSTScatterTableKernel_GetNewEntry(ScatterTable_140076460* table, ScatterEntry_140076460* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140076460 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140076460* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry_140076460* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable_140076460::InsertEntry(ScatterEntry_140076460* entries, uint32_t hash, const uint64_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_140076460* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140076460(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140076460* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140076460* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_140076460* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140076460(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140076460), entry, sizeof(ScatterEntry_140076460));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140076460(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140076460

// @f4 0x140076590
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,unsigned __int64,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1058
namespace f4m_140076590 {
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
}   // namespace f4m_140076590

// @f4 0x140076700
// ConcreteFormFactory<IngredientItem,33>::ConcreteFormFactory<IngredientItem,33>   tesform.h:206
namespace f4m_140076700 {
class IngredientItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    const char* name;
};

// src: RTTI for ConcreteFormFactory<IngredientItem, 33>; registers the named form factory.
template <>
ConcreteFormFactory<IngredientItem, 33>::ConcreteFormFactory(const char* name) : name(name)
{
    IFormFactory_RegisterFormFactory(33, this);
}
}   // namespace f4m_140076700

// @f4 0x140076730
// ConcreteObjectFormFactory<IngredientItem,33,5,1>::ConcreteObjectFormFactory<IngredientItem,33,5,1>   tesform.h:231
namespace f4m_140076730 {
class IngredientItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name) : name(name) { IFormFactory_RegisterFormFactory(static_cast<uint8_t>(Type), this); }
    virtual ~ConcreteFormFactory();
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the IngredientItem object factory specialization.
template <>
ConcreteObjectFormFactory<IngredientItem, 33, 5, 1>::ConcreteObjectFormFactory(const char* name)
    : ConcreteFormFactory<IngredientItem, 33>(name)
{}
}   // namespace f4m_140076730

// @f4 0x1400767c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,unsigned __int64,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1024
namespace f4m_1400767c0 {
// Empties a scatter table whose entries hold one item (a set: the item is both key and value): destroys the item of
// every used entry, frees the entry array and resets the counts.

typedef unsigned int uint32_t;

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* heap, int* state);                 // heap initialization
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);  // MemoryManager::Deallocate (src: CommonLibF4)

inline void FreeMemory(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, block, false);
}

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char item[8];
        Entry* next;
    };

    void BSTScatterTableBase_dtor();

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    unsigned char unknown010[0x10];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(void* key, void* value);  // destroys an entry's key and value

void ScatterTable::BSTScatterTableBase_dtor()
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor(entry->item, entry->item);
                entry->next = 0;
            }
            ++entry;
        }
        FreeMemory(entries);
        capacity = 0;
        freeCount = 0;
        entries = 0;
        freeIndex = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
        freeIndex = 0;
    }
}
}   // namespace f4m_1400767c0

// @f4 0x1400768f0
// ConcreteFormFactory<IngredientItem,33>::~ConcreteFormFactory<IngredientItem,33>   tesform.h:207
namespace f4m_1400768f0 {
class IngredientItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    const char* name;
};

// src: RTTI for ConcreteFormFactory<IngredientItem, 33>; unregisters the form factory.
template <>
ConcreteFormFactory<IngredientItem, 33>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(33);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1400768f0

// @f4 0x140076920
// ConcreteObjectFormFactory<IngredientItem,33,5,1>::~ConcreteObjectFormFactory<IngredientItem,33,5,1>
namespace f4m_140076920 {
class IngredientItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory() {
        IFormFactory_UnregisterFormFactory(static_cast<uint8_t>(Type));
        IFormFactory_dtor(this);
    }
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the IngredientItem object factory specialization; destroys its form-factory base.
template <>
ConcreteObjectFormFactory<IngredientItem, 33, 5, 1>::~ConcreteObjectFormFactory()
{}
}   // namespace f4m_140076920

// @f4 0x1400769c0
// BSTSetBase<BSTSetTraits<unsigned __int64,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachShimFunctor<`anonymous namespace'::ItemPairSaver>::operator()   bstset.h:136
namespace f4m_1400769c0 {
// Object that receives the id halves.
struct IdHalfCarrier
{
    void* target;   // 0x00
};

// Object holding the carrier the id is sent through.
struct IdHalfSource
{
    IdHalfCarrier* carrier;   // 0x00
};

void BGSSaveGameBuffer_SaveFormID(void* target, uint32_t value, uint32_t reserved);

// Splits the id found through the carrier into its two halves and hands each to the target.
int32_t BSTSetBase_SetForEachShimFunctor_op_call(IdHalfSource* source, uint64_t* id)
{
    IdHalfCarrier* carrier = source->carrier;
    uint64_t value = *id;
    BGSSaveGameBuffer_SaveFormID(carrier->target, (uint32_t)(value >> 32), 0);
    BGSSaveGameBuffer_SaveFormID(carrier->target, (uint32_t)value, 0);
    return 1;
}
}   // namespace f4m_1400769c0

// @f4 0x140076a00
// `anonymous namespace'::ItemPairSaver::operator()   ingredientitem.cpp:299
namespace f4m_140076a00 {
// Holder whose first field points at the object that receives the id halves.
struct IdCarrier
{
    void* target;   // 0x00
};

void BGSSaveGameBuffer_SaveFormID(void* target, uint32_t value, uint32_t reserved);

// Splits the id into its two halves and hands each to the target.
int32_t ItemPairSaver_op_call(IdCarrier* carrier, uint64_t id)
{
    BGSSaveGameBuffer_SaveFormID(carrier->target, (uint32_t)(id >> 32), 0);
    BGSSaveGameBuffer_SaveFormID(carrier->target, (uint32_t)id, 0);
    return 1;
}
}   // namespace f4m_140076a00

// @f4 0x140076ac0
// BSTScatterTableEntry<unsigned __int64,unsigned __int64,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_140076ac0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<unsigned___int64, (a set: no value)>: one slot of the hash table.
struct Unsigned___int64SetEntry {
    uint64_t key;
    Unsigned___int64SetEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    Unsigned___int64SetEntry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
Unsigned___int64SetEntry* Unsigned___int64SetEntry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140076ac0

// @f4 0x140076b10
// ConcreteFormFactory<IngredientItem,33>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140076b10 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class IngredientItem;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<IngredientItem, 33>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<IngredientItem, 33>* object, unsigned int flags)
{
    object->ConcreteFormFactory<IngredientItem, 33>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140076b10
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140076b80
// ConcreteObjectFormFactory<IngredientItem,33,5,1>::`scalar deleting destructor'
namespace f4m_140076b80 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142c4f488[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfIngredientItem; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfIngredientItem(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4f488;
    IFormFactory_UnregisterFormFactory(33);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140076b80

// @f4 0x140076bf0
// IngredientItem::`scalar deleting destructor'
namespace f4m_140076bf0 {
class IngredientItem {
public:
    void* IngredientItem_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IngredientItem_dtor(void* object);

void* IngredientItem::IngredientItem_scalar_deleting_destructor(unsigned int flags)
{
    IngredientItem_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140076bf0

// @f4 0x140076c60
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,unsigned __int64,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_140076c60 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace f4m_140076c60

// @f4 0x140076d50
// ConcreteFormFactory<IngredientItem,33>::Create   tesform.h:210
namespace f4m_140076d50 {
class MemoryManager;
class IngredientItem;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern IngredientItem* IngredientItem_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<IngredientItem, static_cast<ENUM_FORM_ID>(33)> {
public:
    virtual IngredientItem* ConcreteFormFactory_Create();
};

// src: RTTI identifies the form factory specialization.
IngredientItem* ConcreteFormFactory<IngredientItem, static_cast<ENUM_FORM_ID>(33)>::ConcreteFormFactory_Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x188;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return IngredientItem_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140076d50

// @f4 0x140076da0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,unsigned __int64,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_140076da0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

// src: uses the global memory manager's deallocator with the aligned flag clear.
void FreeAllocatorEntry_140076da0(void*, void* allocation)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, allocation, false);
}
}   // namespace f4m_140076da0

// @f4 0x140076e70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,unsigned __int64,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1133
namespace f4m_140076e70 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct _140076e70_Entry {
    uint64_t val;
    _140076e70_Entry* next;
};

struct _140076e70_Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    _140076e70_Entry* sentinel;
    uint64_t f18;
    _140076e70_Entry* entries;

    // Looks up a 64-bit key in the scatter table and stores it on hit.
    // src: reasoned name
    bool Find_140076e70(const uint64_t* key, uint64_t* out);
};

bool _140076e70_Table::Find_140076e70(const uint64_t* key, uint64_t* out) {
    uint32_t h;
    BSCRC32_GenerateCRC(&h, *key, 0);
    _140076e70_Entry* found = 0;
    if (entries) {
        _140076e70_Entry* cur = &entries[h & (capacity - 1)];
        if (cur && cur->next) {
            uint64_t k = *key;
            do {
                if (cur->val == k) {
                    found = cur;
                    break;
                }
                cur = cur->next;
            } while (cur && cur != sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *out = found->val;
    }
    return ok;
}
}   // namespace f4m_140076e70

// @f4 0x140076f00
// IngredientItem::GetCastingType   ingredientitem.h:92
namespace f4m_140076f00 {
class IngredientItem;

unsigned int IngredientItem_GetCastingType(const IngredientItem*)
{
    return 0x1u;
}
}   // namespace f4m_140076f00

// @f4 0x140076f10
// BGSLoadFormData::GetChangeFlags   bgsloadformbuffer.h:70
namespace f4m_140076f10 {
// Source record holding the counter at 0x18.
struct CountSource
{
    uint8_t unknown000[0x18];
    uint32_t counter;   // 0x18
};

// Copies the source's counter out and returns the destination pointer.
uint32_t* BGSLoadFormData_GetChangeFlags(CountSource* source, uint32_t* destination)
{
    *destination = source->counter;
    return destination;
}
}   // namespace f4m_140076f10

// @f4 0x140076f20
// BGSSaveFormBuffer::GetChangeFlags   bgssaveformbuffer.h:38
namespace f4m_140076f20 {
// Source record whose counter sits at 0x1b (byte aligned).
struct CountSource1b
{
    uint8_t unknown000[0x1b];
    uint8_t counterBytes[4];   // 0x1b
};

// Copies the source's counter out and returns the destination pointer.
uint32_t* BGSSaveFormBuffer_GetChangeFlags(CountSource1b* source, uint32_t* destination)
{
    *destination = *(const uint32_t*)source->counterBytes;
    return destination;
}
}   // namespace f4m_140076f20

// @f4 0x140076f30
// IngredientItem::GetChunkID   ingredientitem.h:170
namespace f4m_140076f30 {
class IngredientItem;

unsigned int IngredientItem_GetChunkID(const IngredientItem*)
{
    return 0x54494e45u;
}
}   // namespace f4m_140076f30

// @f4 0x140076f40
// IngredientItem::GetData   ingredientitem.h:174
namespace f4m_140076f40 {
struct Obj { char m_pad[1]; };
Obj* IngredientItem_GetData(Obj* self) { return (Obj*)((char*)self + 0x178); }
}   // namespace f4m_140076f40

// @f4 0x140076f50
// IngredientItem::GetData   ingredientitem.h:175
namespace f4m_140076f50 {
void *IngredientItem_GetData_2(void *object) {
  return static_cast<char *>(object) + 0x178;
}
}   // namespace f4m_140076f50

// @f4 0x140076f60
// IngredientItem::GetDataSize   ingredientitem.h:179
namespace f4m_140076f60 {
class IngredientItem;

unsigned int IngredientItem_GetDataSize(const IngredientItem*)
{
    return 0x8u;
}
}   // namespace f4m_140076f60

// @f4 0x140076f70
// IngredientItem::GetDelivery   ingredientitem.h:95
namespace f4m_140076f70 {
// Returns zero.
int IngredientItem_GetDelivery() { return 0; }
}   // namespace f4m_140076f70

// @f4 0x140076f80
// ConcreteFormFactory<IngredientItem,33>::GetFormID   tesform.h:219
namespace f4m_140076f80 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: IngredientItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetIngredientItemFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x21);
}
}   // namespace f4m_140076f80

// @f4 0x140076f90
// ConcreteFormFactory<IngredientItem,33>::GetFormName   tesform.h:215
namespace f4m_140076f90 {
// src: RTTI ?$ConcreteFormFactory@VIngredientItem@@$0CB@, virtual slot 2 of the
// concrete form factory instantiated for IngredientItem; it hands back the form
// it created, held in the pointer at offset 8.
struct ConcreteFormFactoryIngredientItem
{
    int32_t unk00;
    void *unk08;
};

void *ConcreteFormFactory_GetFormName(ConcreteFormFactoryIngredientItem *self)
{
    return self->unk08;
}
}   // namespace f4m_140076f90

// @f4 0x140076fa0
// IngredientItem::GetIngredientEffectLearned   ingredientitem.h:113
namespace f4m_140076fa0 {
// Tests a single bit in a 16-bit flag field. // src: reasoned name

bool TestFlag(void* self, unsigned int bit)
{
    unsigned short flags = *(unsigned short*)((char*)self + 0x180);
    return (flags & (1u << bit)) != 0;
}
}   // namespace f4m_140076fa0

// @f4 0x140076fb0
// BSTSetBase<BSTSetTraits<unsigned __int64,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::GetIsElement   bstset.h:68
namespace f4m_140076fb0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140076fb0 { uint64_t key; ScatterEntry_140076fb0* next; };

struct ScatterTable_140076fb0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140076fb0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140076fb0* entries;

    __forceinline ScatterEntry_140076fb0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_140076fb0* result = 0;
        if (entries) {
            ScatterEntry_140076fb0* e = &entries[hash & (capacity - 1)];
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

struct Owner_140076fb0 {
    uint8_t pad0[0x8];
    ScatterTable_140076fb0 table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains_140076fb0(Owner_140076fb0* owner, const uint64_t& key)
{
    return owner->table.find(key) ? true : false;
}
}   // namespace f4m_140076fb0

// @f4 0x140077040
// IngredientItem::GetMaxEffectCount   ingredientitem.h:101
namespace f4m_140077040 {
class IngredientItem;

unsigned int IngredientItem_GetMaxEffectCount(const IngredientItem*)
{
    return 0x4u;
}
}   // namespace f4m_140077040

// @f4 0x140077050
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,unsigned __int64,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:236
namespace f4m_140077050 {
struct HashEntry_140077050
{
    uint64_t value;     // 00
    HashEntry_140077050* next;    // 08
};

struct HashTable_140077050
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140077050* BSTScatterTableKernel_GetNewEntry(HashTable_140077050* table, HashEntry_140077050* entries)
{
    HashEntry_140077050* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140077050* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140077050

// @f4 0x1400770a0
// ConcreteObjectFormFactory<IngredientItem,33,5,1>::GetObjectCategory   tesform.h:235
namespace f4m_1400770a0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: IngredientItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetIngredientItemFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace f4m_1400770a0

// @f4 0x1400770b0
// ConcreteObjectFormFactory<IngredientItem,33,5,1>::GetObjectName   tesform.h:233
namespace f4m_1400770b0 {
struct HolderF
{
    void* unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(HolderF* self)
{
    return self->unk08;
}
}   // namespace f4m_1400770b0

// @f4 0x1400770c0
// ConcreteObjectFormFactory<IngredientItem,33,5,1>::GetObjectType   tesform.h:234
namespace f4m_1400770c0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, IngredientItem factory object-type template argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(5);
}
}   // namespace f4m_1400770c0

// @f4 0x1400770d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,unsigned __int64,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:171
namespace f4m_1400770d0 {
// BSTScatterTableKernel_GetOccupied: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1400770d0 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1400770d0(const Entry_1400770d0* a_it, const Entry_1400770d0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1400770d0* BSTScatterTableKernel_GetOccupied(Entry_1400770d0* a_begin, Entry_1400770d0* a_end)
{
    while (IsEmpty_1400770d0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1400770d0

// @f4 0x1400770f0
// BGSLoadFormData::GetOldChangeFlags   bgsloadformbuffer.h:72
namespace f4m_1400770f0 {
// Source record holding the counter at 0x1c.
struct CountSource1c
{
    uint8_t unknown000[0x1c];
    uint32_t counter;   // 0x1c
};

// Copies the source's counter out and returns the destination pointer.
uint32_t* BGSLoadFormData_GetOldChangeFlags(CountSource1c* source, uint32_t* destination)
{
    *destination = source->counter;
    return destination;
}
}   // namespace f4m_1400770f0

// @f4 0x140077100
// IngredientItem::GetSkillUseModifierUseDefaultValue   ingredientitem.h:152
namespace f4m_140077100 {
// src: reasoned name (returns a global float constant)
extern float DAT_142c4b1f0;

float IngredientItem_GetSkillUseModifierUseDefaultValue()
{
    return DAT_142c4b1f0;
}
}   // namespace f4m_140077100

// @f4 0x140077110
// IngredientItem::GetSpellType   ingredientitem.h:89
namespace f4m_140077110 {
class IngredientItem;

unsigned int IngredientItem_GetSpellType(const IngredientItem*)
{
    return 0x8u;
}
}   // namespace f4m_140077110

// @f4 0x140077120
// BSTScatterTableDefaultHashPolicy<unsigned __int64>::Hash   bstscattertable.h:1634
namespace f4m_140077120 {
void BSCRC32_GenerateCRC(void*, void*, int);
uint32_t BSTScatterTableDefaultHashPolicy_Hash(void*, void** p)
{
    uint32_t out;
    BSCRC32_GenerateCRC(&out, *p, 0);
    return out;
}
}   // namespace f4m_140077120

// @f4 0x1400771c0
// IngredientItem::IsFood   ingredientitem.h:84
namespace f4m_1400771c0 {
struct FakeVtbl { void* pad[128]; void* (*vf)(void*); };
struct S { FakeVtbl* vtbl; };
uint32_t IngredientItem_IsFood(S* self)
{
    void* p = self->vtbl->vf(self);
    return (*(uint8_t*)((char*)p + 4) >> 1) & 1;
}
}   // namespace f4m_1400771c0

// @f4 0x1400771e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,unsigned __int64,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:148
namespace f4m_1400771e0 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1400771e0

// @f4 0x1400771f0
// BSTScatterTableEntry<unsigned __int64,unsigned __int64,BSTSetKeyValuePolicy>::QKey   bstscattertable.h:77
namespace f4m_1400771f0 {
// Returns the object pointer unchanged.
void* BSTScatterTableEntry_QKey(void* object)
{
    return object;
}
}   // namespace f4m_1400771f0

// @f4 0x140077200
// BSTSetKeyValuePolicy<unsigned __int64,unsigned __int64>::QKey   bstset.h:32
namespace f4m_140077200 {
// Returns the object pointer unchanged.
void* BSTSetKeyValuePolicy_QKey(void* object)
{
    return object;
}
}   // namespace f4m_140077200

// @f4 0x140077210
// BSTSetBase<BSTSetTraits<unsigned __int64,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::QSize   bstset.h:91
namespace f4m_140077210 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTSetBase_QSize(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_140077210

// @f4 0x140077220
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,unsigned __int64,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1243
namespace f4m_140077220 {
// src: reasoned name (returns the difference between two counters stored four
// bytes apart in the same object)
struct CountPair
{
    int unk00;
    int unk04;
    int unk08;
};

int BSTScatterTableBase_QSizeImpl(CountPair* counts)
{
    return counts->unk04 - counts->unk08;
}
}   // namespace f4m_140077220

// @f4 0x140077230
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,unsigned __int64,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:163
namespace f4m_140077230 {
// src: reasoned name

extern unsigned char DAT_1436cfe80[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436cfe80;
}
}   // namespace f4m_140077230

// @f4 0x140077240
// BSTScatterTableEntry<unsigned __int64,unsigned __int64,BSTSetKeyValuePolicy>::QValue   bstscattertable.h:78
namespace f4m_140077240 {
// Returns the object pointer unchanged.
void* BSTScatterTableEntry_QValue(void* object)
{
    return object;
}
}   // namespace f4m_140077240

// @f4 0x140077250
// BSTSetKeyValuePolicy<unsigned __int64,unsigned __int64>::QValue   bstset.h:33
namespace f4m_140077250 {
// Returns the object pointer unchanged.
void* BSTSetKeyValuePolicy_QValue(void* object)
{
    return object;
}
}   // namespace f4m_140077250

// @f4 0x140077260
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,unsigned __int64,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140077260 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 8> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_2(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140077260
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140077370
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,unsigned __int64,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:370
namespace f4m_140077370 {
struct SetEntry
{
    uint64_t key;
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

extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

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
bool BSTScatterTableKernel_SetAt_2(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
}   // namespace f4m_140077370

// @f4 0x140077510
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,unsigned __int64,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1077
namespace f4m_140077510 {
struct HashMap_140077510
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140077510* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140077510* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_140077510* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140077510

// @f4 0x1429a41e0
// `dynamic initializer for 'IngredientItem::iIngredientAlchemyUses''   ingredientitem.cpp:48
namespace f4m_1429a41f0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char IngredientItem_iIngredientAlchemyUses[];
void SettingT_InitCollection();
void destroy_iIngredientAlchemyUses();
int atexit_f(void (*callback)());

// src: string iIngredientAlchemyUses; registers the game setting and its exit handler.
int RegisterIIngredientAlchemyUses() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(IngredientItem_iIngredientAlchemyUses);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iIngredientAlchemyUses);
}
}   // namespace f4m_1429a41f0

// @f4 0x1429a4240
// `dynamic initializer for 'IngredientItem::iIngredientUseEffectThreshold''   ingredientitem.cpp:47
namespace f4m_1429a4250 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char IngredientItem_iIngredientUseEffectThreshold[];
void SettingT_InitCollection();
void destroy_iIngredientUseEffectThreshold();
int atexit_f(void (*callback)());

// src: string iIngredientUseEffectThreshold; registers the game setting and its exit handler.
int RegisterIIngredientUseEffectThreshold() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(IngredientItem_iIngredientUseEffectThreshold);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iIngredientUseEffectThreshold);
}
}   // namespace f4m_1429a4250

// @f4 0x1429a42a0
// `dynamic initializer for 'IngredientItem::iIngredientWortcraftUses''   ingredientitem.cpp:49
namespace f4m_1429a42b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char IngredientItem_iIngredientWortcraftUses[];
void SettingT_InitCollection();
void destroy_iIngredientWortcraftUses();
int atexit_f(void (*callback)());

// src: string iIngredientWortcraftUses; registers the game setting and its exit handler.
int RegisterIIngredientWortcraftUses() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(IngredientItem_iIngredientWortcraftUses);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iIngredientWortcraftUses);
}
}   // namespace f4m_1429a42b0

// @f4 0x1429a4300
// `anonymous namespace'::`dynamic initializer for 'KnownFailures''   ingredientitem.cpp:44
namespace f4m_1429a4310 {
void destroy_KnownFailures();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_KnownFailures()
{
    return atexit_f(destroy_KnownFailures);
}
}   // namespace f4m_1429a4310

// @f4 0x1429a4380
// `anonymous namespace'::`dynamic initializer for 'sIngredientFactory''   ingredientitem.cpp:56
namespace f4m_1429a4390 {
// Registers the IngredientItem concrete object-form factory at startup.
extern "C" {
    extern void* sIngredientFactory_f;
    extern char DAT_142c4f4d8[];
    void IFormFactory_RegisterFormFactory(char aFormType, void* aSlot);
    void destroy_sIngredientFactory();
    void atexit_f(void (*aFactory)());
}

void init_sIngredientFactory() {
    IFormFactory_RegisterFormFactory(0x21, &sIngredientFactory_f);
    sIngredientFactory_f = (void*)DAT_142c4f4d8;
    atexit_f(&destroy_sIngredientFactory);
}
}   // namespace f4m_1429a4390

// @f4 0x142b53170
// `dynamic atexit destructor for 'IngredientItem::iIngredientAlchemyUses''
namespace f4m_142b53180 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "iIngredientAlchemyUses".
extern SettingT<GameSettingCollection> IngredientItem_iIngredientAlchemyUses;

// Exit-time destructor of the game setting "iIngredientAlchemyUses".  src: STRING "iIngredientAlchemyUses" (the setting's key)
void DestroyGameSetting_iIngredientAlchemyUses()
{
    IngredientItem_iIngredientAlchemyUses.~SettingT();
}
}   // namespace f4m_142b53180

// @f4 0x142b531b0
// `dynamic atexit destructor for 'IngredientItem::iIngredientUseEffectThreshold''
namespace f4m_142b531c0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "iIngredientUseEffectThreshold".
extern SettingT<GameSettingCollection> IngredientItem_iIngredientUseEffectThreshold;

// Exit-time destructor of the game setting "iIngredientUseEffectThreshold".  src: STRING "iIngredientUseEffectThreshold" (the setting's key)
void DestroyGameSetting_iIngredientUseEffectThreshold()
{
    IngredientItem_iIngredientUseEffectThreshold.~SettingT();
}
}   // namespace f4m_142b531c0

// @f4 0x142b531f0
// `dynamic atexit destructor for 'IngredientItem::iIngredientWortcraftUses''
namespace f4m_142b53200 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "iIngredientWortcraftUses".
extern SettingT<GameSettingCollection> IngredientItem_iIngredientWortcraftUses;

// Exit-time destructor of the game setting "iIngredientWortcraftUses".  src: STRING "iIngredientWortcraftUses" (the setting's key)
void DestroyGameSetting_iIngredientWortcraftUses()
{
    IngredientItem_iIngredientWortcraftUses.~SettingT();
}
}   // namespace f4m_142b53200

// @f4 0x142b53230
// `anonymous namespace'::`dynamic atexit destructor for 'KnownFailures''
namespace f4m_142b53240 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436cfe30;
void BSTScatterTableBase_dtor(void *object);

void destroy_KnownFailures_2() { BSTScatterTableBase_dtor(&DAT_1436cfe30); }
}   // namespace f4m_142b53240

// @f4 0x142b53280
// `anonymous namespace'::`dynamic atexit destructor for 'sIngredientFactory''
namespace f4m_142b53290 {
class IngredientItem;

void IFormFactory_UnregisterFormFactory(uint8_t formType);

// src: RTTI
struct IFormFactory
{
    virtual void unk00();
};

void IFormFactory_dtor(IFormFactory* factory);

// src: RTTI
template <class T, uint32_t FormType>
class ConcreteFormFactory : public IFormFactory
{
public:
    ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(static_cast<uint8_t>(FormType));
        IFormFactory_dtor(this);
    }
    virtual void unk00();
};

typedef ConcreteFormFactory<IngredientItem, 33> IngredientFactory;

extern IngredientFactory sIngredientFactory_f;

// Start-up initialiser: constructs the factory for ingredient forms (form type 0x21) in its static storage.
void destroy_sIngredientFactory()
{
    sIngredientFactory_f.ConcreteFormFactory<IngredientItem, 33>::ConcreteFormFactory();
}
}   // namespace f4m_142b53290
