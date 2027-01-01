#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <windows.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "NiRefObject.h"

// @f4 0x140c57110
// CloakEffect::CloakEffect   cloakeffect.cpp:44
namespace f4m_140c57120 {
struct Object
{
	void** pVtable;
	char pad08[0x90];
	unsigned __int64 uiValue;
};
extern void* DAT_142d2daf8[];
void ActiveEffect_ctor(Object* apThis);

Object* CloakEffect_ctor(Object* apThis)
{
	ActiveEffect_ctor(apThis);
	apThis->pVtable = DAT_142d2daf8;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_140c57120

// @f4 0x140c57150
// CloakEffect::Instantiate   cloakeffect.cpp:53
namespace f4m_140c57160 {
struct MemoryManager {
    void* Allocate(size_t size, uint32_t align, bool aligned) throw();
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142d2daf8[];
extern __declspec(thread) int etMemContextS;
void ActiveEffect_ctor(void*, void*, void*, void*) throw();
void MemoryManager_UpdateInitState(void*, void*) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

void* CloakEffect_Instantiate(void* actor, void* magicItem, void* effectItem)
{
    ContextGuard guard(0x5c);
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* obj = DAT_1438cc980.Allocate(0xa0, 0, false);
    if (obj)
    {
        ActiveEffect_ctor(obj, actor, magicItem, effectItem);
        *(void**)((uint8_t*)obj + 0x98) = 0;
        ((void**)obj)[0] = (void*)DAT_142d2daf8;
        return obj;
    }
    return obj;
}
}   // namespace f4m_140c57160

// @f4 0x140c57220
// CloakEffect::Start   cloakeffect.cpp:62
namespace f4m_140c57230 {
class CloakEffect;

// src: RTTI (slot 22 of CloakEffect's vtable); the function's name is not known. It does nothing (an empty virtual function).
void CloakEffect_Start(CloakEffect* object)
{
}
}   // namespace f4m_140c57230

// @f4 0x140c57230
// CloakEffect::Update   cloakeffect.cpp:69
namespace f4m_140c57240 {
// Updates the cloak: once the tick count reaches the next check time at +0x98, it looks for targets.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (ActiveEffect; BSIntrusiveRefCounted at +8)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    unsigned char unknown008[0x8];
};

// src: RTTI (CloakEffect); the check time is named in our own words
class CloakEffect : public ActiveEffect
{
public:
    void CloakEffect_Update(float elapsed);   // the cloak's Update
    void CloakEffect_FindTargets(float elapsed);   // looks for targets

    unsigned char unknown010[0x88];
    ULONGLONG nextCheckTick;   // 098
};

void CloakEffect::CloakEffect_Update(float elapsed)
{
    if (GetTickCount64() >= nextCheckTick)
        CloakEffect_FindTargets(elapsed);
}
}   // namespace f4m_140c57240

// @f4 0x140c57680
// <lambda_e91a370d58413ae98416f581f8fda18f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c57690 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e91a370d_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c57690

// @f4 0x140c57780
// <lambda_adf91ab5738386da839d4593378ff81d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c57790 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_adf91ab5_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c57790

// @f4 0x140c57810
// <lambda_ec34e0b99db4080a736007681d56a41a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c57820 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_ec34e0b9_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c57820

// @f4 0x140c57830
// <lambda_ec34e0b99db4080a736007681d56a41a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c57840 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_ec34e0b9(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c57840

// @f4 0x140c57930
// <lambda_27489beb0928a4b209b4ecf3c22a0910>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c57940 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_27489beb_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c57940

// @f4 0x140c57c20
// CloakEffect::`scalar deleting destructor'
namespace f4m_140c57c30 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CloakEffect;

void ActiveEffect_dtor(CloakEffect* object);  // CloakEffect's destructor

// src: RTTI (slot 0 of CloakEffect's vtable, .?AVCloakEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CloakEffect* object, unsigned int flags)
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
}   // namespace f4m_140c57c30

// @f4 0x140c57c80
// `anonymous namespace'::CloakEffectCallbackFunctor::`scalar deleting destructor'
namespace f4m_140c57c90 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct CloakEffectCallbackFunctor;

void MagicTarget_IPostCreationModification_dtor(CloakEffectCallbackFunctor* object);  // CloakEffectCallbackFunctor's destructor

// src: RTTI (slot 0 of CloakEffectCallbackFunctor's vtable, .?AUCloakEffectCallbackFunctor@?A0x917278aa@@ (in an anonymous namespace in the original): its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CloakEffectCallbackFunctor* object, unsigned int flags)
{
    MagicTarget_IPostCreationModification_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c57c90

// @f4 0x140c57ce0
// MagicTarget::IPostCreationModification::`scalar deleting destructor'
namespace f4m_140c57cf0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MagicTarget_IPostCreationModification_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MagicTarget_IPostCreationModification_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MagicTarget_IPostCreationModification_dtor(apArg1, apArg2);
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
}   // namespace f4m_140c57cf0

// @f4 0x140c57e70
// `anonymous namespace'::CloakEffectCallbackFunctor::ModifyActiveEffect   cloakeffect.cpp:80
namespace f4m_140c57e80 {
void ActiveEffect_EnableAudioVisuals(char*, uint32_t);
void ActiveEffect_Adjust(char*, float, uint32_t);
extern float DAT_142c48d60;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void CloakEffectCallbackFunctor_ModifyActiveEffect(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
        if (value2 != value1) {
            ActiveEffect_EnableAudioVisuals(arg1, 0);
        }
        float value5 = DAT_142c48d60;
        ActiveEffect_Adjust(arg1, value5, 0);
    }
}
}   // namespace f4m_140c57e80

// @f4 0x142a94930
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a94940 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a94940

// @f4 0x142a94990
// `anonymous namespace'::`dynamic initializer for 'cloakRegistrar''   cloakeffect.cpp:36
namespace f4m_142a949a0 {
extern unsigned char DAT_145a69fc0[];

void CloakEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, int64_t);

void init_cloakRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a69fc0, 35, CloakEffect_Instantiate, 0, 0);
}
}   // namespace f4m_142a949a0

// @f4 0x142a949c0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a949d0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a949d0

// @f4 0x142a94ab0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a94ac0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a69fe4;
extern float DAT_145a69fe8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a69fe4 = fBS2HkScaleSC_f;
	DAT_145a69fe8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a94ac0

// @f4 0x142a94ae0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a94af0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a69fd4;
extern float DAT_145a69fd8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a69fd4 = fHk2BSScaleSC;
	DAT_145a69fd8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a94af0

// @f4 0x142bd4a80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd4a90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd4a90
