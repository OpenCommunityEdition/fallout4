#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <intrin.h>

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
