#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include "BSFixedString.h"
#include <new>
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include <cstdint>
#include <stddef.h>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140628340
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::TopicResultCallBack>::ConcreteEventCallbackFactory<`anonymous namespace'::TopicResultCallBack>   tesobjectrefr_events.h:92
namespace f4m_140628350 {
// The callback factory object starts with its dispatch table, then a fixed-size
// name buffer, then a single owner link.
struct TopicCallbackFactory {
    void* dispatch;          // +0x00
    char name[0x50];         // +0x08
    void* owner;             // +0x58
};

extern "C" char DAT_142cbe128[];
extern "C" void REFREventCallbacks_IEventCallbackFactory_RegisterFactory(void*);

TopicCallbackFactory* REFREventCallbacks_ConcreteEventCallbackFactory_ctor(TopicCallbackFactory* self, const char* source) {
    self->owner = 0;
    self->dispatch = DAT_142cbe128;
    strncpy_s((char*)self->name, sizeof(self->name), source, sizeof(self->name) - 1);
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(self);
    return self;
}
}   // namespace f4m_140628350

// @f4 0x140629350
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::TopicResultCallBack>::~ConcreteEventCallbackFactory<`anonymous namespace'::TopicResultCallBack>   tesobjectrefr_events.h:96
namespace f4m_140629360 {
extern void* DAT_142cbe128[];
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* apThis);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* apThis);

void REFREventCallbacks_ConcreteEventCallbackFactory_dtor(void** apThis)
{
	*apThis = DAT_142cbe128;
	REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(apThis);
	REFREventCallbacks_IEventCallbackFactory_dtor(apThis);
}
}   // namespace f4m_140629360
