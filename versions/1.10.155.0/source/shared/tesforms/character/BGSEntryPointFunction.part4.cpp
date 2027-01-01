#include "f4_common.h"
#include <stdint.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include <stddef.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140562af0
// <lambda_ba46875e7112ed555beb59a6da35e91a>::operator()   bgsbasealias.h:166
namespace f4m_140562b00 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_ba46875e_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_140562b00

// @f4 0x140562b20
// <lambda_ba46875e7112ed555beb59a6da35e91a>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140562b30 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_ba46875e(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140562b30

// @f4 0x140563300
// BGSEntryPointFunctionDataBooleanGraphVariable::~BGSEntryPointFunctionDataBooleanGraphVariable
namespace f4m_140563310 {
// The engine memory manager with its one-time-init state.  src: reasoned name
extern "C" int32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* manager, int32_t* state);

// The vtable restored when the object is torn down.  src: reasoned name
extern "C" char DAT_142cb42d8[];

// An object owning one pointer that is released during teardown.
// src: reasoned name
struct Payload {
    void*   vtable;    // +0x00
    uint8_t pad08[0x10];
    void*   field18;   // +0x18
};

// Releases the owned pointer and restores the vtable.
// src: reasoned name
void BGSEntryPointFunctionDataBooleanGraphVariable_dtor(Payload* self)
{
    void* owned = self->field18;
    if (owned != NULL)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(owned, false);
        self->field18 = NULL;
    }

    self->vtable = DAT_142cb42d8;
}
}   // namespace f4m_140563310

// @f4 0x1405633b0
// BGSEntryPointFunctionDataText::~BGSEntryPointFunctionDataText
namespace f4m_1405633c0 {
struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
void BSFixedStringCS_dtor(void* apThis);
extern void* DAT_142cb42d8[];

void BGSEntryPointFunctionDataText_dtor(Object* apThis)
{
	BSFixedStringCS_dtor(&apThis->k18);
	apThis->pVtable = DAT_142cb42d8;
}
}   // namespace f4m_1405633c0

// @f4 0x140563470
// BGSEntryPointFunctionDataAVAndValue::`scalar deleting destructor'
namespace f4m_140563480 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cb42d8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSEntryPointFunctionDataAVAndValue_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cb42d8;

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
}   // namespace f4m_140563480

// @f4 0x1405634c0
// BGSEntryPointFunctionDataActivateChoice::`scalar deleting destructor'
namespace f4m_1405634d0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
extern void* DAT_142cb4498[];
void BSFixedStringCS_dtor(void* apThis);
extern void* DAT_142cb42d8[];

Object* BGSEntryPointFunctionDataActivateChoice_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142cb4498;
	BSFixedStringCS_dtor(&apThis->k18);
	apThis->pVtable = DAT_142cb42d8;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1405634d0

// @f4 0x140563530
// BGSEntryPointFunctionDataBooleanGraphVariable::`scalar deleting destructor'
namespace f4m_140563540 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSEntryPointFunctionDataBooleanGraphVariable_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSEntryPointFunctionDataBooleanGraphVariable_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSEntryPointFunctionDataBooleanGraphVariable_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140563540

// @f4 0x140563590
// BGSEntryPointFunctionDataLeveledList::`scalar deleting destructor'
namespace f4m_1405635a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cb42d8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSEntryPointFunctionDataLeveledList_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cb42d8;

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
}   // namespace f4m_1405635a0

// @f4 0x1405635e0
// BGSEntryPointFunctionDataOneValue::`scalar deleting destructor'
namespace f4m_1405635f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cb42d8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSEntryPointFunctionDataOneValue_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cb42d8;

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
}   // namespace f4m_1405635f0

// @f4 0x140563630
// BGSEntryPointFunctionDataSpellItem::`scalar deleting destructor'
namespace f4m_140563640 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cb42d8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSEntryPointFunctionDataSpellItem_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cb42d8;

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
}   // namespace f4m_140563640

// @f4 0x140563680
// BGSEntryPointFunctionDataText::`scalar deleting destructor'
namespace f4m_140563690 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
void BSFixedStringCS_dtor(void* apThis);
extern void* DAT_142cb42d8[];

Object* BGSEntryPointFunctionDataText_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	BSFixedStringCS_dtor(&apThis->k18);
	apThis->pVtable = DAT_142cb42d8;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140563690

// @f4 0x1405636f0
// BGSEntryPointFunctionDataTwoValue::`scalar deleting destructor'
namespace f4m_140563700 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cb42d8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSEntryPointFunctionDataTwoValue_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cb42d8;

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
}   // namespace f4m_140563700
