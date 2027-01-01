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

// @f4 0x140c57fd0
// CommandEffect::CommandEffect   commandeffect.cpp:34
namespace f4m_140c57fe0 {
struct Object
{
	void** pVtable;
	char pad08[0x90];
	volatile unsigned int uiValue;
};
extern void* DAT_142d2dd58[];
void ActiveEffect_ctor(Object* apThis);

Object* CommandEffect_ctor(Object* apThis)
{
	ActiveEffect_ctor(apThis);
	apThis->pVtable = DAT_142d2dd58;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_140c57fe0

// @f4 0x140c58010
// CommandEffect::~CommandEffect   commandeffect.cpp:39
namespace f4m_140c58020 {
extern void* DAT_142d2dd58[];
void ActiveEffect_ClearTarget(void* apThis);
void ActiveEffect_dtor(void* apThis);

void CommandEffect_dtor(void** apThis)
{
	*apThis = DAT_142d2dd58;
	ActiveEffect_ClearTarget(apThis);
	ActiveEffect_dtor(apThis);
}
}   // namespace f4m_140c58020

// @f4 0x140c58130
// CommandEffect::OnAdd   commandeffect.cpp:66
namespace f4m_140c58140 {
template <int A, int B> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle
{
public:
    BSPointerHandle() {}
    H handle;
};

class Actor
{
public:
    char pad0[0x28];
    uint32_t uiRefCount;
};

class HandleManager;

template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
};

extern uint32_t BSUntypedPointerHandle_hNull;

class MagicTarget
{
public:
    Actor* GetTargetAsActor();
};

class ActiveEffect
{
public:
    virtual void OnAdd(MagicTarget* apOriginalTarget);
};

class CommandEffect : public ActiveEffect
{
public:
    virtual void OnAdd(MagicTarget* apOriginalTarget);

    char pad8[0x98 - 8];
    BSPointerHandle<Actor> hCommandedActor;
};

// src: PC_PDB_2019 0x140c58140
void CommandEffect::OnAdd(MagicTarget* apOriginalTarget)
{
    Actor* pActor = apOriginalTarget->GetTargetAsActor();
    uint32_t uiHandle;
    if (pActor && (pActor->uiRefCount & 0x3FF) == 0)
        uiHandle = BSUntypedPointerHandle_hNull;
    else
    {
        BSPointerHandle<Actor> h = BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(pActor);
        uiHandle = h.handle.uiHandle;
    }
    hCommandedActor.handle.uiHandle = uiHandle;
    ActiveEffect::OnAdd(apOriginalTarget);
}
}   // namespace f4m_140c58140

// @f4 0x140c58190
// CommandEffect::GetVisualsTarget   commandeffect.cpp:175
namespace f4m_140c581a0 {
struct Object
{
    uint8_t unknown000[8];
};

struct Container
{
    uint8_t unknown000[0x98];
    Object unknown098;
};

struct Counted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct RefCounted
{
    uint8_t unknown000[0x20];
    Counted counted;
};

void BSPointerHandleManagerInterface_GetSmartPointer(Object* object, RefCounted** result);

RefCounted* CommandEffect_GetVisualsTarget(Container* container)
{
    RefCounted* reference = NULL;
    BSPointerHandleManagerInterface_GetSmartPointer(&container->unknown098, &reference);
    if (reference != NULL)
    {
        Counted* counted = &reference->counted;
        long newCount = _InterlockedDecrement(&counted->refCount);
        if ((newCount & 0x3ff) == 0)
            counted->unknown008();
    }
    return reference;
}
}   // namespace f4m_140c581a0

// @f4 0x140c58300
// CommandEffect::SaveGame   commandeffect.cpp:142
namespace f4m_140c58310 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class CommandHandleRefObject {
public:
    virtual ~CommandHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct CommandedReference {
    uint8_t unk00[0x20];
    CommandHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference; released by hand below)
struct CommandedReferencePointer {
    CommandedReference* object;
};

// src: modding community (ObjectRefHandle: a 32-bit handle to a reference)
struct CommandRefHandle {
    uint32_t value;

    CommandRefHandle(const CommandRefHandle& other) : value(other.value) {}
};

class CommandSaveBuffer;
bool BSPointerHandleManagerInterface_GetSmartPointer_2(const CommandRefHandle& handle, CommandedReferencePointer& reference) throw();  // looks the handle up
void BGSSaveGameBuffer_SaveFormID(CommandSaveBuffer* buffer, CommandedReference* reference, int unk) throw();      // writes a reference

// src: RTTI (.?AVCommandEffect@@, an ActiveEffect); the commanded reference's handle at +0x98
struct CommandEffectSaveView {
    uint8_t unk00[0x98];
    CommandRefHandle commanded;  // 98
};

void ActiveEffect_SaveGame(CommandEffectSaveView* effect, CommandSaveBuffer* buffer);  // ActiveEffect's save

// src: RTTI (slot 11 of CommandEffect's vtable); the function's name is not known. Writes the commanded reference
// (looked up from its handle), then saves the base effect.
void CommandEffect_SaveGame(CommandEffectSaveView* effect, CommandSaveBuffer* buffer)
{
    {
        CommandedReferencePointer commanded;
        commanded.object = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_2(CommandRefHandle(effect->commanded), commanded);
        CommandedReference* reference = commanded.object;
        BGSSaveGameBuffer_SaveFormID(buffer, reference, 0);
        // the NiPointer's release
        if (reference) {
            CommandHandleRefObject* ref = &reference->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
    ActiveEffect_SaveGame(effect, buffer);
}
}   // namespace f4m_140c58310

// @f4 0x140c58390
// CommandEffect::LoadGame   commandeffect.cpp:151
namespace f4m_140c583a0 {
void BGSLoadGameBuffer_LoadFormID(void*, char*);
void ActiveEffect_LoadGame(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void CommandEffect_LoadGame(char* arg0, void* arg1)
{
    BGSLoadGameBuffer_LoadFormID(arg1, (arg0 + 0x98));
    ActiveEffect_LoadGame(arg0, arg1);
}
}   // namespace f4m_140c583a0

// @f4 0x140c583d0
// CommandEffect::FinishLoadGame   commandeffect.cpp:159
namespace f4m_140c583e0 {
struct CommandEffect;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct CommandEffect
{
    uint8_t pad0[0x38];
    int m38; // +0x38
    uint8_t pad3c[0x5c];
    unsigned char m98; // +0x98
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer_2(void*, void*);
void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* ActiveEffect_FinishLoadGame(void*, void*);
void* Actor_InitCommandedActor(void*, void*, void*);

void CommandEffect_FinishLoadGame(CommandEffect* apThis, void* apLoadGameBuffer)
{
    void* tmp;
    void* tmp2;
    int tmp3;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&apThis->m98, &tmp);
    tmp3 = apThis->m38;
    tmp2 = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&tmp3, &tmp2);
    void* value7 = tmp;
    Object2* value8 = (Object2*)tmp2;
    if ((tmp != 0 && tmp2 != 0) && (void*)tmp != (void*)tmp2)
    {
        void* value4 = tmp;
        void* value5 = tmp2;
        Actor_InitCommandedActor(tmp, tmp2, apThis);
        value7 = value4;
        value8 = (Object2*)value5;
    }
    ActiveEffect_FinishLoadGame(apThis, apLoadGameBuffer);
    Object4* value13 = (Object4*)value7;
    if (value8 != 0)
    {
        Object3* sub = (Object3*)&value8->m20;
        long result5 = _InterlockedDecrement((long*)&sub->m8);
        if (((result5) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value13 = (Object4*)tmp;
    }
    int value17 = -1;
    if (value13 != 0)
    {
        Object5* sub2 = (Object5*)&value13->m20;
        long result7 = _InterlockedDecrement((long*)&sub2->m8);
        if (((result7) & 0x3ff) == 0)
        {
            sub2->vf1();
        }
        value17 = result7;
    }
}
}   // namespace f4m_140c583e0

// @f4 0x140c58640
// <lambda_524e1ab6aceca2b1187ce948c621d903>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c58650 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_524e1ab6_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c58650

// @f4 0x140c58750
// <lambda_4ee014d3016914c21faeb62a9edb22d6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c58760 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_4ee014d3_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c58760

// @f4 0x140c58770
// <lambda_4ee014d3016914c21faeb62a9edb22d6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c58780 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_4ee014d3(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c58780

// @f4 0x140c58880
// CommandEffect::`scalar deleting destructor'
namespace f4m_140c58890 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Object
{
	void** pVtable;
};
extern void* DAT_142d2dd58[];
void ActiveEffect_ClearTarget(Object* apThis);
void ActiveEffect_dtor(Object* apThis);

Object* CommandEffect_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d2dd58;
	ActiveEffect_ClearTarget(apThis);
	ActiveEffect_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140c58890

// @f4 0x142a94b70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a94b80 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a94b80

// @f4 0x142a94bd0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a94be0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a94be0

// @f4 0x142a94c50
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a94c60 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6a024;
extern float DAT_145a6a028;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6a024 = fBS2HkScaleSC_f;
	DAT_145a6a028 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a94c60

// @f4 0x142a94c80
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a94c90 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6a014;
extern float DAT_145a6a018;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6a014 = fHk2BSScaleSC;
	DAT_145a6a018 = fHk2BSScaleSC;
}
}   // namespace f4m_142a94c90

// @f4 0x142bd4b50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd4b60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd4b60
