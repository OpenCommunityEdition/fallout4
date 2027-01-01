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
