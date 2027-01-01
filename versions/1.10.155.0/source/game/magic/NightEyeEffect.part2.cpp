#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "NiRefObject.h"
#include "BSPointerHandle.h"
#include "IAnimationGraphManagerHolder.h"
#include "BSExtraData.h"
#include "NiAVObject.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"

// @f4 0x140c76de0
// NightEyeEffect::NightEyeEffect   nighteyeeffect.cpp:40
namespace f4m_140c76df0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void ValueModifierEffect_ctor(ConstructedObject* object);

extern const char DAT_142d30a78;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* NightEyeEffect_ctor(ConstructedObject* object)
{
    ValueModifierEffect_ctor(object);
    object->vtable = &DAT_142d30a78;
    return object;
}
}   // namespace f4m_140c76df0

// @f4 0x140c76e10
// NightEyeEffect::Instantiate   nighteyeeffect.cpp:84
namespace f4m_140c76e20 {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d30a78[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ValueModifierEffect_ctor(void* mem, void* a, void* b, void* c);
}

struct _140c76e20_Tls {
    uint32_t prev;
    _140c76e20_Tls(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~_140c76e20_Tls() { etMemContextS = prev; }
};

struct _140c76e20_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c76e20(void* a, void* b, void* c) {
    _140c76e20_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c76e20_Obj* obj = (_140c76e20_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0xa8, 0, false);
    if (obj) {
        ValueModifierEffect_ctor(obj, a, b, c);
        obj->vtbl = DAT_142d30a78;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c76e20

// @f4 0x140c76ee0
// NightEyeEffect::Update   nighteyeeffect.cpp:62
namespace f4m_140c76ef0 {
void ValueModifierEffect_Update();

void NightEyeEffect_Update(void)
{
    ValueModifierEffect_Update();
    return;
}
}   // namespace f4m_140c76ef0

// @f4 0x140c76ef0
// NightEyeEffect::Start   nighteyeeffect.cpp:46
namespace f4m_140c76f00 {
struct Target_140c76f00;

struct Provider_140c76f00
{
    virtual void unk00();
    virtual void unk01();
    virtual Target_140c76f00* GetTarget(); // slot 2
};

struct Object_140c76f00
{
    Target_140c76f00* NightEyeEffect_Start();
    void              ValueModifierEffect_Start(); // refreshes the state

    uint8_t             unk00[0x58];
    Provider_140c76f00* provider; // 0x58
    uint8_t             unk60[0x20];
    float               scale;    // 0x80
};

// Resets the scale, refreshes, and returns the provider's target.
Target_140c76f00* Object_140c76f00::NightEyeEffect_Start()
{
    scale = 1.0f;
    ValueModifierEffect_Start();
    if (provider->GetTarget())
    {
        return provider->GetTarget();
    }
    return NULL;
}
}   // namespace f4m_140c76f00

// @f4 0x140c76f40
// NightEyeEffect::Finish   nighteyeeffect.cpp:69
namespace f4m_140c76f50 {
void ValueModifierEffect_Finish();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void NightEyeEffect_Finish(char* arg0)
{
    ValueModifierEffect_Finish();
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x58));
    char* value3 = *reinterpret_cast<char**>(value2);
    char* result4 = (*reinterpret_cast<char* (***)(char*)>(value2))[2](value2);
    if (result4 != 0) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x58));
        char* value6 = *reinterpret_cast<char**>(value5);
        (*reinterpret_cast<void (***)(char*)>(value5))[2](value5);
    }
}
}   // namespace f4m_140c76f50

// @f4 0x140c77010
// <lambda_2ecf57ab7a7428471dead5958b554609>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c77020 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_2ecf57ab_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c77020

// @f4 0x140c77170
// <lambda_2b6b1e876929a8d3ba38055436b7faae>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c77180 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_2b6b1e87_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c77180

// @f4 0x140c77190
// <lambda_2b6b1e876929a8d3ba38055436b7faae>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c771a0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_2b6b1e87(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c771a0

// @f4 0x140c771d0
// NightEyeEffect::`scalar deleting destructor'
namespace f4m_140c771e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NightEyeEffect;

void ActiveEffect_dtor(NightEyeEffect* object);  // NightEyeEffect's destructor

// src: RTTI (slot 0 of NightEyeEffect's vtable, .?AVNightEyeEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NightEyeEffect* object, unsigned int flags)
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
}   // namespace f4m_140c771e0

// @f4 0x142a97390
// `anonymous namespace'::`dynamic initializer for 'nighteyeRegistrar''   nighteyeeffect.cpp:30
namespace f4m_142a973a0 {
void ActiveEffectFactory_AutoAERegistrar_ctor(void* table, uint32_t id, void* first, void* unused, void* second);
void NightEyeEffect_Instantiate();
void ActiveEffect_CheckTargetActorsOnly();
extern char DAT_145a6ab08[];

// Registers entry 14 of the table at 0x145a6ab08 with its two handlers; runs once at startup.
void init_nighteyeRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6ab08, 14, NightEyeEffect_Instantiate, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace f4m_142a973a0
