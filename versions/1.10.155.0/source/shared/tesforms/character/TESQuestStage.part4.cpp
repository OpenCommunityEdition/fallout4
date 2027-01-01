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

// @f4 0x1405fa330
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::StageItemFinishedCallback>::ConcreteEventCallbackFactory<`anonymous namespace'::StageItemFinishedCallback>   tesobjectrefr_events.h:92
namespace f4m_1405fa340 {
uint64_t REFREventCallbacks_IEventCallbackFactory_RegisterFactory(uint64_t);

extern unsigned char DAT_142cbbd30[];

uint64_t REFREventCallbacks_ConcreteEventCallbackFactory_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cbbd30);
    static_cast<uint32_t>(strncpy_s(reinterpret_cast<char*>((arg1 + 8)), static_cast<size_t>(static_cast<uint32_t>(static_cast<uint64_t>(0x4f) + 0x1)), reinterpret_cast<const char*>(arg2), static_cast<size_t>(0x4f)));
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(arg1);
    return arg1;
}
}   // namespace f4m_1405fa340

// @f4 0x1405fa440
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::StageItemFinishedCallback>::~ConcreteEventCallbackFactory<`anonymous namespace'::StageItemFinishedCallback>   tesobjectrefr_events.h:96
namespace f4m_1405fa450 {
extern void* DAT_142cbbd30[];
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* apThis);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* apThis);

void REFREventCallbacks_ConcreteEventCallbackFactory_dtor(void** apThis)
{
	*apThis = DAT_142cbbd30;
	REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(apThis);
	REFREventCallbacks_IEventCallbackFactory_dtor(apThis);
}
}   // namespace f4m_1405fa450
