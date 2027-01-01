#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <string.h>
#include <stddef.h>
#include <intrin.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x14058a490
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14058a4a0 {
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
}   // namespace f4m_14058a4a0

// @f4 0x14058a4e0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14058a4f0 {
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
}   // namespace f4m_14058a4f0

// @f4 0x14058a530
// SCENE_QUESTSTAGEDATA::SCENE_QUESTSTAGEDATA   bgsscene.cpp:184
namespace f4m_14058a540 {
struct Object;

struct Object
{
	unsigned short u0;
	unsigned short u2;
};

extern unsigned short TESQuestStage_usInvalidStageIndexC;

Object* SCENE_QUESTSTAGEDATA_ctor(Object* apThis)
{
	apThis->u0 = (unsigned short)TESQuestStage_usInvalidStageIndexC;
	apThis->u2 = (unsigned short)TESQuestStage_usInvalidStageIndexC;
	return apThis;
}
}   // namespace f4m_14058a540

// @f4 0x14058a680
// BGSScene::~BGSScene   bgsscene.cpp:227
namespace f4m_14058a690 {
extern uint8_t DAT_142cb7118[];
extern uint8_t DAT_142cb7370[];
extern void IKeywordFormBase_dtor(uint64_t);
extern void TESForm_dtor(uint64_t);
extern void BGSScene_ClearData(uint64_t);
extern void TESQuest_RemoveScene(uint64_t, uint64_t);
extern void TESCondition_dtor(uint64_t);
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);

void BGSScene_dtor(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142cb7118);
  argument1[4] = reinterpret_cast<uint64_t>(DAT_142cb7370);
  if (argument1[0x15] != 0) {
    TESQuest_RemoveScene((uint64_t)(argument1[0x15]), (uint64_t)(argument1));
  }
  BGSScene_ClearData((uint64_t)(argument1));
  TESCondition_dtor((uint64_t)(argument1 + 0x18));
  if (argument1[0x12] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1 + 0x12));
    *(uint32_t *)(argument1 + 0x14) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x14));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1 + 0x12));
  if (argument1[0xf] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1 + 0xf));
    *(uint32_t *)(argument1 + 0x11) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x11));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1 + 0xf));
  if (argument1[0xc] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1 + 0xc));
    *(uint32_t *)(argument1 + 0xe) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0xe));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1 + 0xc));
  if (argument1[9] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1 + 9));
    *(uint32_t *)(argument1 + 0xb) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0xb));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1 + 9));
  if (argument1[6] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1 + 6));
    *(uint32_t *)(argument1 + 8) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 8));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1 + 6));
  IKeywordFormBase_dtor((uint64_t)(argument1 + 4));
  TESForm_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_14058a690

// @f4 0x14058a7d0
// BGSScene::KillSDM   bgsscene.cpp:241
namespace f4m_14058a7e0 {
class BGSKeywordForm;
class BGSScene;

// src: reasoned layout (8 bytes: the quest-stage table entries are 0x18 long); field names are guesses
struct SCENE_QUESTSTAGEDATA
{
    uint32_t uiQuestStage;
    uint32_t uiFlags;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(Entry* apEntries) const { MemoryManager::Instance().Deallocate(apEntries, false); }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    // kept out of line in the game (called through a function reference)
    static void NoOpFunctor(const key_type& arKey, const value_type& arValue);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    void Clear(bool abFreeMemory = true) { KillTable(BSTScatterTableKernel<Traits>::NoOpFunctor, abFreeMemory); }

private:
    // src: PC_PDB_2019 private template KillTable<F>(F&, bool) (kept copies e.g. 0x14016e430)
    template <class F>
    void KillTable(F& aFunctor, bool abFreeMemory)
    {
        typename Traits::entry_type* pEntry = pTable;
        if (pEntry) {
            unsigned int uiCount = this->uiSize;
            while (uiCount) {
                --uiCount;
                if (pEntry->pNext) {
                    aFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
            if (abFreeMemory) {
                Traits::allocator_type::Deallocate(pTable);
                this->uiSize = 0;
                pTable = 0;
            }
        } else {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

protected:
    typename Traits::entry_type* pTable;
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

// BSTScatterTableKernel<...SCENE_QUESTSTAGEDATA...>::NoOpFunctor (0x140595bd0): its decorated name is not in the shared
// symbol map, so the quest-stage tables' Clear passes it under its address name
void BSTScatterTableKernel_NoOpFunctor(const BGSScene* const& arKey, const SCENE_QUESTSTAGEDATA& arValue);

typedef BSTScatterTableTraits<const BGSScene*, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<const BGSScene*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<const BGSScene*, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage> >, 8>
    SceneQuestStageTraits;

template <>
inline void BSTScatterTableBase<SceneQuestStageTraits>::Clear(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel_NoOpFunctor, abFreeMemory);
}

// the scene tables (static data of BGSScene.cpp; their names are not in the symbol map)
extern BSTHashMap<const BGSScene*, SCENE_QUESTSTAGEDATA> BGSScene_DialogueCameraDistanceOverrideMap;
extern BSTHashMap<const BGSScene*, SCENE_QUESTSTAGEDATA> BGSScene_PlayerDialogueDistanceOverrideMap;
extern BSTHashMap<const BGSScene*, SCENE_QUESTSTAGEDATA> BGSScene_PlayerDialogueFOVOverrideMap;
extern BSTHashMap<const BGSScene*, BGSKeywordForm*> BGSScene_AllKeywordDataMap;

class BGSScene
{
public:
    static void KillSDM();
};

// src: PC_PDB_2019 0x14058a7e0
void BGSScene::KillSDM()
{
    BGSScene_DialogueCameraDistanceOverrideMap.Clear();
    BGSScene_PlayerDialogueDistanceOverrideMap.Clear();
    BGSScene_PlayerDialogueFOVOverrideMap.Clear();
    BGSScene_AllKeywordDataMap.Clear();
}
}   // namespace f4m_14058a7e0

// @f4 0x14058aa20
// BGSScene::AddActorAlias   bgsscene.cpp:836
namespace f4m_14058aa30 {
class BGSScenePhase;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Find(const T& value) const
    {
        unsigned int index = UINT32_MAX;
        for (unsigned int i = 0; i < this->size && index == UINT32_MAX; ++i) {
            if (static_cast<const T*>(this->data)[i] == value)
                index = i;
        }
        return index;
    }

    void PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const unsigned int index = AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != UINT32_MAX)
            new (static_cast<T*>(this->data) + index) T(value);
    }
};

class BGSScene {
public:
    void AddActorAlias(unsigned int aiAliasID);

private:
    unsigned char formAndFlags[0x30];
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned int> ActorsA;
    BSTArray<unsigned int> ActorFlagsA;
    BSTArray<unsigned int> ActorProgressionFlagsA;
};

extern "C" unsigned int DAT_143714650; // src: PC_PDB_2019 uiActorProgressionFlagDefaults

// src: PC_PDB_2019 0x14058aa30
void BGSScene::AddActorAlias(unsigned int aiAliasID)
{
    if (aiAliasID != UINT32_MAX && ActorsA.Find(aiAliasID) == UINT32_MAX) {
        ActorsA.PushBack(aiAliasID);
        ActorFlagsA.PushBack(0);
        ActorProgressionFlagsA.PushBack(DAT_143714650);
    }
}
}   // namespace f4m_14058aa30

// @f4 0x14058ab70
// BGSScene::RemoveActorAlias   bgsscene.cpp:857
namespace f4m_14058ab80 {
class BGSScenePhase;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const
    {
        return static_cast<const T*>(this->data)[index];
    }

    unsigned int Find(const T& value) const
    {
        const unsigned int count = this->size;
        unsigned int index = static_cast<unsigned int>(-1);
        for (unsigned int i = 0; i < count && index == static_cast<unsigned int>(-1); ++i) {
            if ((*this)[i] == value)
                index = i;
        }
        return index;
    }

    void Clear()
    {
        if (this->data) {
            T* items = static_cast<T*>(this->data);
            for (unsigned int i = 0; i < this->size; ++i)
                items[i].~T();
            this->size = 0;
        }
    }

    void RemoveAt(unsigned int index)
    {
        if (this->size == 1) {
            Clear();
        } else {
            this->MoveItems(this->data, index, index + 1, this->size - index - 1, sizeof(T));
            --this->size;
        }
    }
};

class BGSScene {
public:
    void RemoveActorAlias(unsigned int aiAliasID);

private:
    unsigned char formAndFlags[0x30];
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned int> ActorsA;
    BSTArray<unsigned int> ActorFlagsA;
    BSTArray<unsigned int> ActorProgressionFlagsA;
};

// src: PC_PDB_2019 0x14058ab80
void BGSScene::RemoveActorAlias(unsigned int aiAliasID)
{
    const unsigned int index = ActorsA.Find(aiAliasID);
    if (index < static_cast<unsigned int>(-1)) {
        ActorsA.RemoveAt(index);
        ActorFlagsA.RemoveAt(index);
        ActorProgressionFlagsA.RemoveAt(index);
    }
}
}   // namespace f4m_14058ab80

// @f4 0x14058acb0
// BGSScene::AddPhase   bgsscene.cpp:869
namespace f4m_14058acc0 {
class BGSScenePhase;

class BGSSceneAction {
public:
    virtual ~BGSSceneAction();

    uint32_t iActorID;
    uint16_t iStartPhase;
    uint16_t iEndPhase;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }

    unsigned int Find(const T& value) const
    {
        const unsigned int count = this->size;
        unsigned int index = UINT32_MAX;
        for (unsigned int i = 0; i < count && index == UINT32_MAX; ++i) {
            if ((*this)[i] == value)
                index = i;
        }
        return index;
    }

    bool Insert(unsigned int index, const T& value);
    void PushBack(const T& value)
    {
        const T item = value;
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const unsigned int index = AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != UINT32_MAX)
            new (static_cast<T*>(this->data) + index) T(item);
    }
};

class BGSScene {
public:
    void AddPhase(BGSScenePhase* apPhase, unsigned int auiIndex);

private:
    unsigned char formAndKeywordData[0x28];
    uint32_t m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned int> ActorsA;
    BSTArray<unsigned int> ActorFlagsA;
    BSTArray<unsigned int> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
};

// src: PC_PDB_2019 0x14058acc0
void BGSScene::AddPhase(BGSScenePhase* apPhase, unsigned int auiIndex)
{
    if (apPhase && PhasesA.Find(apPhase) == UINT32_MAX) {
        if (auiIndex != UINT32_MAX) {
            PhasesA.Insert(auiIndex, apPhase);
            for (unsigned int i = 0; i < ActionsA.size; ++i) {
                if (ActionsA[i]->iStartPhase >= auiIndex)
                    ++ActionsA[i]->iStartPhase;
                if (ActionsA[i]->iEndPhase >= auiIndex)
                    ++ActionsA[i]->iEndPhase;
            }
        } else {
            PhasesA.PushBack(apPhase);
        }
    }
}
}   // namespace f4m_14058acc0

// @f4 0x14058adf0
// BGSScene::RemovePhase   bgsscene.cpp:916
namespace f4m_14058ae00 {
struct Holder_14058ae00 {
    uint8_t unk00[0x30];
    uint64_t* data;
    uint32_t capacity;
    uint32_t unk3C;
    BSTArrayBase base;
};

void BGSScene_RemovePhase(Holder_14058ae00* obj, uint64_t val) {
    uint32_t size = obj->base.size;
    int32_t idx = -1;
    for (uint32_t i = 0; i < size && idx == -1; ++i) {
        if (obj->data[i] == val) {
            idx = (int32_t)i;
        }
    }
    if (idx != -1) {
        if (size == 1) {
            if (obj->data) {
                obj->base.size = 0;
            }
        } else {
            obj->base.MoveItems(obj->data, (uint32_t)idx, (uint32_t)(idx + 1), size - (uint32_t)idx - 1, sizeof(uint64_t));
            obj->base.size--;
        }
    }
}
}   // namespace f4m_14058ae00

// @f4 0x14058ae80
// BGSScene::AddAction   bgsscene.cpp:926
namespace f4m_14058ae90 {
extern void* DAT_142c4a948;
extern uint32_t BSTArrayBase_AddUninitialized(void* pThis, void* pFunctor, uint32_t uiCapacity, uint32_t uiElemSize);

struct Functor_14058ae90
{
    void* m_o0;
    void* m_o8;
};

struct Array_14058ae90
{
    uint64_t* m_o0;
    uint32_t m_o8;
    uint32_t m_oc;
    uint32_t m_o10;
};

struct This_14058ae90
{
    uint8_t m_o0[0x90];
    Array_14058ae90 m_o90;
};

void BGSScene_AddAction(This_14058ae90* pThis, uint64_t ullVal)
{
    if (ullVal == 0)
    {
        return;
    }

    Array_14058ae90* pArr = &pThis->m_o90;
    uint32_t uiFound = 0xFFFFFFFF;
    uint32_t uiCount = pArr->m_o10;
    for (uint32_t i = 0; i < uiCount && uiFound == 0xFFFFFFFF; ++i)
    {
        if (pArr->m_o0[i] == ullVal)
        {
            uiFound = i;
        }
    }

    if (uiFound != 0xFFFFFFFF)
    {
        return;
    }

    Functor_14058ae90 kFunctor;
    kFunctor.m_o0 = &DAT_142c4a948;
    kFunctor.m_o8 = pArr;

    uint32_t uiIndex = BSTArrayBase_AddUninitialized(&pArr->m_o10, &kFunctor, pArr->m_o8, 8);
    if (uiIndex != 0xFFFFFFFF)
    {
        uint64_t* pDst = &pArr->m_o0[uiIndex];
        if (pDst != nullptr)
        {
            *pDst = ullVal;
        }
    }
}
}   // namespace f4m_14058ae90

// @f4 0x14058af30
// BGSScene::RemoveAction   bgsscene.cpp:943
namespace f4m_14058af40 {
struct ListOwner_140058af40_14058af40 {
    uint8_t unk00[0x90];
    void* items;
    uint8_t unk98[8];
    BSTArrayBase array;
};

void BGSScene_RemoveAction(ListOwner_140058af40_14058af40* owner, void* value)
{
    BSTArrayBase* array = &owner->array;
    uint32_t count = array->size;
    uint32_t index = 0xffffffff;
    for (uint32_t i = 0; i < count && index == 0xffffffff; ++i) {
        if (static_cast<void**>(owner->items)[i] == value)
            index = i;
    }

    if (index < 0xffffffff) {
        if (array->size == 1) {
            if (owner->items != 0)
                array->size = 0;
        } else {
            array->MoveItems(owner->items, index, index + 1, array->size - index - 1, sizeof(void*));
            --array->size;
        }
    }
}
}   // namespace f4m_14058af40

// @f4 0x14058afd0
// BGSScene::HasKeyword   bgsscene.cpp:962
namespace f4m_14058afe0 {
extern unsigned char DAT_1437146f4[];
extern unsigned char DAT_143714700[];
extern unsigned char DAT_143714710[];
unsigned char BSCRC32_GenerateCRC(__int64, __int64, int);

bool BGSScene_HasKeyword(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1014;
    __int64 v1023;
    unsigned int v1024;
    __int64 v1025;
    int v_lh0;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1034;
    __int64 v1035;
    __int64 v1036;
    __int64 v1037;
    __int64 v1038;
    bool v1043;
    __int64 t5;
    __int64 t6;
    v1004 = (__int64)((__int64)(a0) + (__int64)(-32));
    v1005 = (__int64)((__int64)(a2));
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)((__int64)&v_lh0);
    v1008 = (unsigned int)((unsigned int)0);
    v1009 = (__int64)(v1004);
    v1014 = (unsigned char)BSCRC32_GenerateCRC((__int64)(v1007), (__int64)(v1009), (int)((int)(v1008)));
    v1023 = (__int64)((__int64)(*(__int64*)DAT_143714710));
    if (v1023 != (__int64)0) {
        v1024 = (unsigned int)((int)(*(int*)DAT_1437146f4));
        v1025 = (unsigned int)(v_lh0);
        v1026 = (unsigned int)(v1024 - (unsigned int)1);
        v1027 = (__int64)(v1026 & v1025);
        t5 = (__int64)(v1027 << (int)1);
        v1028 = (__int64)(v1027 + t5);
        t6 = (__int64)(v1028 << (int)3);
        v1014 = (__int64)(v1023 + t6);
        if (v1014 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1014) + 16) != (__int64)0) {
                v1029 = (__int64)((__int64)(*(__int64*)DAT_143714700));
                L14058b040:;
                if ((__int64)*(__int64*)((char*)(v1014)) == v1004) goto L14058b065;
                v1014 = (__int64)(*(__int64*)((char*)(v1014) + 16));
                if (v1014 != (__int64)0) {
                    if (v1014 != v1029) goto L14058b040;
                }
            }
        }
    }
    L14058b053:;
    return false;
    L14058b065:;
    if ((uint64_t)v1014 <= (uint64_t)0) goto L14058b053;
    v1034 = (__int64)(*(__int64*)((char*)(v1014) + 8));
    if (v1034 == (__int64)0) goto L14058b053;
    v1035 = (__int64)(*(__int64*)((char*)(v1034) + 8));
    v1036 = (__int64)(v1034 + (__int64)8);
    v1037 = (__int64)(v1005);
    v1038 = (__int64)(v1006);
    v1043 = ((bool (*)(__int64, __int64, __int64, __int64))(*(__int64*)((char*)(v1035) + 8)))((__int64)(v1036), (__int64)(v1038), (__int64)(v1037), (__int64)(v1023));
    return v1043;
}
}   // namespace f4m_14058afe0

// @f4 0x14058b090
// BGSScene::CollectAllKeywords   bgsscene.cpp:974
namespace f4m_14058b0a0 {
class BGSKeyword;
class TBO_InstanceData;
template <class T> class BSScrapArray;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent {
    const void* sourceFiles;
    unsigned int flags;
    unsigned int formID;
    unsigned short inGameFlags;
    unsigned char formType;
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* keyword, const TBO_InstanceData* instance) const = 0;
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& keywords,
                                    const TBO_InstanceData* instance) const = 0;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {};

class BGSScene : public TESForm, public IKeywordFormBase {
public:
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& keywords,
                                    const TBO_InstanceData* instance) const override;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int initial);
}

template <class Key, class Value> class BSTScatterTableBase {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    const Entry* FindEntry(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = nullptr;
        if (table) {
            const Entry* entry = table + (hash & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return found;
    }

public:
    bool GetAt(const Key& key, Value& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        const Entry* entry = FindEntry(entries, hash, key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }

private:
    unsigned int bookkeeping;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* terminator;
    Entry* endEntry;
    Entry* entries;
};

extern BSTScatterTableBase<const BGSScene*, BGSKeywordForm*> DAT_1437146f0;

// src: PC_PDB_2019 0x14058b0a0
void BGSScene::CollectAllKeywords(BSScrapArray<const BGSKeyword*>& keywords, const TBO_InstanceData* instance) const
{
    BGSKeywordForm* keywordForm = nullptr;
    DAT_1437146f0.GetAt(this, keywordForm);
    if (keywordForm)
        keywordForm->CollectAllKeywords(keywords, instance);
}
}   // namespace f4m_14058b0a0

// @f4 0x14058b8e0
// BGSScene::InitItemImpl   bgsscene.cpp:463
namespace f4m_14058b8f0 {
class BGSBaseAlias;
class BGSScene;
class BGSStoryEventManager;
class TESFile;
class TESQuest;

class TESForm {
public:
    virtual ~TESForm();
    virtual void InitItemImpl();

    TESFile* GetFile(int index);
    static void AddCompileIndex(unsigned int& formID, TESFile* file);
    static TESForm* GetFormByNumericID(unsigned int formID);

    bool IsDeleted() const { return ((iFormFlags >> 3) & 1u) != 0; }
    unsigned char GetFormType() const { return cFormType; }

private:
    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class TESQuest : public TESForm {
public:
    void AddScene(BGSScene* scene);
    BGSBaseAlias* GetAlias(unsigned int aliasID) const;
    bool GetHasStage(unsigned short stage) const;

    unsigned char questData[0xf8 - sizeof(TESForm)];
    unsigned int uiEventID;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager> {
public:
    unsigned int GetEventIndex(unsigned int eventCode) const;
};

class TESCondition {
public:
    void InitItem(TESForm* owner);

private:
    void* firstCondition;
};

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BGSScenePhase {
public:
    ~BGSScenePhase();
    void InitItem(BGSScene* scene);
    void GetQuestStages(unsigned short& begin, unsigned short& end) const;

    static void operator delete(void* memory)
    {
        MemoryManager::GetSingleton().Deallocate(memory, false);
    }
};

enum SCENE_ACTION_TYPE {
    kTimerAction = 2,
    kRadioAction = 6
};

class BGSSceneAction {
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);
    virtual void InitItem(BGSScene* scene);
    virtual void ClearData();
    virtual void SetActive(bool active);
    virtual void Copy(BGSSceneAction* action);
    virtual bool AllowsMissingActor() const;
    virtual void Reset();
    virtual SCENE_ACTION_TYPE GetType() const;

    unsigned int GetActorID() const { return actorID; }
    unsigned int GetActionID() const { return actionIDAndFlags & 0x3fffffffu; }

private:
    unsigned int actorID;
    unsigned char actionData[0x18 - 0xc];
    unsigned int actionIDAndFlags;
};

class BGSSceneActionTimer : public BGSSceneAction {
public:
    unsigned short GetQuestStage() const;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }

    unsigned int Find(const T& value) const
    {
        const unsigned int count = size;
        unsigned int result = UINT32_MAX;
        for (unsigned int index = 0; index < count && result == UINT32_MAX; ++index) {
            if ((*this)[index] == value)
                result = index;
        }
        return result;
    }

    T* GetAt(unsigned int index)
    {
        return index < size ? static_cast<T*>(this->data) + index : nullptr;
    }

    void Clear(bool freeMemory = true)
    {
        if (this->data) {
            T* items = static_cast<T*>(this->data);
            for (unsigned int index = 0; index < size; ++index)
                items[index].~T();
            if (freeMemory)
                Allocator::Deallocate();
            size = 0;
        }
    }

    void RemoveAt(unsigned int index)
    {
        if (size == 1) {
            Clear(false);
        } else {
            MoveItems(this->data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int previous);
}

extern const unsigned short TESQuestStage_usInvalidStageIndexC;
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

template <class Value>
class SceneMap {
    struct Entry {
        const BGSScene* key;
        Value value;
        Entry* next;
    };

public:
    bool GetAt(const BGSScene* scene, Value& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(scene), 0);
        const Entry* entry = Find(scene, hash);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }

private:
    const Entry* Find(const BGSScene* scene, unsigned int hash) const
    {
        const Entry* found = nullptr;
        if (entries) {
            const Entry* entry = entries + ((capacity - 1) & hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == scene) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
        return found;
    }

    unsigned int reserved;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    Entry* end;
    unsigned __int64 allocatorData;
    Entry* entries;
};

struct SCENE_QUESTSTAGEDATA {
    SCENE_QUESTSTAGEDATA() : begin(TESQuestStage_usInvalidStageIndexC), end(TESQuestStage_usInvalidStageIndexC) {}
    unsigned short begin;
    unsigned short end;
};

class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();
    virtual void InitializeDataComponent();
    virtual void RevertDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm* owner);
};

extern SceneMap<BGSKeywordForm*> DAT_1437146f0;
extern SceneMap<SCENE_QUESTSTAGEDATA> DAT_143714720;

class BGSScene : public TESForm, public IKeywordFormBase {
public:
    virtual void InitItemImpl();

private:
    enum {
        kActorDialogue = 1u << 4,
        kRadioScene = 1u << 8,
        kActorDialogueState = 1u << 5,
        kQuestFormType = 0x50,
        kActorDialogueEvent = 0x41494441,
        kDialogueProgressionAction = 2,
        kActorActionCount = 4,
        kNoActorProgression = 0
    };

    void GetQuestStages(unsigned short& begin, unsigned short& end) const
    {
        SCENE_QUESTSTAGEDATA stages;
        DAT_143714720.GetAt(this, stages);
        begin = stages.begin;
        end = stages.end;
    }

    void VerifyQuestStage(unsigned short stage, const char*) const
    {
        if (stage != TESQuestStage_usInvalidStageIndexC && pParentQuest)
            pParentQuest->GetHasStage(stage);
    }

    bool BGSScene_QPlayerDialogueScene() const;
    bool AllowsPlayerDialogue() const
    {
        if (pTemplateScene)
            return pTemplateScene->BGSScene_QPlayerDialogueScene();
        return ((uiFlags >> 5) & 1u) != 0;
    }

    bool HasRadioFlag() const { return ((uiFlags >> 8) & 1u) != 0; }

    static unsigned int ReplaceProgressionFlags(unsigned int flags, unsigned int actionType, unsigned int progression)
    {
        // Each action has one bit for pausing the scene and one for ending it.
        for (unsigned int type = 0; type < 2; ++type) {
            const unsigned int mask = 1u << (actionType * 2 + type);
            if (type + 1 == progression)
                flags |= mask;
            else
                flags &= ~mask;
        }
        return flags;
    }

    void ClearDialogueProgressionFlags(unsigned int aliasID)
    {
        const unsigned int index = ActorsA.Find(aliasID);
        if (index < ActorProgressionFlagsA.GetSize()) {
            const unsigned int flags = ActorProgressionFlagsA[index];
            ActorProgressionFlagsA[index] = ReplaceProgressionFlags(flags, kDialogueProgressionAction, kNoActorProgression);
        }
    }

    void SetActorProgressionFlags(unsigned int aliasID, unsigned int actionType, unsigned int progression)
    {
        const unsigned int index = ActorsA.Find(aliasID);
        if (index < ActorProgressionFlagsA.GetSize()) {
            unsigned int* flags = ActorProgressionFlagsA.GetAt(index);
            *flags = ReplaceProgressionFlags(*flags, actionType, progression);
        }
    }

    unsigned int m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned int> ActorsA;
    BSTArray<unsigned int> ActorFlagsA;
    BSTArray<unsigned int> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
    // The loader stores numeric IDs in these slots until the scene is linked.
    union {
        TESQuest* pParentQuest;
        unsigned int parentQuestFormID;
    };
    union {
        BGSScene* pTemplateScene;
        unsigned int templateSceneFormID;
    };
    unsigned int uiFlags;
    TESCondition RepeatConditions;
};

// src: PC_PDB_2019 0x14058b8f0
void BGSScene::InitItemImpl()
{
    if (!IsDeleted()) {
        bool radio = false;
        unsigned int templateID = templateSceneFormID;
        if (templateID) {
            AddCompileIndex(templateID, GetFile(-1));
            pTemplateScene = dynamic_cast<BGSScene*>(GetFormByNumericID(templateID));
        }

        unsigned int parentID = parentQuestFormID;
        AddCompileIndex(parentID, GetFile(-1));
        TESForm* parent = GetFormByNumericID(parentID);
        TESQuest* quest;
        if (parent && parent->GetFormType() == kQuestFormType) {
            quest = static_cast<TESQuest*>(parent);
            pParentQuest = quest;
            quest->AddScene(this);
            if (quest->uiEventID == BGSStoryEventManager::QInstance().GetEventIndex(kActorDialogueEvent)) {
                uiFlags |= kActorDialogue;
                m_uFlags |= kActorDialogueState;
            }

            unsigned short beginStage, endStage;
            GetQuestStages(beginStage, endStage);
            VerifyQuestStage(beginStage, "scene begin");
            VerifyQuestStage(endStage, "scene end");

            char stageDescription[80];
            for (unsigned int phaseIndex = 0; phaseIndex < PhasesA.GetSize(); ++phaseIndex) {
                PhasesA[phaseIndex]->InitItem(this);
                PhasesA[phaseIndex]->GetQuestStages(beginStage, endStage);
                if (beginStage != TESQuestStage_usInvalidStageIndexC) {
                    FormatTextBuffer(stageDescription, sizeof(stageDescription), "phase %u begin", phaseIndex + 1);
                    VerifyQuestStage(beginStage, stageDescription);
                }
                if (endStage != TESQuestStage_usInvalidStageIndexC) {
                    FormatTextBuffer(stageDescription, sizeof(stageDescription), "phase %u end", phaseIndex + 1);
                    VerifyQuestStage(endStage, stageDescription);
                }
            }

            for (unsigned int actorIndex = 0; actorIndex < ActorsA.GetSize(); ++actorIndex) {
                if (!pParentQuest->GetAlias(ActorsA[actorIndex])) {
                    ActorsA.RemoveAt(actorIndex);
                    --actorIndex;
                }
            }

            for (unsigned int actionIndex = 0; actionIndex < ActionsA.GetSize(); ++actionIndex) {
                ActionsA[actionIndex]->InitItem(this);
                unsigned int actorID = ActionsA[actionIndex]->GetActorID();
                switch (ActionsA[actionIndex]->GetType()) {
                case kTimerAction: {
                    BGSSceneActionTimer* timer = static_cast<BGSSceneActionTimer*>(ActionsA[actionIndex]);
                    endStage = timer->GetQuestStage();
                    if (endStage != TESQuestStage_usInvalidStageIndexC) {
                        FormatTextBuffer(stageDescription, sizeof(stageDescription), "action %u", timer->GetActionID());
                        VerifyQuestStage(endStage, stageDescription);
                    }
                    break;
                }
                case kRadioAction:
                    if (!HasRadioFlag())
                        uiFlags |= kRadioScene;
                    radio = true;
                    break;
                default:
                    radio = false;
                    break;
                }
                if (!pParentQuest->GetAlias(actorID)) {
                    ActionsA[actionIndex]->ClearData();
                    ActionsA.RemoveAt(actionIndex);
                    --actionIndex;
                }
            }
        } else {
            quest = nullptr;
            for (unsigned int phaseIndex = 0; phaseIndex < PhasesA.GetSize(); ++phaseIndex)
                delete PhasesA[phaseIndex];
            for (unsigned int actionIndex = 0; actionIndex < ActionsA.GetSize(); ++actionIndex)
                delete ActionsA[actionIndex];
            PhasesA.Clear();
            ActionsA.Clear();
            ActorsA.Clear();
            ActorFlagsA.Clear();
            ActorProgressionFlagsA.Clear();
            pParentQuest = nullptr;
        }

        RepeatConditions.InitItem(this);
        BGSKeywordForm* keywordForm = nullptr;
        if (DAT_1437146f0.GetAt(this, keywordForm) && keywordForm)
            keywordForm->InitComponent(quest);

        if (AllowsPlayerDialogue()) {
            for (unsigned int actorIndex = 0; actorIndex < ActorsA.GetSize(); ++actorIndex)
                ClearDialogueProgressionFlags(ActorsA[actorIndex]);
        }
        if (radio) {
            for (unsigned int actorIndex = 0; actorIndex < ActorsA.GetSize(); ++actorIndex) {
                for (unsigned int actionType = 0; actionType < kActorActionCount; ++actionType)
                    SetActorProgressionFlags(ActorsA[actorIndex], actionType, kNoActorProgression);
            }
        }
    }
}
}   // namespace f4m_14058b8f0

// @f4 0x14058c070
// BGSScene::ClearData   bgsscene.cpp:769
namespace f4m_14058c080 {
extern char DAT_1438cc980[];       // MemoryManager cbuffer
extern unsigned DAT_1438cce00;     // MemoryManager uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned* pFence);
};

inline void operator delete(void* pMemory) { MemoryManager::GetSingleton().Deallocate(pMemory, false); }

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
    T& operator[](unsigned int auiIndex) { return GetData()[auiIndex]; }

    void Remove(unsigned int auiIndex, unsigned int auiCount)
    {
        if (auiCount == size)
        {
            if (data)
                size = 0;
        }
        else
        {
            MoveItems(data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    void Clear(bool abFreeMemory)
    {
        T* pCurrent = GetData();
        if (pCurrent)
        {
            if (size)
            {
                size_t uiRemaining = size;
                do
                {
                    pCurrent->~T();
                    ++pCurrent;
                } while (--uiRemaining);
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

struct BSTDefaultScatterTable;

template <class K, class V>
struct BSTScatterTableEntry
{
    K Key;
    V Value;
    BSTScatterTableEntry* pNext;
};

// Same model as the furniture map of TESFurniture::ClearContainer; the table fields named uiUnknown are guesses.
template <class Key, class Value, class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* GetAt(const Entry* apTable, unsigned int auiHash, const Key& arKey) const
    {
        const Entry* pFound = 0;
        if (apTable)
        {
            const Entry* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    bool GetAtImpl(const Key& arKey, Value& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
        const Entry* pEntry = GetAt(pTable, uiHash, arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    void RemoveAt(Entry* apTable, unsigned int auiHash, const Key& arKey)
    {
        if (!apTable)
            return;
        Entry* pEntry = &apTable[auiHash & (uiSize - 1)];
        if (!pEntry->pNext)
            return;
        Entry* pPrevious = 0;
        do
        {
            if (pEntry->Key == arKey)
            {
                Entry* pNext = pEntry->pNext;
                if (pNext == pTerminator)
                {
                    if (pPrevious)
                        pPrevious->pNext = pTerminator;
                    pEntry->pNext = 0;
                }
                else
                {
                    pEntry->pNext = 0;
                    memcpy_s(pEntry, sizeof(*pEntry), pNext, sizeof(*pNext));
                    pNext->pNext = 0;
                }
                ++uiFree;
                return;
            }
            pPrevious = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pTerminator);
    }

    void RemoveImpl(const Key& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
        RemoveAt(pTable, uiHash, arKey);
    }

    uint64_t uiUnknown00;     // meaning unknown
    unsigned int uiUnknown08; // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    uint64_t uiAllocator;     // meaning unknown (allocator state)
    Entry* pTable;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };

class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };

template <class T, class Owner> struct NiTFlags
{
    T flags; // name is a guess
};

struct TESConditionItem;
class TESCondition
{
public:
    void ClearAllConditionItems();
    TESConditionItem* pHead; // name is a guess
};

class BGSScenePhase
{
public:
    ~BGSScenePhase();
    void ClearData();

    TESCondition StartConditions;
    TESCondition CompletionConditions;
    unsigned short iPhaseFlags;
    bool bActive;
    bool bScriptEndRun;
    bool bRunEnd;
};

class BGSScene;

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* apFile);
    virtual void InitItem(BGSScene* apScene);
    virtual void UnknownVirtual18(); // placeholder: not used here
    virtual void UnknownVirtual20(); // resets the action's flags (and the timer's quest stage)
};

class TESQuest;

class BGSScene : public TESForm, public IKeywordFormBase
{
public:
    virtual void ClearData();
    void SetQuestStages(unsigned short ausBeginStage, unsigned short ausEndStage);

    NiTFlags<unsigned int, BGSScene> m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned int> ActorsA;
    BSTArray<unsigned int> ActorFlagsA;
    BSTArray<unsigned int> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    unsigned int uiFlags;
    TESCondition RepeatConditions;
};

template <class Event> class BSTEventSink;

template <class Event>
class BSTEventSource
{
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

struct BGSHotloadCompletedEvent;
template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};

class TESObjectList;

// src: PC_PDB_2019 (class TESDataHandler; members up to the form arrays, at their real offsets)
class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>,
                       public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    TESObjectList* pObjectList;
    // One form array for each of the 159 form types.
    BSTArray<TESForm*> pFormArrayA[159];
};

extern TESDataHandler* DAT_1458cf080;      // TESDataHandler::pinstanceS
extern const unsigned short TESQuestStage_usInvalidStageIndexC; // the "no quest stage" value (name is a guess)

class BGSSceneMapValue // name is a guess: the value type of the scene map
{
public:
    virtual ~BGSSceneMapValue();
};

// A map from scene to an owned object, in BGSScene.cpp (its real symbol name is unknown).
extern BSTHashMap<BGSScene*, BGSSceneMapValue*, BSTDefaultScatterTable> BGSScene_AllKeywordDataMap;


// src: PC_PDB_2019 0x14058c080
void BGSScene::ClearData()
{
    bool bClearItems = ((iFormFlags >> 14) & 1) == 0;

    for (BSTArray<BGSScenePhase*>::iterator it = PhasesA.begin(), itEnd = PhasesA.end(); it != itEnd; ++it)
    {
        BGSScenePhase* pPhase = *it;
        if (pTemplateScene && (!pPhase || static_cast<bool>((pPhase->iPhaseFlags >> 2) & 1)))
            continue;
        if (bClearItems && pPhase)
            pPhase->ClearData();

        // Scenes built from this one share its phases: take this phase out of them.
        BSTArray<TESForm*>& scenes = DAT_1458cf080->pFormArrayA[126]; // 126: the scene form type
        for (BSTArray<TESForm*>::iterator itScene = scenes.begin(), itSceneEnd = scenes.end(); itScene != itSceneEnd;
             ++itScene)
        {
            BGSScene* pScene = static_cast<BGSScene*>(*itScene);
            if (pScene && pScene->pTemplateScene == this)
            {
                BSTArray<BGSScenePhase*>& phases = pScene->PhasesA;
                unsigned int uiIndex = (unsigned int)-1;
                const unsigned int uiCount = phases.size;
                for (unsigned int i = 0; i < uiCount && uiIndex == (unsigned int)-1; ++i)
                {
                    if (phases[i] == pPhase)
                        uiIndex = i;
                }
                if (uiIndex != (unsigned int)-1)
                    phases.Remove(uiIndex, 1);
            }
        }
        delete pPhase;
    }
    PhasesA.Clear(true);

    for (unsigned int i = 0; i < ActionsA.size; ++i)
    {
        if (bClearItems && ActionsA[i])
            ActionsA[i]->UnknownVirtual20();
        delete ActionsA[i];
    }
    ActionsA.Clear(true);
    ActorsA.Clear(true);
    ActorFlagsA.Clear(true);
    ActorProgressionFlagsA.Clear(true);
    RepeatConditions.ClearAllConditionItems();
    if (bClearItems)
        SetQuestStages(TESQuestStage_usInvalidStageIndexC, TESQuestStage_usInvalidStageIndexC);

    BGSSceneMapValue* pValue = 0;
    if (BGSScene_AllKeywordDataMap.GetAtImpl(this, pValue))
    {
        delete pValue;
        BGSScene_AllKeywordDataMap.RemoveImpl(this);
    }
    pTemplateScene = 0;
}
}   // namespace f4m_14058c080

// @f4 0x14058c470
// BGSScene::SetAltered   bgsscene.cpp:3087
namespace f4m_14058c480 {
class Controller {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void SetActive(bool active);
};

class TESObjectREFR {
public:
    bool IsDisabled() const { return ((formFlags >> 14) & 1) != 0; }
    bool IsPersistent() const { return ((formFlags >> 3) & 1) != 0; }

    uint8_t unk00[0x10];
    uint32_t formFlags;
    uint8_t unk14[0x94];
    Controller* controller;
};

void TESForm_SetAltered(TESObjectREFR* ref, bool enable);

// Activates the controller when enabling a persistent, not disabled reference, then applies the change.
void BGSScene_SetAltered(TESObjectREFR* ref, bool enable) {
    if (!ref->IsDisabled() && enable && ref->IsPersistent() && ref->controller) {
        ref->controller->SetActive(true);
    }
    TESForm_SetAltered(ref, enable);
}
}   // namespace f4m_14058c480

// @f4 0x14058c4d0
// BGSScene::BelongsInGroup   bgsscene.cpp:3111
namespace f4m_14058c4e0 {
// addr: 0x140560680
// src: public PC_PDB_2019 0x140560680 BGSDialogueBranch::BelongsInGroup

struct GroupForm_140560680
{
    unsigned int form;
    unsigned int length;
    unsigned int label;
    unsigned int groupType;
};

struct Quest_140560680
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual bool BelongsInGroup(GroupForm_140560680* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
};

struct Branch_140560680
{
    char pad00[0x20];
    unsigned int uiFlags;
    char pad24[4];
    uint8_t gap1[0x80];
    Quest_140560680* pQuest;
};

extern unsigned int DAT_1436d6810;
extern unsigned int DAT_1436d73b0;

bool TESForm_FormIDMatchesWithoutIndex(const Quest_140560680* apForm, unsigned int aiFormID);

bool BGSScene_BelongsInGroup(Branch_140560680* self, GroupForm_140560680* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly)
{
    bool result = false;
    if (apGroupFORM && apGroupFORM->form == DAT_1436d6810)
    {
        Quest_140560680* quest = self->pQuest;
        if (quest)
        {
            if (abAllowParentGroups)
                result = quest->BelongsInGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
            if (!result)
            {
                if (apGroupFORM->groupType == 10 && TESForm_FormIDMatchesWithoutIndex(quest, apGroupFORM->label))
                    result = true;
                else if (apGroupFORM->groupType == 0 && apGroupFORM->label == DAT_1436d73b0)
                    result = true;
            }
        }
    }
    return result;
}
}   // namespace f4m_14058c4e0

// @f4 0x14058c5a0
// BGSScene::CreateGroupData   bgsscene.cpp:3148
namespace f4m_14058c5b0 {
// Fills a group header for the form's quest when there is a header, a top-level quest group as the parent, and a quest: group type 10 labelled with the quest's form ID. Without that, only the header's record code is cleared.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// FORM after CommonLibF4 TESFile.h.
struct FORM
{
    uint32_t form;             // 00
    uint32_t length;           // 04
    uint32_t flags;            // 08
    uint32_t formID;           // 0C
    uint32_t versionControl;   // 10
    uint16_t formVersion;      // 14
    uint16_t vcVersion;        // 16
};

// FORM_GROUP (CommonLibF4 TESFile.h names the type only); its fields are named by their offset.
struct FORM_GROUP
{
    unsigned char unknown00[0x8];
    uint32_t unknown08;   // 08
    uint32_t unknown0C;   // 0C
};

// One entry of the game's table of form types; the record code is named in our own words.
struct FormTypeEntry
{
    uint32_t recordCode;   // 00
    unsigned char unknown04[0x14];
};

extern FormTypeEntry DAT_1436d67e0[];   // the form type table

// src: RTTI (TESForm); formID after CommonLibF4 TESForms.h
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0xC];
    uint32_t formID;   // 014
    unsigned char unknown018[0x8];
};

// src: RTTI (TESQuest)
class TESQuest : public TESForm
{
};

// src: RTTI (BGSScene); parentQuest after CommonLibF4 TESForms.h
class BGSScene : public TESForm
{
public:
    void BGSScene_CreateGroupData(FORM* header, FORM_GROUP* group);   // CreateGroupData

    unsigned char unknown020[0x88];
    TESQuest* parentQuest;   // 0A8
};

void BGSScene::BGSScene_CreateGroupData(FORM* header, FORM_GROUP* group)
{
    if (header)
    {
        header->form = 0;
        if (group)
        {
            TESQuest* owner = parentQuest;
            if (owner && group->unknown0C == 0 && group->unknown08 == DAT_1436d67e0[0x50].recordCode)
            {
                header->form = DAT_1436d67e0[2].recordCode;
                header->formID = 10;
                header->flags = owner->formID;
                header->length = 0;
                header->versionControl = 0;
            }
        }
    }
}
}   // namespace f4m_14058c5b0

// @f4 0x14058c600
// BGSScene::SetSceneProgressionType   bgsscene.cpp:3015
namespace f4m_14058c610 {
struct LayerData
{
    uint32_t* entries;
    uint32_t capacity;
    uint32_t reserved;
    uint32_t count;

    uint32_t Find(uint32_t id) const;
};

struct LayerState
{
    uint8_t objectState[0x48];
    LayerData layerIds;
    void* layerIdAllocator;
    void* flagsAllocator;
    void* flagsStorage;
    LayerData layerFlags;

    void BGSScene_SetSceneProgressionType(uint32_t layerId, uint32_t channel, uint32_t mode);
};

inline uint32_t LayerData::Find(uint32_t id) const
{
    uint32_t index = uint32_t(-1);
    for (uint32_t i = 0; i < count && index == uint32_t(-1); ++i)
        if (entries[i] == id)
            index = i;
    return index;
}

void LayerState::BGSScene_SetSceneProgressionType(uint32_t layerId, uint32_t channel, uint32_t mode)
{
    const uint32_t bit = channel * 2;
    uint32_t index = layerIds.Find(layerId);
    if (index < layerFlags.count)
    {
        uint32_t& word = layerFlags.entries[index];
        uint32_t updated = word;
        if (mode == 1)
            updated |= 1u << bit;
        else
            updated &= ~(1u << bit);

        if (mode == 2)
            updated |= 1u << (bit + 1);
        else
            updated &= ~(1u << (bit + 1));
        word = updated;
    }
}
}   // namespace f4m_14058c610

// @f4 0x14058c6b0
// BGSScene::GetSceneProgressionType   bgsscene.cpp:3041
namespace f4m_14058c6c0 {
// An array of ids: the heap allocator followed by the shared base with its size.
// src: BSTArray layout
struct IdArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// The object this function belongs to: two inline id arrays and the pointer to
// the shared owner that holds the live ones.  src: reasoned name
struct SlotObject
{
    uint8_t pad00[0x48];  // 0x00
    IdArray ids;          // 0x48
    uint8_t pad60[0x18];  // 0x60
    IdArray flags;        // 0x78
    uint8_t pad90[0x20];  // 0x90
    void* owner;          // 0xb0
};

// Returns the live id array of the owner.  src: reasoned name
extern "C" IdArray* BGSScene_GetActors(void* owner);
// Returns the live flag array of the owner.  src: reasoned name
extern "C" IdArray* BGSScene_GetActorProgressionFlags(void* owner);

// Finds the key's position in the id array, then reads the two flag bits that
// belong to the slot and returns 1 for the first set bit, 2 for the second, or
// 0 when neither is set.  src: reasoned name
uint32_t BGSScene_GetSceneProgressionType(SlotObject* self, uint32_t key, uint32_t slot)
{
    void* owner = self->owner;
    uint32_t result = 0;
    IdArray* ids = owner ? BGSScene_GetActors(owner) : &self->ids;
    uint32_t count = ids->base.size;
    uint32_t bitBase = slot * 2;
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < count && found == 0xffffffff; ++i) {
        if (((uint32_t*)ids->allocator.data)[i] == key)
            found = i;
    }
    IdArray* flags = owner ? BGSScene_GetActorProgressionFlags(owner) : &self->flags;
    if (found < flags->base.size) {
        uint32_t bits = ((uint32_t*)flags->allocator.data)[found];
        uint32_t i = 1;
        uint32_t bit = bitBase - 1;
        while (result == 0) {
            if (i - 1 >= 2)
                break;
            uint8_t b = (uint8_t)(bit + i);
            if (bits & (1u << b))
                result = i;
            ++i;
        }
    }
    return result;
}
}   // namespace f4m_14058c6c0

// @f4 0x14058c790
// BGSScene::GetSceneActorFlagValue   bgsscene.cpp:3064
namespace f4m_14058c7a0 {
// src: PC_PDB_2019 (class key; members as the game's BSTArray: heap block, then the count)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }

    // src: PC_PDB_2019 GetItemIndex (kept copy 0x14018d660): the index of the first item equal to the given one, or -1
    int GetItemIndex(const T& aItem, uint32_t auiStartIndex = 0) const
    {
        int iIndex = -1;
        for (uint32_t i = auiStartIndex; i < size && iIndex == -1; ++i)
        {
            if (static_cast<const T*>(this->data)[i] == aItem)
                iIndex = i;
        }
        return iIndex;
    }
};

// src: PC_PDB_2019 (enum key; the value is a bit number in the actor flag words)
enum SCENE_ACTOR_FLAG
{
};

class BGSScenePhase;
class BGSSceneAction;
class TESQuest;

// src: PC_PDB_2019 (layout from offset 0x28; the TESForm / IKeywordFormBase bases are not used here)
class BGSScene
{
public:
    // src: PC_PDB_2019 GetActors (kept copy 0x14058cb40): the template scene's actors when there is one
    const BSTArray<unsigned int, BSTArrayHeapAllocator>& GetActors() const
    {
        return pTemplateScene ? pTemplateScene->GetActors() : ActorsA;
    }

    // src: reasoned name (the actor flags twin of GetActors; kept copy 0x14058cbb0, not in the map)
    const BSTArray<unsigned int, BSTArrayHeapAllocator>& BGSScene_GetActorFlags() const
    {
        return pTemplateScene ? pTemplateScene->BGSScene_GetActorFlags() : ActorFlagsA;
    }

    bool GetSceneActorFlagValue(unsigned int aiAliasID, SCENE_ACTOR_FLAG aeFlag) const;

    uint8_t unk000[0x28];                                                   // 00 TESForm, IKeywordFormBase
    uint32_t m_uFlags;                                                      // 28 NiTFlags<unsigned int,BGSScene>
    BSTArray<BGSScenePhase*, BSTArrayHeapAllocator> PhasesA;                // 30
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorsA;                  // 48
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorFlagsA;              // 60
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorProgressionFlagsA;   // 78
    BSTArray<BGSSceneAction*, BSTArrayHeapAllocator> ActionsA;              // 90
    TESQuest* pParentQuest;                                                 // a8
    BGSScene* pTemplateScene;                                               // b0
};

// src: PC_PDB_2019 0x14058c7a0
bool BGSScene::GetSceneActorFlagValue(unsigned int aiAliasID, SCENE_ACTOR_FLAG aeFlag) const
{
    const BSTArray<unsigned int, BSTArrayHeapAllocator>& rActors = GetActors();
    const BSTArray<unsigned int, BSTArrayHeapAllocator>& rFlags = BGSScene_GetActorFlags();
    const uint32_t uiIndex = rActors.GetItemIndex(aiAliasID);
    int iValue;  // Q14: an int result with if/else gives the game's mov eax,1 / jb select; a bool local or a return expression gives setb
    if (uiIndex < rFlags.size && (rFlags[uiIndex] & (1 << aeFlag)))
        iValue = 1;
    else
        iValue = 0;
    return iValue != 0;
}
}   // namespace f4m_14058c7a0

// @f4 0x14058c860
// BGSScene::SetSceneActorFlagValue   bgsscene.cpp:3074
namespace f4m_14058c870 {
// Scene actor flag index. The routine only shifts by it, so no enumerators are
// needed here.
enum SCENE_ACTOR_FLAG : unsigned int;

// One engine array of 32-bit values: element block at 0, the shared element
// count at 0x10.
struct SceneValueArray
{
    unsigned int* data;  // 0x00
    uint64_t data08;     // 0x08
    BSTArrayBase base;   // 0x10
};

// A scene. Only the two actor arrays are used by this routine; the rest of the
// layout follows the original class.
struct BGSScene
{
    uint64_t data00;                         // 0x00
    uint64_t data08;                         // 0x08
    uint64_t data10;                         // 0x10
    uint64_t data18;                         // 0x18
    uint64_t data20;                         // 0x20
    uint32_t m_uFlags;                       // 0x28
    uint32_t data2c;                         // 0x2c
    SceneValueArray PhasesA;                 // 0x30
    SceneValueArray ActorsA;                 // 0x48
    SceneValueArray ActorFlagsA;             // 0x60
    SceneValueArray ActorProgressionFlagsA;  // 0x78
    SceneValueArray ActionsA;                // 0x90
    void* pParentQuest;                      // 0xa8
    void* pTemplateScene;                    // 0xb0
    uint32_t uiFlags;                        // 0xb8
    uint32_t dataBc;                         // 0xbc
    uint64_t RepeatConditions;               // 0xc0
    uint32_t iSpeakerID;                     // 0xc8
    uint32_t iCurrentActivePhase;            // 0xcc
    uint32_t iStartPhase;                    // 0xd0
    float fRandomSceneTimer;                 // 0xd4
    float fMaxREFDistanceCenter;             // 0xd8
    uint32_t hTargetRef;                     // 0xdc
    bool bShouldNotRotateToTrack;            // 0xe0

    void SetSceneActorFlagValue(unsigned int aiAliasID, SCENE_ACTOR_FLAG aeFlag, bool abValue);
};

// Finds the actor's slot and sets or clears its bit in the parallel flag array.
// src: PC_PDB_2019 0x14058c870
void BGSScene::SetSceneActorFlagValue(unsigned int aiAliasID, SCENE_ACTOR_FLAG aeFlag, bool abValue)
{
    unsigned int index = 0xFFFFFFFF;
    for (unsigned int i = 0; i < ActorsA.base.size && index == 0xFFFFFFFF; ++i)
    {
        if (ActorsA.data[i] == aiAliasID)
            index = i;
    }

    if (abValue)
        ActorFlagsA.data[index] |= 1u << aeFlag;
    else
        ActorFlagsA.data[index] &= ~(1u << aeFlag);
}
}   // namespace f4m_14058c870

// @f4 0x14058c8d0
// BGSScene::GetUsesAlias   bgsscene.cpp:1006
namespace f4m_14058c8e0 {
extern "C" void* BGSScene_GetActors(void* self);

struct Cls_14058c8e0 {
    uint8_t unk00[0x48];
    uint8_t unk48[0x68];
    void* ptrB0;
};

struct Table_14058c8e0 {
    uint32_t* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t count;
};

extern "C" bool BGSScene_GetUsesAlias(Cls_14058c8e0* self, uint32_t value)
{
    void* p = self->ptrB0;
    Table_14058c8e0* table;
    if (p != nullptr) {
        table = static_cast<Table_14058c8e0*>(BGSScene_GetActors(p));
    } else {
        table = reinterpret_cast<Table_14058c8e0*>(self->unk48);
    }
    uint32_t count = table->count;
    uint32_t idx = 0xFFFFFFFF;
    for (uint32_t i = 0; i < count && idx == 0xFFFFFFFF; ++i) {
        if (table->data[i] == value) {
            idx = i;
        }
    }
    return idx != 0xFFFFFFFF;
}
}   // namespace f4m_14058c8e0

// @f4 0x14058c940
// BGSScene::GetActionFromID   bgsscene.cpp:996
namespace f4m_14058c950 {
// addr: 0x14058c950
// src: reasoned, PC_PDB_2019 0x14058c950

class BGSSceneAction_14058c950;

struct BSTArray_14058c950
{
    BGSSceneAction_14058c950** pData;
    uint32_t uiCapacity;
    uint32_t unk0c;
    uint32_t uiSize;
    uint32_t unk14;
};

bool CompareActionID_f(BGSSceneAction_14058c950* apAction, unsigned int aiUniqueID);

class BGSScene_14058c950
{
public:
    BGSSceneAction_14058c950* BGSScene_GetActionFromID(unsigned int aiUniqueID);
    char pad000[0x90];
    BSTArray_14058c950 ActionsA;
};

BGSSceneAction_14058c950* BGSScene_14058c950::BGSScene_GetActionFromID(unsigned int aiUniqueID)
{
    BGSSceneAction_14058c950* result = nullptr;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t n = ActionsA.uiSize;
    for (uint32_t i = 0; i < n && idx == 0xFFFFFFFF; i++)
    {
        BGSSceneAction_14058c950** p = ActionsA.pData;
        if (CompareActionID_f(p[i], aiUniqueID))
            idx = i;
    }
    if (idx != 0xFFFFFFFF)
        result = ActionsA.pData[idx];
    return result;
}
}   // namespace f4m_14058c950

// @f4 0x14058c9d0
// BGSScene::ComputeSceneActorFlagValue   bgsscene.cpp:2831
namespace f4m_14058c9e0 {
struct TESObjectREFR;
struct TESQuest;
struct BGSBaseAlias;
struct BGSScene;

enum SCENE_ACTOR_FLAG : unsigned int
{
    SCENE_ACTOR_FLAG_NONE = 0
};

struct BGSBaseAlias
{
    uint8_t pad0[0x1f];
    uint8_t flags;
};

struct TESQuest
{
    BGSBaseAlias* GetAlias(unsigned int aliasID) const;
};

struct BGSScene
{
    uint8_t pad0[0xa8];
    TESQuest* pParentQuest;

    unsigned int GetReferencesSceneID(const TESObjectREFR* apRef) const;
    bool GetSceneActorFlagValue(unsigned int auiSceneID, SCENE_ACTOR_FLAG aeFlag) const;
    bool ComputeSceneActorFlagValue(const TESObjectREFR* apRef, SCENE_ACTOR_FLAG aeFlag) const;
};

unsigned int BGSScene_GetReferencesSceneID(const BGSScene* scene, const TESObjectREFR* ref);
BGSBaseAlias* TESQuest_GetAlias(const TESQuest* quest, unsigned int aliasID);
bool BGSScene_GetSceneActorFlagValue(const BGSScene* scene, unsigned int sceneID, SCENE_ACTOR_FLAG flag);

// src: PC_PDB_2019 0x14058c9e0
bool BGSScene::ComputeSceneActorFlagValue(const TESObjectREFR* apRef, SCENE_ACTOR_FLAG aeFlag) const
{
    unsigned int sceneID = BGSScene_GetReferencesSceneID(this, apRef);
    bool result = false;
    if (aeFlag == (SCENE_ACTOR_FLAG)1)
    {
        BGSBaseAlias* alias = TESQuest_GetAlias(pParentQuest, sceneID);
        if (alias != nullptr)
        {
            result = (alias->flags & (uint8_t)aeFlag) != 0;
        }
    }
    if (!result)
    {
        result = BGSScene_GetSceneActorFlagValue(this, sceneID, aeFlag);
    }
    return result;
}
}   // namespace f4m_14058c9e0

// @f4 0x14058ca30
// BGSScene::CopyInheritedPhasesAndActions   bgsscene.cpp:730
namespace f4m_14058ca40 {
class BGSScene;

class BGSScenePhase
{
public:
	bool IsFlagA() const { return (flags & 1) != 0; }
	bool IsFlagC() const { return ((flags >> 2) & 1) != 0; }

	uint8_t unk00[0x10];
	uint16_t flags;  // 10
};

struct PhaseArray
{
	BGSScenePhase** data;  // 00
	uint32_t capacity;     // 08
	uint32_t pad0C;
	uint32_t size;         // 10
	uint32_t pad14;
};

struct ActionCopier
{
	uint32_t* phaseIndex;
	BGSScene* scene;
	uint32_t* newPhaseIndex;
};

struct ActionArray
{
	void BSTArray_ForEach(ActionCopier& a_func);
	uint8_t unk00[0x18];
};

class BGSScene
{
public:
	void CopyInheritedPhasesAndActions();
	void AddPhase(BGSScenePhase* a_phase, uint32_t a_index);

	bool InheritedCopied() const { return ((formFlags >> 11) & 1) != 0; }

	uint8_t unk00[0x28];
	uint32_t formFlags;       // 28
	uint32_t unk2C;
	PhaseArray phases;        // 30
	uint8_t unk48[0x90 - 0x48];
	ActionArray actions;      // 90
	uint8_t unkA8[0xB0 - 0xA8];
	BGSScene* parentScene;    // B0
};

// src: PC_PDB_2019 0x14058ca40
void BGSScene::CopyInheritedPhasesAndActions()
{
	if (!InheritedCopied() && parentScene) {
		uint32_t count = parentScene->phases.size;
		for (uint32_t i = 0; i < count; ++i) {
			BGSScenePhase* phase = parentScene->phases.data[i];
			if (phase && phase->IsFlagA() && phase->IsFlagC()) {
				AddPhase(phase, 0xFFFFFFFF);
				uint32_t newIndex = phases.size - 1;
				ActionCopier copier = { &i, this, &newIndex };
				parentScene->actions.BSTArray_ForEach(copier);
			}
		}
	}
	formFlags |= 0x800;
}
}   // namespace f4m_14058ca40

// @f4 0x14058cb30
// BGSScene::GetActors   bgsscene.cpp:3194
namespace f4m_14058cb40 {
struct ParentedRecord_14058cb40
{
    char reserved00[0x48];
    char block[0xb0 - 0x48];
    ParentedRecord_14058cb40* parent;
};

char* BGSScene_GetActors(ParentedRecord_14058cb40* record);

// src: reasoned name (walks to the root through the parent pointer at +0xb0, returns the root's block at +0x48)
char* ParentedRecord_GetRootBlock_14058cb40(ParentedRecord_14058cb40* record)
{
    if (record->parent)
        return BGSScene_GetActors(record->parent);
    return record->block;
}
}   // namespace f4m_14058cb40

// @f4 0x14058cb50
// BGSScene::GetActorCount   bgsscene.cpp:3200
namespace f4m_14058cb60 {
struct Result { void* field00; void* field08; uint32_t value; };
struct Node {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    Result embedded;
    void* field60;
    void* field68;
    void* field70;
    void* field78;
    void* field80;
    void* field88;
    void* field90;
    void* field98;
    void* fieldA0;
    void* fieldA8;
    Node* parent;
};
Result* BGSScene_GetActors(Node*);
uint32_t BGSScene_GetActorCount(Node* node)
{
    Node* parent = node->parent;
    if (parent) {
        Result* result = parent->parent ? BGSScene_GetActors(parent->parent) : &parent->embedded;
        return result->value;
    }
    return node->embedded.value;
}
}   // namespace f4m_14058cb60

// @f4 0x14058cba0
// BGSScene::GetActorFlags   bgsscene.cpp:3206
namespace f4m_14058cbb0 {
struct ParentedRecord_14058cbb0
{
    char reserved00[0x60];
    char block[0xb0 - 0x60];
    ParentedRecord_14058cbb0* parent;
};

char* BGSScene_GetActorFlags(ParentedRecord_14058cbb0* record);

// src: reasoned name (walks to the root through the parent pointer at +0xb0, returns the root's block at +0x60)
char* ParentedRecord_GetRootBlock_14058cbb0(ParentedRecord_14058cbb0* record)
{
    if (record->parent)
        return BGSScene_GetActorFlags(record->parent);
    return record->block;
}
}   // namespace f4m_14058cbb0

// @f4 0x14058cbc0
// BGSScene::GetActorProgressionFlags   bgsscene.cpp:3212
namespace f4m_14058cbd0 {
struct ParentedRecord_14058cbd0
{
    char reserved00[0x78];
    char block[0xb0 - 0x78];
    ParentedRecord_14058cbd0* parent;
};

char* BGSScene_GetActorProgressionFlags(ParentedRecord_14058cbd0* record);

// src: reasoned name (walks to the root through the parent pointer at +0xb0, returns the root's block at +0x78)
char* ParentedRecord_GetRootBlock_14058cbd0(ParentedRecord_14058cbd0* record)
{
    if (record->parent)
        return BGSScene_GetActorProgressionFlags(record->parent);
    return record->block;
}
}   // namespace f4m_14058cbd0

// @f4 0x14058cbe0
// BGSScene::GetQuestStages   bgsscene.cpp:2950
namespace f4m_14058cbf0 {
namespace BSCRC32
{
	void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

extern const unsigned short TESQuestStage_usInvalidStageIndexC; // the "no stage" value (0xffff)

// Scatter-table hash map keyed by pointer (24-byte entries: key, value, next; a sentinel marks the chain end).
template <class Key, class Value> class BSTHashMap
{
public:
	struct Entry
	{
		Key key;
		Value value;
		Entry* pNext;
	};

	Entry* Find(const Key& arKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
		if (!pEntries)
			return 0;
		Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
		if (!pEntry || !pEntry->pNext)
			return 0;
		Entry* pResult = 0;
		do
		{
			if (pEntry->key == arKey)
			{
				pResult = pEntry;
				break;
			}
			pEntry = pEntry->pNext;
		} while (pEntry && pEntry != pSentinel);
		return pResult;
	}

	bool GetAt(const Key& arKey, Value& arValue) const
	{
		Entry* pEntry = Find(arKey);
		if (!pEntry)
			return false;
		arValue = pEntry->value;
		return true;
	}

	char pad00[0xc];
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	Entry* pSentinel;
	char pad20[0x8];
	Entry* pEntries;
};

class BGSScene
{
public:
	struct QuestStageData
	{
		unsigned short usBeginStage;
		unsigned short usEndStage;
	};

	void GetQuestStages(unsigned short& arusBeginStage, unsigned short& arusEndStage) const;
};

extern BSTHashMap<const BGSScene*, BGSScene::QuestStageData> BGSScene_AllQuestStageDataMap; // scene -> quest stage range

// src: PC_PDB_2019 0x14058cbf0
void BGSScene::GetQuestStages(unsigned short& arusBeginStage, unsigned short& arusEndStage) const
{
	QuestStageData kstageData;
	kstageData.usBeginStage = TESQuestStage_usInvalidStageIndexC;
	kstageData.usEndStage = TESQuestStage_usInvalidStageIndexC;
	BGSScene_AllQuestStageDataMap.GetAt(this, kstageData);
	arusBeginStage = kstageData.usBeginStage;
	arusEndStage = kstageData.usEndStage;
}
}   // namespace f4m_14058cbf0

// @f4 0x14058cca0
// BGSScene::SetQuestStages   bgsscene.cpp:2966
namespace f4m_14058ccb0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t gap;
    HashEntry* entries;
};

struct KeyPair
{
    uint16_t first;
    uint16_t second;
};

extern HashTable DAT_143714720;
extern uint16_t TESQuestStage_usInvalidStageIndexC;

extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, uint64_t* key, KeyPair* pair, uint8_t* result);
extern void BSTScatterTableBase_Rehash(HashTable* table);

// Removes the entry for a key from a chained hash table when both values equal the default, otherwise inserts it.
void BGSScene_SetQuestStages(uint64_t key, uint16_t first, uint16_t second)
{
    if (first == TESQuestStage_usInvalidStageIndexC && second == TESQuestStage_usInvalidStageIndexC) {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        HashEntry* entries = DAT_143714720.entries;
        if (entries) {
            HashEntry* entry = &entries[hash & (DAT_143714720.capacity - 1)];
            if (entry->next) {
                HashEntry* previous = 0;
                do {
                    if (entry->key == key) {
                        HashEntry* next = entry->next;
                        if (next == DAT_143714720.chainEnd) {
                            if (previous)
                                previous->next = DAT_143714720.chainEnd;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                            next->next = 0;
                        }
                        ++DAT_143714720.freeCount;
                        return;
                    }
                    previous = entry;
                    entry = entry->next;
                } while (entry != DAT_143714720.chainEnd);
            }
        }
    } else {
        uint64_t keyCopy = key;
        KeyPair pair;
        pair.first = first;
        pair.second = second;
        uint32_t hash;
        uint8_t result;
        BSCRC32_GenerateCRC(&hash, key, 0);
        uint32_t hashCopy = hash;
        if (!BSTScatterTableKernel_SetAt(&DAT_143714720, DAT_143714720.entries, hashCopy, &keyCopy, &pair, &result)) {
            do {
                BSTScatterTableBase_Rehash(&DAT_143714720);
            } while (!BSTScatterTableKernel_SetAt(&DAT_143714720, DAT_143714720.entries, hashCopy, &keyCopy, &pair, &result));
        }
    }
}
}   // namespace f4m_14058ccb0

// @f4 0x14058d530
// BGSScene::CanActorsRunScene   bgsscene.cpp:2234
namespace f4m_14058d540 {
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

template <class T>
class BSTArrayConstIterator {
    const T* current;
public:
    explicit BSTArrayConstIterator(const T* p) : current(p) {}
    bool operator==(const BSTArrayConstIterator& rhs) const { return current == rhs.current; }
    bool operator!=(const BSTArrayConstIterator& rhs) const { return current != rhs.current; }
    BSTArrayConstIterator& operator++() { ++current; return *this; }
    const T& operator*() const { return *current; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> Iterator;
    Iterator begin() const {
        if (!size) return Iterator(0);
        return Iterator(static_cast<const T*>(data));
    }
    Iterator end() const {
        if (!size) return Iterator(0);
        return Iterator(static_cast<const T*>(data) + size);
    }
};

extern bool bRandomscenerunning_f;   // bRandomscenerunning
extern float fAnotherRandomSceneTimer_f;  // fAnotherRandomSceneTimer

class CombatFormulas {
public:
    static float GetRandomBetween(float minimum, float maximum);
};

class BGSScene {
    unsigned char baseClasses[40];
    unsigned int m_uFlags;
    unsigned char beforeActors[28];
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorsA;
    unsigned char beforeTemplate[80];
    BGSScene* pTemplateScene;

public:
    class CanActorsRunSceneFunctor {
    public:
        BGSScene* pScene;
        bool bCanRun, bInHigh, bEndInterrupt;

        CanActorsRunSceneFunctor() : bCanRun(true), bInHigh(false), bEndInterrupt(false) {}
        BSContainer::ForEachResult operator()(unsigned int actorID);
    };

    const BSTArray<unsigned int, BSTArrayHeapAllocator>& GetActors() const {
        return pTemplateScene ? pTemplateScene->GetActors() : ActorsA;
    }
    void SetSceneRandomDialoguePack();
    bool HasSceneFlag(unsigned int bit) const { return ((m_uFlags >> bit) & 1) != 0; }
    bool CanActorsRunScene();
};

// src: PC_PDB_2019 0x14058d540
bool BGSScene::CanActorsRunScene() {
    bool canRun = true;
    CanActorsRunSceneFunctor func;
    func.pScene = this;
    SetSceneRandomDialoguePack();

    const auto& actors = GetActors();
    auto actor = actors.begin();
    const auto last = actors.end();
    // Q14: Take the result separately on early termination and on exhaustion.
    while (actor != last) {
        if (func(*actor) != BSContainer::Continue) {
            canRun = func.bCanRun;
            break;
        }
        if (++actor == last) {
            canRun = func.bCanRun;
            break;
        }
    }

    if (HasSceneFlag(5)) {
        if (bRandomscenerunning_f || fAnotherRandomSceneTimer_f > 0.0f) {
            canRun = false;
        } else {
            bRandomscenerunning_f = true;
            fAnotherRandomSceneTimer_f = CombatFormulas::GetRandomBetween(5.0f, 10.0f);
        }
    }
    return canRun;
}
}   // namespace f4m_14058d540

// @f4 0x14058d730
// BGSScene::CheckforScenePackage   bgsscene.cpp:1442
namespace f4m_14058d740 {
uint64_t BSTArray_ForEach_2(uint64_t, uint64_t);

uint64_t BGSScene_CheckforScenePackage(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg2;
    localState1.value1 = arg1;
    const uint64_t callResult1 = BSTArray_ForEach_2((arg1 + 0x90), reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace f4m_14058d740

// @f4 0x14058d760
// BGSScene::GetDialogueActionPlayerFOV   bgsscene.cpp:1451
namespace f4m_14058d770 {
struct Owner_14058d770;

struct Accumulator_14058d770
{
    Owner_14058d770* owner;
    float first;
    float second;
};

int CalculateDialogueActionPlayerFOVFunctor_op_call(Accumulator_14058d770* acc, void* item);

struct Owner_14058d770
{
    char pad00[0x90];
    void** data;            // 0x90
    char pad98[0xa0 - 0x98];
    uint32_t size;          // 0xa0

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }

    float BGSScene_GetDialogueActionPlayerFOV(float* out);
};

float Owner_14058d770::BGSScene_GetDialogueActionPlayerFOV(float* out)
{
    Accumulator_14058d770 acc;
    acc.owner = this;
    acc.first = 0.0f;
    void** it = begin();
    void** last = end();
    for (; it != last; ++it)
    {
        if (CalculateDialogueActionPlayerFOVFunctor_op_call(&acc, *it) != 1)
            break;
    }
    *out = acc.second;
    return acc.first;
}
}   // namespace f4m_14058d770

// @f4 0x14058d810
// BGSScene::CompleteActionforRef   bgsscene.cpp:1461
namespace f4m_14058d820 {
struct Quest;
struct QuestAlias;
struct WorldReference;

struct QuestAliasArray
{
    QuestAlias** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    QuestAlias** IteratorAt(uint32_t index) const
    {
        QuestAlias** result = 0;
        if (count)
            result = entries + index;
        return result;
    }

    QuestAlias** Begin() const { return IteratorAt(0); }
    QuestAlias** End() const { return IteratorAt(count); }
};

struct ReferenceAliasVisitor
{
    Quest* quest;
    WorldReference* reference;

    uint32_t CompleteReferenceCurrentActionFunctor_op_call(QuestAlias* alias);
};

struct Quest
{
    QuestAliasArray& Aliases()
    {
        const size_t aliasArrayOffset = 0x90;
        return *reinterpret_cast<QuestAliasArray*>(reinterpret_cast<char*>(this) + aliasArrayOffset);
    }

    void BGSScene_CompleteActionforRef(WorldReference* reference);
};

void Quest::BGSScene_CompleteActionforRef(WorldReference* reference)
{
    ReferenceAliasVisitor visitor = { this, reference };
    QuestAlias** entry = Aliases().Begin();
    QuestAlias** end = Aliases().End();
    for (; entry != end; ++entry)
    {
        if (visitor.CompleteReferenceCurrentActionFunctor_op_call(*entry) != 1)
            break;
    }
}
}   // namespace f4m_14058d820

// @f4 0x14058d880
// BGSScene::EvaluateOutsideActorAction   bgsscene.cpp:2560
namespace f4m_14058d890 {
extern "C" int32_t BGSScene_GetReferencesSceneID(void* self, void* pData);
extern "C" int32_t BGSScene_GetSceneProgressionType(void* self, int32_t iIndex, uint32_t uiFlags);
extern "C" void    BGSScene_EvaluateProgressionFlag(void* self, int32_t iIndex, bool bFlag, uint32_t uiFlags);

// Maps the data block into the object's storage and stamps the entry with the
// caller's flags.  src: reasoned name
void BGSScene_EvaluateOutsideActorAction(void* self, void* pData, uint32_t uiFlags, bool bFlag)
{
    if (pData == 0)
        return;

    int32_t iIndex = BGSScene_GetReferencesSceneID(self, pData);
    if (iIndex == -1)
        return;

    int32_t iSlot = BGSScene_GetSceneProgressionType(self, iIndex, uiFlags);
    BGSScene_EvaluateProgressionFlag(self, iSlot, bFlag, uiFlags);
}
}   // namespace f4m_14058d890

// @f4 0x14058e440
// BGSScene::SetCurrentActionComplete   bgsscene.cpp:1419
namespace f4m_14058e450 {
// The list owner: the pointer block at +0x90 and the count at +0xa0.
// src: reasoned name
struct ListOwner {
    uint8_t pad000[0x90];
    void** m_ppData90;    // +0x90
    uint8_t pad098[0x08];
    uint32_t m_uiCountA0; // +0xa0
};

// The context handed to each element.  src: reasoned name
struct VisitContext {
    void* m_pOwner;   // +0x00
    void* m_pArg;     // +0x08
    int32_t m_iArg;   // +0x10
};

// Visits one element; returns 1 to continue.  src: traced callee
extern "C" int32_t BGSScene_SetCurrentActionCompleteFunctor_op_call(VisitContext* pContext, void* pElement);

// Visits the elements until one of them stops the walk.
// src: reasoned name
void BGSScene_SetCurrentActionComplete(ListOwner* self, void* pArg, int32_t iArg)
{
    VisitContext context;
    context.m_pOwner = self;
    context.m_pArg = pArg;
    context.m_iArg = iArg;

    void** end = NULL;
    void** it = NULL;
    if (self->m_uiCountA0)
        it = self->m_ppData90;
    if (self->m_uiCountA0)
        end = self->m_ppData90 + self->m_uiCountA0;

    for (; it != end; ++it)
    {
        if (BGSScene_SetCurrentActionCompleteFunctor_op_call(&context, *it) != 1)
            break;
    }
}
}   // namespace f4m_14058e450

// @f4 0x14058e4b0
// BGSScene::GetSceneActionComplete   bgsscene.cpp:1932
namespace f4m_14058e4c0 {
struct FUN_14058e4c0_Data
{
    uint8_t unk00[0x14];
    uint8_t unkLow : 1;
    uint8_t flag : 1; // 0x14
    uint8_t unkHigh : 6;
};

struct FUN_14058e4c0_Object;
FUN_14058e4c0_Data* BGSScene_GetActionFromID(FUN_14058e4c0_Object* object);

// Reasoned: whether the object's data has the flag set (bit 0 at 0x7c).
struct FUN_14058e4c0_Object
{
    bool BGSScene_GetSceneActionComplete();
};

bool FUN_14058e4c0_Object::BGSScene_GetSceneActionComplete()
{
    FUN_14058e4c0_Data* data = BGSScene_GetActionFromID(this);
    if (data)
        return data->flag;
    return false;
}
}   // namespace f4m_14058e4c0

// @f4 0x14058e4e0
// BGSScene::GetSceneActionPercent   bgsscene.cpp:1946
namespace f4m_14058e4f0 {
struct LookupResult_14058e4f0;

LookupResult_14058e4f0* BGSScene_GetActionFromID(void* object);

struct LookupResult_14058e4f0
{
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
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual float unk88(void* object);
};

float BGSScene_GetSceneActionPercent(void* object)
{
    LookupResult_14058e4f0* result = BGSScene_GetActionFromID(object);
    if (result)
        return result->unk88(object);
    return 0.0f;
}
}   // namespace f4m_14058e4f0

// @f4 0x14058e520
// BGSScene::ScriptCallback   bgsscene.cpp:2852
namespace f4m_14058e530 {
uint64_t TESForm_GetFormByNumericID();

void BGSScene_ScriptCallback()
{
    const uint64_t callResult1 = TESForm_GetFormByNumericID();
    if (callResult1 == 0) {
        return;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(callResult1 + 0x28);
    if ((value2 & 1) == 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(callResult1 + 0x28) = (*reinterpret_cast<const uint32_t*>(callResult1 + 0x28) | 8);
    return;
}
}   // namespace f4m_14058e530

// @f4 0x14058e550
// BGSScene::GetLastSpeaker   bgsscene.cpp:1126
namespace f4m_14058e560 {
extern uint32_t hPlayer;

struct Result_14058e560
{
    uint32_t value;
};

void TESQuest_GetAliasedRef(void* source, Result_14058e560* out, int index);

class Holder_14058e560
{
public:
    Result_14058e560* BGSScene_GetLastSpeaker(Result_14058e560* out);

    char pad00[0xa8];
    void* source;           // 0xa8
    char padb0[0x18];
    int index;              // 0xc8
};

Result_14058e560* Holder_14058e560::BGSScene_GetLastSpeaker(Result_14058e560* out)
{
    if (index == -2)
        out->value = hPlayer;
    else
        TESQuest_GetAliasedRef(source, out, index);
    return out;
}
}   // namespace f4m_14058e560

// @f4 0x14058e5a0
// BGSScene::SetLastSpeakerID   bgsscene.cpp:1135
namespace f4m_14058e5b0 {
bool BGSScene_QPlayerDialogueScene(void* object);

struct StateObject_14058e5b0
{
    uint8_t unk00[0xB0];
    void* owner;            
    uint32_t flags;         
    uint8_t unkBC[0xC];
    uint32_t value;         
};

void BGSScene_SetLastSpeakerID(StateObject_14058e5b0* self, uint32_t value)
{
    void* owner = self->owner;
    bool flag;
    if (owner != 0)
        flag = BGSScene_QPlayerDialogueScene(owner);
    else
        flag = ((self->flags >> 5) & 1) != 0;

    uint32_t bits = self->flags;
    uint32_t result;
    if (flag)
        result = (uint32_t)(uint8_t)(~(uint8_t)(bits >> 11)) & 1;
    else
        result = (bits >> 11) & 1;

    if ((uint8_t)result != 0)
    {
        self->value = value;
        return;
    }

    bool flag2;
    if (owner != 0)
        flag2 = BGSScene_QPlayerDialogueScene(owner);
    else
        flag2 = ((bits >> 5) & 1) != 0;

    if (flag2)
        self->value = value;
}
}   // namespace f4m_14058e5b0

// @f4 0x14058e630
// BGSScene::GetLastTarget   bgsscene.cpp:1142
namespace f4m_14058e640 {
// BGSScene_GetLastTarget: returns the 32-bit handle at +0xDC by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_14058e640 {
    Handle_14058e640(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_14058e640 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint32_t unkD8;  // D8
    uint32_t handle;  // DC

    Handle_14058e640 BGSScene_GetLastTarget();
};

Handle_14058e640 Object_14058e640::BGSScene_GetLastTarget()
{
    return Handle_14058e640(handle);
}
}   // namespace f4m_14058e640

// @f4 0x14058e650
// BGSScene::IsScenePackageActionActive   bgsscene.cpp:1621
namespace f4m_14058e660 {
class Actor_14058e660;
class TESPackage_14058e660;
class BGSScene_14058e660;

class BGSSceneAction_14058e660
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual bool IsPackageActive(BGSScene_14058e660* apScene, TESPackage_14058e660* apPackage, Actor_14058e660* apActor);   // slot 10

    uint8_t pad08[0x0c];
    uint8_t ucFlags;             // 0x14
};

template <class T>
struct SceneArray_14058e660 : BSTArrayHeapAllocator, BSTArrayBase {
};

class BGSScene_14058e660
{
public:
    bool BGSScene_IsScenePackageActionActive(TESPackage_14058e660* apPackage, Actor_14058e660* apActor);

    uint8_t pad00[0x90];
    SceneArray_14058e660<BGSSceneAction_14058e660*> ActionsA;   // 0x90
};

// addr: 0x14058e660
// src: RTTI, PC_PDB_2019 0x14058e660 (BGSScene::IsScenePackageActionActive)
bool BGSScene_14058e660::BGSScene_IsScenePackageActionActive(TESPackage_14058e660* apPackage, Actor_14058e660* apActor)
{
    bool bActive = false;
    BGSSceneAction_14058e660** pLast = 0;
    BGSSceneAction_14058e660** pFirst = pLast;
    if (ActionsA.size != 0) {
        pFirst = static_cast<BGSSceneAction_14058e660**>(ActionsA.data);
    }
    if (ActionsA.size != 0) {
        pLast = static_cast<BGSSceneAction_14058e660**>(ActionsA.data) + ActionsA.size;
    }
    for (BGSSceneAction_14058e660** ppAction = pFirst; ppAction != pLast; ++ppAction) {
        BGSSceneAction_14058e660* pAction = *ppAction;
        if (pAction && (pAction->ucFlags & 1)) {
            bActive = pAction->IsPackageActive(this, apPackage, apActor);
            if (bActive) {
                break;
            }
        }
    }
    return bActive;
}
}   // namespace f4m_14058e660

// @f4 0x14058ec30
// BGSScene::Revert   bgsscene.cpp:2526
namespace f4m_14058ec40 {
struct BGSScene;
struct Object2;

struct BGSScene
{
    uint8_t pad0[0x28];
    unsigned int m28;
    uint8_t pad2c[0x4];
    void* m30;
    uint8_t pad38[0x8];
    unsigned int m40;
    uint8_t pad44[0x4c];
    void* m90;
    uint8_t pad98[0x8];
    unsigned int ma0;
    uint8_t pada4[0x14];
    unsigned int uiFlags;
    uint8_t padbc[0xc];
    unsigned int iSpeakerID;
    unsigned int iCurrentActivePhase;
    uint8_t padd0[0xc];
    int mdc;
    unsigned char me0;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void* vf13(void*);
};

extern "C" float fAnotherRandomSceneTimer_f;
extern "C" int BSUntypedPointerHandle_hNull;
extern "C" void* TESForm_Revert(void*, void*);
extern "C" void* BGSScenePhase_Revert(void*, void*);

void BGSScene_Revert(BGSScene* apThis, void* apLoadGameBuffer)
{
    TESForm_Revert(apThis, apLoadGameBuffer);
    unsigned int i = 0;
    apThis->m28 = 0;
    (&apThis->uiFlags)[0] &= 0xffffff7f;
    apThis->iCurrentActivePhase = 0xffffffff;
    unsigned int actionIndex = 0;
    if (apThis->ma0 > 0)
    {
        do
        {
            Object2* action = (Object2*)(((void**)apThis->m90)[actionIndex]);
            action->vf13(apLoadGameBuffer);
            ++actionIndex;
        } while (actionIndex < apThis->ma0);
    }
    if (apThis->m40 > 0)
    {
        do
        {
            BGSScenePhase_Revert(((void**)apThis->m30)[i], apLoadGameBuffer);
            ++i;
        } while (i < apThis->m40);
    }
    if (((unsigned int)((uint8_t)(apThis->m28 >> 5)) & 1) != 0)
    {
        fAnotherRandomSceneTimer_f = 0.0f;
    }
    apThis->iSpeakerID = 0xffffffff;
    apThis->mdc = BSUntypedPointerHandle_hNull;
    (&apThis->me0)[0] = 0;
    apThis->m28 &= 0xfffffffb;
}
}   // namespace f4m_14058ec40

// @f4 0x14058ed20
// BGSScene::InitLoadGame   bgsscene.cpp:2550
namespace f4m_14058ed30 {
// BGSScene virtual slot 19: broadcast to the scene's object list.
// src: reasoned name (BGSScene method, virtual slot 19 from RTTI)

class BGSScene;

class SceneObject {
public:
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void visit(BGSScene* scene, void* arg) = 0;
};

class SceneArg;

class BGSScene {
public:
    void broadcast(void* arg);

private:
    char reserved[0x90];
    SceneObject** objects;
    char reserved2[8];
    unsigned int objectCount;
};

void BGSScene::broadcast(void* arg)
{
    for (unsigned int i = 0; i < objectCount; ++i) {
        objects[i]->visit(this, arg);
    }
}
}   // namespace f4m_14058ed30

// @f4 0x14058ee70
// BGSScene::StartWalkAway   bgsscene.cpp:2878
namespace f4m_14058ee80 {
// Advance the cursor past entries whose low flag bit is clear, stopping at the
// first flagged one or at the end of the list. src: reasoned name

struct Entry14058ee80 {
    uint64_t u00;    // 0x00
    uint64_t u08;    // 0x08
    uint8_t  flags;  // 0x10
};

struct Self14058ee80 {
    uint64_t u00, u08, u10, u18, u20, u28;
    Entry14058ee80** entries;   // 0x30
    uint64_t u38;               // 0x38
    uint32_t limit;             // 0x40
};

void BGSScene_StartWalkAway(Self14058ee80* self)
{
    uint32_t* cursor = (uint32_t*)((char*)self + 0xcc);
    uint32_t limit = self->limit;

    if (*cursor >= limit)
        return;

    Entry14058ee80** entries = self->entries;
    do {
        if (entries[*cursor]->flags & 1)
            return;
        ++*cursor;
    } while (*cursor < limit);
}
}   // namespace f4m_14058ee80

// @f4 0x14058eec0
// BGSScene::ResetSpeechChallengeInfos   bgsscene.cpp:1504
namespace f4m_14058eed0 {
class BGSSceneAction
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual uint32_t GetType();   // slot 8
};

class BGSSceneActionPlayerDialogue : public BGSSceneAction
{
public:
    void ResetSpeechChallengeInfo();
};

template <class T>
struct SceneArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* begin() { return size ? static_cast<T*>(data) : 0; }
    T* end() { return size ? static_cast<T*>(data) + size : 0; }
};

class BGSScenePhase;
class BGSScene
{
public:
    void ResetSpeechChallengeInfos();

    uint8_t pad00[0x30];
    SceneArray<BGSScenePhase*> PhasesA;               // 0x30
    SceneArray<uint32_t> ActorsA;                     // 0x48
    SceneArray<uint32_t> ActorFlagsA;                 // 0x60
    SceneArray<uint32_t> ActorProgressionFlagsA;      // 0x78
    SceneArray<BGSSceneAction*> ActionsA;             // 0x90
};

// src: PC_PDB_2019 0x14058eed0
void BGSScene::ResetSpeechChallengeInfos()
{
    BGSSceneAction** last = 0;
    BGSSceneAction** it = 0;
    if (ActionsA.size)
        it = static_cast<BGSSceneAction**>(ActionsA.data);
    if (ActionsA.size)
        last = static_cast<BGSSceneAction**>(ActionsA.data) + ActionsA.size;
    for (; it != last; ++it)
    {
        BGSSceneAction* action = *it;
        if (action->GetType() == 3)
            static_cast<BGSSceneActionPlayerDialogue*>(action)->ResetSpeechChallengeInfo();
    }
}
}   // namespace f4m_14058eed0

// @f4 0x14058ef30
// BGSScene::ResetAllSceneActions   bgsscene.cpp:1496
namespace f4m_14058ef40 {
// src: PC_PDB_2019 (BGSSceneAction, reduced: Reset(void*) is virtual slot 13)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void Reset(void* apData);
};

// src: PC_PDB_2019 (BSTArray<BGSSceneAction*,BSTArrayHeapAllocator>)
struct BGSSceneActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase
{
    BGSSceneAction** begin() { BGSSceneAction** p = 0; if (size) p = (BGSSceneAction**)data; return p; }
    BGSSceneAction** end() { BGSSceneAction** p = 0; if (size) p = (BGSSceneAction**)data + size; return p; }
};

// src: PC_PDB_2019 (BGSScene, reduced)
class BGSScene
{
public:
    void ResetAllSceneActions();

    char unk00[0x90];
    BGSSceneActionPtrArray ActionsA;  // 90
};

// src: PC_PDB_2019 0x14058ef40
void BGSScene::ResetAllSceneActions()
{
    for (BGSSceneAction** it = ActionsA.begin(), **last = ActionsA.end(); it != last; ++it)
    {
        if (*it)
            (*it)->Reset(0);
    }
}
}   // namespace f4m_14058ef40

// @f4 0x14058ef90
// BGSScene::CompleteAllActions   bgsscene.cpp:1513
namespace f4m_14058efa0 {
class BGSSceneAction_14058efa0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool IsComplete();   // slot 6

    uint8_t pad08[6];
    uint16_t usPhase;            // 0x0e
    uint8_t pad10[4];
    uint8_t ucFlags;             // 0x14
};

template <class T>
struct SceneArray_14058efa0 : BSTArrayHeapAllocator, BSTArrayBase {
    struct iterator_14058efa0 {
        T* p;
        T& operator*() const { return *p; }
        iterator_14058efa0& operator++() { ++p; return *this; }
        bool operator!=(T* o) const { return p != o; }
    };
    iterator_14058efa0 begin() { iterator_14058efa0 r; r.p = 0; if (size) r.p = static_cast<T*>(data); return r; }
    T* end() { T* r = 0; if (size) r = static_cast<T*>(data) + size; return r; }
};

class BGSScenePhase_14058efa0;
class BGSScene_14058efa0
{
public:
    void BGSScene_CompleteAllActions(uint32_t auiPhase);   // CompleteAllActions

    uint8_t pad00[0x30];
    SceneArray_14058efa0<BGSScenePhase_14058efa0*> PhasesA;               // 0x30
    SceneArray_14058efa0<uint32_t> ActorsA;                     // 0x48
    SceneArray_14058efa0<uint32_t> ActorFlagsA;                 // 0x60
    SceneArray_14058efa0<uint32_t> ActorProgressionFlagsA;      // 0x78
    SceneArray_14058efa0<BGSSceneAction_14058efa0*> ActionsA;             // 0x90
    uint8_t pad_a8[0xcc - 0xa8];
    uint32_t iCurrentActivePhase;                     // 0xcc
};

// addr: 0x14058efa0
// src: reasoned from PC_PDB_2019 0x14058efa0 (BGSScene::CompleteAllActions)
void BGSScene_14058efa0::BGSScene_CompleteAllActions(uint32_t auiPhase)
{
    SceneArray_14058efa0<BGSSceneAction_14058efa0*>::iterator_14058efa0 it = ActionsA.begin();
    BGSSceneAction_14058efa0** last = ActionsA.end();
    for (; it != last; ++it)
    {
        BGSSceneAction_14058efa0* action = *it;
        if (action && action->usPhase < auiPhase)
        {
            if (!action->IsComplete())
                action->ucFlags |= 2;
            action->ucFlags &= ~1;
        }
    }
    iCurrentActivePhase = 0xFFFFFFFF;
}
}   // namespace f4m_14058efa0

// @f4 0x14058f040
// BGSScene::EndAllSceneDialogue   bgsscene.cpp:2573
namespace f4m_14058f050 {
// addr: 0x14058f050
// src: public symbol name, PC_PDB_2019 0x14058f050

class BGSScene_14058f050;

class NiRefObject_14058f050 {
public:
    virtual ~NiRefObject_14058f050();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class BSHandleRefObject_14058f050 : public NiRefObject_14058f050 {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESForm_14058f050 {
public:
    virtual ~TESForm_14058f050();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    uint8_t unk08[0x18];
};

class TESObjectREFR_14058f050 : public TESForm_14058f050, public BSHandleRefObject_14058f050 {
public:
    virtual BGSScene_14058f050* GetCurrentScene() const;
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void SetCurrentScene(BGSScene_14058f050* apScene);
};

// Receives a strong reference to the object a handle names; the caller releases it.
template <class T>
class NiPointer_14058f050 {
public:
    NiPointer_14058f050() : m_pObject(0) {}
    T* get() const { return m_pObject; }

    T* m_pObject;
};

template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle_14058f050 {
public:
    BSUntypedPointerHandle_14058f050() : uiHandle(0) {}
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle_14058f050<21, 5> >
class BSPointerHandle_14058f050 : public Handle {
};

class TESQuest_14058f050 {
public:
    BSPointerHandle_14058f050<TESObjectREFR_14058f050> TESQuest_GetAliasedRef(uint32_t auiAliasID) const;  // GetAliasedRef
};

template <class T>
struct SimpleArray_14058f050 {
    T* pData;
    uint32_t uiCapacity;
    uint32_t uiPadding;
    uint32_t uiSize;
};

namespace RadioManager {
void StopSceneSounds(uint32_t auiSceneID);
}

class BGSScene_14058f050;
const SimpleArray_14058f050<uint32_t>* BGSScene_GetActors(BGSScene_14058f050* apScene);  // BGSScene::GetActors
bool BSPointerHandleManagerInterface_GetSmartPointer(const BSPointerHandle_14058f050<TESObjectREFR_14058f050>& arHandle, NiPointer_14058f050<TESObjectREFR_14058f050>& arSmartPointerOut);  // GetSmartPointer

// Returns the referenced object with one strong reference held for the caller, or null.
inline TESObjectREFR_14058f050* AcquireReference(const BSPointerHandle_14058f050<TESObjectREFR_14058f050>& arHandle)
{
    NiPointer_14058f050<TESObjectREFR_14058f050> spObject;
    BSPointerHandleManagerInterface_GetSmartPointer(arHandle, spObject);
    return spObject.get();
}

class BGSScene_14058f050 {
public:
    virtual ~BGSScene_14058f050();
    void BGSScene_EndAllSceneDialogue();  // EndAllSceneDialogue

    const SimpleArray_14058f050<uint32_t>& GetActors()
    {
        return pTemplateScene ? *BGSScene_GetActors(pTemplateScene) : ActorsA;
    }

    uint8_t unk08[0x0c];
    uint32_t uiFormID;
    uint8_t unk18[0x10];
    uint32_t m_uFlags;
    uint8_t unk2C[0x1c];
    SimpleArray_14058f050<uint32_t> ActorsA;
    uint8_t unk60[0x48];
    TESQuest_14058f050* pParentQuest;
    BGSScene_14058f050* pTemplateScene;
};

void BGSScene_14058f050::BGSScene_EndAllSceneDialogue()
{
    if (m_uFlags & 1) {
        const SimpleArray_14058f050<uint32_t>& actors = GetActors();
        for (uint32_t i = 0; i < actors.uiSize; ++i) {
            const uint32_t* p = actors.pData;
            TESObjectREFR_14058f050* pActor = AcquireReference(pParentQuest->TESQuest_GetAliasedRef(p[i]));
            if (pActor) {
                if (pActor->GetCurrentScene() == this)
                    pActor->SetCurrentScene(0);
                pActor->DecRefCount();
            }
        }
        RadioManager::StopSceneSounds(uiFormID);
    }
}
}   // namespace f4m_14058f050

// @f4 0x14058f130
// BGSScene::SetSoundForRadioAction   bgsscene.cpp:2938
namespace f4m_14058f140 {
// addr: 0x14058f140
// src: reasoned; PC_PDB_2019 0x14058f140

struct BGSSoundDescriptorForm_14058f140;

struct ObjectRefHandle_14058f140 {
    uint32_t iBits;
    bool operator==(const ObjectRefHandle_14058f140& rhs) const { return iBits == rhs.iBits; }
};

struct TESObjectREFR_14058f140 {
    // TESObjectREFR::GetHandle
    ObjectRefHandle_14058f140 TESObjectREFR_GetHandle();
};

struct TESQuest_14058f140 {
    // TESQuest::GetAliasedRef
    ObjectRefHandle_14058f140 TESQuest_GetAliasedRef(uint32_t aiAliasID) const;
};

struct BGSSceneAction_14058f140 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual uint32_t GetType();

    uint32_t uiAliasID;                         // 0x08
    uint8_t pad0c[8];
    uint8_t ucFlags;                            // 0x14
    uint8_t pad15[0x2b];
    BGSSoundDescriptorForm_14058f140* pSound;   // 0x40
    uint8_t pad48[4];
    uint32_t uiSoundID;                         // 0x4c
};

struct ActionIter_14058f140 {
    BGSSceneAction_14058f140** p;
    ActionIter_14058f140(BGSSceneAction_14058f140** a) : p(a) {}
    BGSSceneAction_14058f140* operator*() const { return *p; }
    ActionIter_14058f140& operator++() { ++p; return *this; }
    bool operator!=(const ActionIter_14058f140& o) const { return p != o.p; }
};

struct ActionArray_14058f140 {
    BGSSceneAction_14058f140** pData;           // 0x00
    uint32_t uiCapacity;                        // 0x08
    uint8_t pad0c[4];
    uint32_t uiSize;                            // 0x10

    ActionIter_14058f140 begin() { BGSSceneAction_14058f140** p = 0; if (uiSize) p = pData; return ActionIter_14058f140(p); }
    ActionIter_14058f140 end() { BGSSceneAction_14058f140** p = 0; if (uiSize) p = pData + uiSize; return ActionIter_14058f140(p); }
};

struct BGSScene_14058f140 {
    uint8_t pad00[0x90];
    ActionArray_14058f140 Actions;              // 0x90
    TESQuest_14058f140* pParentQuest;           // 0xa8

    void BGSScene_SetSoundForRadioAction(TESObjectREFR_14058f140* apRef, BGSSoundDescriptorForm_14058f140* apSound, uint32_t aiID);
};

struct SetSoundFunctor_14058f140 {
    BGSScene_14058f140* pScene;
    TESObjectREFR_14058f140* pRef;
    BGSSoundDescriptorForm_14058f140* pSound;
    uint32_t uiID;
    void operator()(BGSSceneAction_14058f140* pAction) const
    {
        if (pAction && pAction->GetType() == 6 && (pAction->ucFlags & 1) && !(pAction->ucFlags & 2)) {
            uint32_t uiAlias = pAction->uiAliasID;
            TESQuest_14058f140* pQuest = pScene->pParentQuest;
            if (pQuest->TESQuest_GetAliasedRef(uiAlias) == pRef->TESObjectREFR_GetHandle()) {
                pAction->pSound = pSound;
                pAction->uiSoundID = uiID;
            }
        }
    }
};

void BGSScene_14058f140::BGSScene_SetSoundForRadioAction(TESObjectREFR_14058f140* apRef, BGSSoundDescriptorForm_14058f140* apSound, uint32_t aiID)
{
    SetSoundFunctor_14058f140 kFunctor = { this, apRef, apSound, aiID };
    ActionIter_14058f140 it = Actions.begin();
    ActionIter_14058f140 itEnd = Actions.end();
    for (; it != itEnd; ++it) {
        kFunctor(*it);
    }
}
}   // namespace f4m_14058f140

// @f4 0x14058f230
// BGSScene::GetOnlyStartSceneActionActiveInPhase   bgsscene.cpp:2780
namespace f4m_14058f240 {
// src: PC_PDB_2019 0x14058f240

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual bool IsDisabled() const;

    uint32_t uiActorID;
    uint16_t usIndex;
    uint16_t usStartPhase;
    uint16_t usEndPhase;
    uint16_t usPad12;
    uint32_t uiFlags;
};

class BGSSceneActionStartScene : public BGSSceneAction
{
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(T* apItem) : pItem(apItem) {}
        T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }

        T* pItem;
    };

    const_iterator begin() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<T*>(data));
    }

    const_iterator end() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<T*>(data) + size);
    }
};

class BGSScene
{
public:
    bool GetOnlyStartSceneActionActiveInPhase(BGSSceneActionStartScene* apAction);

    uint8_t aucFormData[0x90];
    BSTArray<BGSSceneAction*> ActionsA;
};

bool BGSScene::GetOnlyStartSceneActionActiveInPhase(BGSSceneActionStartScene* apAction)
{
    bool bOnlyAction = true;
    for (BGSSceneAction* action : ActionsA)
    {
        if (action && action != apAction && !action->IsDisabled() && !(action->uiFlags & 2))
        {
            if (apAction->usStartPhase == action->usStartPhase)
                bOnlyAction = false;
        }
    }
    return bOnlyAction;
}
}   // namespace f4m_14058f240

// @f4 0x14058f520
// BGSScene::CalcClosestActorDistSq   bgsscene.cpp:2915
namespace f4m_14058f530 {
// The largest float, kept as a named constant.
extern const float DAT_142c48d68;

// An array of 32-bit handles, laid out as the engine's dynamic array.
struct HandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    // The address of an element, or null when the array is empty.
    uint32_t* Iterator(uint32_t index, uint32_t available) const
    {
        uint32_t* iterator = 0;
        if (available) {
            iterator = static_cast<uint32_t*>(data) + index;
        }
        return iterator;
    }
};

struct EntrySet;
HandleArray* BGSScene_GetActors(EntrySet* parent);

struct EntrySet {
    float BGSScene_CalcClosestActorDistSq();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    HandleArray handles;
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
    EntrySet* parent;
};

// Keeps the smallest value seen while visiting handles.
struct MinimumVisitor {
    MinimumVisitor(EntrySet* entrySet, float& result, float initialMinimum)
    {
        minimum = &result;
        result = initialMinimum;
        owner = entrySet;
    }

    uint32_t lambda_ed088ae5_op_call(uint32_t handle);

    EntrySet* owner;
    float* minimum;
};

// Walks the handles of the set (its parent's, when it has a parent) and returns the smallest value the visitor
// finds, or the largest float when there are none. The walk stops early when the visitor asks for it.
float EntrySet::BGSScene_CalcClosestActorDistSq()
{
    const float initialMinimum = DAT_142c48d68;
    float minimum;
    MinimumVisitor visitor(this, minimum, initialMinimum);
    HandleArray* array = parent ? BGSScene_GetActors(parent) : &handles;
    const uint32_t count = array->size;
    uint32_t* handle = array->Iterator(0, count);
    uint32_t* last = array->Iterator(count, count);
    if (handle != last) {
        do {
            if (visitor.lambda_ed088ae5_op_call(*handle) != 1) {
                break;
            }
            ++handle;
        } while (handle != last);
        return minimum;
    }
    return initialMinimum;
}
}   // namespace f4m_14058f530

// @f4 0x14058f5d0
// BGSScene::GetReferencesSceneID   bgsscene.cpp:2591
namespace f4m_14058f5e0 {
// addr: 0x14058f5e0
// src: public symbol name, PC_PDB_2019 0x14058f5e0
// BGSScene::GetReferencesSceneID looks a reference up in the scene's actor list and returns the
// alias it is registered under, or an invalid id when the reference does not belong to it.

struct BSHandleRefObject_14058f5e0
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_14058f5e0
{
    char pad00[0x20];
    BSHandleRefObject_14058f5e0 handleRefObject;

    void DecRefCount() throw()
    {
        BSHandleRefObject_14058f5e0* o = &handleRefObject;
        if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
            o->DeleteThis();
    }
};

struct ObjectRefHandle_14058f5e0
{
    uint32_t value;
};

struct NiPointer_14058f5e0;
bool BSPointerHandleManagerInterface_GetSmartPointer(const ObjectRefHandle_14058f5e0& handle, NiPointer_14058f5e0& out) throw();   // GetSmartPointer

struct NiPointer_14058f5e0
{
    TESObjectREFR_14058f5e0* m_pObject;
    NiPointer_14058f5e0(const ObjectRefHandle_14058f5e0& arHandle) throw() : m_pObject(0) { BSPointerHandleManagerInterface_GetSmartPointer(arHandle, *this); }
    ~NiPointer_14058f5e0() throw() { if (m_pObject) m_pObject->DecRefCount(); }
    operator TESObjectREFR_14058f5e0*() const throw() { return m_pObject; }
};

struct TESQuest_14058f5e0
{
    ObjectRefHandle_14058f5e0 TESQuest_GetAliasedRef(uint32_t uiAliasID) const throw();   // GetAliasedRef
};

struct ActorArray_14058f5e0
{
    uint32_t* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t& operator[](uint32_t index) const throw() { return data[index]; }
};

struct BGSScene_14058f5e0;
ActorArray_14058f5e0* BGSScene_GetActors(BGSScene_14058f5e0* apScene) throw();

struct BGSScene_14058f5e0
{
    char pad_0000[0x48];
    ActorArray_14058f5e0 Actors;            // 0x48
    char pad_0060[0x48];
    TESQuest_14058f5e0* pParentQuest;       // 0xa8
    BGSScene_14058f5e0* pTemplateScene;     // 0xb0

    uint32_t BGSScene_GetReferencesSceneID(const TESObjectREFR_14058f5e0* apRef);
};

uint32_t BGSScene_14058f5e0::BGSScene_GetReferencesSceneID(const TESObjectREFR_14058f5e0* apRef)
{
    ActorArray_14058f5e0* pActors = pTemplateScene ? BGSScene_GetActors(pTemplateScene) : &Actors;

    uint32_t result = 0xFFFFFFFF;
    for (uint32_t i = 0; i < pActors->size; i++)
    {
        const uint32_t* pIDs = pActors->data;
        NiPointer_14058f5e0 spref(pParentQuest->TESQuest_GetAliasedRef(pIDs[i]));
        if (spref == apRef)
        {
            result = (*pActors)[i];
            break;
        }
    }
    return result;
}
}   // namespace f4m_14058f5e0

// @f4 0x14058f6e0
// BGSScene::DisplayPlayerSpeechChallenge   bgsscene.cpp:2222
namespace f4m_14058f6f0 {
class BGSScene;

class BGSScenePhase {
public:
    bool CheckStartConditions(BGSScene* apScene) const;
};

class BGSSceneAction {
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual uint32_t GetType();

    bool GetInPhaseRange(uint32_t auiPhase);

    bool HasFlag25() const { return ((uiActionFlags >> 25) & 1) != 0; }
    bool IsActive() const { return (ucStateFlags & 1) != 0; }
    bool IsComplete() const { return (ucStateFlags & 2) != 0; }

    uint64_t unk08;
    uint32_t uiActionFlags;
    uint8_t ucStateFlags;
    uint8_t pad15[3];
};

class BGSSceneActionPlayerDialogue : public BGSSceneAction {
public:
    void DisplaySpeechChallenge(BGSScene* apScene);

    uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;
    void* pSpeechChallengeData;
};

template <class T>
struct SimpleBSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    struct iterator {
        T* p;
        iterator(T* ptr) : p(ptr) {}
        bool operator!=(const iterator& o) const { return p != o.p; }
        iterator& operator++() { ++p; return *this; }
        T& operator*() const { return *p; }
    };

    iterator begin() {
        T* p = 0;
        if (base.size)
            p = static_cast<T*>(alloc.data);
        return iterator(p);
    }

    iterator end() {
        T* p = 0;
        if (base.size)
            p = static_cast<T*>(alloc.data) + base.size;
        return iterator(p);
    }

    T& operator[](uint32_t index) {
        return static_cast<T*>(alloc.data)[index];
    }

    uint32_t size() const { return base.size; }
};

class BGSScene {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20;
    uint32_t m_uFlags;
    uint32_t pad2C;
    SimpleBSTArray<BGSScenePhase*> PhasesA;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88;
    SimpleBSTArray<BGSSceneAction*> ActionsA;
    uint64_t pParentQuest;
    uint64_t pTemplateScene;
    uint32_t uiFlags;
    uint32_t padBC;
    uint64_t RepeatConditions;
    uint32_t iSpeakerID;
    uint32_t iCurrentActivePhase;

    bool HasFlag10() const { return ((uiFlags >> 10) & 1) != 0; }
    bool DisplayPlayerSpeechChallenge();
};

// src: PC_PDB_2019 0x14058f6f0
bool BGSScene::DisplayPlayerSpeechChallenge()
{
        bool bDisplayed = false;
    uint32_t uiPhase = iCurrentActivePhase;
    for (BGSSceneAction* pAction : ActionsA)
    {
        if (pAction && pAction->GetType() == 3)
        {
            bool bFound = false;
            while (!bFound && uiPhase < PhasesA.size())
            {
                BGSScenePhase* pPhase = PhasesA[uiPhase];
                if (pPhase)
                {
                    if (pPhase->CheckStartConditions(this))
                        bFound = true;
                    else
                        ++uiPhase;
                }
            }

            BGSSceneActionPlayerDialogue* pDialogue = static_cast<BGSSceneActionPlayerDialogue*>(pAction);
            if ((pDialogue->IsActive() && !pDialogue->IsComplete()
                    && (!pDialogue->HasFlag25() || pDialogue->pSpeechChallengeData == 0))
                || (HasFlag10() && pDialogue->GetInPhaseRange(uiPhase)
                    && !pDialogue->IsActive() && !pDialogue->IsComplete()))
            {
                pDialogue->DisplaySpeechChallenge(this);
                bDisplayed = true;
                break;
            }
        }
    }

    return bDisplayed;
}
}   // namespace f4m_14058f6f0

// @f4 0x14058f800
// BGSScene::SaveGameStaticData   bgsscene.cpp:2147
namespace f4m_14058f810 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);
extern "C" uint8_t bRandomscenerunning_f;
extern "C" float fAnotherRandomSceneTimer_f;

struct Cls_14058f810 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void BGSScene_SaveGameStaticData(Cls_14058f810* self)
{
    uint32_t edi = self->size + 1;
    uint8_t sil = bRandomscenerunning_f;
    if (edi > self->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(self, edi);
    }
    self->data[self->size] = sil;
    self->size = edi;
    edi += 4;
    float xmm6 = fAnotherRandomSceneTimer_f;
    if (edi > self->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(self, edi);
    }
    *reinterpret_cast<float*>(self->data + self->size) = xmm6;
    self->size = edi;
}
}   // namespace f4m_14058f810

// @f4 0x14058f890
// BGSScene::LoadGameStaticData   bgsscene.cpp:2155
namespace f4m_14058f8a0 {
extern unsigned char bRandomscenerunning_f[];
extern unsigned char fAnotherRandomSceneTimer_f[];
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, int, int);

void BGSScene_LoadGameStaticData(void* apArg1)
{
    BGSLoadGameBuffer_LoadDataEndian(apArg1, bRandomscenerunning_f, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apArg1, fAnotherRandomSceneTimer_f, 4, 4);
}
}   // namespace f4m_14058f8a0

// @f4 0x14058f8e0
// BGSScene::RevertStaticData   bgsscene.cpp:2163
namespace f4m_14058f8f0 {
extern uint8_t bRandomscenerunning_f;
extern float fAnotherRandomSceneTimer_f;

void BGSScene_RevertStaticData()
{
    bRandomscenerunning_f = 0;
    fAnotherRandomSceneTimer_f = 0.0f;
}
}   // namespace f4m_14058f8f0

// @f4 0x14058f900
// BGSScene::SetInputActionsScene   bgsscene.cpp:1795
namespace f4m_14058f910 {
// src: RTTI for class names, with reasoned names for the partial action layout.
class BGSScene;
class BGSScenePhase;
class TESFile;
class TESQuest;
class TESConditionItem;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TESTopic;

enum SCENE_ACTION_TYPE
{
    kPlayerDialogue = 3
};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile*);
    virtual void InitItem(BGSScene*);
    virtual void Copy(BGSSceneAction*);
    virtual void StartAction(BGSScene*);
    virtual void EndAction(BGSScene*);
    virtual void UpdateAction(BGSScene*);
    virtual void ResetActionData(BGSScene*);
    virtual SCENE_ACTION_TYPE GetType() const;
    virtual void LoadGame(BGSScene*, BGSLoadFormBuffer*);
    virtual void SaveGame(BGSSaveFormBuffer*);
    virtual void InitLoadGame(BGSScene*, BGSLoadFormBuffer*);
    virtual void Revert(BGSLoadFormBuffer*);
    virtual float GetActionPercentDone(const BGSScene*);
    virtual bool QFaceHeadTrackTarget(const BGSScene*) const;
    virtual bool IsActionComplete() const;
    virtual void SetInputActionScene();

    bool GetInPhaseRange(unsigned int phase);

    enum Status
    {
        kRunning = 1,
        kComplete = 2
    };

    uint32_t actorID;
    uint32_t actionID;
    uint32_t actionFlags;
    uint8_t status;
    uint32_t startPhase;
    uint32_t endPhase;

    enum FlagShift
    {
        kUsesResponseSceneShift = 25
    };
};

// src: RTTI and reasoned names for dialogue state.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class Iterator
    {
    public:
        explicit Iterator(T* item) : item(item) {}
        T& operator*() const { return *item; }
        Iterator& operator++()
        {
            ++item;
            return *this;
        }
        bool operator==(T* other) const { return item == other; }
        bool operator!=(T* other) const { return item != other; }

    private:
        T* item;
    };

    Iterator begin()
    {
        T* first = nullptr;
        if (size)
            first = static_cast<T*>(data);
        return Iterator(first);
    }

    T* end()
    {
        if (!size)
            return nullptr;
        return static_cast<T*>(data) + size;
    }
};

class BGSSceneActionConversationBase : public BGSSceneAction
{
    BSTArray<uint32_t> headTrackActors;
    BSTArray<TESTopic*> dialogueTopics;
    BSTArray<uint32_t> dialogueActors;
};

class BGSSceneActionPlayerDialogue : public BGSSceneActionConversationBase
{
public:
    TESTopic* positiveResponse;
    TESTopic* negativeResponse;
    TESTopic* neutralResponse;
    TESTopic* questionResponse;
    TESTopic* failureResponse;
    TESTopic* successResponse;
    BGSScene* responseScene;
};

class IKeywordFormBase
{
protected:
    virtual ~IKeywordFormBase();
};

class TESCondition
{
    TESConditionItem* head;
};

// src: PC_PDB_2019 0x14058f910
class BGSScene : public TESForm, public IKeywordFormBase
{
public:
    void SetInputActionsScene();

private:
    uint32_t m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned int> ActorsA;
    BSTArray<unsigned int> ActorFlagsA;
    BSTArray<unsigned int> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    unsigned int uiFlags;
    TESCondition RepeatConditions;
    unsigned int iSpeakerID;
    unsigned int iCurrentActivePhase;
};

// src: PC_PDB_2019 0x14058f910
void BGSScene::SetInputActionsScene()
{
    BGSSceneAction* pendingAction = nullptr;
    uintptr_t activeAction = 0;
    auto current = ActionsA.begin();
    const auto end = ActionsA.end();
    if (current == end)
        return;

    do
    {
        BGSSceneAction* action = *current;
        if (action->GetType() == kPlayerDialogue)
        {
            const uint8_t status = action->status;
            if ((status & BGSSceneAction::kRunning) && !(status & BGSSceneAction::kComplete))
            {
                BGSSceneActionPlayerDialogue* dialogue = static_cast<BGSSceneActionPlayerDialogue*>(action);
                // Q14: Test the flag in the shifted byte.
                const uint8_t responseFlags = static_cast<uint8_t>(dialogue->actionFlags >> BGSSceneAction::kUsesResponseSceneShift);
                if (!(responseFlags & 1) || !dialogue->responseScene)
                {
                    activeAction = reinterpret_cast<uintptr_t>(action);
                    break;
                }
            }

            if (action->GetInPhaseRange(iCurrentActivePhase + 1) && !(action->status & BGSSceneAction::kRunning))
                pendingAction = action;
        }
        else if (action->status & BGSSceneAction::kRunning)
        {
            action->SetInputActionScene();
        }
    } while (++current != end);

    // Q14: The integer test preserves the null check on the selected action.
    if (activeAction > 0)
        reinterpret_cast<BGSSceneAction*>(activeAction)->SetInputActionScene();
    else if (pendingAction)
        pendingAction->SetInputActionScene();
}
}   // namespace f4m_14058f910

// @f4 0x14058fa00
// BGSScene::RestartAllCurrentPhaseActions   bgsscene.cpp:1523
namespace f4m_14058fa10 {
class BGSScene;
class BGSScenePhase;
class TESFile;
class TESQuest;

// src: reasoned scene action layout and virtual dispatch names
class BGSSceneAction
{
public:
    enum ActionType
    {
        kDialogue = 0,
        kPlayerDialogue = 3,
        kNPCResponseDialogue = 5
    };

    enum StateFlag
    {
        kRunning = 1,
        kComplete = 2
    };

    virtual ~BGSSceneAction();
    virtual void Unidentified1();
    virtual void Unidentified2();
    virtual void Unidentified3();
    virtual void Unidentified4();
    virtual void Unidentified5();
    virtual void Unidentified6();
    virtual void Unidentified7();
    virtual ActionType GetType() const;
    virtual void Unidentified9();
    virtual void Unidentified10();
    virtual void Unidentified11();
    virtual void Unidentified12();
    virtual void Unidentified13();
    virtual void Unidentified14();
    virtual void Unidentified15();
    virtual void Unidentified16();
    virtual void Unidentified17();
    virtual void StartAction(BGSScene* scene);

    uint32_t actorID;
    uint32_t startPhase;
    uint32_t endPhase;
    uint8_t stateFlags;
};

// src: PC_PDB_2019 scene base layout
class IKeywordFormBase
{
protected:
    virtual ~IKeywordFormBase();
};

// src: reasoned typed iteration over the shared array bases
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class Iterator
    {
    public:
        explicit Iterator(T* position = nullptr) : position(position) {}

        T& operator*() const { return *position; }
        Iterator& operator++()
        {
            ++position;
            return *this;
        }
        bool operator!=(const T* other) const { return position != other; }

    private:
        T* position;
    };

    Iterator begin()
    {
        Iterator first;
        if (this->size != 0)
            first = Iterator(static_cast<T*>(this->data));
        return first;
    }

    const T* end()
    {
        return this->size ? static_cast<T*>(this->data) + this->size : nullptr;
    }
};

// src: PC_PDB_2019 scene member layout
class BGSScene : public TESForm, public IKeywordFormBase
{
public:
    void RestartAllCurrentPhaseActions();

private:
    uint32_t m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<uint32_t> ActorsA;
    BSTArray<uint32_t> ActorFlagsA;
    BSTArray<uint32_t> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
};

// src: PC_PDB_2019 0x14058fa10
void BGSScene::RestartAllCurrentPhaseActions()
{
    // Q14: Compare the iterator to the end pointer.
    auto current = ActionsA.begin();
    const auto last = ActionsA.end();
    for (; current != last; ++current)
    {
        BGSSceneAction* action = *current;
        if (!action)
            continue;
        const uint8_t stateFlags = action->stateFlags;
        if (!(stateFlags & BGSSceneAction::kRunning))
            continue;
        if (stateFlags & BGSSceneAction::kComplete)
            continue;
        if (action->GetType() == BGSSceneAction::kDialogue)
            continue;
        if (action->GetType() == BGSSceneAction::kPlayerDialogue)
            continue;
        if (action->GetType() == BGSSceneAction::kNPCResponseDialogue)
            continue;
        action->StartAction(this);
    }
}
}   // namespace f4m_14058fa10

// @f4 0x14058fab0
// BGSScene::UpdateCurrentPhaseActions   bgsscene.cpp:1428
namespace f4m_14058fac0 {
struct Node_14058fac0;

struct Visitor_14058fac0
{
    Node_14058fac0* owner;      // 0x00
    uint32_t value;             // 0x08
    bool valid;                 // 0x0c
};

int BGSScene_UpdateCurrentPhaseActionsFunctor_op_call(Visitor_14058fac0* visitor, void* item);

struct ItemList_14058fac0
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

struct Node_14058fac0
{
    char pad00[0x28];
    uint32_t flags;             // 0x28
    char pad2c[0x64];
    ItemList_14058fac0 items;   // 0x90
    char pada8[0x24];
    uint32_t value;             // 0xcc

    void BGSScene_UpdateCurrentPhaseActions();
};

void Node_14058fac0::BGSScene_UpdateCurrentPhaseActions()
{
    Visitor_14058fac0 visitor;
    visitor.owner = this;
    visitor.value = value;
    visitor.valid = true;
    void** it = items.begin();
    void** last = items.end();
    for (; it != last; ++it)
    {
        if (BGSScene_UpdateCurrentPhaseActionsFunctor_op_call(&visitor, *it) != 1)
            break;
    }
    if (visitor.valid)
        flags |= 2;
    else
        flags &= 0xfffffffd;
    flags &= 0xfffffbff;
}
}   // namespace f4m_14058fac0

// @f4 0x14058fc90
// BGSScene::AddorRemoveSceneOnActors   bgsscene.cpp:1478
namespace f4m_14058fca0 {
class BGSScene;
class BGSScenePhase;
class BGSSceneAction;
class TESQuest;

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data);
    }

    T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data) + size;
    }

    template <class Visitor> void ForEach(Visitor& visitor)
    {
        for (T* first = begin(), *last = end(); first != last; ++first) {
            if (visitor(*first) != BSContainer::kContinue)
                break;
        }
    }
};

class TESObjectREFR {
public:
    BGSScene* GetCurrentScene() { return vtable->getCurrentScene(this); }
    void SetCurrentScene(BGSScene* scene) { vtable->setCurrentScene(this, scene); }

private:
    struct VTable {
        void* precedingMethods[0x2e0 / sizeof(void*)];
        BGSScene* (*getCurrentScene)(TESObjectREFR*);
        void (*setCurrentScene)(TESObjectREFR*, BGSScene*);
    };
    const VTable* vtable;
};

struct ParentedRecord_14058cb40;
char* ParentedRecord_GetRootBlock_14058cb40(ParentedRecord_14058cb40* scene);
extern "C" bool BGSScene_QPlayerDialogueScene(BGSScene* scene);
extern "C" TESObjectREFR* pPlayer;

class BGSScene {
public:
    struct AddorRemoveSceneOnActorsFunctor {
        BGSScene* scene;
        bool add;
        BSContainer::ForEachResult operator()(unsigned int actorId);
    };

protected:
    void AddorRemoveSceneOnActors(bool add);

private:
    BSTArray<unsigned int>& GetActors()
    {
        if (pTemplateScene)
            return *reinterpret_cast<BSTArray<unsigned int>*>(
                ParentedRecord_GetRootBlock_14058cb40(reinterpret_cast<ParentedRecord_14058cb40*>(pTemplateScene)));
        return ActorsA;
    }

    bool UsesPlayerDialogue() const
    {
        if (pTemplateScene)
            return BGSScene_QPlayerDialogueScene(pTemplateScene);
        return (uiFlags & (1u << 5)) != 0;
    }

    char formAndKeywordData[0x28];
    uint32_t m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned int> ActorsA;
    BSTArray<unsigned int> ActorFlagsA;
    BSTArray<unsigned int> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    uint32_t uiFlags;
};

// src: PC_PDB_2019 0x14058fca0
void BGSScene::AddorRemoveSceneOnActors(bool add)
{
    AddorRemoveSceneOnActorsFunctor visitor = {this, add};
    GetActors().ForEach(visitor);

    if (UsesPlayerDialogue() || pPlayer->GetCurrentScene() == this) {
        if (add) {
            if ((m_uFlags & 1) && pPlayer->GetCurrentScene() != this)
                pPlayer->SetCurrentScene(this);
        } else if (pPlayer->GetCurrentScene() == this) {
            pPlayer->SetCurrentScene(0);
        }
    }
}
}   // namespace f4m_14058fca0

// @f4 0x14058fda0
// BGSScene::ResetSpeechChallengeInfosFunctor::operator()   bgsscene.cpp:1532
namespace f4m_14058fdb0 {
extern void BGSSceneActionPlayerDialogue_ResetSpeechChallengeInfo(void *object);
// src: reasoned — processes objects selecting virtual operation three.
uint32_t ProcessOperationThreeObject(void *context, void *object) {
  (void)context;
  typedef uint32_t (*GetOperation)(void *);
  GetOperation *methods = *static_cast<GetOperation **>(object);
  if (methods[8](object) == 3)
    BGSSceneActionPlayerDialogue_ResetSpeechChallengeInfo(object);
  return 1;
}
}   // namespace f4m_14058fdb0

// @f4 0x14058ff90
// BGSScene::RestartAllCurrentPhaseActionsFunctor::operator()   bgsscene.cpp:1834
namespace f4m_14058ffa0 {
class DispatchInterface14058ffa0_27 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface14058ffa0_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface14058ffa0_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface14058ffa0_53 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

struct ObservedLayout2 {
    uint64_t field0;
    uint8_t unknown8[12];
    uint8_t field14;
};

uint32_t BGSScene_RestartAllCurrentPhaseActionsFunctor_op_call(uint64_t arg1, const ObservedLayout2* typed2)
{
    if (!(reinterpret_cast<uintptr_t>(typed2) == 0)) {
        const uint8_t value211 = typed2->field14;
        if (!((static_cast<uint8_t>(static_cast<uint32_t>(value211)) & 1) == 0)) {
            if (!((static_cast<uint8_t>(static_cast<uint32_t>(value211)) & 2) != 0)) {
                const uint64_t value331 = typed2->field0;
                const uint64_t callResult391 = reinterpret_cast<DispatchInterface14058ffa0_27*>(reinterpret_cast<uintptr_t>(typed2))->Invoke();
                if (!(static_cast<uint32_t>(callResult391) == 0)) {
                    const uint64_t value461 = typed2->field0;
                    const uint64_t callResult521 = reinterpret_cast<DispatchInterface14058ffa0_34*>(reinterpret_cast<uintptr_t>(typed2))->Invoke();
                    if (!(static_cast<uint32_t>(callResult521) == 3)) {
                        const uint64_t value601 = typed2->field0;
                        const uint64_t callResult661 = reinterpret_cast<DispatchInterface14058ffa0_42*>(reinterpret_cast<uintptr_t>(typed2))->Invoke();
                        if (!(static_cast<uint32_t>(callResult661) == 5)) {
                            const uint64_t value741 = typed2->field0;
                            const uint64_t value771 = *reinterpret_cast<const uint64_t*>(arg1);
                            reinterpret_cast<DispatchInterface14058ffa0_53*>(reinterpret_cast<uintptr_t>(typed2))->Invoke(value771);
                        }
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_14058ffa0

// @f4 0x140590000
// BGSScene::ResetAllSceneActionsFunctor::operator()   bgsscene.cpp:1844
namespace f4m_140590010 {
extern "C" {
    typedef void (*VFn_140590010)(void* self, uint32_t param_edx);
}

int32_t BGSScene_ResetAllSceneActionsFunctor_op_call(void* param_rcx, void* param_rdx)
{
    if (param_rdx != nullptr)
    {
        void** vtable = reinterpret_cast<void**>(param_rdx);
        vtable = reinterpret_cast<void**>(*vtable);
        VFn_140590010 func = reinterpret_cast<VFn_140590010>(vtable[(0x68) / 8]);
        func(param_rdx, 0);
    }

    return 1;
}
}   // namespace f4m_140590010

// @f4 0x140590030
// BGSScene::CompleteAllActionsFunctor::operator()   bgsscene.cpp:1853
namespace f4m_140590040 {
// The table an item is validated against.  src: reasoned name
struct TableOwner {
    char pad00[0x08];
    uint32_t count;  // +0x08
};

// A list item with a virtual validity test.  src: reasoned name
struct Item {
    void** vtable;    // +0x00
    char pad08[0x06];
    uint16_t index;   // +0x0e
    char pad10[0x04];
    uint8_t flags;    // +0x14
};

typedef bool (*ItemTest)(Item* item);

// Validates the item and clears its pending flag.  src: reasoned name
int BGSScene_CompleteAllActionsFunctor_op_call(TableOwner* self, Item* item)
{
    if (item != NULL && item->index < self->count) {
        bool valid = ((ItemTest)item->vtable[6])(item);
        if (!valid)
            item->flags |= 2;
        item->flags &= (uint8_t)~1;
    }
    return 1;
}
}   // namespace f4m_140590040

// @f4 0x1405908d0
// BGSScene::SetInputActionsFunctor::operator()   bgsscene.cpp:1807
namespace f4m_1405908e0 {
struct Owner
{
    uint8_t unk00[0xcc];
    uint32_t unkCC;
};

struct Node
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual int GetType();
    virtual void v09();
    virtual void v0A();
    virtual void v0B();
    virtual void v0C();
    virtual void v0D();
    virtual void v0E();
    virtual void v0F();
    virtual void OnReject();

    uint8_t pad08[8];
    uint32_t unk10;
    uint8_t unk14;
    uint8_t pad15[0x83];
    void* unk98;
};

struct Visitor
{
    Owner* owner;
    Node* first;
    Node* second;

    int BGSScene_SetInputActionsFunctor_op_call(Node* node);
};

extern bool BGSSceneAction_GetInPhaseRange(Node* node, uint32_t value);

int Visitor::BGSScene_SetInputActionsFunctor_op_call(Node* node)
{
    uint8_t keepGoing = 1;
    if (node->GetType() == 3)
    {
        if ((keepGoing & node->unk14) && !(node->unk14 & 2) &&
            (!(keepGoing & static_cast<uint8_t>(node->unk10 >> 25)) || !node->unk98))
        {
            first = node;
            keepGoing = 0;
        }
        else if (BGSSceneAction_GetInPhaseRange(node, owner->unkCC + 1) && !(node->unk14 & 1))
        {
            second = node;
        }
    }
    else if (node->unk14 & 1)
    {
        node->OnReject();
    }
    return keepGoing != 0;
}
}   // namespace f4m_1405908e0

// @f4 0x140590dc0
// BGSScene::RestartActionFunctor::operator()   bgsscene.cpp:2689
namespace f4m_140590dd0 {
extern "C" bool BGSSceneAction_GetInPhaseRange(void* self, uint32_t id);

struct Cls_140590dd0 {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct Cls_140590dd0_b {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[4];
    uint8_t flags14;
};

extern "C" int BGSScene_RestartActionFunctor_op_call(Cls_140590dd0* self, Cls_140590dd0_b* other)
{
    if (other != nullptr) {
        if ((other->flags14 & 1) != 0 || BGSSceneAction_GetInPhaseRange(other, self->unk0c)) {
            if (self->unk08 == other->unk08) {
                void* vtbl = other->vtable;
                void* arg = self->unk00;
                typedef void (*Fn)(void*, void*);
                Fn fn = *reinterpret_cast<Fn*>(reinterpret_cast<uint8_t*>(vtbl) + 0x90);
                fn(other, arg);
                other->flags14 &= 0xFD;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140590dd0

// @f4 0x140590e20
// BGSScene::AllowFaceTargetFunctor::operator()   bgsscene.cpp:2814
namespace f4m_140590e30 {
class BGSScene;

namespace BSContainer {
    // src: RTTI-style name from the target's decorated symbol
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// src: decorated symbol of TESQuest::GetAliasedRef
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}

    // Looks the handle up and returns the reference it names (null if none); the caller releases it.
    template <class Ptr>
    Ptr Get() const
    {
        Ptr out;
        ResolveHandle_14000ac90(&handle, out);
        return out;
    }

    uint32_t handle;
};

// src: decorated symbol of TESQuest::GetAliasedRef
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class TESObjectREFR
{
public:
    void* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;
};

struct SmartPtr_14000ac90
{
    TESObjectREFR* ptr;

    SmartPtr_14000ac90() : ptr(0) {}
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);

class TESQuest {
public:
    // src: decorated symbol 0x1405dcf60
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAliasedRef(uint32_t aliasID) const;
};

class BGSSceneAction {
public:
    virtual ~BGSSceneAction();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual bool Unk07(BGSScene* scene);

    uint32_t aliasID;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t flags;
};

class BGSScene {
public:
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    TESQuest* parentQuest;

    // Asks each action whether it lets the given reference face its target.
    class AllowFaceTargetFunctor {
    public:
        BSContainer::ForEachResult operator()(BGSSceneAction* action);

        BGSScene* scene;
        TESObjectREFR* target;
        bool result;
    };
};

// src: decorated symbol 0x140590e30
BSContainer::ForEachResult BGSScene::AllowFaceTargetFunctor::operator()(BGSSceneAction* action)
{
    if (action && (action->flags & 1)) {
        TESQuest* quest = scene->parentQuest;
        TESObjectREFR* refr = quest->GetAliasedRef(action->aliasID).Get<SmartPtr_14000ac90>().ptr;
        if (refr == target) {
            result = action->Unk07(scene);
        }
        if (refr) {
            refr->handleRefObject.DecRefHandle();
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140590e30

// @f4 0x140590ee0
// BGSScene::IsScenePackageActionActiveFunctor::operator()   bgsscene.cpp:1632
namespace f4m_140590ef0 {
class DispatchInterface140590ef0_28 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t) = 0;
};

bool BGSScene_IsScenePackageActionActiveFunctor_op_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint8_t value171 = *reinterpret_cast<const uint8_t*>(arg2 + 0x14);
        if (!((value171 & 1) == 0)) {
            const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg2);
            const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
            const uint64_t value301 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1);
            const uint64_t callResult401 = reinterpret_cast<DispatchInterface140590ef0_28*>(arg2)->Invoke(value341, value301, value261);
            *reinterpret_cast<uint8_t*>(arg1 + 0x10) = static_cast<uint8_t>(callResult401);
        }
    }
    const uint8_t value481 = *reinterpret_cast<const uint8_t*>(arg1 + 0x10);
    return value481 == static_cast<uint8_t>(0);
}
}   // namespace f4m_140590ef0

// @f4 0x140590fe0
// BGSScene::DisplaySpeechChallengeFunctor::operator()   bgsscene.cpp:2706
namespace f4m_140590ff0 {
class BGSScene;

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

// src: PC_PDB_2019 (class name)
class BGSScenePhase {
public:
    bool CheckStartConditions(BGSScene* apScene) const;
};

// src: PC_PDB_2019 (class and member names, layout)
class BGSSceneAction {
public:
    enum Type { kDialogue = 0, kPackage = 1, kTimer = 2, kPlayerDialogue = 3 };
    enum { kFlagBit25 = 25 };

    virtual ~BGSSceneAction();
    virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07();
    virtual Type GetActionType() const;  // 40

    bool GetInPhaseRange(unsigned int auiPhase);
    bool QFlag25() const { return ((iFlags >> kFlagBit25) & 1) != 0; }

    unsigned int iActorID;         // 08
    unsigned short iStartPhase;    // 0C
    unsigned short iEndPhase;      // 0E
    unsigned int iFlags;           // 10
    bool bActive : 1;              // 14
    bool bActionComplete : 1;      // 14
    unsigned int iUniqueID : 30;   // 18
};

// src: PC_PDB_2019 (class name).  Reasoned layout: only the member this functor tests.
class BGSSceneActionPlayerDialogue : public BGSSceneAction {
public:
    void DisplaySpeechChallenge(BGSScene* apScene);

    char pad020[0x98 - 0x20];
    void* pResponseTopic;          // 98
};

template <class T>
class BSTArray {
public:
    unsigned int size() const { return uiSize; }
    T& operator[](unsigned int auiIndex) const { return pData[auiIndex]; }

    T* pData;                 // 00
    unsigned int uiCapacity;  // 08
    unsigned int uiPad0C;     // 0C
    unsigned int uiSize;      // 10
};

// src: PC_PDB_2019 (class name).  Reasoned layout: only the members this functor reads.
class BGSScene {
public:
    enum { kFlagBit10 = 10 };

    bool QFlag10() const { return ((uiFlags >> kFlagBit10) & 1) != 0; }

    char pad000[0x30];
    BSTArray<BGSScenePhase*> PhasesA;  // 30
    char pad048[0xb8 - 0x48];
    unsigned int uiFlags;              // B8

    // src: PC_PDB_2019 (struct name and layout)
    struct DisplaySpeechChallengeFunctor {
        BSContainer::ForEachResult operator()(BGSSceneAction* apAction);

        BGSScene* pScene;      // 00
        bool bFoundtext;       // 08
        unsigned int uiPhase;  // 0C
    };
};

// src: PC_PDB_2019 0x140590ff0
BSContainer::ForEachResult BGSScene::DisplaySpeechChallengeFunctor::operator()(BGSSceneAction* apAction)
{
    if (apAction && apAction->GetActionType() == BGSSceneAction::kPlayerDialogue) {
        bool bSearching = true;
        while (bSearching) {
            if (uiPhase >= pScene->PhasesA.size())
                break;
            BGSScenePhase* pPhase = pScene->PhasesA[uiPhase];
            if (pPhase) {
                if (pPhase->CheckStartConditions(pScene))
                    bSearching = false;
                else
                    ++uiPhase;
            }
        }

        BGSSceneActionPlayerDialogue* pDialogue = static_cast<BGSSceneActionPlayerDialogue*>(apAction);
        if ((apAction->bActive && !apAction->bActionComplete && !(apAction->QFlag25() && pDialogue->pResponseTopic)) ||
            (pScene->QFlag10() && apAction->GetInPhaseRange(uiPhase) && !apAction->bActive && !apAction->bActionComplete)) {
            pDialogue->DisplaySpeechChallenge(pScene);
            bFoundtext = true;
        }
    }
    return bFoundtext ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_140590ff0

// @f4 0x1405910b0
// BGSScene::StartSceneActionsOnEarlyExit::operator()   bgsscene.cpp:2749
namespace f4m_1405910c0 {
class DispatchInterface1405910c0_1b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1405910c0_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint32_t BGSScene_StartSceneActionsOnEarlyExit_op_call(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1405910c0_1b*>(arg2)->Invoke();
    if (static_cast<uint32_t>(callResult1) != 4) {
        return 1;
    }
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg2 + 0x14);
    if ((static_cast<uint8_t>(static_cast<uint32_t>(value3)) & 1) != 0) {
        return 1;
    }
    if ((static_cast<uint8_t>(static_cast<uint32_t>(value3)) & 2) != 0) {
        return 1;
    }
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if ((static_cast<uint8_t>((value4 >> 12)) & 1) == 0) {
        return 1;
    }
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1);
    reinterpret_cast<DispatchInterface1405910c0_42*>(arg2)->Invoke(value6);
    return 1;
}
}   // namespace f4m_1405910c0

// @f4 0x140591110
// BGSScene::SetSoundForRadioActionFunctor::operator()   bgsscene.cpp:2764
namespace f4m_140591120 {
struct Result_140591120
{
    uint32_t value;
};

struct Source_140591120
{
    char pad00[0xa8];
    void* source;           // 0xa8
};

class Item_140591120
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual int GetKind();      // 0x40

    uint32_t id;                // 0x08
    char pad0c[8];
    uint8_t flags;              // 0x14
    char pad15[0x40 - 0x15];
    uint64_t position;          // 0x40
    char pad48[4];
    uint32_t extra;             // 0x4c
};

struct Closure_140591120
{
    void* key;                  // 0x00
    Source_140591120* owner;    // 0x08
    uint64_t position;          // 0x10
    uint32_t extra;             // 0x18

    int BGSScene_SetSoundForRadioActionFunctor_op_call(Item_140591120* item);
};

Result_140591120* TESObjectREFR_GetHandle(void* key, Result_140591120* tmp);
Result_140591120* TESQuest_GetAliasedRef(void* source, Result_140591120* out, int index);

int Closure_140591120::BGSScene_SetSoundForRadioActionFunctor_op_call(Item_140591120* item)
{
    if (item && item->GetKind() == 6 && (item->flags & 1) && !(item->flags & 2))
    {
        Result_140591120 tmp1;
        Result_140591120 tmp2;
        int id = item->id;
        void* source = owner->source;
        Result_140591120* a = TESObjectREFR_GetHandle(key, &tmp1);
        Result_140591120* b = TESQuest_GetAliasedRef(source, &tmp2, id);
        if (b->value == a->value)
        {
            item->position = position;
            item->extra = extra;
        }
    }
    return 1;
}
}   // namespace f4m_140591120

// @f4 0x1405913d0
// BGSScene::GetOnlyStartSceneActionActiveInPhaseFunctor::operator()   bgsscene.cpp:2789
namespace f4m_1405913e0 {
class DispatchInterface1405913e0_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t BGSScene_GetOnlyStartSceneActionActiveInPhaseFunctor_op_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        if (!(arg2 == value1)) {
            const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
            const uint64_t callResult1 = reinterpret_cast<DispatchInterface1405913e0_21*>(arg2)->Invoke();
            if (!(static_cast<uint8_t>(callResult1) != 0)) {
                const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg2 + 0x14);
                if (!((value4 & 2) != 0)) {
                    const uint16_t value5 = *reinterpret_cast<const uint16_t*>(arg2 + 0xe);
                    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                    const uint16_t value7 = *reinterpret_cast<const uint16_t*>(value6 + 0xe);
                    if (!(value7 != static_cast<uint16_t>(static_cast<uint32_t>(value5)))) {
                        *reinterpret_cast<uint8_t*>(arg1 + 0x10) = 0;
                        return 1;
                    }
                    return 1;
                }
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1405913e0

// @f4 0x140591490
// <lambda_df2cd6fd40832f739322876668ecfa3f>::operator()   bgsbasealias.h:166
namespace f4m_1405914a0 {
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
int lambda_df2cd6fd_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1405914a0

// @f4 0x1405914c0
// <lambda_df2cd6fd40832f739322876668ecfa3f>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1405914d0 {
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
int lambda_df2cd6fd(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1405914d0

// @f4 0x140591500
// <lambda_eb651fb84632fbfa6ef8b8eb990b53ce>::operator()   aiprocess.h:1380
namespace f4m_140591510 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_eb651fb8_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140591510

// @f4 0x140591530
// <lambda_bd6029a044e56aa6d13c28b213ddf1cc>::operator()   aiprocess.h:1395
namespace f4m_140591540 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_bd6029a0_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140591540

// @f4 0x140591550
// CalculateActorScenePackageFunctor::operator()   bgsscene.cpp:1714
namespace f4m_140591560 {
struct ObjectReference;
struct ReferenceRegistry;
struct ReferenceEntry;

struct ReferenceEntryDispatch
{
    void* baseMethods[8];
    uint32_t (*GetKind)(ReferenceEntry* entry);
};

struct ReferenceEntry
{
    const ReferenceEntryDispatch* dispatch;
    uint32_t formId;
    uint32_t state;
    uint32_t generation;
    uint32_t flags;
};

struct ReferenceOwner
{
    uint8_t ownerState[0xa8];
    ReferenceRegistry* registry;
};

void TESQuest_GetAliasedRef(ReferenceRegistry* registry, uint32_t* handle, uint32_t formId);
const uint32_t* TESObjectREFR_GetHandle(ObjectReference* reference, uint32_t* handle);
void BGSSceneActionPackage_CalculateCurrentScenePackage(ReferenceEntry* entry, ReferenceOwner* owner, ObjectReference* reference);

struct ReferenceVisitor
{
    ReferenceOwner* owner;
    ObjectReference* reference;

    uint32_t CalculateActorScenePackageFunctor_op_call(ReferenceEntry* entry);
};

uint32_t ReferenceVisitor::CalculateActorScenePackageFunctor_op_call(ReferenceEntry* entry)
{
    if (entry && (entry->flags & 1))
    {
        uint32_t entryHandle;
        TESQuest_GetAliasedRef(owner->registry, &entryHandle, entry->formId);

        uint32_t referenceHandle;
        if (entryHandle == *TESObjectREFR_GetHandle(reference, &referenceHandle) &&
            entry->dispatch->GetKind(entry) == 1)
        {
            BGSSceneActionPackage_CalculateCurrentScenePackage(entry, owner, reference);
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_140591560

// @f4 0x1405917e0
// <lambda_d9ad01da6ead444646f4cb5307e31ed4>::operator()   bgsscene.cpp:746
namespace f4m_1405917f0 {
extern "C" void* BGSSceneAction_CreateAction(uint32_t id);
extern "C" void BGSScene_AddAction(void* a, void* b);

struct Cls_1405917f0 {
    uint32_t* unk00;
    void* unk08;
    uint16_t* unk10;
};

struct Sub_1405917f0 {
    void** vtbl;
    uint8_t unk08[4];
    uint16_t unk0c;
    uint16_t unk0e;
};

extern "C" int lambda_d9ad01da_op_call(Cls_1405917f0* self, Sub_1405917f0* obj)
{
    uint32_t id = *self->unk00;
    if (obj->unk0c > id) {
        return 1;
    }
    if (id > obj->unk0e) {
        return 1;
    }
    void** vtbl = *reinterpret_cast<void***>(obj);
    uint32_t v = reinterpret_cast<uint32_t(*)(void*)>(vtbl[8])(obj);
    void* res = BGSSceneAction_CreateAction(v);
    void** vtbl2 = *reinterpret_cast<void***>(res);
    reinterpret_cast<void(*)(void*, void*)>(vtbl2[5])(res, obj);
    BGSScene_AddAction(self->unk08, res);
    uint16_t* p = self->unk10;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(res) + 0xc) = *p;
    uint16_t* p2 = self->unk10;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(res) + 0xe) = *p2;
    return 1;
}
}   // namespace f4m_1405917f0

// @f4 0x140591890
// <lambda_639945cfaab7832d08bc3e043fb7f8d8>::operator()   bgsscene.cpp:782
namespace f4m_1405918a0 {
// Applies the change to the object.  src: reasoned name
extern "C" void BGSScene_RemovePhase(void* aObject, void* aValue);

// The owner.  src: reasoned name
struct Self
{
    void* m_p0;     // 0x00
    void** m_pp8;   // 0x08
};

// The object being changed.  src: reasoned name
struct Object
{
    char pad000[0xb0];
    void* m_pB0;  // 0xB0
};

// Applies the owner's value when the object belongs to the owner.
// src: reasoned name
int lambda_639945cf_op_call(Self* self, Object* obj)
{
    if (obj->m_pB0 == self->m_p0)
        BGSScene_RemovePhase(obj, *self->m_pp8);

    return 1;
}
}   // namespace f4m_1405918a0

// @f4 0x1405918d0
// `anonymous namespace'::CompareActionID   bgsscene.cpp:988
namespace f4m_1405918e0 {
struct TargetStruct
{
    uint8_t unk00[0x18];
    uint32_t unk18;
};

extern "C" bool CompareActionID_f(TargetStruct* self, uint32_t val)
{
    if (self != nullptr)
    {
        if ((self->unk18 & 0x3FFFFFFF) == val)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1405918e0

// @f4 0x140591bc0
// <lambda_ed088ae5aca15ec2523b822e7662fb54>::operator()   bgsscene.cpp:2918
namespace f4m_140591bd0 {
// The player reference skipped by the distance pass.  src: PDB 1.10.155
extern "C" void* TESObjectREFR_pPlayerRefr;

// The player reference used as the distance target.  src: PDB 1.10.155
extern "C" void* pPlayer;

struct SmartPointer
{
    void* m_pObject;
};

struct RefVtable
{
    void* m_pSlots[0x2E0 / 8];
    void* (*m_pGetCurrentScene)(void* self);  // src: PDB 1.10.155
    void* m_pBetween[0x178 / 8];
    void* (*m_pGet3D)(void* self);  // src: PDB 1.10.155
};

struct RefBlock;

struct RefBlockVtable
{
    void* m_pUnused;
    void (*m_pDeleteThis)(RefBlock* self);  // src: PDB 1.10.155
};

struct RefBlock
{
    RefBlockVtable* m_pVtable;
    volatile long m_iRefCount;
};

unsigned int* TESQuest_GetAliasedRef(void* quest, unsigned int* handle, unsigned int aliasId);
bool BSPointerHandleManagerInterface_GetSmartPointer(const unsigned int* handle, SmartPointer* out);
float TESObjectREFR_GetDistanceSqFromReference(void* self, void* other, bool checkScene, bool checkActor, bool check3D);

struct ClosestActorFunctor
{
    void* m_pScene;
    float* m_pMinDistanceSq;
};

int lambda_ed088ae5_op_call(ClosestActorFunctor* self, unsigned int aliasId)
{
    if (aliasId != 0xFFFFFFFFu)
    {
        void* quest = *(void**)((char*)self->m_pScene + 0xA8);
        unsigned int aliasedHandle;
        unsigned int* aliasedRef = TESQuest_GetAliasedRef(quest, &aliasedHandle, aliasId);
        SmartPointer spref = { nullptr };
        BSPointerHandleManagerInterface_GetSmartPointer(aliasedRef, &spref);
        void* target = spref.m_pObject;
        if (target != nullptr)
        {
            if (target != TESObjectREFR_pPlayerRefr)
            {
                if ((*(RefVtable**)target)->m_pGetCurrentScene(target) == self->m_pScene)
                {
                    if ((*(RefVtable**)target)->m_pGet3D(target) != nullptr)
                    {
                        float limit = *self->m_pMinDistanceSq;
                        float distance = TESObjectREFR_GetDistanceSqFromReference(target, pPlayer, false, false, true);
                        if (distance >= limit)
                            distance = limit;
                        *self->m_pMinDistanceSq = distance;
                    }
                }
            }
            RefBlock* ref = reinterpret_cast<RefBlock*>(reinterpret_cast<char*>(target) + 0x20);
            if ((_InterlockedDecrement(&ref->m_iRefCount) & 0x3FF) == 0)
                ref->m_pVtable->m_pDeleteThis(ref);
        }
    }
    return 1;
}
}   // namespace f4m_140591bd0

// @f4 0x140591cd0
// <lambda_ce1595245b4951254a1bca32993a2aaf>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140591ce0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_ce159524_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140591ce0

// @f4 0x140591d50
// <lambda_9987d9f72a5f2ad99b2e69ebb46f3757>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140591d60 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_9987d9f7_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140591d60

// @f4 0x140591de0
// <lambda_c2bbe7de35c11cbe90f44b78542dd294>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140591df0 {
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

bool lambda_c2bbe7de_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140591df0

// @f4 0x140591e30
// <lambda_c2bbe7de35c11cbe90f44b78542dd294>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140591e40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c2bbe7de(ManagedObject* const& object)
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
}   // namespace f4m_140591e40

// @f4 0x140591eb0
// <lambda_2e3627f5db5eb95c0f54721de19c52b9>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140591ec0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_2e3627f5_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140591ec0

// @f4 0x140591ed0
// <lambda_2e3627f5db5eb95c0f54721de19c52b9>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140591ee0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_2e3627f5(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140591ee0

// @f4 0x140591f80
// <lambda_d0e2b31b24a339b6c6dec5b029887ce8>::operator()   aiprocess.h:1441
namespace f4m_140591f90 {
class TESForm;
class FormEntryArray;

struct FormEntry140591f90 {
    TESForm* form;
};

struct FormTypeCollector140591f90 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry140591f90* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140591f90(FormTypeCollector140591f90* collector, const FormEntry140591f90& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140591f90

// @f4 0x140591fc0
// <lambda_f8af395d65f114fb611f49a2717a94a8>::operator()   aiprocess.h:1453
namespace f4m_140591fd0 {
void BSTArray_Add_2(void* apArg1);

int lambda_f8af395d_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140591fd0

// @f4 0x140592000
// <lambda_4bd41d9b611fcf332c237ea8a59e0dd6>::operator()   aiprocess.h:1441
namespace f4m_140592010 {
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
int lambda_4bd41d9b_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140592010

// @f4 0x140592050
// BSTArray<unsigned int,BSTArrayHeapAllocator>::Add<int>   bstarray.inl:629
namespace f4m_140592060 {
// src: reasoned -- the engine array's append: the allocator's capacity is handed to
// BSTArrayBase::AddUninitialized and the new index is left in eax.
class IntArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t Append(int value);
};

uint32_t IntArray::Append(int value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(int));
    if (index != UINT32_MAX) {
        int* slot = static_cast<int*>(data) + index;
        if (slot)
            *slot = value;
    }
    return index;
}
}   // namespace f4m_140592060

// @f4 0x1405920b0
// BSCRC32::CRC<BGSSceneActionDialogue *>   bscrc32.h:107
namespace f4m_1405920c0 {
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
}   // namespace f4m_1405920c0

// @f4 0x1405920d0
// BSCRC32::CRC<BGSSceneActionDialogue *>   bscrc32.h:96
namespace f4m_1405920e0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_2(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_1405920e0

// @f4 0x1405920f0
// BSCRC32::CRC<BGSScene const *>   bscrc32.h:107
namespace f4m_140592100 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_3: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_3(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140592100

// @f4 0x140592110
// BSCRC32::CRC<BGSScene const *>   bscrc32.h:96
namespace f4m_140592120 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_4(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140592120

// @f4 0x140592130
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *,f   bstscattertable.h:606
namespace f4m_140592140 {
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
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_140592140

// @f4 0x140592200
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:606
namespace f4m_140592210 {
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
bool ScatterTable64_Remove_140592210(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_140592210

// @f4 0x1405922d0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:606
namespace f4m_1405922e0 {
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
bool ScatterTable64_Remove_1405922e0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_1405922e0

// @f4 0x140592430
// Find<BGSSceneAction *,bool __cdecl(BGSSceneAction *,unsigned int),BSTArrayHeapAllocator,unsigned int>   bstarrayalg.h:197
namespace f4m_140592440 {
struct Entry;

struct EntryArray
{
    Entry** entries;
    uint64_t capacity;
    uint32_t count;
};

typedef bool (*EntryPredicate)(const Entry* entry, uint32_t key);

uint32_t Find_f(const EntryArray* array, const uint32_t& key,
                       uint32_t start, EntryPredicate predicate)
{
    const uint32_t count = array->count;
    uint32_t match = uint32_t(-1);
    for (uint32_t index = start; index < count && match == uint32_t(-1); ++index)
    {
        Entry** entries = array->entries;
        if (predicate(entries[index], key))
            match = index;
    }
    return match;
}
}   // namespace f4m_140592440

// @f4 0x1405924c0
// Find<BGSSceneAction *,ArrayEqualFunctor<BGSSceneAction *,BGSSceneAction *>,BSTArrayHeapAllocator,BGSSceneAction *>   bstarrayalg.h:197
namespace f4m_1405924d0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_2(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405924d0

// @f4 0x140592510
// Find<BGSSceneAction *,BSTArrayHeapAllocator,BGSSceneAction *>   bstarrayalg.h:220
namespace f4m_140592520 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_3(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140592520

// @f4 0x140592560
// Find<BGSScenePhase *,ArrayEqualFunctor<BGSScenePhase *,BGSScenePhase *>,BSTArrayHeapAllocator,BGSScenePhase *>   bstarrayalg.h:197
namespace f4m_140592570 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_4(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140592570

// @f4 0x1405925b0
// Find<BGSScenePhase *,BSTArrayHeapAllocator,BGSScenePhase *>   bstarrayalg.h:220
namespace f4m_1405925c0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_5(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405925c0

// @f4 0x140592600
// BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>::ForEach<<lambda_d9ad01da6ead444646f4cb5307e31ed4> >   bstarray.h:712
namespace f4m_140592610 {
// addr: 0x140592610
// src: public symbol name, PC_PDB_2019 0x140592610
// BSTArray<BGSSceneAction*>::ForEach with the lambda that copies the actions of one phase into another

enum SCENE_ACTION_TYPE_140592610
{
    SCENE_ACTION_TYPE_DIALOGUE_140592610 = 0
};

class BGSSceneAction_140592610
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void Copy(BGSSceneAction_140592610* apSource);     // 0x28
    virtual void v06();
    virtual void v07();
    virtual SCENE_ACTION_TYPE_140592610 GetActionType();      // 0x40

    uint32_t uiUniqueID;                                        // 0x08
    uint16_t usStartPhase;                                      // 0x0c
    uint16_t usEndPhase;                                        // 0x0e
};

class BGSScene_140592610;

// BGSSceneAction::CreateAction
BGSSceneAction_140592610* BGSSceneAction_CreateAction(SCENE_ACTION_TYPE_140592610 aeType);
// BGSScene::AddAction
void BGSScene_AddAction(BGSScene_140592610* apScene, BGSSceneAction_140592610* apAction);

enum ForEachResult_140592610
{
    kStop_140592610 = 0,
    kContinue_140592610 = 1
};

// captures of the lambda: the source phase, the scene and the new phase
struct DuplicatePhaseLambda_140592610
{
    uint32_t* puiPhase;
    BGSScene_140592610* pScene;
    uint16_t* pusNewPhase;

    ForEachResult_140592610 operator()(BGSSceneAction_140592610* apAction) const
    {
        if (apAction->usStartPhase <= *puiPhase && *puiPhase <= apAction->usEndPhase)
        {
            BGSSceneAction_140592610* pNew = BGSSceneAction_CreateAction(apAction->GetActionType());
            pNew->Copy(apAction);
            BGSScene_AddAction(pScene, pNew);
            pNew->usStartPhase = *pusNewPhase;
            pNew->usEndPhase = *pusNewPhase;
        }
        return kContinue_140592610;
    }
};

struct ActionArray_140592610 : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator_140592610
    {
        BGSSceneAction_140592610** p;
        BGSSceneAction_140592610*& operator*() const { return *p; }
        iterator_140592610& operator++() { ++p; return *this; }
        bool operator!=(BGSSceneAction_140592610** o) const { return p != o; }
    };
    iterator_140592610 begin() { iterator_140592610 r; r.p = 0; if (size) r.p = static_cast<BGSSceneAction_140592610**>(data); return r; }
    BGSSceneAction_140592610** end() { BGSSceneAction_140592610** r = 0; if (size) r = static_cast<BGSSceneAction_140592610**>(data) + size; return r; }

    ForEachResult_140592610 BSTArray_ForEach(DuplicatePhaseLambda_140592610& arFunctor);
};

ForEachResult_140592610 ActionArray_140592610::BSTArray_ForEach(DuplicatePhaseLambda_140592610& arFunctor)
{
    iterator_140592610 it = begin();
    BGSSceneAction_140592610** itEnd = end();
    for (; it != itEnd; ++it)
    {
        if (arFunctor(*it) == kStop_140592610)
            return kStop_140592610;
    }
    return kContinue_140592610;
}
}   // namespace f4m_140592610

// @f4 0x1405926d0
// BSTArray<unsigned int,BSTArrayHeapAllocator>::ForEach<<lambda_ed088ae5aca15ec2523b822e7662fb54> >   bstarray.h:712
namespace f4m_1405926e0 {
class Visitor
{
public:
    uint32_t lambda_ed088ae5_op_call(uint32_t value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_3(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_3(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->lambda_ed088ae5_op_call(value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1405926e0

// @f4 0x140592740
// BSTArray<unsigned int,BSTArrayHeapAllocator>::ForEach<BGSScene::AddorRemoveSceneOnActorsFunctor>   bstarray.h:688
namespace f4m_140592750 {
class Visitor
{
public:
    uint32_t BGSScene_AddorRemoveSceneOnActorsFunctor_op_call(uint32_t value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_4(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_4(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->BGSScene_AddorRemoveSceneOnActorsFunctor_op_call(value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140592750

// @f4 0x1405927b0
// BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>::ForEach<BGSScene::AllowFaceTargetFunctor>   bstarray.h:676
namespace f4m_1405927c0 {
struct Item;
struct Context;

uint32_t BGSScene_AllowFaceTargetFunctor_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_5(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BGSScene_AllowFaceTargetFunctor_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1405927c0

// @f4 0x140592820
// BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>::ForEach<CalculateActorScenePackageFunctor>   bstarray.h:676
namespace f4m_140592830 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TESFile;
class BGSScene;

enum SCENE_ACTION_TYPE
{
    SAT_DIALOGUE = 0,
    SAT_PACKAGE = 1
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}

    bool operator==(const BSUntypedPointerHandle& arOther) const { return iBits == arOther.iBits; }

    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR
{
};

class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;
};

class BGSScene
{
public:
    uint8_t unk00[0xA8];
    TESQuest* pParentQuest;
};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* apFile);
    virtual void InitItem(BGSScene* apScene);
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy(BGSSceneAction* apOther);
    virtual bool QIsLooping();
    virtual bool QFaceHeadTrackTarget(const BGSScene* apScene);
    virtual SCENE_ACTION_TYPE GetActionType();

    uint32_t iActorID;
    uint16_t iStartPhase;
    uint16_t iEndPhase;
    uint32_t iFlags;
    uint8_t bActive : 1;
    uint8_t bActionComplete : 1;
};

class BGSSceneActionPackage : public BGSSceneAction
{
public:
    void CalculateCurrentScenePackage(BGSScene* apScene, Actor* apActor);
};

// Finds the package action of the functor's actor and lets it pick the current scene package.
class CalculateActorScenePackageFunctor
{
public:
    BSContainer::ForEachResult operator()(BGSSceneAction* apAction)
    {
        if (apAction && apAction->bActive)
        {
            BSPointerHandle<TESObjectREFR> aliased = pParentScene->pParentQuest->GetAliasedRef(apAction->iActorID);
            if (aliased == pActor->GetHandle() && apAction->GetActionType() == SAT_PACKAGE)
            {
                static_cast<BGSSceneActionPackage*>(apAction)->CalculateCurrentScenePackage(pParentScene, pActor);
                return BSContainer::kStop;
            }
        }
        return BSContainer::kContinue;
    }

    BGSScene* pParentScene;
    Actor* pActor;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator
    {
        iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }

        T* pEntry;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 0x140592830
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>::ForEach<CalculateActorScenePackageFunctor>(CalculateActorScenePackageFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSSceneAction*& action : *this)
    {
        result = functor(action);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_140592830

// @f4 0x140592900
// BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>::ForEach<CalculateDialogueActionPlayerFOVFunctor>   bstarray.h:676
namespace f4m_140592910 {
struct Item;
struct Context;

uint32_t CalculateDialogueActionPlayerFOVFunctor_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_6(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = CalculateDialogueActionPlayerFOVFunctor_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140592910

// @f4 0x140592970
// BSTArray<unsigned int,BSTArrayHeapAllocator>::ForEach<BGSScene::CanActorsRunSceneFunctor>   bstarray.h:688
namespace f4m_140592980 {
class Visitor
{
public:
    uint32_t BGSScene_CanActorsRunSceneFunctor_op_call(uint32_t value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_7(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_7(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->BGSScene_CanActorsRunSceneFunctor_op_call(value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140592980

// @f4 0x1405929e0
// BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>::ForEach<BGSScene::CompleteAllActionsFunctor>   bstarray.h:676
namespace f4m_1405929f0 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

class BGSScene;

// src: PC_PDB_2019 (class name).  Reasoned layout: phase range and run status.
class BGSSceneAction {
public:
    enum {
        kStatus_Running = 1,
        kStatus_Incomplete = 2
    };

    virtual ~BGSSceneAction();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual bool IsComplete();

    uint32_t uiID;
    uint16_t usStartPhase;
    uint16_t usEndPhase;
    uint32_t uiFlags;
    uint8_t cStatus;
};

// src: PC_PDB_2019 (class and field names)
class BGSScene {
public:
    class CompleteAllActionsFunctor {
    public:
        BSContainer::ForEachResult operator()(BGSSceneAction* apAction)
        {
            if (apAction && apAction->usEndPhase < iPhase) {
                if (!apAction->IsComplete()) {
                    apAction->cStatus |= BGSSceneAction::kStatus_Incomplete;
                }
                apAction->cStatus &= ~BGSSceneAction::kStatus_Running;
            }
            return BSContainer::Continue;
        }

        BGSScene* pParentScene;
        unsigned int iPhase;
    };
};

// src: PC_PDB_2019 0x1405929f0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>::ForEach(BGSScene::CompleteAllActionsFunctor&);
}   // namespace f4m_1405929f0

// @f4 0x140592a60
// BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>::ForEach<CompleteReferenceCurrentActionFunctor>   bstarray.h:676
namespace f4m_140592a70 {
struct Item;
struct Context;

uint32_t CompleteReferenceCurrentActionFunctor_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_8(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = CompleteReferenceCurrentActionFunctor_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140592a70

// @f4 0x140592ad0
// BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>::ForEach<BGSScene::DisplaySpeechChallengeFunctor>   bstarray.h:676
namespace f4m_140592ae0 {
struct Item;
struct Context;

uint32_t BGSScene_DisplaySpeechChallengeFunctor_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_9(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BGSScene_DisplaySpeechChallengeFunctor_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140592ae0

// @f4 0x140592b40
// BSTArray<unsigned int,BSTArrayHeapAllocator>::ForEach<BGSScene::FindCenterPointFunctor>   bstarray.h:688
namespace f4m_140592b50 {
class Visitor
{
public:
    uint32_t BGSScene_FindCenterPointFunctor_op_call(uint32_t value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_10(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_10(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->BGSScene_FindCenterPointFunctor_op_call(value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140592b50

// @f4 0x140592bb0
// BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>::ForEach<BGSScene::GetOnlyStartSceneActionActiveInPhaseFunctor>   bstarray.h:676
namespace f4m_140592bc0 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 (class name).  Reasoned layout: phase range and run status.
class BGSSceneAction {
public:
    enum {
        kStatus_Running = 1,
        kStatus_Incomplete = 2
    };

    virtual ~BGSSceneAction();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual bool IsComplete();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool IsIgnoredForPhase();

    uint32_t uiID;
    uint16_t usStartPhase;
    uint16_t usEndPhase;
    uint32_t uiFlags;
    uint8_t cStatus;
};

class BGSSceneActionStartScene : public BGSSceneAction {};

// src: PC_PDB_2019 (class and field names)
class BGSScene {
public:
    class GetOnlyStartSceneActionActiveInPhaseFunctor {
    public:
        BSContainer::ForEachResult operator()(BGSSceneAction* apAction)
        {
            if (apAction && apAction != pAction && !apAction->IsIgnoredForPhase() &&
                !(apAction->cStatus & BGSSceneAction::kStatus_Incomplete) && pAction->usEndPhase == apAction->usEndPhase) {
                bOnlyAction = false;
            }
            return BSContainer::Continue;
        }

        BGSScene* pParentScene;
        BGSSceneActionStartScene* pAction;
        bool bOnlyAction;
    };
};

// src: PC_PDB_2019 0x140592bc0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>::ForEach(BGSScene::GetOnlyStartSceneActionActiveInPhaseFunctor&);
}   // namespace f4m_140592bc0

// @f4 0x140592c40
// BSTArray<unsigned int,BSTArrayHeapAllocator>::ForEach<BGSScene::IsDialogueWaitFunctor>   bstarray.h:688
namespace f4m_140592c50 {
class Visitor
{
public:
    uint32_t BGSScene_IsDialogueWaitFunctor_op_call(uint32_t value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_11(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_11(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->BGSScene_IsDialogueWaitFunctor_op_call(value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140592c50

// @f4 0x140592cb0
// BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>::ForEach<BGSScene::IsScenePackageActionActiveFunctor>   bstarray.h:676
namespace f4m_140592cc0 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

class BGSScene;
class TESPackage;
class Actor;

// src: PC_PDB_2019 (class name).  Reasoned layout and virtual functions: alias, phase range, flags and run status.
class BGSSceneAction {
public:
    enum {
        kStatus_Running = 1,
        kStatus_Incomplete = 2
    };
    enum {
        kType_StartScene = 4
    };

    virtual ~BGSSceneAction();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual bool IsComplete();
    virtual void Unk38();
    virtual int GetType();
    virtual bool IsIgnoredForPhase();
    virtual bool IsPackageActive(BGSScene* apScene, TESPackage* apPackage, Actor* apActor);
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void StartAction(BGSScene* apScene);

    bool GetInPhaseRange(unsigned int auiPhase);
    bool RunsOnEarlyExit() const { return ((uiFlags >> 12) & 1) != 0; }

    unsigned int uiAliasID;
    uint16_t usStartPhase;
    uint16_t usEndPhase;
    unsigned int uiFlags;
    uint8_t cStatus;
};

// src: PC_PDB_2019 (class and field names)
class BGSScene {
public:
    class IsScenePackageActionActiveFunctor {
    public:
        BSContainer::ForEachResult operator()(BGSSceneAction* apAction)
        {
            if (apAction && (apAction->cStatus & BGSSceneAction::kStatus_Running)) {
                bActive = apAction->IsPackageActive(pParentScene, pPackage, pActor);
            }
            return bActive ? BSContainer::Stop : BSContainer::Continue;
        }

        BGSScene* pParentScene;
        TESPackage* pPackage;
        bool bActive;
        Actor* pActor;
    };
};

// src: PC_PDB_2019 0x140592cc0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>::ForEach(BGSScene::IsScenePackageActionActiveFunctor&);
}   // namespace f4m_140592cc0

// @f4 0x140592d50
// BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>::ForEach<BGSScene::ResetAllSceneActionsFunctor>   bstarray.h:676
namespace f4m_140592d60 {
class Entry
{
public:
    virtual void unknown000();
    virtual void unknown008();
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
    virtual void unknown068(void* context);
};

class EntryArray
{
public:
    uint32_t BSTArray_ForEach_12();

    Entry** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t EntryArray::BSTArray_ForEach_12()
{
    Entry** current = count == 0 ? 0 : entries;
    Entry** end = count == 0 ? 0 : entries + count;
    for (; current != end; ++current)
    {
        Entry* entry = *current;
        if (entry != 0)
            entry->unknown068(0);
    }
    return 1;
}
}   // namespace f4m_140592d60

// @f4 0x140592da0
// BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>::ForEach<BGSScene::ResetSpeechChallengeInfosFunctor>   bstarray.h:676
namespace f4m_140592db0 {
class BGSSceneAction;
class BGSSceneActionPlayerDialogue;
class BGSScene;

extern "C" int BSTArray_ForEach_13(BGSScene* object, BGSScene* functor);

class BGSSceneActionBase
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual uint32_t unknown040();
};

class BGSSceneActionArray
{
public:
    BGSSceneAction** data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

class BGSScene
{
public:
    BGSSceneActionArray actions;
    uint8_t unknown018[0x58];
};

class BGSSceneActionPlayerDialogue : public BGSSceneActionBase
{
public:
    void ResetSpeechChallengeInfo();
};

int BSTArray_ForEach_13(BGSScene* object, BGSScene* functor)
{
    BGSSceneAction** current = object->actions.count == 0 ? 0 : object->actions.data;
    BGSSceneAction** end = object->actions.count == 0 ? 0 : object->actions.data + object->actions.count;
    for (; current != end; ++current)
    {
        BGSSceneActionBase* action = (BGSSceneActionBase*)*current;
        if (action->unknown040() == 3)
            ((BGSSceneActionPlayerDialogue*)action)->ResetSpeechChallengeInfo();
    }
    return 1;
}
}   // namespace f4m_140592db0

// @f4 0x140592e10
// BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>::ForEach<BGSScene::RestartActionFunctor>   bstarray.h:676
namespace f4m_140592e20 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

class BGSScene;
class TESPackage;
class Actor;

// src: PC_PDB_2019 (class name).  Reasoned layout and virtual functions: alias, phase range, flags and run status.
class BGSSceneAction {
public:
    enum {
        kStatus_Running = 1,
        kStatus_Incomplete = 2
    };
    enum {
        kType_StartScene = 4
    };

    virtual ~BGSSceneAction();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual bool IsComplete();
    virtual void Unk38();
    virtual int GetType();
    virtual bool IsIgnoredForPhase();
    virtual bool IsPackageActive(BGSScene* apScene, TESPackage* apPackage, Actor* apActor);
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void StartAction(BGSScene* apScene);

    bool GetInPhaseRange(unsigned int auiPhase);
    bool RunsOnEarlyExit() const { return ((uiFlags >> 12) & 1) != 0; }

    unsigned int uiAliasID;
    uint16_t usStartPhase;
    uint16_t usEndPhase;
    unsigned int uiFlags;
    uint8_t cStatus;
};

// src: PC_PDB_2019 (class and field names)
class BGSScene {
public:
    class RestartActionFunctor {
    public:
        BSContainer::ForEachResult operator()(BGSSceneAction* apAction)
        {
            if (apAction && ((apAction->cStatus & BGSSceneAction::kStatus_Running) || apAction->GetInPhaseRange(iCurrentPhase)) &&
                iAliasID == apAction->uiAliasID) {
                apAction->StartAction(pParentScene);
                apAction->cStatus &= ~BGSSceneAction::kStatus_Incomplete;
            }
            return BSContainer::Continue;
        }

        BGSScene* pParentScene;
        unsigned int iAliasID;
        int iCurrentPhase;
    };
};

// src: PC_PDB_2019 0x140592e20
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>::ForEach(BGSScene::RestartActionFunctor&);
}   // namespace f4m_140592e20

// @f4 0x140592ea0
// BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>::ForEach<BGSScene::RestartAllCurrentPhaseActionsFunctor>   bstarray.h:676
namespace f4m_140592eb0 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

class BGSScene;
class TESPackage;
class Actor;

// src: PC_PDB_2019 (class name).  Reasoned layout and virtual functions: alias, phase range, flags and run status.
class BGSSceneAction {
public:
    enum {
        kStatus_Running = 1,
        kStatus_Incomplete = 2
    };
    enum {
        kType_StartScene = 4
    };

    virtual ~BGSSceneAction();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual bool IsComplete();
    virtual void Unk38();
    virtual int GetType();
    virtual bool IsIgnoredForPhase();
    virtual bool IsPackageActive(BGSScene* apScene, TESPackage* apPackage, Actor* apActor);
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void StartAction(BGSScene* apScene);

    bool GetInPhaseRange(unsigned int auiPhase);
    bool RunsOnEarlyExit() const { return ((uiFlags >> 12) & 1) != 0; }

    unsigned int uiAliasID;
    uint16_t usStartPhase;
    uint16_t usEndPhase;
    unsigned int uiFlags;
    uint8_t cStatus;
};

// src: PC_PDB_2019 (class and field names)
class BGSScene {
public:
    class RestartAllCurrentPhaseActionsFunctor {
    public:
        BSContainer::ForEachResult operator()(BGSSceneAction* apAction)
        {
            if (apAction) {
                const uint8_t cStatus = apAction->cStatus;
                if ((cStatus & BGSSceneAction::kStatus_Running) && !(cStatus & BGSSceneAction::kStatus_Incomplete) &&
                    apAction->GetType() != 0 && apAction->GetType() != 3 && apAction->GetType() != 5) {
                    apAction->StartAction(pParentScene);
                }
            }
            return BSContainer::Continue;
        }

        BGSScene* pParentScene;
    };
};

// src: PC_PDB_2019 0x140592eb0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>::ForEach(BGSScene::RestartAllCurrentPhaseActionsFunctor&);
}   // namespace f4m_140592eb0

// @f4 0x140592f50
// BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>::ForEach<BGSScene::SetCurrentActionCompleteFunctor>   bstarray.h:676
namespace f4m_140592f60 {
struct Item;
struct Context;

uint32_t BGSScene_SetCurrentActionCompleteFunctor_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_14(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BGSScene_SetCurrentActionCompleteFunctor_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140592f60

// @f4 0x140592fc0
// BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>::ForEach<BGSScene::SetInputActionsFunctor>   bstarray.h:676
namespace f4m_140592fd0 {
struct Item;
struct Context;

uint32_t BGSScene_SetInputActionsFunctor_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_15(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BGSScene_SetInputActionsFunctor_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140592fd0

// @f4 0x140593030
// BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>::ForEach<BGSScene::SetSoundForRadioActionFunctor>   bstarray.h:676
namespace f4m_140593040 {
struct Item;
struct Context;

uint32_t BGSScene_SetSoundForRadioActionFunctor_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_16(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BGSScene_SetSoundForRadioActionFunctor_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140593040

// @f4 0x1405930a0
// BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>::ForEach<BGSScene::StartSceneActionsOnEarlyExit>   bstarray.h:676
namespace f4m_1405930b0 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

class BGSScene;
class TESPackage;
class Actor;

// src: PC_PDB_2019 (class name).  Reasoned layout and virtual functions: alias, phase range, flags and run status.
class BGSSceneAction {
public:
    enum {
        kStatus_Running = 1,
        kStatus_Incomplete = 2
    };
    enum {
        kType_StartScene = 4
    };

    virtual ~BGSSceneAction();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual bool IsComplete();
    virtual void Unk38();
    virtual int GetType();
    virtual bool IsIgnoredForPhase();
    virtual bool IsPackageActive(BGSScene* apScene, TESPackage* apPackage, Actor* apActor);
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void StartAction(BGSScene* apScene);

    bool GetInPhaseRange(unsigned int auiPhase);
    bool RunsOnEarlyExit() const { return ((uiFlags >> 12) & 1) != 0; }

    unsigned int uiAliasID;
    uint16_t usStartPhase;
    uint16_t usEndPhase;
    unsigned int uiFlags;
    uint8_t cStatus;
};

// src: PC_PDB_2019 (class and field names)
class BGSScene {
public:
    class StartSceneActionsOnEarlyExit {
    public:
        BSContainer::ForEachResult operator()(BGSSceneAction* apAction)
        {
            if (apAction && apAction->GetType() == BGSSceneAction::kType_StartScene) {
                const uint8_t cStatus = apAction->cStatus;
                if (!(cStatus & BGSSceneAction::kStatus_Running) && !(cStatus & BGSSceneAction::kStatus_Incomplete) &&
                    apAction->RunsOnEarlyExit()) {
                    apAction->StartAction(pParentScene);
                }
            }
            return BSContainer::Continue;
        }

        BGSScene* pParentScene;
    };
};

// src: PC_PDB_2019 0x1405930b0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>::ForEach(BGSScene::StartSceneActionsOnEarlyExit&);
}   // namespace f4m_1405930b0

// @f4 0x140593140
// BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>::ForEach<BGSScene::StopAllActionsFunctor>   bstarray.h:676
namespace f4m_140593150 {
struct Item;
struct Context;

uint32_t BGSScene_StopAllActionsFunctor_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_17(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BGSScene_StopAllActionsFunctor_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140593150

// @f4 0x1405931b0
// BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>::ForEach<BGSScene::UpdateCurrentPhaseActionsFunctor>   bstarray.h:676
namespace f4m_1405931c0 {
int BGSScene_UpdateCurrentPhaseActionsFunctor_op_call(void* visitor, void* item);

struct ItemList_1405931c0
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

// Visits every item; stops at the first result other than 1 and returns it.
int BSTArray_ForEach_18(ItemList_1405931c0* list, void* visitor)
{
    void** it = list->begin();
    void** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = BGSScene_UpdateCurrentPhaseActionsFunctor_op_call(visitor, *it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1405931c0

// @f4 0x140593220
// TESDataHandler::ForEachFormOfType<<lambda_639945cfaab7832d08bc3e043fb7f8d8> >   tesdatahandler.h:413
namespace f4m_140593230 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class BGSScenePhase;

class BGSScene
{
public:
    void RemovePhase(BGSScenePhase* phase);

    uint8_t unknown000[0xb0];
    BGSScenePhase* unknown0b0;
};

struct FormArray
{
    BGSScene** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct RemovePhaseLambda
{
    BGSScenePhase* capturedPhase;
    BGSScenePhase** phaseArgument;
};

enum ENUM_FORM_ID
{
    kFormNone = 0
};

class TESDataHandler
{
public:
    void TESDataHandler_ForEachFormOfType(ENUM_FORM_ID aeType, const RemovePhaseLambda& arFunc);

    uint8_t unknown000[0x68];
    FormArray pFormArrayA[159];
};

void TESDataHandler::TESDataHandler_ForEachFormOfType(ENUM_FORM_ID aeType, const RemovePhaseLambda& arFunc)
{
    FormArray& forms = pFormArrayA[aeType];
    BGSScene** begin = forms.count == 0 ? 0 : forms.items;
    BGSScene** end = forms.count == 0 ? 0 : forms.items + forms.count;
    for (; begin != end; ++begin)
    {
        BGSScene* scene = *begin;
        if (scene != 0)
        {
            BGSScenePhase* captured = arFunc.capturedPhase;
            if (scene->unknown0b0 == captured)
                scene->RemovePhase(*arFunc.phaseArgument);
        }
    }
}
}   // namespace f4m_140593230

// @f4 0x1405932a0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:342
namespace f4m_1405932b0 {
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

bool BSTScatterTableKernel_GetAt(HashMapCtl* map, BucketNode** table, unsigned int want,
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
}   // namespace f4m_1405932b0

// @f4 0x140593310
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *,FOVDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:342
namespace f4m_140593320 {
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
}   // namespace f4m_140593320

// @f4 0x140593380
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:342
namespace f4m_140593390 {
struct TableEntry {
    void* key;
    uint32_t value;
    TableEntry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    TableEntry* end;
};

// Looks up a key in a chained table and copies the found value out.
bool BSTScatterTableKernel_GetAt_3(Table* table, TableEntry* entries, uint32_t hash, void** key, uint32_t* result)
{
    TableEntry* found = 0;
    if (entries) {
        TableEntry* node = &entries[(table->size - 1) & hash];
        if (node && node->next) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool hit = found != 0;
    if (hit) {
        *result = found->value;
    }
    return hit;
}
}   // namespace f4m_140593390

// @f4 0x140593430
// TESForm::InitItemTT<BGSScene,TESForm::DefaultFormIDResolver<BGSScene> >   tesform.h:1165
namespace f4m_140593440 {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
};

class BGSScene : public TESForm
{
public:
    virtual ~BGSScene();
};

TESForm* TESForm_GetFormByNumericID(unsigned int aFormID);

bool TESForm_InitItemTT(BGSScene** apSlot, unsigned int& aFormID, TESForm* apOwner)
{
    aFormID = *reinterpret_cast<unsigned int*>(apSlot);
    if (aFormID && apOwner) {
        TESForm::AddCompileIndex(aFormID, apOwner->GetFile(-1));
        TESForm* pForm = TESForm_GetFormByNumericID(aFormID);
        *apSlot = dynamic_cast<BGSScene*>(pForm);
        return *apSlot ? true : false;
    }
    return true;
}
}   // namespace f4m_140593440

// @f4 0x1405934b0
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *,flo   bstscattertable.h:962
namespace f4m_1405934c0 {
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

void BSTScatterTableBase_KillTable(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_1405934c0

// @f4 0x140593570
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:962
namespace f4m_140593580 {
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

struct HashEntry;

// Hash-map slot: key, value and chain link (null while the slot is free).
struct HashEntry
{
    uint64_t key;      // 0x00
    uint64_t value;    // 0x08
    HashEntry* next;   // 0x10
};

typedef void (*EntryDestroy)(HashEntry* entry, uint64_t* value);

// Hash map (BSTScatterTable layout).
struct HashTable
{
    uint32_t pad00;
    uint32_t capacity;     // 0x04
    uint32_t freeCount;    // 0x08
    uint32_t freeOffset;   // 0x0c
    uint8_t pad10[0x10];
    HashEntry* entries;    // 0x20

    void BSTScatterTableBase_KillTable_2(EntryDestroy destroy, bool freeStorage);
};

// Destroys every used slot through destroy, optionally frees the slots, and resets the free counters.
void HashTable::BSTScatterTableBase_KillTable_2(EntryDestroy destroy, bool freeStorage)
{
    HashEntry* entry = entries;
    if (entry)
    {
        uint32_t count = capacity;
        while (count)
        {
            --count;
            if (entry->next)
            {
                destroy(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (freeStorage)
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
    freeOffset = capacity;
}
}   // namespace f4m_140593580

// @f4 0x140593630
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:962
namespace f4m_140593640 {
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
}   // namespace f4m_140593640

// @f4 0x1405936f0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *,f   bstscattertable.h:438
namespace f4m_140593700 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140593700

// @f4 0x140593860
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:438
namespace f4m_140593870 {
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

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_2(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_3(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_3(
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
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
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
}   // namespace f4m_140593870

// @f4 0x1405939d0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:438
namespace f4m_1405939e0 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_3(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1405939e0

// @f4 0x140593b40
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *,flo   bstscattertable.h:1058
namespace f4m_140593b50 {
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
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_140593b50

// @f4 0x140593bd0
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1058
namespace f4m_140593be0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_3(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_140593be0

// @f4 0x140593c60
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1058
namespace f4m_140593c70 {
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
void BSTScatterTableBase_SetAtImpl_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_140593c70

// @f4 0x140593cf0
// BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>::BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140593d00 {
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
}   // namespace f4m_140593d00

// @f4 0x140593d10
// BSTArray<BGSScenePhase *,BSTArrayHeapAllocator>::BSTArray<BGSScenePhase *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140593d20 {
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
}   // namespace f4m_140593d20

// @f4 0x1405940a0
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::SceneResultsCallBack>::ConcreteEventCallbackFactory<`anonymous namespace'::SceneResultsCallBack>   tesobjectrefr_events.h:92
namespace f4m_1405940b0 {
extern "C" {
    extern const void* DAT_142cb7420;
    extern void* imp_strncpy_s;
    void REFREventCallbacks_IEventCallbackFactory_RegisterFactory(void* self);
}

struct SceneResultsCallBack_1405940b0 {
    const void* vtable;
    char name[0x50];
    uint64_t unk58;
};

extern "C" SceneResultsCallBack_1405940b0* REFREventCallbacks_ConcreteEventCallbackFactory_ctor(SceneResultsCallBack_1405940b0* self, const char* src)
{
    self->unk58 = 0;
    self->vtable = &DAT_142cb7420;
    typedef int (__cdecl *strncpy_s_t)(char*, size_t, const char*, size_t);
    reinterpret_cast<strncpy_s_t>(imp_strncpy_s)(self->name, 0x50, src, 0x4f);
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(self);
    return self;
}
}   // namespace f4m_1405940b0

// @f4 0x1405940f0
// ConcreteFormFactory<BGSScene,126>::ConcreteFormFactory<BGSScene,126>   tesform.h:206
namespace f4m_140594100 {
class TESForm;
class BGSScene;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSScene, 126>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(126, this);
}
}   // namespace f4m_140594100

// @f4 0x1405943d0
// BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>::~BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1405943e0 {
struct BGSSceneAction;  // BGSSceneAction
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>
struct BGSSceneActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSSceneActionPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1405943e0

// @f4 0x140594410
// BSTArray<BGSScenePhase *,BSTArrayHeapAllocator>::~BSTArray<BGSScenePhase *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140594420 {
struct BGSScenePhase;  // BGSScenePhase
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSScenePhase*, BSTArrayHeapAllocator>
struct BGSScenePhasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSScenePhasePtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140594420

// @f4 0x140594550
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *,flo   bstscattertable.h:1024
namespace f4m_140594560 {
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
void BSTScatterTableBase_dtor(Collection* object)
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
}   // namespace f4m_140594560

// @f4 0x140594610
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1024
namespace f4m_140594620 {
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
void BSTScatterTableBase_dtor_2(Collection* object)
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
}   // namespace f4m_140594620

// @f4 0x1405946d0
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1024
namespace f4m_1405946e0 {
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
void BSTScatterTableBase_dtor_3(Collection* object)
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
}   // namespace f4m_1405946e0

// @f4 0x140594840
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::SceneResultsCallBack>::~ConcreteEventCallbackFactory<`anonymous namespace'::SceneResultsCallBack>   tesobjectrefr_events.h:96
namespace f4m_140594850 {
extern void* DAT_142cb7420[];
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* apThis);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* apThis);

void REFREventCallbacks_ConcreteEventCallbackFactory_dtor(void** apThis)
{
	*apThis = DAT_142cb7420;
	REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(apThis);
	REFREventCallbacks_IEventCallbackFactory_dtor(apThis);
}
}   // namespace f4m_140594850

// @f4 0x140594870
// ConcreteFormFactory<BGSScene,126>::~ConcreteFormFactory<BGSScene,126>   tesform.h:207
namespace f4m_140594880 {
class TESForm;
class BGSScene;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSScene, 126>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(126);
    IFormFactory_dtor(this);
}
}   // namespace f4m_140594880

// @f4 0x1405949e0
// TESForm::DefaultFormIDResolver<BGSScene>::operator()   tesform.h:1147
namespace f4m_1405949f0 {
// src: RTTI
class BGSScene : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSScene.
BGSScene* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSScene*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_1405949f0

// @f4 0x140594a40
// `anonymous namespace'::SceneResultsCallBack::operator()   bgsscene.cpp:105
namespace f4m_140594a50 {
uint64_t TESForm_GetFormByNumericID(uint32_t);

void SceneResultsCallBack_op_call(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t callResult1 = TESForm_GetFormByNumericID(value1);
    if (callResult1 == 0) {
        return;
    }
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(callResult1 + 0x28);
    if ((value3 & 1) == 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(callResult1 + 0x28) = (*reinterpret_cast<const uint32_t*>(callResult1 + 0x28) | 8);
    return;
}
}   // namespace f4m_140594a50

// @f4 0x140594a70
// BSTScatterTableEntry<BGSScene *,float,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140594a80 {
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
}   // namespace f4m_140594a80

// @f4 0x140594ac0
// BSTScatterTableEntry<BGSScene const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140594ad0 {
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

void* BSTScatterTableEntry_scalar_deleting_destructor_2(OwnedObject* object, uint32_t flags)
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
}   // namespace f4m_140594ad0

// @f4 0x140594b10
// BSTScatterTableEntry<BGSScene const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140594b20 {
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

void* BSTScatterTableEntry_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140594b20

// @f4 0x140594b60
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::SceneResultsCallBack>::`scalar deleting destructor'
namespace f4m_140594b70 {
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* object);
extern const void* const DAT_142cb7420[];
void REFREventCallbacks_IEventCallbackFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteEventCallbackFactoryOfSceneResultsCallBack; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteEventCallbackFactoryOfSceneResultsCallBack(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cb7420;
    REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(object);
    REFREventCallbacks_IEventCallbackFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140594b70

// @f4 0x140594bd0
// ConcreteFormFactory<BGSScene,126>::`scalar deleting destructor'
namespace f4m_140594be0 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142cb7398[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfBGSScene; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfBGSScene(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cb7398;
    IFormFactory_UnregisterFormFactory(126);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140594be0

// @f4 0x140594c40
// BGSScene::`scalar deleting destructor'
namespace f4m_140594c50 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSScene_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSScene_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSScene_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140594c50

// @f4 0x140594ca0
// BGSScenePhase::`scalar deleting destructor'
namespace f4m_140594cb0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSScenePhase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSScenePhase_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSScenePhase_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140594cb0

// @f4 0x140594d00
// `anonymous namespace'::SceneResultsCallBack::`scalar deleting destructor'
namespace f4m_140594d10 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void REFREventCallbacks_IEventCallback_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* SceneResultsCallBack_scalar_deleting_destructor(void* object, uint32_t flags)
{
    REFREventCallbacks_IEventCallback_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140594d10

// @f4 0x140594d70
// BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140594d80 {
struct Element;

struct ArrayStorage
{
    Element** elements;
    uint32_t capacity;
};

struct Array
{
    ArrayStorage storage;
    uint32_t size;
};

extern const void* DAT_142c4a948[];

struct ArrayAllocator
{
    const void* vtable;
    ArrayStorage* storage;

    explicit ArrayAllocator(ArrayStorage& owner) : vtable(DAT_142c4a948), storage(&owner) {}
};

uint32_t BSTArrayBase_AddUninitialized(uint32_t* size, ArrayAllocator* allocator, uint32_t capacity, uint32_t elementSize);

uint32_t BSTArray_Add_3(Array* array, Element* const& element)
{
    ArrayAllocator allocator(array->storage);
    uint32_t index = BSTArrayBase_AddUninitialized(&array->size, &allocator, array->storage.capacity, sizeof(Element*));
    if (index != uint32_t(-1))
        new (array->storage.elements + index) Element*(element);
    return index;
}
}   // namespace f4m_140594d80

// @f4 0x140594dd0
// BSTArray<BGSScenePhase *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140594de0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_4(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140594de0

// @f4 0x140594e30
// BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140594e40 {
struct BGSSceneAction;  // BGSSceneAction

// BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>
struct BGSSceneActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSSceneActionPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSSceneAction*));
}
}   // namespace f4m_140594e40

// @f4 0x140594e70
// BSTArray<BGSScenePhase *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140594e80 {
struct BGSScenePhase;  // BGSScenePhase

// BSTArray<BGSScenePhase*, BSTArrayHeapAllocator>
struct BGSScenePhasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSScenePhasePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSScenePhase*));
}
}   // namespace f4m_140594e80

// @f4 0x140594eb0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *,float,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140594ec0 {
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
}   // namespace f4m_140594ec0

// @f4 0x140594f00
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140594f10 {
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
}   // namespace f4m_140594f10

// @f4 0x140594f50
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140594f60 {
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
}   // namespace f4m_140594f60

// @f4 0x140594fa0
// BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140594fb0 {
struct BGSSceneAction;  // BGSSceneAction

// BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>
struct BGSSceneActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSSceneActionPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140594fb0

// @f4 0x140594fd0
// BSTArray<BGSScenePhase *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140594fe0 {
struct BGSScenePhase;  // BGSScenePhase

// BSTArray<BGSScenePhase*, BSTArrayHeapAllocator>
struct BGSScenePhasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSScenePhasePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140594fe0

// @f4 0x1405950c0
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::SceneResultsCallBack>::Create   tesobjectrefr_events.h:100
namespace f4m_1405950d0 {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace REFREventCallbacks
{
class IEventCallback : public BSIntrusiveRefCounted
{
public:
    virtual ~IEventCallback();
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
};

class IEventCallbackFactory
{
public:
    virtual ~IEventCallbackFactory();
    virtual void Create(BSTSmartPointer<IEventCallback>& apNewObj) const = 0;
};

template <class T>
class ConcreteEventCallbackFactory : public IEventCallbackFactory
{
public:
    virtual void Create(BSTSmartPointer<IEventCallback>& apNewObj) const;
};

template <class T>
void ConcreteEventCallbackFactory<T>::Create(BSTSmartPointer<IEventCallback>& apNewObj) const
{
    apNewObj = new T();
}
}

namespace
{
class SceneResultsCallBack : public REFREventCallbacks::IEventCallback
{
public:
    SceneResultsCallBack() : uiUnk10(0) {}
    virtual ~SceneResultsCallBack();
    unsigned int uiUnk10;
};
}

// src: PC_PDB_2019 0x1405950d0
template class REFREventCallbacks::ConcreteEventCallbackFactory<SceneResultsCallBack>;
}   // namespace f4m_1405950d0

// @f4 0x140595160
// ConcreteFormFactory<BGSScene,126>::Create   tesform.h:210
namespace f4m_140595170 {
class MemoryManager;
class BGSScene;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSScene* BGSScene_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSScene, static_cast<ENUM_FORM_ID>(126)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSScene* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSScene* ConcreteFormFactory<BGSScene, static_cast<ENUM_FORM_ID>(126)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0xe8;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSScene_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140595170

// @f4 0x1405951b0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *,float,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1405951c0 {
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
}   // namespace f4m_1405951c0

// @f4 0x1405951f0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140595200 {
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
}   // namespace f4m_140595200

// @f4 0x140595230
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140595240 {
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
}   // namespace f4m_140595240

// @f4 0x140595300
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *,FOVDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:301
namespace f4m_140595310 {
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
ScatterEntry24* BSTScatterTableKernel_GetAt_4(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_140595310

// @f4 0x140595360
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:301
namespace f4m_140595370 {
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
ScatterEntry24* BSTScatterTableKernel_GetAt_5(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_140595370

// @f4 0x1405953c0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:301
namespace f4m_1405953d0 {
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
ScatterEntry24* BSTScatterTableKernel_GetAt_6(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_1405953d0

// @f4 0x140595420
// BSTScatterTableBase<BSTScatterTableTraits<BGSSceneActionDialogue *,FOVDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:1133
namespace f4m_140595430 {
void BSCRC32_GenerateCRC(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_140595430

// @f4 0x1405954c0
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1133
namespace f4m_1405954d0 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1405954d0
{
    uint64_t key;
    uint64_t value;
    HashEntry_1405954d0* next;
};

struct HashMap_1405954d0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1405954d0* sentinel;
    uint64_t unk18;
    HashEntry_1405954d0* entries;
};

bool BSTScatterTableBase_GetAtImpl_2(HashMap_1405954d0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_1405954d0* found = nullptr;
    if (map->entries) {
        HashEntry_1405954d0* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_1405954d0

// @f4 0x140595560
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1133
namespace f4m_140595570 {
// Looks a 64-bit key up in a scatter table; when it is there, copies its 32-bit value out. Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

// A BSTScatterTable (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint32_t value;
        Entry* next;
    };

    bool BSTScatterTableBase_GetAtImpl_3(const uint64_t& key, uint32_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[8];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl_3(const uint64_t& key, uint32_t& value) const
{
    uint32_t hash = HashKey(key);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_140595570

// @f4 0x140595600
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::SceneResultsCallBack>::GetCallbackType   tesobjectrefr_events.h:104
namespace f4m_140595610 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140595610

// @f4 0x140595610
// BGSSceneActionDialogue::GetFOVChangeRate   bgssceneactiondialogue.h:167
namespace f4m_140595620 {
// src: RTTI (class key)
class BGSSceneActionDialogue;

// Two values kept together in the dialogue camera settings table.  src: reasoned (8 bytes, copied whole)
struct DialogueFOV {
    float maxFOV;
    float changeRate;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the dialogue-camera-settings hash table.  src: reasoned (key, value, next: 24 bytes)
struct DialogueFOVEntry {
    const BGSSceneActionDialogue* key;
    DialogueFOV value;
    DialogueFOVEntry* next;
};

// A hash table from dialogue action to dialogue camera settings.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct DialogueFOVMap {
    DialogueFOVEntry* Find(const BGSSceneActionDialogue* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        DialogueFOVEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    DialogueFOVEntry* sentinel;
    uint64_t pad20;
    DialogueFOVEntry* entries;
};

// The dialogue camera settings of each dialogue action.  src: reasoned (read by GetFOVChangeRate)
extern DialogueFOVMap BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap;

// src: RTTI
class BGSSceneActionDialogue {
public:
    float GetFOVChangeRate() const;
};

// The rate at which the camera field of view changes during this dialogue action, or 0.  src: modding community (Buffout 4 PDB)
float BGSSceneActionDialogue::GetFOVChangeRate() const
{
    float result = 0.0f;
    DialogueFOVEntry* entry = BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap.Find(this);
    if (entry) {
        DialogueFOV values = entry->value;
        result = values.changeRate;
    }
    return result;
}
}   // namespace f4m_140595620

// @f4 0x1405956a0
// ConcreteFormFactory<BGSScene,126>::GetFormID   tesform.h:219
namespace f4m_1405956b0 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSScene;

const ENUM_FORM_ID kSCEN = static_cast<ENUM_FORM_ID>(0x7E);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSScene, kSCEN>*)
{
    return kSCEN;
}
}   // namespace f4m_1405956b0

// @f4 0x1405956b0
// ConcreteFormFactory<BGSScene,126>::GetFormName   tesform.h:215
namespace f4m_1405956c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405956c0

// @f4 0x1405956c0
// BGSSceneActionDialogue::GetMaxDialogueFOV   bgssceneactiondialogue.h:147
namespace f4m_1405956d0 {
// src: RTTI (class key)
class BGSSceneActionDialogue;

// Two values kept together in the dialogue camera settings table.  src: reasoned (8 bytes, copied whole)
struct DialogueFOV {
    float maxFOV;
    float changeRate;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the dialogue-camera-settings hash table.  src: reasoned (key, value, next: 24 bytes)
struct DialogueFOVEntry {
    const BGSSceneActionDialogue* key;
    DialogueFOV value;
    DialogueFOVEntry* next;
};

// A hash table from dialogue action to dialogue camera settings.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct DialogueFOVMap {
    DialogueFOVEntry* Find(const BGSSceneActionDialogue* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        DialogueFOVEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    DialogueFOVEntry* sentinel;
    uint64_t pad20;
    DialogueFOVEntry* entries;
};

// The dialogue camera settings of each dialogue action.  src: reasoned (read by GetMaxDialogueFOV)
extern DialogueFOVMap BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap;

// src: RTTI
class BGSSceneActionDialogue {
public:
    float GetMaxDialogueFOV() const;
};

// The largest camera field of view during this dialogue action, or 0.  src: modding community (Buffout 4 PDB)
float BGSSceneActionDialogue::GetMaxDialogueFOV() const
{
    float result = 0.0f;
    DialogueFOVEntry* entry = BGSSceneActionDialogue_PlayerDialogueFOVOverrideMap.Find(this);
    if (entry) {
        DialogueFOV values = entry->value;
        result = values.maxFOV;
    }
    return result;
}
}   // namespace f4m_1405956d0

// @f4 0x140595750
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *,f   bstscattertable.h:236
namespace f4m_140595760 {
// One 24-byte slot of a scatter table (BSTScatterTable layout): key/value, then the chain link.
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;  // 0x10, null while the slot is free
};

// Scatter table bookkeeping (BSTScatterTable layout, public modding-community facts).
struct ScatterTable
{
    uint32_t pad;
    uint32_t capacity;   // 0x04
    uint32_t freeCount;  // 0x08
    uint32_t freeIndex;  // 0x0c
};

// Finds an unused slot by walking down from the last free index; null when the table is full.
ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries)
{
    ScatterEntry* entry = 0;
    if (table->freeCount)
    {
        uint32_t mask = table->capacity - 1;
        do
        {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry* candidate = &entries[table->freeIndex];
            if (!candidate->next)
                entry = candidate;
        } while (!entry);
        --table->freeCount;
    }
    return entry;
}
}   // namespace f4m_140595760

// @f4 0x1405957b0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:236
namespace f4m_1405957c0 {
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
}   // namespace f4m_1405957c0

// @f4 0x140595810
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:236
namespace f4m_140595820 {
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
}   // namespace f4m_140595820

// @f4 0x140595870
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::SceneResultsCallBack>::GetNext   tesobjectrefr_events.h:108
namespace f4m_140595880 {
struct UnkObject {
    uint64_t unk00;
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
    void* unk58;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetNext(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_140595880

// @f4 0x140595880
// `anonymous namespace'::SceneResultsCallBack::GetType   bgsscene.cpp:123
namespace f4m_140595890 {
extern void* DAT_1459da8e0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da8e0.
void* SceneResultsCallBack_GetType()
{
    return &DAT_1459da8e0;
}
}   // namespace f4m_140595890

// @f4 0x140595890
// BGSScenePhase::HasScriptRun   bgsscenephase.h:130
namespace f4m_1405958a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12;
    uint8_t unk13;
};

unsigned int BGSScenePhase_HasScriptRun(UnkObject* self) {
    return self->unk13;
}
}   // namespace f4m_1405958a0

// @f4 0x1405958a0
// BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>::Hash   bstscattertable.h:1634
namespace f4m_1405958b0 {
void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* object, void* const& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    return hash;
}
}   // namespace f4m_1405958b0

// @f4 0x1405958c0
// BSTScatterTableDefaultHashPolicy<BGSScene const *>::Hash   bstscattertable.h:1634
namespace f4m_1405958d0 {
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
extern "C" void BSCRC32_GenerateCRC(unsigned int* outCrc, unsigned __int64 value, int initialCrc);

// BSTScatterTableDefaultHashPolicy<BGSScene const*>::Hash  // src: PDB 1.10.155
__int64 BSTScatterTableDefaultHashPolicy_Hash_2(void* aThis, const void* const* aKey)
{
    unsigned int aiCRC;
    BSCRC32_GenerateCRC(&aiCRC, (unsigned __int64)*aKey, 0);
    return aiCRC;
}
}   // namespace f4m_1405958d0

// @f4 0x140595a30
// BSTArray<BGSScenePhase *,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_140595a40 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Insert(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_140595a40

// @f4 0x140595aa0
// BSTArray<BGSScenePhase *,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_140595ab0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_140595ab0

// @f4 0x140595b00
// `anonymous namespace'::SceneResultsCallBack::Load   bgsscene.cpp:126
namespace f4m_140595b10 {
class BSStorage
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual int Read(uint64_t auiSize, void* apBuffer) const;
};

class BGSNumericIDIndex
{
public:
    BGSNumericIDIndex() { data[0] = 0; data[1] = 0; data[2] = 0; }
    uint32_t GetNumericID();
    uint8_t data[3];
};

namespace REFREventCallbacks {
class IEventCallback
{
protected:
    virtual bool Load(const BSStorage& akStorage);
    char pad8[8];
};
}

class SceneResultsCallBack : public REFREventCallbacks::IEventCallback
{
protected:
    virtual bool Load(const BSStorage& akStorage);
    uint32_t uiSceneID;
};

// src: PC_PDB_2019 0x140595b10
bool SceneResultsCallBack::Load(const BSStorage& akStorage)
{
    bool bLoaded = IEventCallback::Load(akStorage);
    BGSNumericIDIndex kIndex;
    bool bResult = bLoaded && akStorage.Read(3, &kIndex) == 0;
    uiSceneID = kIndex.GetNumericID();
    return bResult;
}
}   // namespace f4m_140595b10

// @f4 0x140595b60
// BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140595b70 {
struct BGSSceneAction;  // BGSSceneAction

// BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>
struct BGSSceneActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSSceneActionPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSSceneAction*));
}
}   // namespace f4m_140595b70

// @f4 0x140595b90
// BSTArray<BGSScenePhase *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140595ba0 {
struct BGSScenePhase;  // BGSScenePhase

// BSTArray<BGSScenePhase*, BSTArrayHeapAllocator>
struct BGSScenePhasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSScenePhasePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSScenePhase*));
}
}   // namespace f4m_140595ba0

// @f4 0x140595bc0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *,f   bstscattertable.h:148
namespace f4m_140595bd0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140595bd0

// @f4 0x140595bd0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:148
namespace f4m_140595be0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_140595be0

// @f4 0x140595be0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:148
namespace f4m_140595bf0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_140595bf0

// @f4 0x140595bf0
// BGSScene::QActions   bgsscene.h:340
namespace f4m_140595c00 {
struct Obj { char m_pad[1]; };
Obj* BGSScene_QActions(Obj* self) { return (Obj*)((char*)self + 0x90); }
}   // namespace f4m_140595c00

// @f4 0x140595c00
// BGSScenePhase::QActive   bgsscenephase.h:125
namespace f4m_140595c10 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12;
};

unsigned int BGSScenePhase_QActive(UnkObject* self) {
    return self->unk12;
}
}   // namespace f4m_140595c10

// @f4 0x140595c10
// Actor::QAddingToOrRemovingFromScene   actor.h:2202
namespace f4m_140595c20 {
struct Obj { char m_pad[1]; };
Obj* Actor_QAddingToOrRemovingFromScene(Obj* self) { return (Obj*)((char*)self + 0x430); }
}   // namespace f4m_140595c20

// @f4 0x140595c20
// BGSScene::QBroadCastScene   bgsscene.h:372
namespace f4m_140595c30 {
struct Record_140595c30
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned int flags;
};
unsigned char BGSScene_QBroadCastScene(const Record_140595c30* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 8);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_140595c30

// @f4 0x140595c30
// BGSScene::QCombatPause   bgsscene.h:557
namespace f4m_140595c40 {
struct Object_140595c40
{
    uint32_t BGSScene_QCombatPause() const;

    uint8_t unk00[0x28];
    uint32_t unkBits : 6; // 0x28
    uint32_t flag : 1;    // bit 6
};

// Returns flag bit 6.
uint32_t Object_140595c40::BGSScene_QCombatPause() const
{
    return flag;
}
}   // namespace f4m_140595c40

// @f4 0x140595c40
// BGSSceneActionConversationBase::QCurrentTopic   bgssceneactionconversationbase.h:151
namespace f4m_140595c50 {
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void* BGSSceneActionConversationBase_QCurrentTopic(Obj* self) { return self->m_value; }
}   // namespace f4m_140595c50

// @f4 0x140595c50
// BGSScene::QDialoguePause   bgsscene.h:560
namespace f4m_140595c60 {
struct Object_140595c60
{
    uint32_t BGSScene_QDialoguePause() const;

    uint8_t unk00[0x28];
    uint32_t unkBits : 7; // 0x28
    uint32_t flag : 1;    // bit 7
};

// Returns flag bit 7.
uint32_t Object_140595c60::BGSScene_QDialoguePause() const
{
    return flag;
}
}   // namespace f4m_140595c60

// @f4 0x140595c60
// Actor::QDisableQueued   actor.h:1865
namespace f4m_140595c70 {
struct Record_140595c70
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 unk278;
    unsigned __int64 unk280;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 unk298;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 unk2b0;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 unk2f0;
    unsigned __int64 unk2f8;
    unsigned __int64 unk300;
    unsigned __int64 unk308;
    unsigned __int64 unk310;
    unsigned __int64 unk318;
    unsigned __int64 unk320;
    unsigned __int64 unk328;
    unsigned __int64 unk330;
    unsigned __int64 unk338;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 unk350;
    unsigned __int64 unk358;
    unsigned __int64 unk360;
    unsigned __int64 unk368;
    unsigned __int64 unk370;
    unsigned __int64 unk378;
    unsigned __int64 unk380;
    unsigned __int64 unk388;
    unsigned __int64 unk390;
    unsigned __int64 unk398;
    unsigned __int64 unk3a0;
    unsigned __int64 unk3a8;
    unsigned __int64 unk3b0;
    unsigned __int64 unk3b8;
    unsigned __int64 unk3c0;
    unsigned __int64 unk3c8;
    unsigned __int64 unk3d0;
    unsigned __int64 unk3d8;
    unsigned __int64 unk3e0;
    unsigned __int64 unk3e8;
    unsigned __int64 unk3f0;
    unsigned __int64 unk3f8;
    unsigned __int64 unk400;
    unsigned __int64 unk408;
    unsigned __int64 unk410;
    unsigned __int64 unk418;
    unsigned __int64 unk420;
    unsigned __int64 unk428;
    unsigned __int64 unk430;
    unsigned __int64 unk438;
    unsigned int flags;
};
unsigned char Actor_QDisableQueued(const Record_140595c70* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 10);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_140595c70

// @f4 0x140595c70
// BGSSceneAction::QEndPhase   bgssceneaction.h:132
namespace f4m_140595c80 {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint16_t unk0C;
    uint16_t unk0E;
};

unsigned int BGSSceneAction_QEndPhase(UnkObject* self) {
    return self->unk0E;
}
}   // namespace f4m_140595c80

// @f4 0x140595c80
// NiTFlags<unsigned int,BGSScene>::QFlags   niflags.h:30
namespace f4m_140595c90 {
// Returns the object itself.
void* NiTFlags_QFlags(void* self) { return self; }
}   // namespace f4m_140595c90

// @f4 0x140595c90
// BGSScene::QGamePause   bgsscene.h:563
namespace f4m_140595ca0 {
struct Object_140595ca0
{
    uint32_t BGSScene_QGamePause() const;

    uint8_t unk00[0x28];
    uint32_t unkBits : 22; // 0x28
    uint32_t flag : 1;    // bit 22
};

// Returns flag bit 22.
uint32_t Object_140595ca0::BGSScene_QGamePause() const
{
    return flag;
}
}   // namespace f4m_140595ca0

// @f4 0x140595ca0
// TESQuest::QHasDialogueData   tesquest.h:329
namespace f4m_140595cb0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t ShiftRightWordAtF4ByF(const uint16_t* fields) {
    return static_cast<uint32_t>(fields[122]) >> 0xf;
}
}   // namespace f4m_140595cb0

// @f4 0x140595cb0
// BGSSceneAction::QID   bgssceneaction.h:134
namespace f4m_140595cc0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt18By3FFFFFFF(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[6]) & 0x3fffffff;
}
}   // namespace f4m_140595cc0

// @f4 0x140595cc0
// BGSScenePhase::QInheritPhase   bgsscenephase.h:117
namespace f4m_140595cd0 {
struct Flags
{
	char pad00[0x10];
	unsigned char ucLow : 2;
	unsigned char ucField : 1;
};

bool BGSScenePhase_QInheritPhase(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140595cd0

// @f4 0x140595cd0
// BSTScatterTableDefaultKVStorage<BGSSceneActionDialogue *,FOVDATA>::QKey   bstscattertable.h:1615
namespace f4m_140595ce0 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey(void* self) { return self; }
}   // namespace f4m_140595ce0

// @f4 0x140595ce0
// BSTScatterTableDefaultKVStorage<BGSScene const *,BGSKeywordForm *>::QKey   bstscattertable.h:1615
namespace f4m_140595cf0 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_2(void* self) { return self; }
}   // namespace f4m_140595cf0

// @f4 0x140595cf0
// BSTScatterTableDefaultKVStorage<BGSScene const *,SCENE_QUESTSTAGEDATA>::QKey   bstscattertable.h:1615
namespace f4m_140595d00 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_3(void* self) { return self; }
}   // namespace f4m_140595d00

// @f4 0x140595d00
// BSTScatterTableEntry<BGSSceneActionDialogue *,FOVDATA,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140595d10 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_140595d10

// @f4 0x140595d10
// BSTScatterTableEntry<BGSScene const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140595d20 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_2(void* self) { return self; }
}   // namespace f4m_140595d20

// @f4 0x140595d20
// BSTScatterTableEntry<BGSScene const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140595d30 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_3(void* self) { return self; }
}   // namespace f4m_140595d30

// @f4 0x140595d30
// MenuTopicManager::QLeaveOpen   menutopic.h:132
namespace f4m_140595d40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint16_t unk50;
    uint8_t unk52;
};

unsigned int MenuTopicManager_QLeaveOpen(UnkObject* self) {
    return self->unk52;
}
}   // namespace f4m_140595d40

// @f4 0x140595d40
// BGSScene::QLookAhead   bgsscene.h:382
namespace f4m_140595d50 {
struct Record_140595d50
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned int flags;
};
unsigned char BGSScene_QLookAhead(const Record_140595d50* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 10);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_140595d50

// @f4 0x140595d50
// BGSScene::QNeedsToEnd   bgsscene.h:580
namespace f4m_140595d60 {
struct Object_140595d60
{
    uint32_t BGSScene_QNeedsToEnd() const;

    uint8_t unk00[0x28];
    uint32_t unkBits : 4; // 0x28
    uint32_t flag : 1;    // bit 4
};

// Returns flag bit 4.
uint32_t Object_140595d60::BGSScene_QNeedsToEnd() const
{
    return flag;
}
}   // namespace f4m_140595d60

// @f4 0x140595d60
// BGSScene::QNoFollowerIdleChatter   bgsscene.h:379
namespace f4m_140595d70 {
// Reasoned: bit 12 of the flags at 0xb8.
struct FUN_140595d70_Object
{
    bool BGSScene_QNoFollowerIdleChatter() const;
    bool IsBit() const { return bit12 ? true : false; }

    uint8_t  unk00[0xb8];
    uint32_t unkLow : 12; // 0xb8
    uint32_t bit12 : 1;
    uint32_t unkHigh : 19;
};

bool FUN_140595d70_Object::BGSScene_QNoFollowerIdleChatter() const
{
    return IsBit();
}
}   // namespace f4m_140595d70

// @f4 0x140595d70
// BGSScene::QNoUpdate   bgsscene.h:615
namespace f4m_140595d80 {
struct Object_140595d80
{
    uint32_t BGSScene_QNoUpdate() const;

    uint8_t unk00[0x28];
    uint32_t unkBits : 10; // 0x28
    uint32_t flag : 1;    // bit 10
};

// Returns flag bit 10.
uint32_t Object_140595d80::BGSScene_QNoUpdate() const
{
    return flag;
}
}   // namespace f4m_140595d80

// @f4 0x140595d80
// BGSScene::QObserveCombatPause   bgsscene.h:567
namespace f4m_140595d90 {
struct Object_140595d90
{
    uint32_t BGSScene_QObserveCombatPause() const;

    uint8_t unk00[0x28];
    uint32_t unkBits : 8; // 0x28
    uint32_t flag : 1;    // bit 8
};

// Returns flag bit 8.
uint32_t Object_140595d90::BGSScene_QObserveCombatPause() const
{
    return flag;
}
}   // namespace f4m_140595d90

// @f4 0x140595d90
// BGSScene::QPhaseActionsDone   bgsscene.h:583
namespace f4m_140595da0 {
struct Object_140595da0
{
    uint32_t BGSScene_QPhaseActionsDone() const;

    uint8_t unk00[0x28];
    uint32_t unkBits : 1; // 0x28
    uint32_t flag : 1;    // bit 1
};

// Returns flag bit 1.
uint32_t Object_140595da0::BGSScene_QPhaseActionsDone() const
{
    return flag;
}
}   // namespace f4m_140595da0

// @f4 0x140595da0
// BGSScene::QPhases   bgsscene.h:338
namespace f4m_140595db0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* BGSScene_QPhases(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_140595db0

// @f4 0x140595db0
// BGSScene::QQueueSceneInactive   bgsscene.h:553
namespace f4m_140595dc0 {
struct Object_140595dc0
{
    uint32_t BGSScene_QQueueSceneInactive() const;

    uint8_t unk00[0x28];
    uint32_t unkBits : 20; // 0x28
    uint32_t flag : 1;    // bit 20
};

// Returns flag bit 20.
uint32_t Object_140595dc0::BGSScene_QQueueSceneInactive() const
{
    return flag;
}
}   // namespace f4m_140595dc0

// @f4 0x140595dc0
// BGSSceneActionStartScene::QRunEndEarly   bgssceneactionstartscene.h:105
namespace f4m_140595dd0 {
struct Record_140595dd0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char BGSSceneActionStartScene_QRunEndEarly(const Record_140595dd0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 12);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_140595dd0

// @f4 0x140595dd0
// PlayerCharacter::QSceneAllowsDialogueCamera   playercharacter.h:1382
namespace f4m_140595de0 {
struct FUN_140595de0_Struct {
    uint64_t unk00;
    uint8_t unk08[0xd68];
    uint64_t unkD70;
};

extern "C" uint64_t PlayerCharacter_QSceneAllowsDialogueCamera(FUN_140595de0_Struct* self)
{
    typedef uint64_t (*VFunc)(FUN_140595de0_Struct*);
    uint64_t result = reinterpret_cast<VFunc>(reinterpret_cast<uint64_t*>(self->unk00)[0x5c])(self);
    if (result != 0) {
        return reinterpret_cast<VFunc>(reinterpret_cast<uint64_t*>(self->unk00)[0x5c])(self);
    }
    return self->unkD70;
}
}   // namespace f4m_140595de0

// @f4 0x140595f40
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *,flo   bstscattertable.h:916
namespace f4m_140595f50 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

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

// src: reasoned
struct ActorRefLinkMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, ActorRefLinkMapTag> ActorRefLinkScatterTable;

// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_4(
    ActorRefLinkScatterTable* table,
    ActorRefLinkScatterTable::Entry* entries,
    uint32_t hash,
    ActorRefLinkScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, ActorRefLinkMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, ActorRefLinkMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_4(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140595f50

// @f4 0x140596050
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:916
namespace f4m_140596060 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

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

// src: reasoned
struct ActorRefSecondaryMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, ActorRefSecondaryMapTag> ActorRefSecondaryScatterTable;

// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_5(
    ActorRefSecondaryScatterTable* table,
    ActorRefSecondaryScatterTable::Entry* entries,
    uint32_t hash,
    ActorRefSecondaryScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, ActorRefSecondaryMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, ActorRefSecondaryMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_5(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140596060

// @f4 0x140596160
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:916
namespace f4m_140596170 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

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

// src: reasoned
struct ActorRefTertiaryMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, ActorRefTertiaryMapTag> ActorRefTertiaryScatterTable;

// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_6(
    ActorRefTertiaryScatterTable* table,
    ActorRefTertiaryScatterTable::Entry* entries,
    uint32_t hash,
    ActorRefTertiaryScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, ActorRefTertiaryMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, ActorRefTertiaryMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_6(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140596170

// @f4 0x140596270
// BSTArray<BGSSceneAction *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140596280 {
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
}   // namespace f4m_140596280

// @f4 0x1405962d0
// BSTArray<BGSScenePhase *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1405962e0 {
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
}   // namespace f4m_1405962e0

// @f4 0x140596330
// BSTHashMapBase<BSTHashMapTraits<BGSScene *,float,BSTDefaultScatterTable<BGSScene *,float> > >::Remove   bsthashmap.h:238
namespace f4m_140596340 {
struct UnkTable_140596340
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_140596340
{
    uint64_t unk00;
    UnkTable_140596340 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_140596340* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_140596340* owner, uint64_t* key)
{
    UnkTable_140596340* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_140596340

// @f4 0x140596380
// BSTHashMapBase<BSTHashMapTraits<BGSScene const *,BGSKeywordForm *,BSTDefaultScatterTable<BGSScene const *,BGSKeywordForm *> > >::Remove   bsthashmap.h:238
namespace f4m_140596390 {
struct UnkTable_140596390
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_140596390
{
    uint64_t unk00;
    UnkTable_140596390 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_2(UnkTable_140596390* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_2(UnkOwner_140596390* owner, uint64_t* key)
{
    UnkTable_140596390* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_2(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_140596390

// @f4 0x1405963d0
// BSTHashMapBase<BSTHashMapTraits<BGSScene const *,SCENE_QUESTSTAGEDATA,BSTDefaultScatterTable<BGSScene const *,SCENE_QUESTSTAGEDATA> > >::Remove   bsthashmap.h:238
namespace f4m_1405963e0 {
struct UnkTable_1405963e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1405963e0
{
    uint64_t unk00;
    UnkTable_1405963e0 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_3(UnkTable_1405963e0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_3(UnkOwner_1405963e0* owner, uint64_t* key)
{
    UnkTable_1405963e0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_3(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1405963e0

// @f4 0x140596420
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *,f   bstscattertable.h:691
namespace f4m_140596430 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, entries, count, key, &removed);
}
}   // namespace f4m_140596430

// @f4 0x140596440
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:691
namespace f4m_140596450 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_2(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_2(self, a, b, c, scratch);
}
}   // namespace f4m_140596450

// @f4 0x140596460
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:691
namespace f4m_140596470 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_3(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_3(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_3(self, a, b, c, scratch);
}
}   // namespace f4m_140596470

// @f4 0x140596480
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *,flo   bstscattertable.h:1159
namespace f4m_140596490 {
struct HashMap_140596490
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashMap_140596490* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_140596490* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_140596490

// @f4 0x1405964d0
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1159
namespace f4m_1405964e0 {
struct HashMap_1405964e0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(HashMap_1405964e0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_2(HashMap_1405964e0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_2(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1405964e0

// @f4 0x140596520
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1159
namespace f4m_140596530 {
struct HashMap_140596530
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_3(HashMap_140596530* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_3(HashMap_140596530* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_3(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_140596530

// @f4 0x140596570
// `anonymous namespace'::SceneResultsCallBack::Save   bgsscene.cpp:110
namespace f4m_140596580 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual int vf5(int, void*);
};

struct StackObj30
{
    uint8_t m0;
    uint8_t m0_hi; // +0x0
    unsigned char m2; // +0x2
};

unsigned char REFREventCallbacks_IEventCallback_Save(void*, void*);
void* BGSNumericIDIndex_SetNumericID(void*, int);

bool SceneResultsCallBack_Save(Object* apArg1, Object2* apArg2)
{
    StackObj30 tmp;
    unsigned char result = REFREventCallbacks_IEventCallback_Save(apArg1, apArg2);
    int value2 = apArg1->m10;
    tmp.m0 = 0x0; tmp.m0_hi = 0x0;
    tmp.m2 = 0;
    BGSNumericIDIndex_SetNumericID(&tmp, value2);
    if (result != 0)
    {
        int result3 = apArg2->vf5(3, &tmp);
        if (result3 == 0)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140596580

// @f4 0x140596620
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *,f   bstscattertable.h:370
namespace f4m_140596630 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_4(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_140596630

// @f4 0x140596770
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:370
namespace f4m_140596780 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_5(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_140596780

// @f4 0x1405968c0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:370
namespace f4m_1405968d0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_3(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_6(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1405968d0

// @f4 0x140596a10
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *,flo   bstscattertable.h:1077
namespace f4m_140596a20 {
struct HashMap_140596a20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_140596a20* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_140596a20* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_140596a20* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_140596a20

// @f4 0x140596aa0
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,BGSKeywordForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1077
namespace f4m_140596ab0 {
struct HashMap_140596ab0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_140596ab0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_3(HashMap_140596ab0* map);

void BSTScatterTableBase_SetAtImpl_5(HashMap_140596ab0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_3(map);
}
}   // namespace f4m_140596ab0

// @f4 0x140596b30
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1077
namespace f4m_140596b40 {
struct BGSScene;

// SCENE_QUESTSTAGEDATA  // src: PDB 1.10.155
struct SCENE_QUESTSTAGEDATA
{
    uint16_t usBeginStageID;
    uint16_t usEndStageID;
};

// BSTScatterTableEntry<BGSScene const*, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage>  // src: PDB 1.10.155
struct ScatterTableEntry
{
    const BGSScene* Key;
    SCENE_QUESTSTAGEDATA Value;
    ScatterTableEntry* pNext;
};

// BSTScatterTableKernel<...>::NoOpPreviousValueFunctor  // src: PDB 1.10.155
struct NoOpPreviousValueFunctor
{
};

// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const*, SCENE_QUESTSTAGEDATA, ...>>  // src: PDB 1.10.155
struct BSTScatterTableBase
{
    uint8_t pad0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterTableEntry* pTerminator;
    uint8_t pad18[8];
    ScatterTableEntry* pTable;
};

// BSTScatterTableKernel<...>::SetAt  // src: PDB 1.10.155
bool BSTScatterTableKernel_SetAt(BSTScatterTableBase* self, ScatterTableEntry* pTable, uint32_t uiHash, const BGSScene** aKey,
                   const SCENE_QUESTSTAGEDATA* aValue, NoOpPreviousValueFunctor& previousValue);
// BSTScatterTableBase<...>::Rehash  // src: PDB 1.10.155
void BSTScatterTableBase_Rehash(BSTScatterTableBase* self);
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void BSCRC32_GenerateCRC(uint32_t* pcrc, uint64_t uiKey, uint32_t uiHash);

// BSTScatterTableBase<...>::SetAtImpl  // src: PDB 1.10.155
// Inserts the key/value pair; while the insertion fails the table is rehashed and the insert retried.
bool BSTScatterTableBase_SetAtImpl_6(BSTScatterTableBase* self, const BGSScene** aKey, const SCENE_QUESTSTAGEDATA* aValue)
{
    uint32_t aiCRC;
    BSCRC32_GenerateCRC(&aiCRC, (uint64_t)*aKey, 0);
    uint32_t uiHash = aiCRC;

    NoOpPreviousValueFunctor previousValue;
    bool result = BSTScatterTableKernel_SetAt(self, self->pTable, uiHash, aKey, aValue, previousValue);
    while (!result)
    {
        BSTScatterTableBase_Rehash(self);
        result = BSTScatterTableKernel_SetAt(self, self->pTable, uiHash, aKey, aValue, previousValue);
    }
    return result;
}
}   // namespace f4m_140596b40

// @f4 0x140596bf0
// BGSScene::SetDialogueCameraDistance   bgsscene.h:467
namespace f4m_140596c00 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t gap;
    HashEntry* entries;
};

extern HashTable DAT_143714660;
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const float& amount, void* result);
extern void BSTScatterTableBase_Rehash_2(HashTable* table);

// Adds a key to a global scatter table when the amount is positive, otherwise removes it.
void BGSScene_SetDialogueCameraDistance(uint64_t key, float amount)
{
    if (!(amount > 0.0f)) {
        uint32_t& hash = *reinterpret_cast<uint32_t*>(&amount);
        BSCRC32_GenerateCRC(&hash, key, 0);
        HashEntry* entries = DAT_143714660.entries;
        if (entries) {
            HashEntry* entry = &entries[size_t(hash) & (DAT_143714660.capacity - 1)];
            if (entry->next) {
                HashEntry* previous = 0;
                do {
                    if (entry->key == key) {
                        HashEntry* following = entry->next;
                        if (following == DAT_143714660.chainEnd) {
                            if (previous)
                                previous->next = DAT_143714660.chainEnd;
                            entry->next = 0;
                            ++DAT_143714660.freeCount;
                            return;
                        }
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), following, sizeof(*following));
                        following->next = 0;
                        ++DAT_143714660.freeCount;
                        return;
                    }
                    previous = entry;
                    entry = entry->next;
                } while (entry != DAT_143714660.chainEnd);
            }
        }
    } else {
        uint64_t keyCopy = key;
        uint32_t insertHash;
        uint8_t result;
        BSCRC32_GenerateCRC(&insertHash, key, 0);
        uint32_t hashValue = insertHash;
        if (!BSTScatterTableKernel_SetAt_2(&DAT_143714660, DAT_143714660.entries, hashValue, &keyCopy, amount, &result)) {
            do {
                BSTScatterTableBase_Rehash_2(&DAT_143714660);
            } while (!BSTScatterTableKernel_SetAt_2(&DAT_143714660, DAT_143714660.entries, hashValue, &keyCopy, amount, &result));
        }
    }
}
}   // namespace f4m_140596c00

// @f4 0x140596de0
// BGSScene::SetMaxDialogueDistance   bgsscene.h:491
namespace f4m_140596df0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class BGSScene;

typedef BSTScatterTableTraits<BGSScene*, float, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BGSScene*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene*, float,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSTScatterTable<OverrideTraits> DAT_143714690;        // BGSScene -> max dialogue distance

// src: PC_PDB_2019
class BGSScene
{
public:
    void SetMaxDialogueDistance(float afDistance);
};

// src: PC_PDB_2019 0x140596df0
void BGSScene::SetMaxDialogueDistance(float afDistance)
{
    if (!(afDistance > 0.0f))
        DAT_143714690.Remove(this);
    else
        DAT_143714690.SetAt(this, afDistance);
}
}   // namespace f4m_140596df0

// @f4 0x140596f50
// BGSScene::SetMaxDialogueFOV   bgsscene.h:522
namespace f4m_140596f60 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class BGSScene;

typedef BSTScatterTableTraits<BGSScene*, float, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BGSScene*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene*, float,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSTScatterTable<OverrideTraits> DAT_1437146c0;        // BGSScene -> max dialogue FOV

// src: PC_PDB_2019
class BGSScene
{
public:
    void SetMaxDialogueFOV(float afFOV);
};

// src: PC_PDB_2019 0x140596f60
void BGSScene::SetMaxDialogueFOV(float afFOV)
{
    if (!(afFOV > 0.0f))
        DAT_1437146c0.Remove(this);
    else
        DAT_1437146c0.SetAt(this, afFOV);
}
}   // namespace f4m_140596f60

// @f4 0x1405970d0
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::SceneResultsCallBack>::SetNext   tesobjectrefr_events.h:115
namespace f4m_1405970e0 {
// Replaces the handler stored at +0x58, handing the previous one to the new handler first.

struct Handler58_1405970e0
{
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void TakeOver(Handler58_1405970e0* a_previous);
};

struct Owner58_1405970e0
{
	void*      field00;
	void*      field08;
	void*      field10;
	void*      field18;
	void*      field20;
	void*      field28;
	void*      field30;
	void*      field38;
	void*      field40;
	void*      field48;
	void*      field50;
	Handler58_1405970e0* current;
};

void REFREventCallbacks_ConcreteEventCallbackFactory_SetNext(Owner58_1405970e0* a_this, Handler58_1405970e0* a_new)
{
	if (a_this->current) {
		a_new->TakeOver(a_this->current);
	}
	a_this->current = a_new;
}
}   // namespace f4m_1405970e0

// @f4 0x1429d4b50
// `dynamic initializer for 'BGSScene::AllKeywordDataMap''   bgsscene.cpp:62
namespace f4m_1429d4b60 {
extern uint8_t destroy_AllKeywordDataMap;
void* atexit_f(void*);

void* init_AllKeywordDataMap(void) {
    return atexit_f(&destroy_AllKeywordDataMap);
}
}   // namespace f4m_1429d4b60

// @f4 0x1429d4b60
// `dynamic initializer for 'BGSScene::AllQuestStageDataMap''   bgsscene.cpp:63
namespace f4m_1429d4b70 {
extern uint8_t destroy_AllQuestStageDataMap;
void* atexit_f(void*);

void* init_AllQuestStageDataMap(void) {
    return atexit_f(&destroy_AllQuestStageDataMap);
}
}   // namespace f4m_1429d4b70

// @f4 0x1429d4b70
// `dynamic initializer for 'BGSScene::DialogueCameraDistanceOverrideMap''   bgsscene.cpp:68
namespace f4m_1429d4b80 {
extern uint8_t destroy_DialogueCameraDistanceOverrideMap;
void* atexit_f(void*);

void* init_DialogueCameraDistanceOverrideMap(void) {
    return atexit_f(&destroy_DialogueCameraDistanceOverrideMap);
}
}   // namespace f4m_1429d4b80

// @f4 0x1429d4b80
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429d4b90 {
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
}   // namespace f4m_1429d4b90

// @f4 0x1429d4bb0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429d4bc0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429d4bc0

// @f4 0x1429d4bc0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_1429d4bd0 {
// The three 16-byte blocks hold a lone unit float at offsets 0, 4 and 8
// respectively; the remaining words are cleared.
union InitWord {
    uint64_t all;
    struct { float lo; float hi; } half;
};

struct InitBlock {
    InitWord first;
    InitWord second;
};

extern InitBlock Render_Matrix3x4_Identity;
extern InitBlock DAT_1458d0820;
extern InitBlock DAT_1458d0830;

void init_Identity()
{
    Render_Matrix3x4_Identity.first.all = 0;
    DAT_1458d0820.first.all = 0;
    DAT_1458d0830.second.all = 0;

    Render_Matrix3x4_Identity.first.half.lo = 1.0f;
    DAT_1458d0820.first.half.hi = 1.0f;
    DAT_1458d0830.second.half.lo = 1.0f;

    Render_Matrix3x4_Identity.second.all = 0;
    DAT_1458d0820.second.all = 0;
    DAT_1458d0830.first.all = 0;
}
}   // namespace f4m_1429d4bd0

// @f4 0x1429d4c10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d4c20 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429d4c20

// @f4 0x1429d4c20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429d4c30 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429d4c30

// @f4 0x1429d4c30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429d4c40 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429d4c40

// @f4 0x1429d4c40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429d4c50 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429d4c50

// @f4 0x1429d4c50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429d4c60 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429d4c60

// @f4 0x1429d4c60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429d4c70 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429d4c70

// @f4 0x1429d4c70
// `dynamic initializer for 'BGSScene::PlayerDialogueDistanceOverrideMap''   bgsscene.cpp:69
namespace f4m_1429d4c80 {
extern uint8_t destroy_PlayerDialogueDistanceOverrideMap;
void* atexit_f(void*);

void* init_PlayerDialogueDistanceOverrideMap(void) {
    return atexit_f(&destroy_PlayerDialogueDistanceOverrideMap);
}
}   // namespace f4m_1429d4c80

// @f4 0x1429d4c80
// `dynamic initializer for 'BGSScene::PlayerDialogueFOVOverrideMap''   bgsscene.cpp:70
namespace f4m_1429d4c90 {
extern uint8_t destroy_PlayerDialogueFOVOverrideMap;
void* atexit_f(void*);

void* init_PlayerDialogueFOVOverrideMap(void) {
    return atexit_f(&destroy_PlayerDialogueFOVOverrideMap);
}
}   // namespace f4m_1429d4c90

// @f4 0x1429d4c90
// `dynamic initializer for '`anonymous namespace'::SceneResultsCallBack::sCallbackTypeC''   bgsscene.cpp:145
namespace f4m_1429d4ca0 {
class BSFixedString;

extern BSFixedString DAT_1459da8e0;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_sCallbackTypeC();
extern int atexit_f(void (*cleanup)());

void init_sCallbackTypeC()
{
    BSFixedString_ctor(&DAT_1459da8e0, "SceneResults");
    atexit_f(destroy_sCallbackTypeC);
}
}   // namespace f4m_1429d4ca0

// @f4 0x1429d4cc0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429d4cd0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429d4cd0

// @f4 0x1429d4ce0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429d4cf0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429d4cf0

// @f4 0x1429d4d00
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d4d10 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d4d10

// @f4 0x1429d4d10
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d4d20 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d4d20

// @f4 0x1429d4d30
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d4d40 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d4d40

// @f4 0x1429d4d50
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429d4d60 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429d4d60

// @f4 0x1429d4d70
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d4d80 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d4d80

// @f4 0x1429d4d90
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d4da0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d4da0

// @f4 0x1429d4db0
// `anonymous namespace'::`dynamic initializer for 'sSceneFactory''   bgsscene.cpp:86
namespace f4m_1429d4dc0 {
extern char sSceneFactory_f;
void IFormFactory_RegisterFormFactory(unsigned char type, void *factory);
void destroy_sSceneFactory();
void atexit_f(void (*callback)());

void init_sSceneFactory()
{
    IFormFactory_RegisterFormFactory(0x7e, &sSceneFactory_f);
    atexit_f(destroy_sSceneFactory);
}
}   // namespace f4m_1429d4dc0

// @f4 0x1429d4de0
// `anonymous namespace'::`dynamic initializer for 'sSceneResultsCallbackFactory''   bgsscene.cpp:146
namespace f4m_1429d4df0 {
const char* BSFixedString_QString(void* name);
void REFREventCallbacks_IEventCallbackFactory_RegisterFactory(void* factory);
int atexit_f(void (*handler)());
void destroy_sSceneResultsCallbackFactory();

extern char DAT_1459da8e0;
extern void* sSceneResultsCallbackFactory_f;
extern char DAT_1459da8f8[0x50];
extern void* DAT_1459da948;
extern void* DAT_142cb7420[];

// Static initializer: sets up the terminal-run-results callback factory with its event name and registers an exit handler.
void init_sSceneResultsCallbackFactory()
{
    const char* name = BSFixedString_QString(&DAT_1459da8e0);
    sSceneResultsCallbackFactory_f = DAT_142cb7420;
    DAT_1459da948 = 0;
    strncpy_s(DAT_1459da8f8, 0x50, name, 0x4f);
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(&sSceneResultsCallbackFactory_f);
    atexit_f(destroy_sSceneResultsCallbackFactory);
}
}   // namespace f4m_1429d4df0

// @f4 0x1429d4e40
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d4e50 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459da964;
extern float DAT_1459da968;

// Copies one float constant into three consecutive float globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float value = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = value;
    DAT_1459da964 = value;
    DAT_1459da968 = value;
}
}   // namespace f4m_1429d4e50

// @f4 0x1429d4e70
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d4e80 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459da954;
extern float DAT_1459da958;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459da954 = fHk2BSScaleSC;
	DAT_1459da958 = fHk2BSScaleSC;
}
}   // namespace f4m_1429d4e80

// @f4 0x142b6dcb0
// `dynamic atexit destructor for 'BGSScene::AllKeywordDataMap''
namespace f4m_142b6dcc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437146f0;
void BSTScatterTableBase_dtor_2(void *object);

void destroy_AllKeywordDataMap_2() { BSTScatterTableBase_dtor_2(&DAT_1437146f0); }
}   // namespace f4m_142b6dcc0

// @f4 0x142b6dcc0
// `dynamic atexit destructor for 'BGSScene::AllQuestStageDataMap''
namespace f4m_142b6dcd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714720;
void BSTScatterTableBase_dtor_3(void *object);

void destroy_AllQuestStageDataMap_2() { BSTScatterTableBase_dtor_3(&DAT_143714720); }
}   // namespace f4m_142b6dcd0

// @f4 0x142b6dcd0
// `dynamic atexit destructor for 'BGSScene::DialogueCameraDistanceOverrideMap''
namespace f4m_142b6dce0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714660;
void BSTScatterTableBase_dtor(void *object);

void destroy_DialogueCameraDistanceOverrideMap_2() { BSTScatterTableBase_dtor(&DAT_143714660); }
}   // namespace f4m_142b6dce0

// @f4 0x142b6dce0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6dcf0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b6dcf0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b6dcf0

// @f4 0x142b6dd40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b6dd50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b6dd50

// @f4 0x142b6dd50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b6dd60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b6dd60

// @f4 0x142b6dd60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b6dd70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b6dd70

// @f4 0x142b6dd70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b6dd80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b6dd80

// @f4 0x142b6dd80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b6dd90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142b6dd90

// @f4 0x142b6dd90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b6dda0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142b6dda0

// @f4 0x142b6dda0
// `dynamic atexit destructor for 'BGSScene::PlayerDialogueDistanceOverrideMap''
namespace f4m_142b6ddb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714690;
void BSTScatterTableBase_dtor(void *object);

void destroy_PlayerDialogueDistanceOverrideMap_2() { BSTScatterTableBase_dtor(&DAT_143714690); }
}   // namespace f4m_142b6ddb0

// @f4 0x142b6ddb0
// `dynamic atexit destructor for 'BGSScene::PlayerDialogueFOVOverrideMap''
namespace f4m_142b6ddc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437146c0;
void BSTScatterTableBase_dtor(void *object);

void destroy_PlayerDialogueFOVOverrideMap_2() { BSTScatterTableBase_dtor(&DAT_1437146c0); }
}   // namespace f4m_142b6ddc0

// @f4 0x142b6ddc0
// `dynamic atexit destructor for '`anonymous namespace'::SceneResultsCallBack::sCallbackTypeC''
namespace f4m_142b6ddd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da8e0;
void BSFixedString_dtor(void *object);

void destroy_sCallbackTypeC() { BSFixedString_dtor(&DAT_1459da8e0); }
}   // namespace f4m_142b6ddd0

// @f4 0x142b6de00
// `anonymous namespace'::`dynamic atexit destructor for 'sSceneResultsCallbackFactory''
namespace f4m_142b6de10 {
extern unsigned char DAT_142cb7420[];
extern void* sSceneResultsCallbackFactory_f;

void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* object);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* object);

void destroy_sSceneResultsCallbackFactory()
{
    sSceneResultsCallbackFactory_f = DAT_142cb7420;
    REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(&sSceneResultsCallbackFactory_f);
    REFREventCallbacks_IEventCallbackFactory_dtor(&sSceneResultsCallbackFactory_f);
}
}   // namespace f4m_142b6de10
