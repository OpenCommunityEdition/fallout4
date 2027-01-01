#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include <float.h>
#include "BSScrapArray.h"
#include <cstdint>
#include <string.h>
#include "BSSpinLock.h"

// @f4 0x1406fc400
// BGSTypedItem<BGSProcedureSandboxExecState,IProcedureTreeExecState>::~BGSTypedItem<BGSProcedureSandboxExecState,IProcedureTreeExecState>
namespace f4m_1406fc410 {
// src: RTTI
class IProcedureTreeExecState
{
public:
    IProcedureTreeExecState() {}
    virtual ~IProcedureTreeExecState();

    void BGSTypedItem_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IProcedureTreeExecState::BGSTypedItem_dtor()
{
    this->IProcedureTreeExecState::IProcedureTreeExecState();
}
}   // namespace f4m_1406fc410

// @f4 0x1406fc8a0
// BGSTypedItem<BGSProcedureSandboxExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406fc8b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49808;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49808;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406fc8b0

// @f4 0x1406fc9a0
// BGSProcedureSandboxExecState::`scalar deleting destructor'
namespace f4m_1406fc9b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSProcedureSandboxExecState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureSandboxExecState_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSProcedureSandboxExecState_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406fc9b0
