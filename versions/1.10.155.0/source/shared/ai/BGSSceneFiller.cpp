#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <intrin.h>

// @f4 0x140029e50
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140029e50 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140029e50

// @f4 0x140029ea0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140029ea0 {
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
}   // namespace f4m_140029ea0

// @f4 0x140029fb0
// BGSSceneFillerData::LoadGame   bgsscenefiller.cpp:48
namespace f4m_140029fb0 {
struct ActorRecordFields {
    uint32_t actorHandle;
    float angle;
    uint8_t flags;
};

bool BGSLoadGameBuffer_LoadFormID(void* reader, uint32_t* actorHandle);
void AITimeStamp_LoadGame(float* angle, void* reader);
void BGSLoadGameBuffer_LoadDataEndian(void* reader, void* destination, uint32_t size, uint32_t elementSize);

// src: REASONED reads an actor handle, an angle and a trailing byte.
void ReadActorRecordFields(ActorRecordFields* record, void* reader) {
    BGSLoadGameBuffer_LoadFormID(reader, &record->actorHandle);
    AITimeStamp_LoadGame(&record->angle, reader);
    BGSLoadGameBuffer_LoadDataEndian(reader, &record->flags, 1, 1);
}
}   // namespace f4m_140029fb0

// @f4 0x14002a000
// BGSSceneFillerSingleton::RegisterSceneFiller   bgsscenefiller.cpp:65
namespace f4m_14002a000 {
// Does nothing (an empty override or callback).
void BGSSceneFillerSingleton_RegisterSceneFiller()
{
}
}   // namespace f4m_14002a000

// @f4 0x14002a010
// BGSSceneFillerSingleton::UnRegisterSceneFiller   bgsscenefiller.cpp:88
namespace f4m_14002a010 {
struct ActorHandle_14002a010
{
    uint32_t value;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return (T*)this->data; }
    uint32_t Find(const ActorHandle_14002a010& h) const
    {
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < size && index == 0xffffffff; ++i)
            if (GetData()[i].hActor.value == h.value)
                index = i;
        return index;
    }
};

struct BGSSceneFillerData_14002a010
{
    ActorHandle_14002a010 hActor;
    uint32_t unk04;
    bool bFlag;
};

struct BGSSceneFillerMatchFunctor_14002a010
{
};

class Actor;

class BGSSceneFillerSingleton
{
public:
    void UnRegisterSceneFiller(Actor& arActor);

    uint64_t unk00;
    BSTArray<BGSSceneFillerData_14002a010, BSTArrayHeapAllocator> SceneFillers;
};

ActorHandle_14002a010* Actor_GetActorHandle(Actor* actor, ActorHandle_14002a010* result);
uint32_t RemoveAllEqual_f(BSTArray<BGSSceneFillerData_14002a010, BSTArrayHeapAllocator>* array,
    const ActorHandle_14002a010* handle, const BGSSceneFillerMatchFunctor_14002a010* functor);

// src: PC_PDB_2019 0x14002a010
void BGSSceneFillerSingleton::UnRegisterSceneFiller(Actor& arActor)
{
    ActorHandle_14002a010 hActor;
    Actor_GetActorHandle(&arActor, &hActor);
    uint32_t index = SceneFillers.Find(hActor);
    if (index != 0xffffffff && !SceneFillers.GetData()[index].bFlag)
    {
        BGSSceneFillerMatchFunctor_14002a010 functor;
        RemoveAllEqual_f(&SceneFillers, &hActor, &functor);
    }
}
}   // namespace f4m_14002a010

// @f4 0x14002a210
// BGSSceneFillerSingleton::SaveGame   bgsscenefiller.cpp:145
namespace f4m_14002a210 {
// rewrite: select (insights buffy-p48)

// src: PC_PDB_2019 0x14002a210 (declaration types; members are read and written at byte offsets)

void BGSSceneFillerData_SaveGame(uint8_t*, uint8_t*);
void BGSSaveGameBuffer_SaveVariableSizedValue(uint8_t*, uint32_t);

void BGSSceneFillerSingleton_SaveGame(uint8_t* self, uint8_t* a1)
{
    uint32_t v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    v0 = ((((uint64_t)(self + 0x8) != (uint64_t)0)) ? (*(uint32_t*)(self + 0x18)) : (0));
    v1 = ((((uint64_t)(self + 0x8) != (uint64_t)0)) ? ((self + 0x8)) : (0));
    BGSSaveGameBuffer_SaveVariableSizedValue(a1, v0);
    if ((v0 != 0)) {
        v2 = 0;
        v3 = (uint64_t)v0;
        do {
            BGSSceneFillerData_SaveGame((uint8_t*)(*(uint64_t*)(v1) + v2), a1);
            v2 = (v2 + (uint64_t)0xc);
            v3 = (v3 - (uint64_t)1);
        } while ((v3 != (uint64_t)0));
        v4 = v2;
        v5 = v3;
    } else {
        v4 = 0;
        v5 = 0;
    }
}
}   // namespace f4m_14002a210

// @f4 0x14002a290
// BGSSceneFillerSingleton::LoadGame   bgsscenefiller.cpp:154
namespace f4m_14002a290 {
// An untyped handle to a reference.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

// A typed handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

class Actor;

// A save game being read.  src: f4decomp_symbols.json (BGSLoadGameBuffer members)
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
    uint32_t LoadVariableSizedValue();

    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

// A point in game time.  src: PC_PDB_2019 AITimeStamp
class AITimeStamp {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fTimeStamp;
};

// An actor that fills a scene, and when it was last seen.  src: PC_PDB_2019 BGSSceneFillerData
class BGSSceneFillerData {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadFormID(hActor);
        LastOnScreenTime.LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&bSuspended, sizeof(bSuspended), sizeof(bSuspended));
    }

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    AITimeStamp LastOnScreenTime;
    bool bSuspended;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout), f4decomp_symbols.json (BSTArray::SetSize)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t auiSize);

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    void Clear()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

// The singleton bases.  src: RTTI (BSTSingletonSDM, BSTSingletonSDMBase, BSTSDMTraits, BSTSingletonSDMOpStaticBuffer)
template <class T>
struct BSTSingletonSDMOpStaticBuffer {
};

template <class T, class Op>
struct BSTSDMTraits {
};

template <class Traits, class Op>
struct BSTSingletonSDMBase : Traits, Op {
};

template <class T, template <class> class Op>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> >, Op<T> > {
};

// The actors that fill scenes.  src: PC_PDB_2019 BGSSceneFillerSingleton
class BGSSceneFillerSingleton : public BSTSingletonSDM<BGSSceneFillerSingleton, BSTSingletonSDMOpStaticBuffer> {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator> SceneFillers;
};

// Reads the scene fillers from a save game, then drops them again.  src: PC_PDB_2019 0x14002a290
void BGSSceneFillerSingleton::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    SceneFillers.SetSize(count);
    for (uint32_t i = 0; i < count; ++i) {
        SceneFillers[i].LoadGame(apLoadGameBuffer);
    }
    SceneFillers.Clear();
}
}   // namespace f4m_14002a290

// @f4 0x14002a350
// BGSSceneFillerSingleton::Revert   bgsscenefiller.cpp:165
namespace f4m_14002a350 {
extern "C" void BGSSceneFillerSingleton_Revert(void* self)
{
    BSTArrayHeapAllocator* allocator =
        reinterpret_cast<BSTArrayHeapAllocator*>(static_cast<char*>(self) + 8);

    if (allocator->data) {
        allocator->Deallocate();
        reinterpret_cast<BSTArrayBase*>(allocator + 1)->size = 0;
    }
}
}   // namespace f4m_14002a350

// @f4 0x14002a390
// <lambda_5b6b5f4818eed01a46822133d910f8fb>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14002a390 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_5b6b5f48_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14002a390

// @f4 0x14002a410
// <lambda_213b2b6f2e5db194b525c789d7c4dbdf>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14002a410 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_213b2b6f_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14002a410

// @f4 0x14002a4a0
// <lambda_98a9c93ddb01847b03419205f7f18879>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14002a4a0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_98a9c93d_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14002a4a0

// @f4 0x14002a4c0
// <lambda_98a9c93ddb01847b03419205f7f18879>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14002a4c0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_98a9c93d(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14002a4c0

// @f4 0x14002a510
// <lambda_d1be490643bfbc20cc5533bc6777a41c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14002a510 {
struct ResourceStreamEntry {
    char pad00[0xc];
    volatile uint32_t stateFlags;

    uint32_t GetState() const { return stateFlags & 0x70000000; }
};

extern char* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* queue, ResourceStreamEntry* entry);

struct ResourceStreamRequeueFunctor {
    bool operator()(ResourceStreamEntry** entryRef);
};

// src: reasoned name (requeues an entry whose state is 1 or 2)
bool ResourceStreamRequeueFunctor::operator()(ResourceStreamEntry** entryRef)
{
    ResourceStreamEntry* entry = *entryRef;
    char* manager = DAT_1438ccfd0;
    uint32_t state = entry->GetState();
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, entry);
        entry->GetState(); // the state is re-read after requeueing
    }
    return true;
}
}   // namespace f4m_14002a510

// @f4 0x14002a560
// <lambda_d1be490643bfbc20cc5533bc6777a41c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14002a560 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d1be4906(ManagedObject* const& object)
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
}   // namespace f4m_14002a560

// @f4 0x14002a5c0
// Find<BGSSceneFillerData,BGSSceneFillerData::MatchFunctor,BSTArrayHeapAllocator,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >   bstarrayalg.h:197
namespace f4m_14002a5c0 {
// src: Fallout 4 1.10.163 disassembly
uint32_t FindArrayElementByFirstWord(const BSTArrayHeapAllocator* allocator,
                                    const uint32_t* key, uint32_t index)
{
    const uint32_t size = reinterpret_cast<const BSTArrayBase*>(allocator + 1)->size;
    uint32_t result = UINT32_MAX;

    for (; index < size && result == UINT32_MAX; ++index)
    {
        const uint32_t* words = static_cast<const uint32_t*>(allocator->data);
        if (words[static_cast<size_t>(index) * 3] == *key)
            result = index;
    }

    return result;
}
}   // namespace f4m_14002a5c0

// @f4 0x14002a610
// RemoveAllEqual<BGSSceneFillerData,BGSSceneFillerData::MatchFunctor,BSTArrayHeapAllocator,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >   bstarrayalg.h:428
namespace f4m_14002a610 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class Actor;

class BGSSceneFillerData {
public:
    struct MatchFunctor {
        bool operator()(const BGSSceneFillerData& arData, const BSPointerHandle<Actor>& arHandle) const {
            return arData.hActor.uiHandle == arHandle.uiHandle;
        }
    };

    BSPointerHandle<Actor> hActor;   // name is a guess
    uint32_t uiUnknown04;            // meaning unknown
    uint32_t uiUnknown08;            // meaning unknown
};

template<class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* entry) : pEntry(entry) {}
    bool operator!=(const BSTArrayIterator& rhs) const { return pEntry != rhs.pEntry; }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }

    T* pEntry;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(data); }

    BSTArrayIterator<T> begin() { return size == 0 ? 0 : GetData(); }
    BSTArrayIterator<T> end() { return size == 0 ? 0 : GetData() + size; }

    BSTArrayIterator<T> IteratorAt(unsigned int index) {
        return size == 0 ? 0 : GetData() + index;
    }

    unsigned int IndexOf(BSTArrayIterator<T> item) {
        return static_cast<unsigned int>(item.pEntry - GetData());
    }

    void Remove(unsigned int index, unsigned int count) {
        if (count == size) {
            if (GetData())
                size = 0;
        } else {
            unsigned int trailingCount = size - index - count;
            MoveItems(GetData(), index, index + count, trailingCount, sizeof(T));
            size -= count;
        }
    }
};

// src: PC_PDB_2019 0x14002a610
template<class T, class Functor, class Allocator, class Value>
unsigned int RemoveAllEqual(BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor)
{
    unsigned int originalSize = arArray.size;
    for (BSTArrayIterator<T> item = arArray.begin(); item != arArray.end();) {
        if (arFunctor(*item, arValue)) {
            unsigned int index = arArray.IndexOf(item);
            arArray.Remove(index, 1);
            item = arArray.IteratorAt(index);
        } else
            ++item;
    }
    return originalSize - arArray.size;
}

template unsigned int RemoveAllEqual<BGSSceneFillerData, BGSSceneFillerData::MatchFunctor, BSTArrayHeapAllocator,
    BSPointerHandle<Actor> >(BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>&, const BSPointerHandle<Actor>&,
    const BGSSceneFillerData::MatchFunctor&);
}   // namespace f4m_14002a610

// @f4 0x14002a810
// BSTArray<BGSSceneFillerData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14002a810 {
struct BGSSceneFillerData;  // BGSSceneFillerData

// BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>
struct BGSSceneFillerDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSSceneFillerDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14002a810

// @f4 0x14002a840
// BSTArray<BGSSceneFillerData,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_14002a840 {
struct ObjectHandle {
    unsigned int value;
    ObjectHandle(const ObjectHandle& other) : value(other.value) {}
};
extern ObjectHandle BSUntypedPointerHandle_hNull;

class BGSSceneFillerData {
    ObjectHandle handle;
    float value;
    bool active;

public:
    BGSSceneFillerData() : handle(BSUntypedPointerHandle_hNull), value(0.0f), active(false) {}
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x14002a840
void BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>::ConstructDefaultItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    BGSSceneFillerData* next = static_cast<BGSSceneFillerData*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        new (next + i) BGSSceneFillerData;
}
}   // namespace f4m_14002a840

// @f4 0x14002a880
// BSTArray<BGSSceneFillerData,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14002a880 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_14002a880

// @f4 0x14002a890
// AITimeStamp::ElapsedTime   aitimer.h:78
namespace f4m_14002a890 {
struct Object;

struct Object
{
	float f0;
};

extern float AITimer_fTimer;

float AITimeStamp_ElapsedTime(Object* apThis)
{

	return AITimer_fTimer - apThis->f0;
}
}   // namespace f4m_14002a890

// @f4 0x14002a8a0
// BSTArray<BGSSceneFillerData,BSTArrayHeapAllocator>::GetIndex   bstarray.inl:865
namespace f4m_14002a8a0 {
int64_t FUN_0(const int64_t* first, const int64_t* last)
{
    return (*last - *first) / 12;
}
}   // namespace f4m_14002a8a0

// @f4 0x14002a8d0
// Actor::GetWasInFrustum   actor.h:755
namespace f4m_14002a8d0 {
struct Obj {
    char m_pad_0x0[0x2d0];
    unsigned m_value;
};

unsigned Actor_GetWasInFrustum(Obj* self) { return (self->m_value >> 21) & 1; }
}   // namespace f4m_14002a8d0

// @f4 0x14002a8e0
// BSTArray<BGSSceneFillerData,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14002a8e0 {
struct BGSSceneFillerData;  // BGSSceneFillerData

// BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>
struct BGSSceneFillerDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSSceneFillerDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 12  /* sizeof(BGSSceneFillerData) */);
}
}   // namespace f4m_14002a8e0

// @f4 0x14002a910
// BSTArray<BGSSceneFillerData,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_14002a910 {
struct Array12 : BSTArrayHeapAllocator, BSTArrayBase
{
};

void BSTArray_Remove(Array12* array, uint32_t index, uint32_t count)
{
    if (count == array->size) {
        if (array->data)
            array->size = 0;
    } else {
        array->MoveItems(array->data, index, index + count,
                         array->size - index - count, 12);
        array->size -= count;
    }
}
}   // namespace f4m_14002a910

// @f4 0x14002a970
// BSTArray<BGSSceneFillerData,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_14002a970 {
struct BGSSceneFillerData_14002a970
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct BSTArrayIterator_14002a970
{
    explicit BSTArrayIterator_14002a970(BGSSceneFillerData_14002a970* p) : ptr(p) {}
    BSTArrayIterator_14002a970(const BSTArrayIterator_14002a970& other) : ptr(other.ptr) {}
    BGSSceneFillerData_14002a970* ptr;
};

struct BSTArray_14002a970
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BSTArrayIterator_14002a970 BSTArray_RemoveAt(BSTArrayIterator_14002a970 aWhere);
};

BSTArrayIterator_14002a970 BSTArray_14002a970::BSTArray_RemoveAt(BSTArrayIterator_14002a970 aWhere)
{
    BSTArrayIterator_14002a970 where(aWhere);
    BGSSceneFillerData_14002a970*& pos = where.ptr;
    BGSSceneFillerData_14002a970* data = (BGSSceneFillerData_14002a970*)allocator.data;
    uint32_t index = (uint32_t)(pos - data);
    if (base.size == 1) {
        if (allocator.data)
            base.size = 0;
    } else {
        base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, 12);
        base.size--;
    }
    if (base.size == 0)
        return BSTArrayIterator_14002a970(0);
    return BSTArrayIterator_14002a970((BGSSceneFillerData_14002a970*)allocator.data + index);
}
}   // namespace f4m_14002a970

// @f4 0x14002aa30
// BSTArray<BGSSceneFillerData,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_14002aa30 {
struct BGSSceneFillerData;  // BGSSceneFillerData
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>
struct BGSSceneFillerDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool BGSSceneFillerDataArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 12  /* sizeof(BGSSceneFillerData) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 12  /* sizeof(BGSSceneFillerData) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14002aa30

// @f4 0x1429a2090
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429a20a0 {
extern unsigned char DAT_1438cd038[];   // registration table base

void destroy_HandleEntries();
void atexit_f(void* handler);

// Clears the pointer column of the registration table, then registers the
// table's handler with the companion block.
void init_HandleEntries()
{
    int count = 0x1FFFFF;
    void** slot = reinterpret_cast<void**>(DAT_1438cd038);

    for (; count >= 0; --count) {
        *slot = NULL;
        slot += 2;
    }

    atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429a20a0

// @f4 0x1429a20c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429a20d0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429a20d0

// @f4 0x1429a20d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429a20e0 {
void destroy_MaxKeyValue();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429a20e0

// @f4 0x1429a20e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429a20f0 {
void destroy_MaxKeyValue_2();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_2()
{
    return atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429a20f0

// @f4 0x1429a20f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429a2100 {
void destroy_MaxKeyValue_3();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_3()
{
    return atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429a2100

// @f4 0x1429a2100
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429a2110 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429a2110

// @f4 0x1429a2120
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429a2130 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429a2130

// @f4 0x1429a2140
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429a2150 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429a2150

// @f4 0x1429a2150
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429a2160 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429a2160

// @f4 0x1429a2170
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429a2180 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429a2180

// @f4 0x1429a2190
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429a21a0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429a21a0

// @f4 0x1429a21b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429a21c0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429a21c0

// @f4 0x1429a21d0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429a21e0 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458cec04;
extern "C" float DAT_1458cec08;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458cec04 = v;
    DAT_1458cec08 = v;
}
}   // namespace f4m_1429a21e0

// @f4 0x1429a2200
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429a2210 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458cebf4;
extern "C" float DAT_1458cebf8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458cebf4 = v;
    DAT_1458cebf8 = v;
}
}   // namespace f4m_1429a2210

// @f4 0x142b52440
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b52450 {
struct ReferenceCount;
struct ReferenceMethods
{
    void (*Destroy)(ReferenceCount*);
    void (*DeleteThis)(ReferenceCount*);
};

struct ReferenceCount
{
    ReferenceMethods* methods;
    long packedCount;
};

struct HandleEntry
{
    ReferenceCount* object;
    uint32_t handle;
    uint32_t nextFree;
};

static const int32_t handleCapacity = 0x200000;
extern HandleEntry DAT_1458cd038[];

void destroy_HandleEntries()
{
    int32_t remaining = handleCapacity - 1;
    uintptr_t entry = reinterpret_cast<uintptr_t>(DAT_1458cd038);
    do
    {
        entry -= sizeof(HandleEntry);
        ReferenceCount* object = reinterpret_cast<HandleEntry*>(entry)->object;
        if (object && !(_InterlockedDecrement(&object->packedCount) & 0x3ff))
            object->methods->DeleteThis(object);
    }
    while (--remaining >= 0);
}
}   // namespace f4m_142b52450

// @f4 0x142b524a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b524b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b524b0

// @f4 0x142b524b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b524c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b524c0

// @f4 0x142b524c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b524d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b524d0
