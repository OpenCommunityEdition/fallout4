#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include "Actor.h"
#include "ActorValue.h"
#include "BSIntrusiveRefCounted.h"

// @f4 0x140c5f9a0
// <lambda_a18914ab7815ab49d6030069d0bac1ba>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c5f9b0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a18914ab_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5f9b0

// @f4 0x140c5fb50
// <lambda_aeed3b54c1ca09042a0889ee48533470>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c5fb60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_aeed3b54_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c5fb60

// @f4 0x140c5fc00
// ImmunityEffect::ImmunityEffect   immunityeffect.cpp:34
namespace f4m_140c5fc10 {
void ValueModifierEffect_ctor();
char* ActiveEffect_QEffectSetting(char*);
extern char DAT_142d2f668[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* ImmunityEffect_ctor(char* arg0)
{
    ValueModifierEffect_ctor();
    *reinterpret_cast<char**>(arg0) = DAT_142d2f668;
    char* result2 = ActiveEffect_QEffectSetting(arg0);
    char* value3 = *reinterpret_cast<char**>((result2 + 0x78));
    if (value3 != 0) {
        uint8_t value4 = *reinterpret_cast<uint8_t*>((value3 + 0x1A));
        if (value4 == 0xC) {
            char* value5 = *reinterpret_cast<char**>((value3 + 0x20));
            *reinterpret_cast<char**>((arg0 + 0x98)) = value5;
        }
    }
    return arg0;
}
}   // namespace f4m_140c5fc10

// @f4 0x140c5fc60
// ImmunityEffect::`scalar deleting destructor'
namespace f4m_140c5fc70 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ImmunityEffect;

void ActiveEffect_dtor(ImmunityEffect* object);  // ImmunityEffect's destructor

// src: RTTI (slot 0 of ImmunityEffect's vtable, .?AVImmunityEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ImmunityEffect* object, unsigned int flags)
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
}   // namespace f4m_140c5fc70

// @f4 0x140c5fcc0
// ImmunityEffect::Instantiate   immunityeffect.cpp:50
namespace f4m_140c5fcd0 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142d2f668[];
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall ValueModifierEffect_ctor(void* mem, void* a, void* b, void* c);
struct Setting_140c5fcd0* __fastcall ActiveEffect_QEffectSetting(void* obj);
}

struct Form_140c5fcd0 {
    uint8_t pad00[0x1a];
    uint8_t formType;
    uint8_t pad1b[5];
    uint64_t f20;
};

struct Setting_140c5fcd0 {
    uint8_t pad00[0x78];
    Form_140c5fcd0* form;
};

struct AutoTag_140c5fcd0 {
    uint32_t prev;
    AutoTag_140c5fcd0(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~AutoTag_140c5fcd0() { etMemContextS = prev; }
};

struct Effect_140c5fcd0 {
    void* vtbl;
    uint8_t pad08[0x90];
    uint64_t f98;
};

// Allocates and initializes an active effect instance under guarded TLS tag 0x5c.
// src: PC_PDB_2019 0x140c5fcd0
void* CreateEffect_140c5fcd0(void* a, void* b, void* c) {
    AutoTag_140c5fcd0 guard(0x5c);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Effect_140c5fcd0* obj = reinterpret_cast<Effect_140c5fcd0*>(MemoryManager_Allocate(DAT_1438cc980, 0xa8, 0, false));
    if (obj) {
        ValueModifierEffect_ctor(obj, a, b, c);
        obj->vtbl = DAT_142d2f668;
        Form_140c5fcd0* form = ActiveEffect_QEffectSetting(obj)->form;
        if (form && form->formType == 0xc) {
            obj->f98 = form->f20;
        }
        return obj;
    }
    return 0;
}
}   // namespace f4m_140c5fcd0

// @f4 0x142a96270
// `anonymous namespace'::`dynamic initializer for 'immunityRegistrar''   immunityeffect.cpp:59
namespace f4m_142a96280 {
extern unsigned char DAT_145a6a3c0[];

void ActiveEffect_CheckTargetActorsOnly();
void ImmunityEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_immunityRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a3c0, 46, ImmunityEffect_Instantiate, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace f4m_142a96280
