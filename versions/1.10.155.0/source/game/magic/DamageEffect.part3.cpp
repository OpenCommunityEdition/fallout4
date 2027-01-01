#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x140c59870
// <lambda_9cfa07d4ce88517cdacf6830eaab4ee2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c59880 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_9cfa07d4_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c59880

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

// @f4 0x140c59a50
// <lambda_ffd45cbf9f94db611b2661e8c04945ed>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c59a60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_ffd45cbf_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c59a60

// @f4 0x140c59a70
// <lambda_ffd45cbf9f94db611b2661e8c04945ed>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c59a80 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_ffd45cbf(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c59a80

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

// @f4 0x142a95140
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a95150 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a95150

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

// @f4 0x142a951d0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a951e0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a951e0

// @f4 0x142a951f0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a95200 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a95200

// @f4 0x142a95210
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a95220 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a95220

// @f4 0x142a95230
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a95240 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a95240

// @f4 0x142a95250
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a95260 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6a114;
extern float DAT_145a6a118;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6a114 = fBS2HkScaleSC_f;
	DAT_145a6a118 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a95260

// @f4 0x142a95280
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a95290 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6a104;
extern float DAT_145a6a108;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6a104 = fHk2BSScaleSC;
	DAT_145a6a108 = fHk2BSScaleSC;
}
}   // namespace f4m_142a95290

// @f4 0x142bd4d00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd4d10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd4d10
