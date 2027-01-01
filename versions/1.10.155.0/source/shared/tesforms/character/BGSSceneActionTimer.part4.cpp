#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <type_traits>
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <memory>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x14059de30
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::SceneActionResultsCallBack>::ConcreteEventCallbackFactory<`anonymous namespace'::SceneActionResultsCallBack>   tesobjectrefr_events.h:92
namespace f4m_14059de40 {
extern "C" void* DAT_142cb7c48;
extern "C" __declspec(dllimport) int __cdecl strncpy_s(char* dest, size_t destSize, const char* src, size_t count);
extern "C" void REFREventCallbacks_IEventCallbackFactory_RegisterFactory(void* self);

struct SceneActionResultsCallBack_14059de40 {
    void* vtable;
    char name[0x50];
    uint64_t unk58;
};

extern "C" SceneActionResultsCallBack_14059de40* REFREventCallbacks_ConcreteEventCallbackFactory_ctor(SceneActionResultsCallBack_14059de40* self, const char* src)
{
    self->unk58 = 0;
    self->vtable = &DAT_142cb7c48;
    strncpy_s(self->name, 0x50, src, 0x4F);
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(self);
    return self;
}
}   // namespace f4m_14059de40

// @f4 0x14059e000
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::SceneActionResultsCallBack>::~ConcreteEventCallbackFactory<`anonymous namespace'::SceneActionResultsCallBack>   tesobjectrefr_events.h:96
namespace f4m_14059e010 {
extern void* DAT_142cb7c48[];
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* apThis);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* apThis);

void REFREventCallbacks_ConcreteEventCallbackFactory_dtor(void** apThis)
{
	*apThis = DAT_142cb7c48;
	REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(apThis);
	REFREventCallbacks_IEventCallbackFactory_dtor(apThis);
}
}   // namespace f4m_14059e010
