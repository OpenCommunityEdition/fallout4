#include "f4_common.h"
#include <string.h>
#include "BSPointerHandle.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include <stdlib.h>
#include <emmintrin.h>

// @f4 0x1405f92a0
// TESQuestStageItem::LoadLogEntry   tesqueststage.cpp:310
namespace f4m_1405f92b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void BGSLocalizedStringDL_LoadChunk(void*);

void TESQuestStageItem_LoadLogEntry(Object* apArg1)
{
    BGSLocalizedStringDL_LoadChunk(&apArg1->m10);
}
}   // namespace f4m_1405f92b0

// @f4 0x1405fa7f0
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::StageItemFinishedCallback>::GetCallbackType   tesobjectrefr_events.h:104
namespace f4m_1405fa800 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405fa800

// @f4 0x1405fa810
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::StageItemFinishedCallback>::GetNext   tesobjectrefr_events.h:108
namespace f4m_1405fa820 {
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
}   // namespace f4m_1405fa820

// @f4 0x1405faac0
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::StageItemFinishedCallback>::SetNext   tesobjectrefr_events.h:115
namespace f4m_1405faad0 {
struct StateNode;

struct StateNodeDispatch
{
    void (*stateMethods[4])();
    void (*InheritState)(StateNode* replacement, StateNode* previous);
};

struct StateNode
{
    const StateNodeDispatch* dispatch;
};

struct StateOwner
{
    uint8_t ownerState[0x58];
    StateNode* current;

    void REFREventCallbacks_ConcreteEventCallbackFactory_SetNext(StateNode* replacement);
};

void StateOwner::REFREventCallbacks_ConcreteEventCallbackFactory_SetNext(StateNode* replacement)
{
    StateNode* previous = current;
    if (previous)
        replacement->dispatch->InheritState(replacement, previous);
    current = replacement;
}
}   // namespace f4m_1405faad0
