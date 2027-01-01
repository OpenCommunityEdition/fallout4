#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <memory>
#include <string.h>
#include "BSSimpleList.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "BSTArray.h"

// @f4 0x1405a00a0
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::ScenePhaseResultsCallBack>::ConcreteEventCallbackFactory<`anonymous namespace'::ScenePhaseResultsCallBack>   tesobjectrefr_events.h:92
namespace f4m_1405a00b0 {
extern "C" void* DAT_142cb7de0;
extern "C" void* imp_strncpy_s;
extern "C" void REFREventCallbacks_IEventCallbackFactory_RegisterFactory(void* self);

struct Cls_1405a00b0 {
    void* vtable;
    char name[0x50];
    void* unk58;
};

extern "C" Cls_1405a00b0* REFREventCallbacks_ConcreteEventCallbackFactory_ctor(Cls_1405a00b0* self, const char* src)
{
    self->unk58 = nullptr;
    self->vtable = &DAT_142cb7de0;
    strncpy_s(self->name, 0x50, src, 0x4F);
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(self);
    return self;
}
}   // namespace f4m_1405a00b0

// @f4 0x1405a0270
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::ScenePhaseResultsCallBack>::~ConcreteEventCallbackFactory<`anonymous namespace'::ScenePhaseResultsCallBack>   tesobjectrefr_events.h:96
namespace f4m_1405a0280 {
extern void* DAT_142cb7de0[];
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* apThis);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* apThis);

void REFREventCallbacks_ConcreteEventCallbackFactory_dtor(void** apThis)
{
	*apThis = DAT_142cb7de0;
	REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(apThis);
	REFREventCallbacks_IEventCallbackFactory_dtor(apThis);
}
}   // namespace f4m_1405a0280
