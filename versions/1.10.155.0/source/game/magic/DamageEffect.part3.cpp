#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x140c598f0
// <lambda_b8a964edfabe1efe5689aa8afab6eda2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c59900 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b8a964ed_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c59900

// @f4 0x140c59aa0
// <lambda_07af6b5c3e293f9a86e2b19a310ad2cc>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c59ab0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c59ab0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c59ab0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c59ab0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c59ab0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_07af6b5c_op_call(void* context, Entry140c59ab0** item)
{
    EntryManager140c59ab0* manager = DAT_1458cd0a0;
    Entry140c59ab0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c59ab0

// @f4 0x140c59b50
// DamageEffect::DamageEffect   damageeffect.cpp:34
namespace f4m_140c59b60 {
char* BSTSingletonImplicit_QInstance();
void ValueModifierEffect_ctor(char*, char*, char*, char*, char*);
extern char DAT_142d2e358[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* DamageEffect_ctor(char* arg0, char* arg1, char* arg2, char* arg3)
{
    char* result1 = BSTSingletonImplicit_QInstance();
    char* value2 = *reinterpret_cast<char**>((result1 + 0xD8));
    ValueModifierEffect_ctor(arg0, arg1, arg2, arg3, value2);
    *reinterpret_cast<char**>(arg0) = DAT_142d2e358;
    return arg0;
}
}   // namespace f4m_140c59b60

// @f4 0x140c59bd0
// DamageEffect::`scalar deleting destructor'
namespace f4m_140c59be0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class DamageEffect;

void ActiveEffect_dtor(DamageEffect* object);  // DamageEffect's destructor

// src: RTTI (slot 0 of DamageEffect's vtable, .?AVDamageEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DamageEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c59be0

// @f4 0x142a951a0
// `anonymous namespace'::`dynamic initializer for 'damageRegistrar''   damageeffect.cpp:89
namespace f4m_142a951b0 {
extern unsigned char DAT_145a6a0f0[];

void DamageEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void ValueModifierEffect_CheckTarget();

void init_damageRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a0f0, 45, DamageEffect_Instantiate, 0, ValueModifierEffect_CheckTarget);
}
}   // namespace f4m_142a951b0
