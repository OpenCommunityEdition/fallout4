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
