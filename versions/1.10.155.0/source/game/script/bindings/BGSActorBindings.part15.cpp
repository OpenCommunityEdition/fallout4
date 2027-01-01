#include "f4_common.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <stdint.h>
#include "Actor.h"
#include "BSFixedString.h"
#include <new>
#include <float.h>
#include <emmintrin.h>
#include "IMovementInterface.h"
#include "MagicTarget.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BaseFormComponent.h"
#include <type_traits>
#include "BSScrapArray.h"
#include <utility>
#include <cstdint>

// @f4 0x1413863b0
// GameScript::`anonymous namespace'::LogAVError   bgsactorbindings.cpp:101
namespace f4m_1413863c0 {
extern "C" __declspec(dllimport) int __cdecl strncpy_s(char* dest, size_t size,
                                                        const char* source, size_t count);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern "C" void BSScript_ICachedErrorMessage_ctor(void* self);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* self);
extern "C" void* BSFixedString_ctor(void* self);

// The concrete error message vtable.  src: RTTI
extern "C" char DAT_142d8dfc8[];

// Ownership-checked string; only its destructor is needed here.  src: reasoned name
class BSFixedString {
public:
    ~BSFixedString();
};

// The script error interface the message is delivered to.  src: reasoned name
struct TargetVtbl {
    void* unused[0x3c];
    void (*send)(void* self, void* error, int32_t id, int32_t flags);    // +0x1e0
};

// A cached error message: vtable plus the text it reports.  src: reasoned name
struct ErrorObject {
    void* vtable;           // +0x00
    const char* message;    // +0x08
};

// The message object together with its compressed name.  src: reasoned name
struct ErrorBlock {
    ErrorObject error;      // +0x00
    char name[8];           // +0x10
};

// Reports that an actor value is missing or invalid.  src: reasoned name
void GameScript_LogAVError(const char* value, const char* extra, void* target, int32_t id)
{
    char valueBuf[0x50];
    char extraBuf[0x50];
    char text[0x100];
    ErrorBlock block;

    strncpy_s(valueBuf, 0x50, value, 0x4f);
    valueBuf[0x4f] = 0;
    strncpy_s(extraBuf, 0x50, extra, 0x4f);
    extraBuf[0x4f] = 0;
    FormatTextBuffer(text, 0x100, "Actor value \"%s\" %s.", valueBuf, extraBuf);

    BSScript_ICachedErrorMessage_ctor(&block.error);
    block.error.vtable = DAT_142d8dfc8;
    block.error.message = text;
    BSFixedString_ctor(block.name);

    (*(TargetVtbl**)target)->send(target, &block.error, id, 2);
    ((BSFixedString*)block.name)->~BSFixedString();
    BSScript_ICachedErrorMessage_dtor(&block.error);
}
}   // namespace f4m_1413863c0

// @f4 0x1413864b0
// GameScript::`anonymous namespace'::PlayIdle   bgsactorbindings.cpp:124
namespace f4m_1413864c0 {
struct FixedString_1413864c0
{
    const char* data;
};

void BSFixedString_ctor(FixedString_1413864c0* self) throw();
void BSFixedString_dtor(FixedString_1413864c0* self) throw();
void BSScript_ICachedErrorMessage_dtor(void* self) throw();

namespace BSScript {

class __declspec(novtable) ErrorMessageBase_FUN_14270a120
{
public:
    ErrorMessageBase_FUN_14270a120() throw();
    virtual void Dummy0() = 0;
    virtual void Dummy1() = 0;
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ErrorMessageBase_FUN_14270a120
{
public:
    CachedErrorMessageImpl(T v) throw() : value(v) { BSFixedString_ctor(&text); }
    virtual void Dummy0() {}
    virtual void Dummy1() {}
    T value;
    FixedString_1413864c0 text;
};

template class CachedErrorMessageImpl<const char*>;

}

class Logger_1413864c0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Log(void* msg, uint32_t stackId, int severity);
};

}

struct Actor_1413864c0
{
    uint8_t pad00[0x300];
    void* process;              // 0x300
};

bool AIProcess_SetupSpecialIdle(void* process, Actor_1413864c0* actor, int type, void* idle, bool flag, void* arg) throw();
void GameScript_LogFormError(Actor_1413864c0* actor, const char* text, BSScript::Logger_1413864c0* vm, uint32_t stackId, int severity);
void BSScript_IVirtualMachine_PostErrorToLogger(BSScript::Logger_1413864c0* vm, const char* text, uint32_t stackId, int severity);

bool GameScript_PlayIdle(Actor_1413864c0* actor, void* idle, void* arg, BSScript::Logger_1413864c0* vm, uint32_t stackId)
{
    if (actor)
    {
        if (idle)
        {
            if (actor->process)
                return AIProcess_SetupSpecialIdle(actor->process, actor, 0x35, idle, true, arg);
            GameScript_LogFormError(actor, "has no AI process, so no idle can be played.", vm, stackId, 2);
            return false;
        }
        BSScript_IVirtualMachine_PostErrorToLogger(vm, "Cannot play a None idle on an actor", stackId, 2);
        return false;
    }
    BSScript::Internal::CachedErrorMessageImpl<const char*> msg("Cannot play an idle on a None actor");
    vm->Log(&msg, stackId, 2);
    BSFixedString_dtor(&msg.text);
    BSScript_ICachedErrorMessage_dtor(&msg);
    return false;
}
}   // namespace f4m_1413864c0

// @f4 0x141386dc0
// GameScript::`anonymous namespace'::AttachAshPileFunctor::SaveImpl   bgsactorbindings.cpp:305
namespace f4m_141386dd0 {
struct RefPointer
{
    TESObjectREFR* object;
};

struct ConditionList;

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, RefPointer& out);
bool GameScript_WriteFormIDToSave(ConditionList* list, uint32_t formID);

struct TargetPair
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t targetHandle;
    uint32_t unk14;
    TESForm* other;

    bool GameScript_AttachAshPileFunctor_SaveImpl(ConditionList* list);
};

// True when the list accepts both the target reference and the other form.
bool TargetPair::GameScript_AttachAshPileFunctor_SaveImpl(ConditionList* list)
{
    RefPointer ref = { 0 };
    BSPointerHandleManagerInterface_GetSmartPointer(&targetHandle, ref);
    RefPointer held = ref;
    uint32_t targetID = 0;
    if (held.object)
        targetID = held.object->iFormID;
    bool first = GameScript_WriteFormIDToSave(list, targetID);
    uint32_t otherID = 0;
    if (other)
        otherID = other->iFormID;
    bool result = first && GameScript_WriteFormIDToSave(list, otherID);
    if (held.object)
        held.object->DecRefCount();
    return result;
}
}   // namespace f4m_141386dd0

// @f4 0x141386e70
// GameScript::`anonymous namespace'::AttachAshPileFunctor::LoadImpl   bgsactorbindings.cpp:331
namespace f4m_141386e80 {
struct BSStorage;

struct BSPointerHandle {
    unsigned int handle;
};

struct TESForm {
    void** vptr;
    char pad[0x12];
    unsigned char formType;
};

struct Actor : TESForm {
    BSPointerHandle Actor_GetActorHandle();
};

struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

struct GameVM {
    char pad[0xb0];
    RefObject* ref;
};

extern GameVM* DAT_1458d3308;

extern "C" bool GameScript_ReadFormIDFromSave(BSStorage const& aStorage, unsigned int& formID);
extern "C" TESForm* TESForm_GetFormByNumericID(unsigned int formID);

struct AttachAshPileFunctor {
    void* vptr;
    char pad0[8];
    BSPointerHandle actorHandle;
    char pad1[4];
    TESForm* ashPile;
    RefObject* ref;
};

// src: PC_PDB_2019 0x141386e80
extern "C" bool GameScript_AttachAshPileFunctor_LoadImpl(AttachAshPileFunctor* self, BSStorage const& aStorage, unsigned int, bool& arDataValid)
{
    unsigned int formID = 0;
    bool ret;

    if (GameScript_ReadFormIDFromSave(aStorage, formID))
    {
        if (formID)
        {
            TESForm* form = TESForm_GetFormByNumericID(formID);
            if (form && form->formType == 0x41)
                self->actorHandle = ((Actor*)form)->Actor_GetActorHandle();
        }
        if (GameScript_ReadFormIDFromSave(aStorage, formID))
        {
            ret = true;
            if (formID)
            {
                TESForm* form2 = TESForm_GetFormByNumericID(formID);
                bool valid;
                if (form2 && ((bool (*)(TESForm*))form2->vptr[0x170 / 8])(form2))
                {
                    valid = ret;
                    self->ashPile = form2;
                }
                else
                    valid = false;
                arDataValid = arDataValid && valid;
            }
        }
        else
            ret = false;
    }
    else
        ret = false;

    RefObject* newRef = DAT_1458d3308->ref;
    RefObject* oldRef = self->ref;
    if (newRef != oldRef)
    {
        if (newRef)
            _InterlockedIncrement(&newRef->refCount);
        self->ref = newRef;
        if (oldRef)
        {
            if (_InterlockedDecrement(&oldRef->refCount) == 0)
                delete oldRef;
        }
    }
    return ret;
}
}   // namespace f4m_141386e80

// @f4 0x141387160
// GameScript::`anonymous namespace'::ResurrectFunctor::LoadImpl   bgsactorbindings.cpp:436
namespace f4m_141387170 {
extern unsigned __int64 DAT_1458d3308;

// src: PDB 1.10.155  GameScript::ReadFormIDFromSave
extern bool GameScript_ReadFormIDFromSave(void* apStorage, unsigned int* apFormID);

// src: PDB 1.10.155  TESForm::GetFormByNumericID
struct TESForm {
    unsigned char pad[0x1a];
    unsigned char cFormType;
};
extern TESForm* TESForm_GetFormByNumericID(unsigned int aFormID);

// src: PDB 1.10.155  BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >
struct BSPointerHandle {
    unsigned int iBits;
};

// src: PDB 1.10.155  Actor::GetActorHandle
extern BSPointerHandle* Actor_GetActorHandle(void* apActor, BSPointerHandle* apResult);

// src: PDB 1.10.155  BSScript::IVirtualMachine: vtable at 0, refcount at 8
struct IVirtualMachine {
    volatile long refCount;
    virtual ~IVirtualMachine() {} // src: PDB 1.10.155  dtr_IVirtualMachine, slot 0
};

// src: PDB 1.10.155  GameVM singleton instance holder
struct GameVMHolder {
    unsigned char pad[0xb0];
    IVirtualMachine* pVM;
};

// src: PDB 1.10.155  GameScript::ResurrectFunctor
struct ResurrectFunctor {
    void* m_vftable;
    volatile long refCount;
    unsigned int uiStackID;
    BSPointerHandle hTargetActor;
    unsigned int pad;
    IVirtualMachine* pVM;

    bool __fastcall GameScript_ResurrectFunctor_LoadImpl(void* aStorage, unsigned int, bool* arDataValid);
};

// src: PDB 1.10.155  GameScript::`anonymous namespace'::ResurrectFunctor::LoadImpl
bool __fastcall ResurrectFunctor::GameScript_ResurrectFunctor_LoadImpl(void* aStorage, unsigned int, bool* arDataValid)
{
    unsigned int formID = 0;
    bool readOK = GameScript_ReadFormIDFromSave(aStorage, &formID);

    if (readOK && formID != 0)
    {
        TESForm* form = TESForm_GetFormByNumericID(formID);
        bool isActor;
        if (form != nullptr && form->cFormType == 65)
        {
            isActor = true;
            BSPointerHandle handle;
            this->hTargetActor.iBits = Actor_GetActorHandle(form, &handle)->iBits;
        }
        else
        {
            isActor = false;
        }
        *arDataValid = (*arDataValid && isActor);
    }

    IVirtualMachine* oldVM = this->pVM;
    IVirtualMachine* newVM = ((GameVMHolder*)DAT_1458d3308)->pVM;
    if (newVM != oldVM)
    {
        if (newVM != nullptr)
            _InterlockedIncrement(&newVM->refCount);
        this->pVM = newVM;
        if (oldVM != nullptr && _InterlockedDecrement(&oldVM->refCount) == 0)
            delete oldVM;
    }
    return readOK;
}
}   // namespace f4m_141387170

// @f4 0x141387240
// GameScript::`anonymous namespace'::mem_Actor_AddPerk   bgsactorbindings.cpp:464
namespace f4m_141387250 {
// Reports a failed perk addition, either through a formatted warning or through
// the script error channel.  src: string "Attempted to add invalid perk to the actor".

extern "C" {
extern void* TESObjectREFR_pPlayerRefr;
extern const char* DAT_14372fff8;
extern char DAT_142d8dce0;

void Actor_AddPerk(void* actor, void* perk, int unused);
void BSsprintf(char* buffer, size_t size, const char* format, const char* value);
void SendHUDMessage_ShowHUDMessage(char* buffer, int mode, bool first, bool second);
void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
}

struct PerkName {
    void** vtable;
};

struct Perk {
    char reserved[0x20];
    PerkName name;
};

struct ErrorImpl {
    void* vtable;
    const char* text;
};

struct ErrorStorage {
    char reserved[0x10];
};

struct ErrorReporter {
    void** vtable;
};

void GameScript_mem_Actor_AddPerk(ErrorReporter* reporter, int code, void* actor, Perk* perk, bool warn)
{
    if (perk) {
        Actor_AddPerk(actor, perk, 0);
        if (warn && actor == TESObjectREFR_pPlayerRefr) {
            void** vtable = perk->name.vtable;
            const char* format = DAT_14372fff8;
            char buffer[0x400];
            const char* value = ((const char* (*)(PerkName*))vtable[8])(&perk->name);
            BSsprintf(buffer, sizeof(buffer), format, value);
            bool enabled = true;
            SendHUDMessage_ShowHUDMessage(buffer, 0, enabled, enabled);
        }
    } else {
        ErrorImpl error;
        BSScript_ICachedErrorMessage_ctor(&error);
        error.vtable = &DAT_142d8dce0;
        error.text = "Attempted to add invalid perk to the actor";
        ErrorStorage storage;
        BSFixedString_ctor(&storage);
        void** vtable = reporter->vtable;
        ((void (*)(ErrorReporter*, ErrorImpl*, int, int))vtable[0x1e0 / 8])(reporter, &error, code, 2);
        BSFixedString_dtor(&storage);
        BSScript_ICachedErrorMessage_dtor(&error);
    }
}
}   // namespace f4m_141387250

// @f4 0x141387490
// GameScript::`anonymous namespace'::mem_Actor_RemoveSpell   bgsactorbindings.cpp:517
namespace f4m_1413874a0 {
struct Source
{
    uint8_t unknown000[0x28];
    uint32_t unknown028;
};

struct Object
{
    uint32_t unknown000;
};

extern uint32_t BSUntypedPointerHandle_hNull;
extern void* TaskQueueInterface_pInstance;

void BSPointerHandleManagerInterface_CreateHandle(Object* object, const Source* source);
bool TaskQueueInterface_QueueRemoveSpell(void* global, Object* object, void* context);

bool GameScript_mem_Actor_RemoveSpell(void* parent, void* category, const Source* source, void* context)
{
    Object object;
    if (source && (source->unknown028 & 0x3ff) == 0) {
        object.unknown000 = BSUntypedPointerHandle_hNull;
    } else {
        BSPointerHandleManagerInterface_CreateHandle(&object, source);
    }
    TaskQueueInterface_QueueRemoveSpell(TaskQueueInterface_pInstance, &object, context);
    return true;
}
}   // namespace f4m_1413874a0

// @f4 0x1413874f0
// GameScript::`anonymous namespace'::mem_Actor_DispelSpell   bgsactorbindings.cpp:530
namespace f4m_141387500 {
struct Source
{
    uint8_t unknown000[0x28];
    uint32_t unknown028;
};

struct Object
{
    uint32_t unknown000;
};

extern uint32_t BSUntypedPointerHandle_hNull;
extern void* TaskQueueInterface_pInstance;

void BSPointerHandleManagerInterface_CreateHandle(Object* object, const Source* source);
bool TaskQueueInterface_QueueDispelSpell(void* global, Object* object, void* context);

bool GameScript_mem_Actor_DispelSpell(void* parent, void* category, const Source* source, void* context)
{
    Object object;
    if (source && (source->unknown028 & 0x3ff) == 0) {
        object.unknown000 = BSUntypedPointerHandle_hNull;
    } else {
        BSPointerHandleManagerInterface_CreateHandle(&object, source);
    }
    TaskQueueInterface_QueueDispelSpell(TaskQueueInterface_pInstance, &object, context);
    return true;
}
}   // namespace f4m_141387500

// @f4 0x141387550
// GameScript::`anonymous namespace'::mem_Actor_HasMagicEffect   bgsactorbindings.cpp:543
namespace f4m_141387560 {
struct EffectSetting;

// The magic-target part of an actor (at +0x110).
struct MagicTarget {
    bool MagicTarget_HasEffect(EffectSetting* effect);
};

struct Actor;

// A cached string handle (one pointer).
struct CachedString {
    const char* data;
};

// BSScript::Internal::CachedErrorMessageImpl<const char*>, built and torn down by hand.
struct CachedErrorMessage {
    const void* const* vtable;
    const char* text;
    CachedString message;
};

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* error);
void BSFixedString_ctor(CachedString* text);
void BSFixedString_dtor(CachedString* text);

extern const void* DAT_142d8dce0[];

enum ErrorSeverity {
    kSeverityInfo,
    kSeverityWarning,
    kSeverityError,
    kSeverityFatal
};

class VirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void PostError(const CachedErrorMessage* error, uint32_t stackId, ErrorSeverity severity);
};

// Papyrus Actor.HasMagicEffect: reports a script error when the effect is missing.
bool GameScript_mem_Actor_HasMagicEffect(VirtualMachine* vm, uint32_t stackId, Actor* actor, EffectSetting* effect) {
    bool result = false;
    if (effect)
        result = reinterpret_cast<MagicTarget*>(reinterpret_cast<uint8_t*>(actor) + 0x110)->MagicTarget_HasEffect(effect);
    else {
        CachedErrorMessage error;
        BSScript_ICachedErrorMessage_ctor(&error);
        error.vtable = DAT_142d8dce0;
        error.text = "HasMagicEffect called with invalid Magic Effect";
        BSFixedString_ctor(&error.message);
        vm->PostError(&error, stackId, kSeverityError);
        BSFixedString_dtor(&error.message);
        BSScript_ICachedErrorMessage_dtor(&error);
    }
    return result;
}
}   // namespace f4m_141387560

// @f4 0x141387d20
// GameScript::`anonymous namespace'::mem_Actor_ChangeHeadPart   bgsactorbindings.cpp:758
namespace f4m_141387d30 {
struct BGSHeadPart;
struct TESNPC;
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void* vf60(void*, int, int);
};

struct StackObj30
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142d8dce0[];
void* TESNPC_RemoveHeadPart(void*, void*, bool);
void* TESNPC_AddUniqueHeadType(void*, void*);
void* Actor_Reset3D(void*, bool, uint32_t, bool, uint32_t);
void* Actor_GetNPC(void*);
void* AIProcess_Set3DUpdateFlag(void*, int);
void* BSFixedString_ctor(void*);
void* BSFixedString_dtor(void*);
void* BSScript_ICachedErrorMessage_ctor(void*);
void* BSScript_ICachedErrorMessage_dtor(void*);

void GameScript_mem_Actor_ChangeHeadPart(Object* apVM, int auiStackID, Actor* apSelf, BGSHeadPart* arg1, bool arg2, bool arg3)
{
    StackObj30 errorMsg;
    unsigned char errorText[16];
    if (arg1 != 0)
    {
        TESNPC* npc = (TESNPC*)Actor_GetNPC(apSelf);
        if (arg2)
            TESNPC_RemoveHeadPart(npc, arg1, arg3);
        else
            TESNPC_AddUniqueHeadType(npc, arg1);

        AIProcess* process = apSelf->pCurrentProcess;
        if (process != 0)
            AIProcess_Set3DUpdateFlag(process, 4);

        Actor_Reset3D(apSelf, 0, 0, 1, 0);
    }
    else
    {
        BSScript_ICachedErrorMessage_ctor(&errorMsg);
        errorMsg.m0 = DAT_142d8dce0;
        errorMsg.m8 = "Cannot ChangeHeadPart with a None item";
        BSFixedString_ctor(errorText);
        apVM->vf60(&errorMsg, auiStackID, 2);
        BSFixedString_dtor(errorText);
        BSScript_ICachedErrorMessage_dtor(&errorMsg);
    }
}
}   // namespace f4m_141387d30

// @f4 0x141387f10
// GameScript::`anonymous namespace'::mem_Actor_ClearLookAt   bgsactorbindings.cpp:822
namespace f4m_141387f20 {
struct Obj {
    uint8_t unknown0[0x100];
    void* f100;
    uint8_t unknown108[0x1f8];
    void* f300;
};
extern int BSUntypedPointerHandle_hNull;
void ExtraDataList_SetHeadTrackTargetExtra(void* a, int* v);
void AIProcess_ClearScriptHeadTrackTarget(void* a, Obj* b);
void Actor_ClearLookAtTarget(Obj* a);
void AIProcess_SetPathLookAtTarget(void* a, int* v);
// Processes the object's secondary target under the global mode value.
void GameScript_mem_Actor_ClearLookAt(void* a, void* b, Obj* c)
{
    int v = BSUntypedPointerHandle_hNull;
    ExtraDataList_SetHeadTrackTargetExtra(c->f100, &v);
    if (c->f300) {
        AIProcess_ClearScriptHeadTrackTarget(c->f300, c);
        Actor_ClearLookAtTarget(c);
        v = BSUntypedPointerHandle_hNull;
        AIProcess_SetPathLookAtTarget(c->f300, &v);
    }
}
}   // namespace f4m_141387f20

// @f4 0x141387f80
// GameScript::`anonymous namespace'::mem_Actor_Dismember   bgsactorbindings.cpp:845
namespace f4m_141387f90 {
extern "C" bool op_equals(const char* apString, const BSFixedString& arString);

class Actor;
class BGSBodyPart;

namespace BGSBodyPartDefs
{
enum LIMB_ENUM
{
    kLimb_Count = 26
};

enum CAUSE_OF_DEATH
{
    kCause_None = -1
};
}

class BGSBodyPartData
{
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
};

struct BGSObjectInstance
{
    void* pObject;
    void* pInstanceData;
};

class HitData
{
public:
    void InitializeHitData(Actor* apAggressor, Actor* apTarget, float afDamage);

    unsigned int& Flags() { return *(unsigned int*)((char*)this + 0xc4); }
    int& Limb() { return *(int*)((char*)this + 0xd0); }
    const BGSObjectInstance& Weapon() const { return *(const BGSObjectInstance*)((const char*)this + 0x58); }

    char cData[0xe0];
};

class Actor
{
public:
    void* GetCurrentProcess() const { return *(void* const*)((const char*)this + 0x300); }
};

extern "C" BGSBodyPartData* Actor_GetBodyPartData(const Actor* apActor);
extern "C" BGSBodyPart* BGSBodyPartData_GetBodyPart(const BGSBodyPartData* apData, BGSBodyPartDefs::LIMB_ENUM aeLimb);
extern "C" void Actor_DismemberLimbs(Actor* apActor, const HitData& arHitData, const BGSObjectInstance& arWeapon, BGSBodyPartDefs::CAUSE_OF_DEATH aeCause, bool abExplode, bool abForce, bool abBlood);

class TESForm;

extern const char* pLimbEnumNames[];
extern const char* DEG_TO_RAD;
extern "C" void HitData_ctor(HitData* aData);
extern "C" void HitData_dtor(HitData* aData);
extern "C" void HitData_InitializeHitData(HitData* aData, Actor* apAggressor, Actor* apTarget, float afDamage);

extern "C" int BSsprintf(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

namespace BSScript
{
class IVirtualMachine;

namespace ErrorLogger
{
enum Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};
}
}

namespace GameScript
{
extern "C" void GameScript_LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

// src: PC_PDB_2019 0x141387f90
void mem_Actor_Dismember(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, const BSFixedString& arg1, bool arg2, bool arg3, bool arg4)
{
    if (apSelf->GetCurrentProcess())
    {
        int iLimb;
        for (iLimb = 0; iLimb < BGSBodyPartDefs::kLimb_Count; ++iLimb)
        {
            if (op_equals(pLimbEnumNames[iLimb], arg1))
            {
                BGSBodyPartData* pBodyParts = Actor_GetBodyPartData(apSelf);
                if (pBodyParts && BGSBodyPartData_GetBodyPart(pBodyParts, (BGSBodyPartDefs::LIMB_ENUM)iLimb))
                {
                    HitData hitData;
                    HitData_ctor(&hitData);
                    HitData_InitializeHitData(&hitData, 0, 0, 0.0f);
                    hitData.Flags() |= 0x20;
                    hitData.Limb() = iLimb;
                    if (arg2)
                        hitData.Flags() |= 0x80;
                    else if (arg3)
                        hitData.Flags() |= 0x40;
                    Actor_DismemberLimbs(apSelf, hitData, hitData.Weapon(), BGSBodyPartDefs::kCause_None, arg4, arg3, arg2);
                    HitData_dtor(&hitData);
                }
                break;
            }
        }
        if (iLimb == BGSBodyPartDefs::kLimb_Count)
        {
            char smessageBuffer[256];
            BSsprintf(smessageBuffer, sizeof(smessageBuffer), "Cannot find limb '%s' to be dismembered.", arg1.QString());
            GameScript_LogFormError(reinterpret_cast<TESForm*>(apSelf), smessageBuffer, apVM, auiStackID, BSScript::ErrorLogger::Severity_Error);
        }
    }
    else
    {
        GameScript_LogFormError(reinterpret_cast<TESForm*>(apSelf), "Cannot dismember a disabled actor.", apVM, auiStackID, BSScript::ErrorLogger::Severity_Error);
    }
}
}
}   // namespace f4m_141387f90

// @f4 0x1413885d0
// <lambda_7c024ea40152a4aacd174f533140d0e4>::operator()   bgsactorbindings.cpp:971
namespace f4m_1413885e0 {
uint8_t ExtraDataList_GetQuickkeyIndex(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_7c024ea4_op_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x18));
    uint8_t result2 = ExtraDataList_GetQuickkeyIndex(value1);
    char* value3 = *reinterpret_cast<char**>(arg0);
    uint8_t value4 = *reinterpret_cast<uint8_t*>(value3);
    if (result2 == value4) {
        *reinterpret_cast<uint8_t*>(value3) = 0xFF;
    }
    char* value5 = *reinterpret_cast<char**>(arg0);
    uint8_t value6 = *reinterpret_cast<uint8_t*>(value5);
    bool value7 = value6 != 0xFF;
    return value7;
}
}   // namespace f4m_1413885e0

// @f4 0x1413886e0
// GameScript::`anonymous namespace'::mem_Actor_UnequipSpell   bgsactorbindings.cpp:1016
namespace f4m_1413886f0 {
struct CachedErrorMessage
{
    const void* dispatchTable;
    const char* text;
    const char* cachedText;
};

struct ScriptLog;
typedef void (*ReportError)(ScriptLog*, CachedErrorMessage*, uint32_t, uint32_t);

struct ScriptLogDispatch
{
    void* inheritedSlots[60];
    ReportError reportError;
};

struct ScriptLog
{
    const ScriptLogDispatch* dispatchTable;
};

extern const void* const DAT_142d8dce0[];
CachedErrorMessage* BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void BSFixedString_ctor(const char** text);
void BSFixedString_dtor(const char** text);

struct Actor;
struct Spell;
struct SpellManager;
extern SpellManager* DAT_1459d75c8;

void BSScript_IVirtualMachine_PostErrorToLogger_2(ScriptLog* log, const char* text, uint32_t stackId, uint32_t severity);
void ActorEquipManager_UnequipSpell(SpellManager* manager, Actor* actor, Spell* spell, uint32_t castingSource);

void GameScript_mem_Actor_UnequipSpell(ScriptLog* log, uint32_t stackId, Actor* actor, Spell* spell, uint32_t castingSource)
{
    const uint32_t errorSeverity = 2;
    if (spell)
    {
        if (castingSource >= 3)
            return BSScript_IVirtualMachine_PostErrorToLogger_2(log, "Casting source is invalid", stackId, errorSeverity);
        return ActorEquipManager_UnequipSpell(DAT_1459d75c8, actor, spell, castingSource);
    }
    else
    {
        CachedErrorMessage message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.dispatchTable = DAT_142d8dce0;
        message.text = "Cannot unequip a None spell";
        BSFixedString_ctor(&message.cachedText);
        log->dispatchTable->reportError(log, &message, stackId, errorSeverity);
        BSFixedString_dtor(&message.cachedText);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
}
}   // namespace f4m_1413886f0

// @f4 0x1413887b0
// GameScript::`anonymous namespace'::mem_Actor_EvaluatePackage   bgsactorbindings.cpp:1034
namespace f4m_1413887c0 {
namespace BSScript {
class IVirtualMachine;
}

class Actor : public TESObjectREFR
{
public:
    bool IsDisabled() const { return (iFormFlags & 0x800) != 0; }
    bool IsDeleted() const { return (iFormFlags & 0x20) != 0; }
    void EvaluatePackage(bool abImmediate, bool abResetAI);
};

namespace GameScript {

// src: STRING "EvaluatePackage" (native function of the script class Actor)
void EvaluatePackage(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, bool abResetAI)
{
    if (!apActor->IsDisabled() && !apActor->IsDeleted())
        apActor->EvaluatePackage(false, abResetAI);
}

}
}   // namespace f4m_1413887c0

// @f4 0x141388910
// <lambda_55c84e4cfb9bb08b0f27189cc6af2b4b>::operator()   bgsactorbindings.cpp:1056
namespace f4m_141388920 {
struct ScriptValue;

struct ScrapValueArray
{
    void* heap;
    ScriptValue** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

extern const void* const DAT_142c49db8[];

struct ScrapArrayAllocatorFunctor
{
    const void* const* dispatch;
    ScrapValueArray* array;

    ScrapArrayAllocatorFunctor(ScrapValueArray& owner)
        : dispatch(DAT_142c49db8), array(&owner) {}
};

uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, ScrapArrayAllocatorFunctor* allocator,
    uint32_t capacity, uint32_t elementSize);

struct ScriptValueCollector
{
    ScrapValueArray* array;

    uint32_t lambda_55c84e4c_op_call(ScriptValue* value);
};

uint32_t ScriptValueCollector::lambda_55c84e4c_op_call(ScriptValue* value)
{
    ScrapValueArray* values = array;
    const uint32_t capacity = values->capacity;
    ScrapArrayAllocatorFunctor allocator(*values);
    const uint32_t index = BSTArrayBase_AddUninitialized(&values->count, &allocator, capacity, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (&values->entries[index]) ScriptValue*(value);
    }
    return 1;
}
}   // namespace f4m_141388920

// @f4 0x1413889a0
// GameScript::`anonymous namespace'::mem_Actor_GetCombatTarget   bgsactorbindings.cpp:1083
namespace f4m_1413889b0 {
struct VirtualMachine;

struct RefCountedBase {
    virtual void Destroy();
    virtual void Release();
    long refCount;
};

struct ObjectRef {
    uint8_t unk_0000[0x20];
    RefCountedBase refBase;
};

struct Actor {
    uint8_t unk_0000[0x380];
    uint32_t combatTargetHandle;
};

void BSPointerHandleManagerInterface_GetSmartPointer(uint32_t* handle, ObjectRef** result);

// Papyrus native: returns the object held by the actor's stored handle, or null when the handle is empty.
ObjectRef* GameScript_mem_Actor_GetCombatTarget(VirtualMachine* virtualMachine, uint32_t stackId, Actor* self)
{
    uint32_t handle = self->combatTargetHandle;
    ObjectRef* object = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&handle, &object);
    if (object != 0) {
        RefCountedBase* base = &object->refBase;
        if ((_InterlockedExchangeAdd(&base->refCount, -1) - 1 & 0x3ff) == 0) {
            base->Release();
        }
    }
    return object;
}
}   // namespace f4m_1413889b0

// @f4 0x141388a00
// GameScript::`anonymous namespace'::mem_Actor_GetCurrentPackage   bgsactorbindings.cpp:1096
namespace f4m_141388a10 {
extern uint64_t ExtraDataList_GetPackageExtra(uint64_t);
extern uint64_t TESPackage_GetIsCreated(uint64_t);
extern uint64_t Actor_GetPackageSetAsPcurrent(uint64_t);

int64_t GameScript_mem_Actor_GetCurrentPackage(uint64_t argument1,uint64_t argument2,int64_t argument3)
{
  char value1;
  int64_t value2;
  int64_t value3;

  value2 = Actor_GetPackageSetAsPcurrent((uint64_t)(argument3));
  int64_t result = value2;
  if (!(((value2 == 0) || (value1 = (char)TESPackage_GetIsCreated((uint64_t)(value2)), value1 == '\0')) ||
      (value3 = ExtraDataList_GetPackageExtra((uint64_t)(*(uint64_t *)(argument3 + 0x100))), value3 == 0))) {
    value2 = ExtraDataList_GetPackageExtra((uint64_t)(*(uint64_t *)(argument3 + 0x100)));
    result = value2;
  }
  return result;
}
}   // namespace f4m_141388a10

// @f4 0x141388a70
// GameScript::`anonymous namespace'::mem_Actor_GetDialogueTarget   bgsactorbindings.cpp:1114
namespace f4m_141388a80 {
// The reference header every resolved form carries at +0x20; the low ten bits of
// the count decide when the object is released.  src: reasoned name
struct FormHandleHeader
{
    virtual void Unknown00();
    virtual void DeleteThis();
    long handleAndCount;   // +0x08

    void Release()
    {
        if ((_InterlockedDecrement(&handleAndCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

// A resolved form: its type byte at +0x1A and the reference header at +0x20.
// src: reasoned name
typedef struct
{
    char pad00[0x1a];
    unsigned char formType;   // 0x1A
    char pad1b[5];
    FormHandleHeader header;  // 0x20
} FormRef;

// The object that carries the form handle.
// src: reasoned name
typedef struct
{
    char pad00[0x37c];
    uint32_t formID;   // 0x37C
} FormHolder;

extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_2(uint32_t* handle, FormRef** out);

// Resolves the holder's form handle and returns the form while it is of type
// 0x41, dropping the resolver's reference on the way out.
// src: reasoned name
FormRef* GetForm41(void* context, void* argument, FormHolder* holder)
{
    uint32_t handle = holder->formID;
    FormRef* ref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&handle, &ref);

    FormRef* result = 0;
    if (ref)
    {
        if (ref->formType == 0x41)
            result = ref;
        ref->header.Release();
    }
    return result;
}
}   // namespace f4m_141388a80

// @f4 0x141388bb0
// GameScript::`anonymous namespace'::mem_Actor_GetEquippedWeapon   bgsactorbindings.cpp:1155
namespace f4m_141388bc0 {
// The refcounted object's virtual table.  src: reasoned name
struct RefVtbl
{
    void (*m_pfn0)(void* aSelf, int aFlags);  // 0x00
};

// The refcounted object.  src: reasoned name
struct Ref
{
    RefVtbl* m_pVtbl;          // 0x00
    volatile long m_refCount;  // 0x08
};

// The 16-byte scratch record.  src: reasoned name
struct Local
{
    void* m_p0;  // 0x00
    void* m_p8;  // 0x08
};

// Looks up the record.  src: reasoned name
extern "C" void** Actor_GetCurrentWeapon(void* a1, Local* aLocal, unsigned int a3);

// Looks up the value and releases the temporary reference.
// src: reasoned name
void* GameScript_mem_Actor_GetEquippedWeapon(void* a1, void* a2, void* a3, unsigned int a4)
{
    Local local;
    void** result = Actor_GetCurrentWeapon(a3, &local, a4);
    void* value = *result;

    Ref* r = (Ref*)local.m_p8;
    if (r != NULL && _InterlockedDecrement(&r->m_refCount) == 0)
        r->m_pVtbl->m_pfn0(r, 1);

    return value;
}
}   // namespace f4m_141388bc0

// @f4 0x141388c00
// GameScript::`anonymous namespace'::mem_Actor_GetEquippedItemType   bgsactorbindings.cpp:1168
namespace f4m_141388c10 {
// Papyrus native: returns the type code of the item in an equipment slot, or 0 when the slot is empty.
struct VirtualMachine;
struct Item;

struct RefCountBlock {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct ItemHandle {
    Item* object;
    RefCountBlock* block;
};

extern char DAT_142d94248;

void* TESObjectREFR_GetEquipSlot(Actor* self, int32_t index);
ItemHandle* AIProcess_GetEquippedItem(void* container, ItemHandle* result, void* item);
int16_t BGSEquipType_GetEquipTypeID(Item* object);
void GameScript_LogFormError(Actor* self, const char* message, VirtualMachine* vm, uint32_t stackId, int32_t severity);
void BSScript_IVirtualMachine_PostErrorToLogger_3(VirtualMachine* vm, const char* message, uint32_t stackId, int32_t severity);

int32_t GameScript_mem_Actor_GetEquippedItemType(VirtualMachine* vm, uint32_t stackId, Actor* self, int32_t equipIndex)
{
    if (self->pCurrentProcess != 0) {
        void* item = TESObjectREFR_GetEquipSlot(self, equipIndex);
        if (item != 0) {
            ItemHandle handle;
            Item* object = AIProcess_GetEquippedItem(self->pCurrentProcess, &handle, item)->object;
            RefCountBlock* block = handle.block;
            if (block != 0 && _InterlockedDecrement(&block->refCount) == 0) {
                block->DeleteThis(1);
            }
            if (object != 0) {
                return BGSEquipType_GetEquipTypeID(object);
            }
            return 0;
        }
        BSScript_IVirtualMachine_PostErrorToLogger_3(vm, "Invalid slot index specified", stackId, 2);
        return 0;
    }
    GameScript_LogFormError(self, &DAT_142d94248, vm, stackId, 2);
    return 0;
}
}   // namespace f4m_141388c10

// @f4 0x141388da0
// GameScript::`anonymous namespace'::mem_Actor_GetFactionReaction   bgsactorbindings.cpp:1210
namespace f4m_141388db0 {
struct ICachedErrorMessage
{
    void* vftable;
    const char* message;
    BSFixedString cached;
};

namespace BSScript
{
class ErrorLogger
{
public:
    enum Severity
    {
        kError = 2
    };
};

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();

private:
    virtual void UnidentifiedSlot01();
    virtual void UnidentifiedSlot02();
    virtual void UnidentifiedSlot03();
    virtual void UnidentifiedSlot04();
    virtual void UnidentifiedSlot05();
    virtual void UnidentifiedSlot06();
    virtual void UnidentifiedSlot07();
    virtual void UnidentifiedSlot08();
    virtual void UnidentifiedSlot09();
    virtual void UnidentifiedSlot10();
    virtual void UnidentifiedSlot11();
    virtual void UnidentifiedSlot12();
    virtual void UnidentifiedSlot13();
    virtual void UnidentifiedSlot14();
    virtual void UnidentifiedSlot15();
    virtual void UnidentifiedSlot16();
    virtual void UnidentifiedSlot17();
    virtual void UnidentifiedSlot18();
    virtual void UnidentifiedSlot19();
    virtual void UnidentifiedSlot20();
    virtual void UnidentifiedSlot21();
    virtual void UnidentifiedSlot22();
    virtual void UnidentifiedSlot23();
    virtual void UnidentifiedSlot24();
    virtual void UnidentifiedSlot25();
    virtual void UnidentifiedSlot26();
    virtual void UnidentifiedSlot27();
    virtual void UnidentifiedSlot28();
    virtual void UnidentifiedSlot29();
    virtual void UnidentifiedSlot30();
    virtual void UnidentifiedSlot31();
    virtual void UnidentifiedSlot32();
    virtual void UnidentifiedSlot33();
    virtual void UnidentifiedSlot34();
    virtual void UnidentifiedSlot35();
    virtual void UnidentifiedSlot36();
    virtual void UnidentifiedSlot37();
    virtual void UnidentifiedSlot38();
    virtual void UnidentifiedSlot39();
    virtual void UnidentifiedSlot40();
    virtual void UnidentifiedSlot41();
    virtual void UnidentifiedSlot42();
    virtual void UnidentifiedSlot43();
    virtual void UnidentifiedSlot44();
    virtual void UnidentifiedSlot45();
    virtual void UnidentifiedSlot46();
    virtual void UnidentifiedSlot47();
    virtual void UnidentifiedSlot48();
    virtual void UnidentifiedSlot49();
    virtual void UnidentifiedSlot50();
    virtual void UnidentifiedSlot51();
    virtual void UnidentifiedSlot52();
    virtual void UnidentifiedSlot53();
    virtual void UnidentifiedSlot54();
    virtual void UnidentifiedSlot55();
    virtual void UnidentifiedSlot56();
    virtual void UnidentifiedSlot57();
    virtual void UnidentifiedSlot58();
    virtual void UnidentifiedSlot59();

    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message,
        ErrorLogger::Severity severity) const;

public:
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message,
        unsigned int stackID, ErrorLogger::Severity severity) const;
};
}

extern "C" unsigned int Actor_GetFactionFightReaction(void*, void*);
extern "C" void BSScript_ICachedErrorMessage_ctor(void*) throw();
extern "C" void BSFixedString_ctor(void*);
extern "C" void BSFixedString_dtor(void*);
extern "C" void BSScript_ICachedErrorMessage_dtor(void*);
extern char DAT_142d942b8[];
extern unsigned char DAT_142d8dce0[];

unsigned int GameScript_mem_Actor_GetFactionReaction(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void* apSelf, void* arg1)
{
    unsigned int reaction = 0;
    if (arg1)
        reaction = Actor_GetFactionFightReaction(apSelf, arg1);
    else
    {
        ICachedErrorMessage error;
        BSScript_ICachedErrorMessage_ctor(&error);
        error.vftable = DAT_142d8dce0;
        error.message = DAT_142d942b8;
        BSFixedString_ctor(&error.cached);
        apVM->PostCachedErrorToLogger(error, auiStackID, BSScript::ErrorLogger::kError);
        BSFixedString_dtor(&error.cached);
        BSScript_ICachedErrorMessage_dtor(&error);
    }
    return reaction;
}
}   // namespace f4m_141388db0

// @f4 0x141388e80
// GameScript::`anonymous namespace'::mem_Actor_GetKiller   bgsactorbindings.cpp:1243
namespace f4m_141388e90 {
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer(unsigned *handle, void **outPtr);

typedef char (*VFn0)(void *, int);
typedef void (*VFn1)(void *);

struct RefObj {
    void **vt;
    long refs;
};

__forceinline void dec_ref(RefObj *q) {
    long r = _InterlockedExchangeAdd(&q->refs, -1) - 1;
    if ((r & 0x3ff) == 0)
        ((VFn1 *)q->vt)[1](q);
}

void *GameScript_mem_Actor_GetKiller(void *a1, void *a2, void *obj) {
    void *p = obj;
    if (((VFn0 *)*(void ***)p)[0x600 / 8](p, 0)) {
        unsigned handle = *(unsigned *)((char *)p + 0x384);
        void *found = 0;
        BSPointerHandleManagerInterface_GetSmartPointer(&handle, &found);
        p = found;
        if (p)
            dec_ref((RefObj *)((char *)p + 0x20));
        return p;
    }
    return 0;
}
}   // namespace f4m_141388e90

// @f4 0x141388f00
// GameScript::`anonymous namespace'::mem_Actor_GetForcedLandingMarker   bgsactorbindings.cpp:1258
namespace f4m_141388f10 {
// The header at +0x20 of a form reference: its second virtual slot deletes
// the object.  src: reasoned name
struct FormHandleHeader {
    virtual void Unknown00();
    virtual void DeleteThis();
    long handleAndCount;  // +0x08

    inline void Release()
    {
        if ((_InterlockedDecrement(&handleAndCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

// A resolved form reference.  src: reasoned name
struct FormRef {
    char pad00[0x20];         // +0x00
    FormHandleHeader header;  // +0x20
};

// An object that owns a form handle.  src: reasoned name
struct HandleOwner {
    char pad00[0x100];  // +0x00
    void* handle;       // +0x100
};

// Reads the form id stored in a handle.  src: reasoned name
extern "C" uint32_t* ExtraDataList_GetForcedLandingMarker(void* handle, uint32_t* formId);

// Resolves a form id to a reference in the caller's slot.  src: reasoned name
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_2(uint32_t* formId, FormRef** out);

// Resolves the owner's handle to a form reference and drops the temporary.
// src: reasoned name
FormRef* GetFormRef(void* unused1, void* unused2, HandleOwner* owner)
{
    uint32_t formId;
    uint32_t* id = ExtraDataList_GetForcedLandingMarker(owner->handle, &formId);

    FormRef* result = NULL;
    BSPointerHandleManagerInterface_GetSmartPointer_2(id, &result);

    if (result != NULL)
        result->header.Release();

    return result;
}
}   // namespace f4m_141388f10

// @f4 0x141389160
// GameScript::`anonymous namespace'::mem_Actor_HasFamilyRelationship   bgsactorbindings.cpp:1364
namespace f4m_141389170 {
void* Actor_GetActorBase(void* p) throw();
void* BGSRelationship_GetRelationship(void* a, void* b) throw();
bool BGSRelationship_GetFamilyRelationship(void* p) throw();
bool TESNPC_HasFamilyRelationship(void* p) throw();

bool GameScript_mem_Actor_HasFamilyRelationship(void* unused1, void* unused2, void* a, void* c)
{
    void* x = Actor_GetActorBase(a);
    if (c) {
        void* h = BGSRelationship_GetRelationship(x, Actor_GetActorBase(c));
        if (h) { if (BGSRelationship_GetFamilyRelationship(h)) return true; }
        return false;
    }
    return TESNPC_HasFamilyRelationship(x);
}
}   // namespace f4m_141389170

// @f4 0x1413892b0
// GameScript::`anonymous namespace'::mem_Actor_IsAlarmed   bgsactorbindings.cpp:1408
namespace f4m_1413892c0 {
// True when the actor's current package is of package type 21; the package is looked up again for the test.
// Written after the matched Skyrim SE source of a function with the same shape (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class Actor;   // src: RTTI (the callee reads its process at +0x300, CommonLibF4 Actor.h currentProcess)

// src: CommonLibF4 TESPackages.h
struct PACKAGE_DATA
{
    uint32_t packFlags;               // 0
    int8_t packType;                  // 4
    int8_t interruptOverrideType;     // 5
    int8_t maxSpeed;                  // 6
    uint16_t foBehaviorFlags;         // 8
    uint16_t packageSpecificFlags;    // A
};

// src: RTTI (TESPackage), members after CommonLibF4 TESPackages.h
class TESPackage
{
public:
    uint8_t unknown000[0x20];
    PACKAGE_DATA data;   // 20
};

// The actor's current package; null when the actor has no process.
TESPackage* Actor_GetCurrentPackage(const Actor* actor);

bool GameScript_mem_Actor_IsAlarmed(void*, uint32_t, Actor* actor)
{
    return Actor_GetCurrentPackage(actor) && Actor_GetCurrentPackage(actor)->data.packType == 21;
}
}   // namespace f4m_1413892c0

// @f4 0x141389330
// GameScript::`anonymous namespace'::mem_Actor_IsBleedingOut   bgsactorbindings.cpp:1444
namespace f4m_141389340 {
namespace BSScript {
class IVirtualMachine;
}

namespace GameScript {

// src: STRING "IsBleedingOut" (native function of the script class Actor)
bool IsBleedingOut(BSScript::IVirtualMachine*, unsigned int, Actor* apActor)
{
    const unsigned int essentialDownState = 7;
    const unsigned int bleedoutState = 8;
    const unsigned int lifeState = apActor->nLifeState;
    return lifeState == essentialDownState || lifeState == bleedoutState;
}

}
}   // namespace f4m_141389340

// @f4 0x141389370
// GameScript::`anonymous namespace'::mem_Actor_IsDetectedBy   bgsactorbindings.cpp:1470
namespace f4m_141389380 {
struct FixedString_1413e9170
{
    const char* data;
};

void BSFixedString_ctor(FixedString_1413e9170* self) throw();
void BSFixedString_dtor(FixedString_1413e9170* self) throw();
void BSScript_ICachedErrorMessage_dtor(void* self) throw();

namespace BSScript {

class __declspec(novtable) ErrorMessageBase_FUN_14270a120
{
public:
    ErrorMessageBase_FUN_14270a120() throw();
    virtual void Dummy0() = 0;
    virtual void Dummy1() = 0;
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ErrorMessageBase_FUN_14270a120
{
public:
    CachedErrorMessageImpl(T v) throw() : value(v) { BSFixedString_ctor(&text); }
    virtual void Dummy0() {}
    virtual void Dummy1() {}
    T value;
    FixedString_1413e9170 text;
};

template class CachedErrorMessageImpl<const char*>;

}

class Logger_141389380
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Log(void* msg, uint32_t stackId, int severity);
};

}

struct Actor_141389380
{
    uint8_t pad00[0x300];
    void* handle;               // 0x300
};

int Actor_RequestDetectionLevel(Actor_141389380* a, Actor_141389380* b, int mode);

bool GameScript_mem_Actor_IsDetectedBy(BSScript::Logger_141389380* vm, uint32_t stackId, Actor_141389380* observer, Actor_141389380* target)
{
    if (target)
    {
        if (observer->handle && target->handle)
            return Actor_RequestDetectionLevel(target, observer, 3) > 0;
    }
    else
    {
        BSScript::Internal::CachedErrorMessageImpl<const char*> msg("Cannot be detected by a None actor");
        vm->Log(&msg, stackId, 2);
        BSFixedString_dtor(&msg.text);
        BSScript_ICachedErrorMessage_dtor(&msg);
    }
    return false;
}
}   // namespace f4m_141389380

// @f4 0x141389430
// GameScript::`anonymous namespace'::mem_Actor_IsDismembered   bgsactorbindings.cpp:1489
namespace f4m_141389440 {
namespace BSScript {
class IVirtualMachine;
}

class Actor;
class BSFixedString;

extern const char* pLimbEnumNames[];
extern const char DAT_142d94390[];

extern bool op_equals(const char* a, const BSFixedString& b);
extern uint32_t BSFixedString_QLength(const BSFixedString* s);
extern const char* BSFixedString_QString(const BSFixedString* s);
extern bool TESObjectREFR_GetDismembered(Actor* self, int limb);
extern int BSsprintf(char* buf, size_t size, const char* fmt, ...);
extern void GameScript_LogFormError(const Actor* form, const char* msg, BSScript::IVirtualMachine* vm, unsigned int stackId, int severity);

namespace GameScript {
namespace {

// src: PC_PDB_2019 0x141389440
bool mem_Actor_IsDismembered(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, const BSFixedString& arg1) {
    bool bDismembered = false;
    int i;
    for (i = 0; !bDismembered && i < 26; ++i) {
        if (op_equals(pLimbEnumNames[i], arg1) || BSFixedString_QLength(&arg1) == 0) {
            if (TESObjectREFR_GetDismembered(apSelf, i)) {
                bDismembered = true;
            }
        }
    }
    if (BSFixedString_QLength(&arg1) != 0 && i == 26) {
        char smessageBuffer[256];
        BSsprintf(smessageBuffer, sizeof(smessageBuffer), DAT_142d94390, BSFixedString_QString(&arg1));
        GameScript_LogFormError(apSelf, smessageBuffer, apVM, auiStackID, 2);
    }
    return bDismembered;
}

} // namespace
} // namespace GameScript
}   // namespace f4m_141389440

// @f4 0x141389530
// GameScript::`anonymous namespace'::mem_Actor_IsEquipped   bgsactorbindings.cpp:1520
namespace f4m_141389540 {
class Actor;

struct ICachedErrorMessage
{
    const void* vftable;
    const char* message;
};

class IVirtualMachine
{
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot0a() = 0;
    virtual void Slot0b() = 0;
    virtual void Slot0c() = 0;
    virtual void Slot0d() = 0;
    virtual void Slot0e() = 0;
    virtual void Slot0f() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot1a() = 0;
    virtual void Slot1b() = 0;
    virtual void Slot1c() = 0;
    virtual void Slot1d() = 0;
    virtual void Slot1e() = 0;
    virtual void Slot1f() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot2a() = 0;
    virtual void Slot2b() = 0;
    virtual void Slot2c() = 0;
    virtual void Slot2d() = 0;
    virtual void Slot2e() = 0;
    virtual void Slot2f() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot3a() = 0;
    virtual void Slot3b() = 0;
    virtual void PostError(ICachedErrorMessage* message, unsigned int stackID, int severity) = 0;
    virtual ~IVirtualMachine() {}
};

struct FormArrayBuffer
{
    TESForm** pData;
    uint32_t capacity;
};

struct FormArray
{
    FormArrayBuffer buffer;
    uint32_t count;

    bool empty() const { return count == 0; }
    TESForm** begin() const { return empty() ? 0 : buffer.pData; }
    TESForm** end() const { return empty() ? 0 : buffer.pData + count; }
};

struct FormList : TESForm
{
    FormArray arrayOfForms;
};

extern unsigned char DAT_142d8dce0[];

void BSScript_ICachedErrorMessage_ctor(void*) throw();
void* BSFixedString_ctor(void*);
void BSFixedString_dtor(void*) throw();
void BSScript_ICachedErrorMessage_dtor(void*) throw();
void GameScript_LogFormError(const TESForm*, const char*, IVirtualMachine*, unsigned int, int);
bool TESObjectREFR_WearingObject(Actor*, TESBoundObject*, unsigned int*);

bool GameScript_mem_Actor_IsEquipped(IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, TESForm* arg1)
{
    ICachedErrorMessage cachedMessage;
    BSFixedString fixedString[2];

    if (arg1 != 0)
    {
        if (arg1->cFormType == 0x5e)
        {
            FormList* list = static_cast<FormList*>(arg1);
            for (TESForm* object : list->arrayOfForms)
            {
                if (object->IsBoundObject())
                {
                    if (TESObjectREFR_WearingObject(apSelf, reinterpret_cast<TESBoundObject*>(object), 0))
                        return true;
                }
            }
        }
        else
        {
            if (arg1->IsBoundObject())
                return TESObjectREFR_WearingObject(apSelf, reinterpret_cast<TESBoundObject*>(arg1), 0);
            GameScript_LogFormError(arg1, "has no 3d and cannot be equipped", apVM, auiStackID, 2);
        }
    }
    else
    {
        BSScript_ICachedErrorMessage_ctor(&cachedMessage);
        cachedMessage.vftable = DAT_142d8dce0;
        cachedMessage.message = "Cannot check to for a None item to be equipped";
        BSFixedString_ctor(fixedString);
        apVM->PostError(&cachedMessage, auiStackID, 2);
        BSFixedString_dtor(fixedString);
        BSScript_ICachedErrorMessage_dtor(&cachedMessage);
    }
    return false;
}
}   // namespace f4m_141389540

// @f4 0x1413896a0
// <lambda_56027774be6c5279955507f97fb249a4>::operator()   bgsactorbindings.cpp:1529
namespace f4m_1413896b0 {
struct Form;
struct FormCollection;

struct FormDispatch
{
    void (*baseMethods[46])();
    bool (*IsEligible)(Form*);
};

struct Form
{
    const FormDispatch* dispatch;
};

struct CollectionHandle
{
    FormCollection* collection;
};

struct SearchVisitor
{
    const CollectionHandle* source;
    bool* found;
};

bool TESObjectREFR_WearingObject(FormCollection*, Form*, uint32_t*);

uint32_t lambda_56027774_op_call(const SearchVisitor* visitor, Form* candidate)
{
    if (candidate->dispatch->IsEligible(candidate) &&
        TESObjectREFR_WearingObject(visitor->source->collection, candidate, 0))
    {
        *visitor->found = true;
        return 0;
    }
    return 1;
}
}   // namespace f4m_1413896b0

// @f4 0x141389700
// GameScript::`anonymous namespace'::mem_Actor_IsPlayersLastRiddenHorse   bgsactorbindings.cpp:1560
namespace f4m_141389710 {
char* TESObjectREFR_GetHandle(char*, uint64_t*);
extern char* pPlayer;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool GameScript_mem_Actor_IsPlayersLastRiddenHorse(char* arg0, char* arg1, char* arg2)
{
    uint64_t out1;
    uint64_t out2;
    char* value1 = pPlayer;
    char* value2 = *reinterpret_cast<char**>(value1);
    char* result3 = (*reinterpret_cast<char* (***)(char*, uint64_t*)>(value1))[285](value1, &out2);
    char* result4 = TESObjectREFR_GetHandle(arg2, &out1);
    uint32_t value5 = *reinterpret_cast<uint32_t*>(result3);
    uint32_t value6 = *reinterpret_cast<uint32_t*>(result4);
    bool value7 = value6 == value5;
    return value7;
}
}   // namespace f4m_141389710

// @f4 0x141389750
// GameScript::`anonymous namespace'::mem_Actor_GetRelationshipRank   bgsactorbindings.cpp:1573
namespace f4m_141389760 {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct VirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

struct Actor;

void* Actor_GetActorBase(Actor* actor);
int BGSRelationship_GetRelationshipLevel_2(void* a, void* b);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* object);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);
extern char DAT_142d8dce0;
extern char DAT_142d943f8;
extern int BGSRelationship_iNumericValueForRelationShip[];

// Papyrus native: returns the relationship rank between the actor and akOther.
int GameScript_mem_Actor_GetRelationshipRank(VirtualMachine* vm, unsigned int stackId, Actor* self, Actor* other)
{
    int rank = 4;
    if (other != 0) {
        void* a = Actor_GetActorBase(self);
        void* b = Actor_GetActorBase(other);
        if (a != 0 && b != 0) {
            rank = BGSRelationship_GetRelationshipLevel_2(a, b);
        }
    } else {
        CachedErrorMessageImpl errorMessage;
        BSScript_ICachedErrorMessage_ctor(&errorMessage);
        errorMessage.vtable = &DAT_142d8dce0;
        errorMessage.message = (const char*)&DAT_142d943f8;
        BSFixedString_ctor(&errorMessage.name);
        vm->LogError(&errorMessage, stackId, 2);
        BSFixedString_dtor(&errorMessage.name);
        BSScript_ICachedErrorMessage_dtor(&errorMessage);
    }
    return BGSRelationship_iNumericValueForRelationShip[rank];
}
}   // namespace f4m_141389760

// @f4 0x141389830
// GameScript::`anonymous namespace'::mem_Actor_GetSitState   bgsactorbindings.cpp:1593
namespace f4m_141389840 {
class Actor;
namespace BSScript {
class IVirtualMachine;
}

namespace GameScript {
namespace {

struct SitStateVtable {
    void* slot00;
    void* slot08;
    void* slot10;
    void* slot18;
    void* slot20;
    void* slot28;
    void* slot30;
    void* slot38;
    void* slot40;
    void* slot48;
    void* slot50;
    void* slot58;
    void* slot60;
    void* slot68;
    void* slot70;
    void* slot78;
    void* slot80;
    void* slot88;
    void* slot90;
    void* slot98;
    void* slotA0;
    void* slotA8;
    void* slotB0;
    void* slotB8;
    void* slotC0;
    void* slotC8;
    void* slotD0;
    void* slotD8;
    void* slotE0;
    void* slotE8;
    void* slotF0;
    void* slotF8;
    void* slot100;
    void* slot108;
    void* slot110;
    void* slot118;
    unsigned int(__fastcall* GetSitState)(void*);
};

struct ActorStateView {
    SitStateVtable* vtable;
};

unsigned int mem_Actor_GetSitState(BSScript::IVirtualMachine*, unsigned int, Actor* apSelf) // src: PC_PDB_2019 0x141389840
{
    ActorStateView* stateView = reinterpret_cast<ActorStateView*>(reinterpret_cast<char*>(apSelf) + 0x128);
    int sitState = static_cast<int>(stateView->vtable->GetSitState(stateView));

    unsigned int result = 0;
    switch (sitState) {
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    case 4:
        result = 4;
        break;
    default:
        break;
    }
    return result;
}

} // namespace
} // namespace GameScript
}   // namespace f4m_141389840

// @f4 0x141389890
// GameScript::`anonymous namespace'::mem_Actor_GetSleepState   bgsactorbindings.cpp:1623
namespace f4m_1413898a0 {
// The vtable, with the entry this function uses.  src: reasoned name
struct VT
{
    char pad000[0x120];
    int (*m_pVf120)(void* aObj);   // 0x120
};

// The queried object.  src: reasoned name
struct Obj
{
    VT* m_pVtable;   // 0x00
};

// Maps the queried state to a code.
// src: reasoned name
int GameScript_mem_Actor_GetSleepState(void* a1, void* a2, char* a3, void* a4)
{
    Obj* o = (Obj*)(a3 + 0x128);
    int r = o->m_pVtable->m_pVf120(o);

    switch (r)
    {
    case 5:
    case 6:
        return 2;
    case 7:
        return 3;
    case 8:
        return 4;
    default:
        return 0;
    }
}
}   // namespace f4m_1413898a0

// @f4 0x1413898f0
// GameScript::`anonymous namespace'::mem_Actor_IsInCell   bgsactorbindings.cpp:1652
namespace f4m_141389900 {
struct FixedString_1413e9170
{
    const char* data;
};

void BSFixedString_ctor(FixedString_1413e9170* self) throw();
void BSFixedString_dtor(FixedString_1413e9170* self) throw();
void BSScript_ICachedErrorMessage_dtor(void* self) throw();

namespace BSScript {

class __declspec(novtable) ErrorMessageBase_FUN_14270a120
{
public:
    ErrorMessageBase_FUN_14270a120() throw();
    virtual void Dummy0() = 0;
    virtual void Dummy1() = 0;
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ErrorMessageBase_FUN_14270a120
{
public:
    CachedErrorMessageImpl(T v) throw() : value(v) { BSFixedString_ctor(&text); }
    virtual void Dummy0() {}
    virtual void Dummy1() {}
    T value;
    FixedString_1413e9170 text;
};

template class CachedErrorMessageImpl<const char*>;

}

class Logger_141389900
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Log(void* msg, uint32_t stackId, int severity);
};

}

struct Cell_141389900;

struct Actor_141389900
{
    uint8_t pad00[0xb8];
    Cell_141389900* cell;       // 0xb8
};

bool GameScript_mem_Actor_IsInCell(BSScript::Logger_141389900* vm, uint32_t stackId, Actor_141389900* actor, Cell_141389900* cell)
{
    bool result = false;
    if (cell)
    {
        result = actor->cell == cell;
    }
    else
    {
        BSScript::Internal::CachedErrorMessageImpl<const char*> msg("Actor can not be inside a None cell");
        vm->Log(&msg, stackId, 2);
        BSFixedString_dtor(&msg.text);
        BSScript_ICachedErrorMessage_dtor(&msg);
    }
    return result;
}
}   // namespace f4m_141389900

// @f4 0x141389e40
// GameScript::`anonymous namespace'::MoveToPackLocFunctor::LoadImpl   bgsactorbindings.cpp:1826
namespace f4m_141389e50 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <uint32_t Bits, uint32_t Age>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() throw() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) throw() : handle(o.handle) {}
    uint32_t handle;
};

template <class T, class U>
class BSPointerHandle : public U
{
};

class BSStorage;

class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t aiFormID);

    char pad00[0x1a];
    uint8_t formType;       // 0x1a
};

class Actor : public TESForm
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
};

class RefCounted
{
public:
    virtual ~RefCounted();
    volatile long refCount;     // 0x08
};

struct GameVM
{
    char pad00[0xb0];
    RefCounted* spField;        // 0xb0
};

extern GameVM* DAT_1458d3308;       // GameVM* pinstanceS

namespace GameScript {
bool ReadFormIDFromSave(const BSStorage& aStorage, uint32_t& arFormID);
}

struct MoveToPackLocFunctor_FUN_141389e50
{
    char pad00[0x10];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;      // 0x10
    RefCounted* spVM;                                                   // 0x18
};

// src: PC_PDB_2019 0x141389e50
bool GameScript_MoveToPackLocFunctor_LoadImpl(MoveToPackLocFunctor_FUN_141389e50* self, const BSStorage& aStorage, uint32_t, bool& arDataValid)
{
    uint32_t formID = 0;
    bool bRead = GameScript::ReadFormIDFromSave(aStorage, formID);
    if (formID)
    {
        bool bFound;
        TESForm* form = TESForm::GetFormByNumericID(formID);
        if (form && form->formType == 0x41)
        {
            bFound = true;
            self->hActor = static_cast<Actor*>(form)->GetActorHandle();
        }
        else
            bFound = false;
        arDataValid = arDataValid && bFound;
    }
    RefCounted* newVM = DAT_1458d3308->spField;
    RefCounted* oldVM = self->spVM;
    if (newVM != oldVM)
    {
        if (newVM)
            _InterlockedIncrement(&newVM->refCount);
        self->spVM = newVM;
        if (oldVM && AtomicDecrement(&oldVM->refCount) == 0)
            delete oldVM;
    }
    return bRead;
}
}   // namespace f4m_141389e50

// @f4 0x14138a0c0
// GameScript::`anonymous namespace'::mem_Actor_OpenInventory   bgsactorbindings.cpp:1886
namespace f4m_14138a0d0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_14138a0d0;

struct Object_14138a0d0
{
    uint8_t pad0[0x2d0];
    int m2d0; // +0x2d0
};

unsigned int ContainerMenu_OpenContainerMenu(Object_14138a0d0*, int, int, unsigned char);

unsigned int GameScript_mem_Actor_OpenInventory(void* apArg1, void* apArg2, Object_14138a0d0* apArg3, unsigned char apArg4)
{
    if ((((unsigned int)apArg3->m2d0 >> 0x1a) & 1) != 0 || apArg4 != 0)
    {
        return ContainerMenu_OpenContainerMenu(apArg3, 0 + 3, 0, apArg4);
    }
    return (unsigned int)apArg3->m2d0 >> 0x1a;
}
}   // namespace f4m_14138a0d0

// @f4 0x14138a240
// GameScript::`anonymous namespace'::mem_Actor_PlaySubGraphAnimation   bgsactorbindings.cpp:1953
namespace f4m_14138a250 {
// src: reasoned name; reference-counted object returned by event target resolution.
struct EventTarget {
    virtual ~EventTarget();
    long referenceCount;
};

// src: reasoned names; interface whose fifth slot resolves an event target.
struct EventTargetResolver {
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual bool Resolve(EventTarget** target);
};

// src: reasoned names; services preceding the embedded target resolver.
struct EventContext {
    void* virtualTable;
    void* typeRegistry;
    void* scriptLoader;
    void* objectRegistry;
    void* handlePolicy;
    void* bindPolicy;
    void* stackRegistry;
    void* eventRegistry;
    void* errorLogger;
    EventTargetResolver targetResolver;
};

extern bool BSAnimationGraphManager_SendEventToSubManagers(EventTarget* target, const void* eventName);
extern const char* BSFixedString_QString(const void* eventName);
extern int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);
extern void GameScript_LogFormError(EventContext* context, const char* message, void* source,
                         unsigned int stackId, unsigned int severity);
extern "C" const char DAT_142d94668[];

// src: reasoned name; resolves a target, sends an event, and reports failures.
void SendEventWithDiagnostics(void* source, unsigned int stackId, EventContext* context,
                              const void* eventName)
{
    EventTarget* target = 0;
    if (context->targetResolver.Resolve(&target)) {
        if (!BSAnimationGraphManager_SendEventToSubManagers(target, eventName)) {
            char message[1024];
            FormatTextBuffer(message, sizeof(message),
                             "Failed to send event %s for unspecified reasons",
                             BSFixedString_QString(eventName));
            GameScript_LogFormError(context, message, source, stackId, 2);
        }
    } else {
        GameScript_LogFormError(context, DAT_142d94668, source, stackId, 2);
    }
    EventTarget* releasedTarget = target;
    if (releasedTarget && _InterlockedDecrement(&releasedTarget->referenceCount) == 0)
        delete releasedTarget;
}
}   // namespace f4m_14138a250

// @f4 0x14138a780
// GameScript::`anonymous namespace'::mem_Actor_SetAllowFlying   bgsactorbindings.cpp:2075
namespace f4m_14138a790 {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct VirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct ActorStandIn {
    unsigned char field_00[0x10];
    uint32_t field_10;
    unsigned char field_14[0x130 - 0x14];
    uint32_t field_130;
    uint32_t field_134;
};

struct PlayerStandIn {
    unsigned char field_00[0xd0];
    void* field_d0;
};

bool Actor_IsInActiveCombat(void* object);
void* TESObjectREFR_GetWorldSpace(void* object);
void* Actor_FindClosestLandingZone(void* object, void* container, bool flag, bool allowCrash);
void Actor_InitiateLandingPackage(void* object, void* found, bool allowSearch, bool a4, bool a5, bool a6);
extern PlayerStandIn* pPlayer;

// Papyrus native: sets whether the actor may fly.
void GameScript_mem_Actor_SetAllowFlying(VirtualMachine* vm, unsigned int stackId, ActorStandIn* actor, bool abAllowed, bool abAllowCrash, bool abAllowSearch)
{
    if (abAllowed) {
        actor->field_134 |= 0x100;
        return;
    }
    uint32_t mode = (actor->field_130 >> 14) & 7;
    bool hidden = ((actor->field_10 >> 11) & 1) != 0;
    if (mode != 0 && mode != 5 && !hidden && !Actor_IsInActiveCombat(actor)) {
        void* worldSpace = TESObjectREFR_GetWorldSpace(actor);
        if (worldSpace != 0 && worldSpace == TESObjectREFR_GetWorldSpace(pPlayer)) {
            void* found = Actor_FindClosestLandingZone(actor, &pPlayer->field_d0, true, abAllowCrash);
            if (found != 0 || abAllowSearch) {
                Actor_InitiateLandingPackage(actor, found, abAllowSearch, false, false, false);
            }
        }
    }
    actor->field_134 &= 0xfffffeff;
}
}   // namespace f4m_14138a790

// @f4 0x14138a8e0
// GameScript::`anonymous namespace'::mem_Actor_SetCriticalStage   bgsactorbindings.cpp:2132
namespace f4m_14138a8f0 {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct VirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct Actor;

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

extern char DAT_142d8dfc8;
extern void* TaskQueueInterface_pInstance;

void Actor_SetCriticalStage(Actor* self, uint32_t criticalStage);
void TaskQueueInterface_QueueActorApplyCriticalStage(void* singleton, Actor* self);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* object);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);

// Papyrus native: sets the actor's critical stage, or reports a stage outside the valid range.
void GameScript_mem_Actor_SetCriticalStage(VirtualMachine* virtualMachine, unsigned int stackId, Actor* self, uint32_t criticalStage)
{
    if (criticalStage < 7) {
        Actor_SetCriticalStage(self, criticalStage);
        TaskQueueInterface_QueueActorApplyCriticalStage(TaskQueueInterface_pInstance, self);
        return;
    }
    char message[0x400];
    FormatTextBuffer(message, 0x400, "Actor critical stage of %u is invalid", criticalStage);
    CachedErrorMessageImpl errorMessage;
    BSScript_ICachedErrorMessage_ctor(&errorMessage);
    errorMessage.vtable = &DAT_142d8dfc8;
    errorMessage.message = message;
    BSFixedString_ctor(&errorMessage.name);
    virtualMachine->LogError(&errorMessage, stackId, 2);
    BSFixedString_dtor(&errorMessage.name);
    BSScript_ICachedErrorMessage_dtor(&errorMessage);
}
}   // namespace f4m_14138a8f0

// @f4 0x14138abf0
// GameScript::`anonymous namespace'::mem_Actor_SetEssential   bgsactorbindings.cpp:2205
namespace f4m_14138ac00 {
void ExtraDataList_OverrideEssential(char*, uint8_t);
void Actor_CalculateEssentialProtected(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GameScript_mem_Actor_SetEssential(void* p0, void* p1, char* p2, uint8_t p3)
{
    char* v1 = *reinterpret_cast<char**>((p2 + 0x100));
    ExtraDataList_OverrideEssential(v1, p3);
    Actor_CalculateEssentialProtected(p2);
}
}   // namespace f4m_14138ac00

// @f4 0x14138ac20
// GameScript::`anonymous namespace'::mem_Actor_SetFactionRank   bgsactorbindings.cpp:2219
namespace f4m_14138ac30 {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct VirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct Actor;
struct Faction;

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

extern char DAT_142d8dce0;

void Actor_SetFactionRank(Actor* self, Faction* faction, bool flag);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* object);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);

// Papyrus native: sets an actor's rank in a faction, or reports a None faction to the script VM.
void GameScript_mem_Actor_SetFactionRank(VirtualMachine* virtualMachine, uint32_t stackId, Actor* self, Faction* faction, bool flag)
{
    if (faction != 0) {
        Actor_SetFactionRank(self, faction, flag);
    }
    else {
        CachedErrorMessageImpl errorMessage;
        BSScript_ICachedErrorMessage_ctor(&errorMessage);
        errorMessage.vtable = &DAT_142d8dce0;
        errorMessage.message = "Cannot set the faction rank with a None faction";
        BSFixedString_ctor(&errorMessage.name);
        virtualMachine->LogError(&errorMessage, stackId, 2);
        BSFixedString_dtor(&errorMessage.name);
        BSScript_ICachedErrorMessage_dtor(&errorMessage);
    }
}
}   // namespace f4m_14138ac30

// @f4 0x14138acc0
// GameScript::`anonymous namespace'::mem_Actor_SetHeadTracking   bgsactorbindings.cpp:2232
namespace f4m_14138acd0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_14138acd0;

struct Object_14138acd0
{
    uint8_t pad0[0x130];
    int m130; // +0x130
};


int GameScript_mem_Actor_SetHeadTracking(void* apArg1, void* apArg2, Object_14138acd0* apArg3, unsigned char apArg4)
{
    apArg3->m130 &= 0x7fffffff;
    apArg3->m130 |= apArg4 << 0x1f;
    return apArg4 << 0x1f;
}
}   // namespace f4m_14138acd0

// @f4 0x14138ace0
// GameScript::`anonymous namespace'::mem_Actor_SetForcedLandingMarker   bgsactorbindings.cpp:2247
namespace f4m_14138acf0 {
extern "C" unsigned int BSUntypedPointerHandle_hNull;

template<int A, int B>
class BSUntypedPointerHandle {
public:
    unsigned int value;
};

template<class T, class H>
class BSPointerHandle {
public:
    unsigned int handle;
    BSPointerHandle() : handle(0) {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
};

class HandleManager {};

template<class T, class M>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* ref);
};

class ExtraDataList {
public:
    void SetForcedLandingMarker(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > marker);
};

struct Actor;
typedef void (*LandingMarkerFn)(Actor*, unsigned int);
struct ActorVTable {
    void* unusedSlots[13];
    LandingMarkerFn setForcedLandingMarker;
};
struct Actor {
    unsigned char reserved[0x100];
    ExtraDataList* spExtraList;
};

// src: PC_PDB_2019 0x14138acf0
void mem_Actor_SetForcedLandingMarker(void* apVM, unsigned int auiStackID, Actor* apSelf, TESObjectREFR* arg1)
{
    unsigned int handle;
    if (arg1 != nullptr && !(arg1->m_uiRefCount & 0x3ff))
        handle = BSUntypedPointerHandle_hNull;
    else {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > result =
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(arg1);
        handle = result.handle;
    }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hmarker;
    hmarker.handle = handle;
    apSelf->spExtraList->SetForcedLandingMarker(hmarker);
    ActorVTable* vtable = *(ActorVTable**)apSelf;
    LandingMarkerFn markerFn = vtable->setForcedLandingMarker;
    markerFn(apSelf, 0x80000000u);
}
}   // namespace f4m_14138acf0

// @f4 0x14138ad40
// GameScript::`anonymous namespace'::mem_Actor_SetLookAt   bgsactorbindings.cpp:2263
namespace f4m_14138ad50 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void* vf13(unsigned int);
    uint8_t pad8[0xf8];
    void* m100;
    uint8_t pad108[0x1f8];
    void* m300;
};

struct Object2
{
    uint8_t pad0[0xd0];
    unsigned char md0;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void* vf60(void*, int, int);
};

struct StackObj30
{
    void* m0;
    const char* m8;
};

struct StackObj78
{
};

extern float DAT_142c48d60;
extern float DAT_142c9bdc0;
extern unsigned char DAT_142d8dce0[];
extern unsigned char DAT_142d948d0[];
extern unsigned char DAT_142d94910[];
void ExtraDataList_SetHeadTrackTargetExtra(void*, void*);
void TESObjectREFR_SetTargeted(void*, unsigned char);
void* TESObjectREFR_GetHandle(void*, void*);
void Actor_SetLookAtTarget(Object*, void*, float, float, float);
void AIProcess_SetScriptHeadTrackTarget(void*, void*, Object2*, Object2*);
void AIProcess_SetPathLookAtTarget(void*, void*);
void GameScript_LogFormError(void*, const char*, void*, int, int);
void BSFixedString_ctor(void*);
void BSFixedString_dtor(void*);
void BSScript_ICachedErrorMessage_ctor(void*);
void BSScript_ICachedErrorMessage_dtor(void*);

void GameScript_mem_Actor_SetLookAt(Object3* apArg1, int apArg2, Object* apArg3, Object2* apArg4, unsigned char apArg5)
{
    StackObj78 tmp;
    StackObj30 tmp2;
    unsigned char tmp3[16];
    if (apArg4 != 0)
    {
        if (apArg3->m300 != 0)
        {
            if (apArg5 != 0)
            {
                Actor_SetLookAtTarget(apArg3, &apArg4->md0, DAT_142c9bdc0, DAT_142c48d60, DAT_142c48d60);
                void* value2 = apArg3->m300;
                void* result2 = TESObjectREFR_GetHandle(apArg4, &tmp);
                AIProcess_SetPathLookAtTarget(value2, result2);
                TESObjectREFR_SetTargeted(apArg4, 1);
                apArg3->vf13(0x80000000);
                return;
            }
            AIProcess_SetScriptHeadTrackTarget(apArg3->m300, apArg3, apArg4, apArg4);
            void* value8 = apArg3->m100;
            void* result7 = TESObjectREFR_GetHandle(apArg4, &tmp);
            ExtraDataList_SetHeadTrackTargetExtra(value8, result7);
            apArg3->vf13(0x80000000);
            return;
        }
        GameScript_LogFormError(apArg3, (const char*)DAT_142d948d0, apArg1, apArg2, 2);
        return;
    }
    BSScript_ICachedErrorMessage_ctor(&tmp2);
    tmp2.m0 = DAT_142d8dce0;
    tmp2.m8 = (const char*)DAT_142d94910;
    BSFixedString_ctor(tmp3);
    apArg1->vf60(&tmp2, apArg2, 2);
    BSFixedString_dtor(tmp3);
    BSScript_ICachedErrorMessage_dtor(&tmp2);
}
}   // namespace f4m_14138ad50

// @f4 0x14138aec0
// GameScript::`anonymous namespace'::mem_Actor_SetOutfit   bgsactorbindings.cpp:2295
namespace f4m_14138aed0 {
namespace BSScript {
class IVirtualMachine;
namespace ErrorLogger {
enum Severity { kInfo, kWarning, kError };
}
}
class TESForm {};
enum RESET_3D_FLAGS { RESET_3D_MODEL = 1 };
class BGSOutfit;
class AIProcess {
public:
    void Set3DUpdateFlag(RESET_3D_FLAGS flag);
};
class TESNPC {
public:
    char pad[0x2b0];
    BGSOutfit* defaultOutfit;
    BGSOutfit* sleepOutfit;
};
struct LoadedRefData {
    char pad[0x44];
    char flag44;
};
class TESObjectREFR : public TESForm {
public:
    char pad0[0x10];
    unsigned int flags;
    char pad1[0xa4];
    LoadedRefData* loaded;
    char pad2[0x20];
    TESNPC* baseForm;
    char pad3[0x218];
    AIProcess* currentProcess;
    char pad4[0x138];
    unsigned int moreFlags;
    void RemoveOutfitItems(BGSOutfit* outfit);
    void AddWornOutfit(BGSOutfit* outfit, bool update);
    bool InitInventoryIfRequired(bool force);
};
typedef TESObjectREFR Actor;
void TESNPC_SetSleepOutfit(TESNPC* npc, BGSOutfit* outfit);
void TESNPC_SetDefaultOutfit(TESNPC* npc, BGSOutfit* outfit);

namespace GameScript {
void LogFormError(const TESForm* form, const char* msg, BSScript::IVirtualMachine* vm, unsigned int stackID, BSScript::ErrorLogger::Severity severity);
}

// src: PC_PDB_2019 0x14138aed0
void mem_Actor_SetOutfit(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, BGSOutfit* arg1, bool arg2)
{
    if (arg1) {
    TESNPC* npc = apSelf->baseForm;
    if (arg2) {
        if (arg1 == npc->sleepOutfit)
            return;
        apSelf->RemoveOutfitItems(npc->sleepOutfit);
        TESNPC_SetSleepOutfit(npc, arg1);
    } else {
        if (arg1 == npc->defaultOutfit)
            return;
        apSelf->RemoveOutfitItems(npc->defaultOutfit);
        TESNPC_SetDefaultOutfit(npc, arg1);
        apSelf->moreFlags &= ~0x1000u;
    }
    apSelf->InitInventoryIfRequired(false);
    bool update = !((apSelf->flags >> 11) & 1);
    bool hasLoaded = !apSelf->loaded || apSelf->loaded->flag44;
    if (!hasLoaded || !apSelf->currentProcess)
        update = false;
    apSelf->AddWornOutfit(arg1, update);
    if (update)
        apSelf->currentProcess->Set3DUpdateFlag(RESET_3D_MODEL);
    } else {
        GameScript::LogFormError(apSelf, "Cannot set sleep or default outfit to None", apVM, auiStackID, BSScript::ErrorLogger::kError);
    }
}
}   // namespace f4m_14138aed0

// @f4 0x14138b080
// GameScript::`anonymous namespace'::mem_Actor_SetProtected   bgsactorbindings.cpp:2380
namespace f4m_14138b090 {
void ExtraDataList_OverrideProtected(char*, uint8_t);
void Actor_CalculateEssentialProtected(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GameScript_mem_Actor_SetProtected(void* p0, void* p1, char* p2, uint8_t p3)
{
    char* v1 = *reinterpret_cast<char**>((p2 + 0x100));
    ExtraDataList_OverrideProtected(v1, p3);
    Actor_CalculateEssentialProtected(p2);
}
}   // namespace f4m_14138b090

// @f4 0x14138b0b0
// GameScript::`anonymous namespace'::mem_Actor_SetRace   bgsactorbindings.cpp:2393
namespace f4m_14138b0c0 {
uint64_t Actor_SwitchRace(uint64_t, uint64_t, bool, uint8_t);
uint64_t TES_IsCellLoaded(uint64_t, uint64_t, uint32_t);
uint64_t AIProcess_Set3DUpdateFlag(uint64_t, uint32_t);
uint64_t ModelLoader_QueueReference(uint64_t, uint64_t, uint32_t, uint32_t);

extern uint64_t TESObjectREFR_pPlayerRefr;
extern uint64_t tes_f;
extern uint64_t DAT_1458cee90;

uint64_t GameScript_mem_Actor_SetRace(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3 + 0x418);
    if (arg4 == value1) {
        return arg4;
    }
    const uint64_t value2 = TESObjectREFR_pPlayerRefr;
    const uint64_t callResult1 = Actor_SwitchRace(arg3, arg4, arg3 == value2, 1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg3 + 0xb8);
    if (value4 == 0) {
        return callResult1;
    }
    const uint64_t value5 = tes_f;
    const uint64_t callResult2 = TES_IsCellLoaded(value5, value4, 0);
    if (static_cast<uint8_t>(callResult2) == 0) {
        return callResult2;
    }
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg3 + 0x300);
    AIProcess_Set3DUpdateFlag(value7, 0x17);
    const uint64_t value9 = DAT_1458cee90;
    return ModelLoader_QueueReference(value9, arg3, 0, 0);
}
}   // namespace f4m_14138b0c0

// @f4 0x14138b300
// GameScript::`anonymous namespace'::mem_Actor_SetRestrained   bgsactorbindings.cpp:2473
namespace f4m_14138b310 {
extern void Actor_SetRestrained(void* self, bool flag);
extern void Actor_ClearPath(void* self);

bool GameScript_mem_Actor_SetRestrained(void*, uint32_t, void* self, bool flag)
{
    typedef bool (*SlotFn)(void*, uint32_t);
    void* const* vtable = *reinterpret_cast<void* const* const*>(self);
    bool ok = !reinterpret_cast<SlotFn>(vtable[192])(self, 0);
    if (ok) {
        Actor_SetRestrained(self, flag);
        if (flag) {
            Actor_ClearPath(self);
        }
    }
    return ok;
}
}   // namespace f4m_14138b310

// @f4 0x14138b3b0
// GameScript::`anonymous namespace'::mem_Actor_SetCommandState   bgsactorbindings.cpp:2513
namespace f4m_14138b3c0 {
extern void* DAT_1458e2b30;

struct Identifiable_14138b3c0
{
    uint32_t id;                     
};

Identifiable_14138b3c0* TESObjectREFR_GetHandle(void* item, uint32_t* out);
Identifiable_14138b3c0* ViewCasterBase_QActivatePickRef(void* holder, uint32_t* out);
void Actor_SetCommandState(void* item, uint8_t flag, void* context);

void GameScript_mem_Actor_SetCommandState(void* unused1, void* unused2, void* item, uint8_t flag)
{
    Identifiable_14138b3c0* first;
    void* holder = DAT_1458e2b30;
    uint32_t firstId;
    first = TESObjectREFR_GetHandle(item, &firstId);
    uint32_t secondId;
    Identifiable_14138b3c0* second = ViewCasterBase_QActivatePickRef(holder, &secondId);
    if (second->id == first->id)
        Actor_SetCommandState(item, flag, 0);
}
}   // namespace f4m_14138b3c0

// @f4 0x14138b420
// GameScript::`anonymous namespace'::mem_Actor_SetSubGraphFloatVariable   bgsactorbindings.cpp:2542
namespace f4m_14138b430 {
// Papyrus native: sets a float sub-graph variable on the actor's animation graph; reports an error when no graph
// variable block is found.
struct VirtualMachine;

struct RefCountBlock {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct SubGraphFloatRequest {
    BSFixedString name;
    float value;
    bool enabled;
};

struct AnimationGraph {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual bool FindVariableBlock(RefCountBlock** result) { return false; }
};

struct Actor {
    unsigned char field_00[0x48];
    AnimationGraph graph;
};

extern char DAT_142d94668;

void GameScript_LogFormError(Actor* self, const char* message, VirtualMachine* vm, unsigned int stackId, int severity);
void BSAnimationGraphManager_ForEachSubGraphManager(RefCountBlock* block, SubGraphFloatRequest* request);
void BSFixedString_ctor_2(BSFixedString* destination, const BSFixedString* source);
void BSFixedString_dtor(BSFixedString* name);

void GameScript_mem_Actor_SetSubGraphFloatVariable(VirtualMachine* vm, unsigned int stackId, Actor* self, const BSFixedString& variableName, float value)
{
    RefCountBlock* block = 0;
    if (self->graph.FindVariableBlock(&block)) {
        SubGraphFloatRequest request;
        BSFixedString_ctor_2(&request.name, &variableName);
        request.value = value;
        request.enabled = true;
        BSAnimationGraphManager_ForEachSubGraphManager(block, &request);
        BSFixedString_dtor(&request.name);
    } else {
        GameScript_LogFormError(self, &DAT_142d94668, vm, stackId, 2);
    }
    RefCountBlock* found = block;
    if (found != 0 && _InterlockedDecrement(&found->refCount) == 0) {
        found->DeleteThis(1);
    }
}
}   // namespace f4m_14138b430

// @f4 0x14138b4f0
// GameScript::`anonymous namespace'::mem_Actor_SetUnconscious   bgsactorbindings.cpp:2561
namespace f4m_14138b500 {
struct VirtualMachine {
    void** vtable;
};

struct HandlerOwner;

struct ActorObject {
    void** vtable;
    uint8_t pad_0008[0x128];
    uint32_t flags_130;
    uint8_t pad_134[0x1cc];
    void* handler_300;
};

extern float DAT_142c4b1f0;

void SetTargetHandler(HandlerOwner* owner, void* target);
void Actor_SetUnconscious(ActorObject* actor, bool value);
void Actor_ClearPath(ActorObject* actor);
void AIProcess_SetIdleTimer(void* handler, float value);

// Papyrus native: sets the actor's unconscious state; returns whether the state changed.
bool GameScript_mem_Actor_SetUnconscious(VirtualMachine* vm, unsigned int stackId, ActorObject* actor, bool unconscious)
{
    bool changed = !reinterpret_cast<bool (*)(ActorObject*, int)>(actor->vtable[192])(actor, 0);
    if (changed) {
        if (unconscious) {
            reinterpret_cast<void (*)(ActorObject*)>(actor->vtable[256])(actor);
            if ((actor->flags_130 & 0x1e0000) != 0x60000 && actor->handler_300 != 0) {
                SetTargetHandler(reinterpret_cast<HandlerOwner*>(actor->handler_300), 0);
            }
            Actor_SetUnconscious(actor, true);
            Actor_ClearPath(actor);
            if (actor->handler_300 != 0) {
                AIProcess_SetIdleTimer(actor->handler_300, DAT_142c4b1f0);
            }
        } else {
            if ((actor->flags_130 & 0x1e0000) == 0x60000 && actor->handler_300 != 0) {
                SetTargetHandler(reinterpret_cast<HandlerOwner*>(actor->handler_300), 0);
            }
            Actor_SetUnconscious(actor, false);
        }
    }
    return changed;
}
}   // namespace f4m_14138b500

// @f4 0x14138b5f0
// GameScript::`anonymous namespace'::mem_Actor_SetVehicle   bgsactorbindings.cpp:2595
namespace f4m_14138b600 {
char* TESObjectREFR_GetHandle(char*, uint64_t*);
void ExtraDataList_SetHorse(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_mem_Actor_SetVehicle(char* arg0, char* arg1, char* arg2, char* arg3)
{
    uint64_t out1;
    if (arg3 != 0) {
        char* value1 = *reinterpret_cast<char**>((arg2 + 0x100));
        char* result2 = TESObjectREFR_GetHandle(arg3, &out1);
        ExtraDataList_SetHorse(value1, result2);
    }
}
}   // namespace f4m_14138b600

// @f4 0x14138b630
// GameScript::`anonymous namespace'::mem_Actor_SetOverrideVoiceType   bgsactorbindings.cpp:2612
namespace f4m_14138b640 {
void ExtraDataList_SetOverrideVoiceType(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GameScript_mem_Actor_SetOverrideVoiceType(void* p0, void* p1, char* p2, void* p3)
{
    char* v1 = *reinterpret_cast<char**>((p2 + 0x100));
    ExtraDataList_SetOverrideVoiceType(v1, p3);
    char* v3 = *reinterpret_cast<char**>(p2);
    (*reinterpret_cast<void (***)(char*, uint32_t)>(p2))[13](p2, 0x80000000);
}
}   // namespace f4m_14138b640

// @f4 0x14138b680
// GameScript::`anonymous namespace'::mem_Actor_SnapIntoInteraction   bgsactorbindings.cpp:2637
namespace f4m_14138b690 {
struct Reference;
struct SceneNode;
struct ScriptVM;

struct ReferenceDispatch
{
    void* referenceOperations[0x460 / sizeof(void*)];
    SceneNode* (*Get3D)(Reference* reference);
};

struct Reference
{
    const ReferenceDispatch* dispatch;

    SceneNode* Get3D()
    {
        return dispatch->Get3D(this);
    }
};

void GameScript_LogFormError(Reference* reference, const char* message, ScriptVM* vm,
                   uint32_t stackId, uint32_t severity);
bool Actor_ShouldBeRagdolled(Reference* actor);
bool ActorUtils_SnapIntoInteraction(Reference* actor, Reference* interactionObject);

bool GameScript_mem_Actor_SnapIntoInteraction(ScriptVM* vm, uint32_t stackId, Reference* actor,
                   Reference* interactionObject)
{
    if (!actor->Get3D())
        GameScript_LogFormError(actor, "Cannot call SnapIntoInteraction on actors without 3D", vm, stackId, 2);

    bool snapped = false;
    if (Actor_ShouldBeRagdolled(actor))
    {
        GameScript_LogFormError(actor, "An actor that wants to be ragdolled should not SnapIntoInteraction", vm, stackId, 2);
    }
    else if (interactionObject)
    {
        if (!interactionObject->Get3D())
            GameScript_LogFormError(interactionObject, "Cannot SnapIntoInteraction into an object without 3D", vm, stackId, 2);
        else
            snapped = ActorUtils_SnapIntoInteraction(actor, interactionObject);
    }
    return snapped;
}
}   // namespace f4m_14138b690

// @f4 0x14138b750
// GameScript::`anonymous namespace'::mem_Actor_StartCannibal   bgsactorbindings.cpp:2667
namespace f4m_14138b760 {
typedef uint64_t vfunc_t(...);

class TESForm;
namespace BSScript {
class IVirtualMachine;
namespace ErrorLogger {
enum Severity {};
}
}
namespace GameScript { void LogFormError(TESForm const *, char const *, BSScript::IVirtualMachine *, unsigned int, BSScript::ErrorLogger::Severity); }
void GameScript_mem_Actor_StartCannibal(uint8_t *a1,uint32_t a2,uint8_t *a3,uint8_t *a4);

extern uint8_t DAT_142d8dce0;

uint8_t BSFixedString_ctor(uint8_t *);
void BSFixedString_dtor(uint8_t *);
uint8_t BSScript_ICachedErrorMessage_ctor(uint8_t *);
void BSScript_ICachedErrorMessage_dtor(uint8_t *);

void GameScript_mem_Actor_StartCannibal(uint8_t *a1,uint32_t a2,uint8_t *a3,uint8_t *a4)
{
    char v1;
    uint8_t *v2;
    struct { uint8_t **f0; char *f1; } m_s28;
    uint8_t s18[16];

    if (a4 != (uint8_t *)0x0) {
        v2 = a4[0x1a] == 0x41 ? a4 : (uint8_t *)0x0;
        if (v2 != (uint8_t *)0x0) {
            v1 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)a4 + 0x600)))(a4,0));
            if ((v1 != '\0') && (*(int64_t *)(a4 + 0x300) != 0)) {
                (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)a3 + 0x720)))(a3,a4);
                return;
            }
            v1 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)a4 + 0x600)))(a4,0));
            if (v1 == '\0') {
                GameScript::LogFormError((TESForm const *)(a4), (char const *)("Actor param is not dead so actor cannot start cannibal on the actor"), (BSScript::IVirtualMachine *)(a1), a2, (BSScript::ErrorLogger::Severity)(2));
                return;
            }
            if (*(int64_t *)(a4 + 0x300) != 0) {
                return;
            }
            GameScript::LogFormError((TESForm const *)(a3), (char const *)("Actor param has no AI process so actor cannot start cannibal on the actor"), (BSScript::IVirtualMachine *)(a1), a2, (BSScript::ErrorLogger::Severity)(2));
            return;
        }
    }
    BSScript_ICachedErrorMessage_ctor((uint8_t *)&m_s28.f0);
    m_s28.f0 = (uint8_t **)(&DAT_142d8dce0);
    m_s28.f1 = "Cannot start cannibal  with a None actor";
    BSFixedString_ctor(s18);
    (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)a1 + 0x1e0)))(a1,&m_s28.f0,a2,2);
    BSFixedString_dtor(s18);
    BSScript_ICachedErrorMessage_dtor((uint8_t *)&m_s28.f0);
    return;
}
}   // namespace f4m_14138b760

// @f4 0x14138baa0
// GameScript::`anonymous namespace'::mem_Actor_StartFrenzyAttack   bgsactorbindings.cpp:2733
namespace f4m_14138bab0 {
// The process memory manager and its one-time-init state.  src: reasoned name
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* pManager, int* pState);
extern "C" void* MemoryManager_Allocate(void* pManager, size_t uiSize, bool bAligned, uint32_t uiExtra);

// Builds the random target selector.  src: reasoned name
extern "C" void* CombatTargetSelectorRandom_ctor(void* pNew, void* pParent, uint32_t uiFlags, float fFirst, float fSecond);

// Stores the new selector in the container's smart pointer.  src: reasoned name
extern "C" void CombatController_SetDefaultTargetSelector(void* pContainer, void* pNew);

// The constructed selector, 0x38 bytes.  src: reasoned name
struct TargetSelector
{
    uint8_t m_auData[0x38];
};

// The owning object with the selector container at 0x328.  src: reasoned name
struct Owner
{
    uint8_t m_auUnk000[0x328];
    void* m_pSelector;  // 0x328
};

// Replaces the container's selector when the given limit is positive.  src: reasoned name
void GameScript_mem_Actor_StartFrenzyAttack(int iA, float fB, Owner* pOwner, float fArg4, float fLimit)
{
    if (fLimit > 0.0f)
    {
        void* pContainer = pOwner->m_pSelector;
        if (pContainer != NULL)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

            void* pNew = MemoryManager_Allocate(DAT_1438cc980, sizeof(TargetSelector), false, 0);
            if (pNew != NULL)
                pNew = CombatTargetSelectorRandom_ctor(pNew, pContainer, 3, fArg4, fLimit);

            CombatController_SetDefaultTargetSelector(pContainer, pNew);
        }
    }
}
}   // namespace f4m_14138bab0

// @f4 0x14138bcf0
// GameScript::`anonymous namespace'::mem_Actor_StopCombat   bgsactorbindings.cpp:2780
namespace f4m_14138bd00 {
void ExtraDataList_RemovePlayerCrimeListExtra(char*, char*);
void Actor_SetAngryAtPlayer(char*, uint32_t);
extern char* TESObjectREFR_pPlayerRefr;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_mem_Actor_StopCombat(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>((arg2 + 0x328));
    if (value1 != 0) {
        *reinterpret_cast<uint8_t*>((value1 + 0x189)) = 1;
    } else {
        char* value2 = TESObjectREFR_pPlayerRefr;
        if (arg2 == value2) {
            char* value3 = *reinterpret_cast<char**>(arg2);
            (*reinterpret_cast<void (***)(char*)>(arg2))[256](arg2);
        }
    }
    char* value7 = *reinterpret_cast<char**>((arg2 + 0x100));
    ExtraDataList_RemovePlayerCrimeListExtra(value7, arg2);
    Actor_SetAngryAtPlayer(arg2, 0);
}
}   // namespace f4m_14138bd00

// @f4 0x14138bd90
// GameScript::A0x930aebc0::`anonymous namespace'::SwitchFromHelper   bgsactorbindings.cpp:2811
namespace f4m_14138bda0 {
extern void* TESObjectREFR_pPlayerRefr;

uint8_t PowerArmor_IsExitLocationClear(void*, int);
void PowerArmor_SwitchFromPowerArmorStart(void*);
void Actor_InitiateClearPowerArmorExit(void*);

bool GameScript_A0x930aebc0_SwitchFromHelper(void* object)
{
    if (PowerArmor_IsExitLocationClear(object, 0) != 0) {
        PowerArmor_SwitchFromPowerArmorStart(object);
        return true;
    }
    if (object != TESObjectREFR_pPlayerRefr) {
        Actor_InitiateClearPowerArmorExit(object);
        return true;
    }
    return false;
}
}   // namespace f4m_14138bda0

// @f4 0x14138c2b0
// GameScript::`anonymous namespace'::mem_Actor_UnequipItemSlot   bgsactorbindings.cpp:2958
namespace f4m_14138c2c0 {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct VirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

// Stand-in for the actor class: only the virtual slots up to the one this function calls.
struct Actor {
    virtual void Slot000() {}
    virtual void Slot001() {}
    virtual void Slot002() {}
    virtual void Slot003() {}
    virtual void Slot004() {}
    virtual void Slot005() {}
    virtual void Slot006() {}
    virtual void Slot007() {}
    virtual void Slot008() {}
    virtual void Slot009() {}
    virtual void Slot010() {}
    virtual void Slot011() {}
    virtual void Slot012() {}
    virtual void Slot013() {}
    virtual void Slot014() {}
    virtual void Slot015() {}
    virtual void Slot016() {}
    virtual void Slot017() {}
    virtual void Slot018() {}
    virtual void Slot019() {}
    virtual void Slot020() {}
    virtual void Slot021() {}
    virtual void Slot022() {}
    virtual void Slot023() {}
    virtual void Slot024() {}
    virtual void Slot025() {}
    virtual void Slot026() {}
    virtual void Slot027() {}
    virtual void Slot028() {}
    virtual void Slot029() {}
    virtual void Slot030() {}
    virtual void Slot031() {}
    virtual void Slot032() {}
    virtual void Slot033() {}
    virtual void Slot034() {}
    virtual void Slot035() {}
    virtual void Slot036() {}
    virtual void Slot037() {}
    virtual void Slot038() {}
    virtual void Slot039() {}
    virtual void Slot040() {}
    virtual void Slot041() {}
    virtual void Slot042() {}
    virtual void Slot043() {}
    virtual void Slot044() {}
    virtual void Slot045() {}
    virtual void Slot046() {}
    virtual void Slot047() {}
    virtual void Slot048() {}
    virtual void Slot049() {}
    virtual void Slot050() {}
    virtual void Slot051() {}
    virtual void Slot052() {}
    virtual void Slot053() {}
    virtual void Slot054() {}
    virtual void Slot055() {}
    virtual void Slot056() {}
    virtual void Slot057() {}
    virtual void Slot058() {}
    virtual void Slot059() {}
    virtual void Slot060() {}
    virtual void Slot061() {}
    virtual void Slot062() {}
    virtual void Slot063() {}
    virtual void Slot064() {}
    virtual void Slot065() {}
    virtual void Slot066() {}
    virtual void Slot067() {}
    virtual void Slot068() {}
    virtual void Slot069() {}
    virtual void Slot070() {}
    virtual void Slot071() {}
    virtual void Slot072() {}
    virtual void Slot073() {}
    virtual void Slot074() {}
    virtual void Slot075() {}
    virtual void Slot076() {}
    virtual void Slot077() {}
    virtual void Slot078() {}
    virtual void Slot079() {}
    virtual void Slot080() {}
    virtual void Slot081() {}
    virtual void Slot082() {}
    virtual void Slot083() {}
    virtual void Slot084() {}
    virtual void Slot085() {}
    virtual void Slot086() {}
    virtual void Slot087() {}
    virtual void Slot088() {}
    virtual void Slot089() {}
    virtual void Slot090() {}
    virtual void Slot091() {}
    virtual void Slot092() {}
    virtual void Slot093() {}
    virtual void Slot094() {}
    virtual void Slot095() {}
    virtual void Slot096() {}
    virtual void Slot097() {}
    virtual void Slot098() {}
    virtual void Slot099() {}
    virtual void Slot100() {}
    virtual void Slot101() {}
    virtual void Slot102() {}
    virtual void Slot103() {}
    virtual void Slot104() {}
    virtual void Slot105() {}
    virtual void Slot106() {}
    virtual void Slot107() {}
    virtual void Slot108() {}
    virtual void Slot109() {}
    virtual void Slot110() {}
    virtual void Slot111() {}
    virtual void Slot112() {}
    virtual void Slot113() {}
    virtual void Slot114() {}
    virtual void Slot115() {}
    virtual void UnequipSlotVirtual(unsigned int slot, void* extra) {}
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

extern char DAT_142d8dfc8;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* object);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);

// Papyrus native: unequips the item in a slot by calling the actor's virtual, or reports a slot outside the valid range.
void GameScript_mem_Actor_UnequipItemSlot(VirtualMachine* virtualMachine, unsigned int stackId, Actor* self, int slot)
{
    if ((unsigned int)slot < 44) {
        self->UnequipSlotVirtual((unsigned int)slot, nullptr);
    } else {
        char message[0x400];
        FormatTextBuffer(message, 0x400, "Slot of %u is out of range", slot);
        CachedErrorMessageImpl errorMessage;
        BSScript_ICachedErrorMessage_ctor(&errorMessage);
        errorMessage.vtable = &DAT_142d8dfc8;
        errorMessage.message = message;
        BSFixedString_ctor(&errorMessage.name);
        virtualMachine->LogError(&errorMessage, stackId, 2);
        BSFixedString_dtor(&errorMessage.name);
        BSScript_ICachedErrorMessage_dtor(&errorMessage);
    }
}
}   // namespace f4m_14138c2c0

// @f4 0x14138c380
// GameScript::`anonymous namespace'::mem_Actor_UnlockOwnedDoorsInCell   bgsactorbindings.cpp:2974
namespace f4m_14138c390 {
struct ScriptVM;
struct Position;
struct Cell;

struct ObjectReference
{
    Cell* GetParentCell() const
    {
        const size_t parentCellOffset = 0xb8;
        return *reinterpret_cast<Cell* const*>(
            reinterpret_cast<const char*>(this) + parentCellOffset);
    }
};

struct Cell
{
    bool IsInterior() const
    {
        const size_t flagsOffset = 0x40;
        return (reinterpret_cast<const uint8_t*>(this)[flagsOffset] & 1) != 0;
    }
};

const Position* Actor_GetLocationOnActor(ObjectReference* reference);
bool AIProcessUtils_UnLockDoorsatLocation(ObjectReference* candidate, ObjectReference* owner);
bool TESObjectCELL_EnumReferencesCloseToPoint(Cell* cell, const Position* center, float radius, const Position* origin,
                   float height, bool (*visitor)(ObjectReference*, ObjectReference*),
                   ObjectReference* owner);
void GameScript_LogFormError(ObjectReference* reference, const char* message, ScriptVM* vm,
                   uint32_t stackId, uint32_t severity);

void GameScript_mem_Actor_UnlockOwnedDoorsInCell(ScriptVM* vm, uint32_t stackId, ObjectReference* reference)
{
    Cell* cell = reference->GetParentCell();
    if (cell && cell->IsInterior())
    {
        TESObjectCELL_EnumReferencesCloseToPoint(cell, Actor_GetLocationOnActor(reference), FLT_MAX, Actor_GetLocationOnActor(reference),
                      FLT_MAX, AIProcessUtils_UnLockDoorsatLocation, reference);
    }
    else
    {
        GameScript_LogFormError(reference,
            "has no parentcell or parentcell is not an interior so can not unlock any doors",
            vm, stackId, 2);
    }
}
}   // namespace f4m_14138c390

// @f4 0x14138c580
// GameScript::`anonymous namespace'::mem_Actor_WouldRefuseCommand   bgsactorbindings.cpp:3026
namespace f4m_14138c590 {
class Actor;
class TESObjectREFR;

extern const void* DAT_142d8dce0[];  // CachedErrorMessageImpl<const char*> vtable

// Cached error message posted to the virtual machine.
struct CachedStringMessage {
    const void* const* vtable;
    const char* text;
    void* message;
};

class VirtualMachine {
public:
    void PostError(CachedStringMessage* error, uint32_t stackID, uint32_t severity) {
        PostErrorImpl(error, stackID, severity);
    }

private:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void PostErrorImpl(CachedStringMessage* error, uint32_t stackID, uint32_t severity);  // slot 60
};

void BSScript_ICachedErrorMessage_ctor(CachedStringMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedStringMessage* message);
void BSFixedString_ctor(void** text);
void BSFixedString_dtor(void** text);
uint32_t TESObjectREFR_CalculateWouldDoFavor(TESObjectREFR* target, Actor* actor);

namespace PapyrusActor {
uint32_t WouldRefuseCommand(VirtualMachine* vm, uint32_t stackID, Actor* actor, TESObjectREFR* target);
}

// Actor.WouldRefuseCommand: whether the actor would refuse a command on the target.
uint32_t PapyrusActor::WouldRefuseCommand(VirtualMachine* vm, uint32_t stackID, Actor* actor,
                                      TESObjectREFR* target)  // src: STRING "WouldRefuseCommand"
{
    uint32_t result = 0;
    if (target) {
        result = TESObjectREFR_CalculateWouldDoFavor(target, actor);
    } else {
        CachedStringMessage error;
        BSScript_ICachedErrorMessage_ctor(&error);
        error.vtable = DAT_142d8dce0;
        error.text = "Cannot check doing a command on a none ref";
        BSFixedString_ctor(&error.message);
        vm->PostError(&error, stackID, 2);
        BSFixedString_dtor(&error.message);
        BSScript_ICachedErrorMessage_dtor(&error);
    }
    return result;
}
}   // namespace f4m_14138c590

// @f4 0x14138c620
// GameScript::`anonymous namespace'::mem_Actor_StartSneaking   bgsactorbindings.cpp:3039
namespace f4m_14138c630 {
struct VirtualMachine;

struct Actor;

struct ScalarValue {
    float value;
};


struct DefaultObjectManager {
    unsigned char field_0000[0x1a0];
    void* field_01a0;
};

struct ActionData {
    void* vtable;
    unsigned char field_08[0x20];
    BSFixedString field_28;
    BSFixedString field_30;
    unsigned int field_38;
    unsigned char field_3c[0x04];
    __m128i field_40;
    unsigned int field_50;
    unsigned char field_54[0x04];
    unsigned int field_58;
};

extern char DAT_142c4a2a8;
extern char DAT_142c4a270;

DefaultObjectManager* BSTSingletonImplicit_QInstance();
void ActionInput_ctor(ActionData* action, int actionType, Actor* actor, void* defaultObject, void* unused, ScalarValue value);
void ActionInput_dtor(ActionData* action);
void TESActionData_DoIt(ActionData* action);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);

// Papyrus native body: builds a default action record for the actor and runs it.
void GameScript_mem_Actor_StartSneaking(VirtualMachine* vm, unsigned int stackId, Actor* actor)
{
    DefaultObjectManager* manager = BSTSingletonImplicit_QInstance();
    ScalarValue zero;
    zero.value = 0.0f;
    ActionData action;
    ActionInput_ctor(&action, 2, actor, manager->field_01a0, nullptr, zero);
    BSFixedString_ctor(&action.field_28);
    BSFixedString_ctor(&action.field_30);
    action.field_40 = _mm_setzero_si128();
    action.vtable = &DAT_142c4a2a8;
    action.field_38 = 0;
    action.field_50 = 0;
    action.field_58 = 0;
    TESActionData_DoIt(&action);
    action.vtable = &DAT_142c4a270;
    BSFixedString_dtor(&action.field_30);
    BSFixedString_dtor(&action.field_28);
    ActionInput_dtor(&action);
}
}   // namespace f4m_14138c630

// @f4 0x14138c950
// GameScript::BindActorToScript   bgsactorbindings.cpp:3249
namespace f4m_14138c960 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t etMemContextS; // allocation context of the current thread

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateScriptMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Saves the thread's allocation context on entry and puts it back on exit.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kString = 2,
        kInteger = 3,
        kFloat = 4,
        kBoolean = 5,
        kVariable = 6
    };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    ScriptType() {}
    explicit ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

typedef void (*NativeCallback)();

// Layout of BSScript::NF_util::NativeFunctionBase followed by the callback of the NativeFunction classes.
struct NativeFunction
{
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint16_t parameterCount;
    uint16_t parameterCapacity;
    uint32_t parameterFlags;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t userFlags;
    const char* documentation;
    NativeCallback callback;
};

struct VirtualMachine
{
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(NativeFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

NativeFunction* NF_util_NativeFunctionBase_ctor(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);

void GameScript_mem_Actor_AddPerk();
NativeFunction* BSScript_NativeFunction2_ctor(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_AddSpell();
NativeFunction* BSScript_NativeFunction2_ctor_2(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void f_2_mem_Actor_AllowBleedoutDialogue_Actor_AllowBleedoutDialogue();
extern const void* const DAT_142d95078[];
void GameScript_mem_Actor_AllowPCDialogue();
void GameScript_mem_Actor_AttachAshPile();
NativeFunction* BSScript_NativeFunction1_ctor(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_AttemptAnimationSetSwitch();
extern const void* const DAT_142d95228[];
void f_3_mem_Actor_CanFlyHere_Actor_CanFlyHere();
extern const void* const DAT_142d95308[];
void GameScript_mem_Actor_ChangeAnimArchetype();
NativeFunction* BSScript_NativeFunction1_ctor_2(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_ChangeAnimFlavor();
void GameScript_mem_Actor_ChangeHeadPart();
NativeFunction* BSScript_NativeFunction3_ctor(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_ClearArrested();
void GameScript_mem_Actor_ClearExpressionOverride();
void GameScript_mem_Actor_ClearExtraArrows_2();
void GameScript_mem_Actor_ClearLookAt();
void GameScript_mem_Actor_Dismember();
NativeFunction* BSScript_NativeFunction4_ctor(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void f_4_mem_Actor_Dismount_Actor_Dismount();
void f_5_mem_Actor_DispelAllSpells_Actor_DispelAllSpells();
void GameScript_mem_Actor_DispelSpell();
NativeFunction* BSScript_NativeFunction1_ctor_3(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void f_6_mem_Actor_DoCombatSpellApply_Actor_DoCombatSpellApply();
NativeFunction* BSScript_NativeFunction2_ctor_3(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void f_7_mem_Actor_EnableAI_Actor_EnableAI();
extern const void* const DAT_142d95838[];
void GameScript_mem_Actor_EndDeferredKill_2();
void GameScript_mem_Actor_EquipItem();
NativeFunction* BSScript_NativeFunction3_ctor_2(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_EquipSpell();
NativeFunction* BSScript_NativeFunction2_ctor_4(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_EvaluatePackage();
void GameScript_mem_Actor_GetAllCombatTargets();
void BSScript_ArrayWrapper_QTypeInfo(ScriptType *, VirtualMachine *);
extern const void* const DAT_142d95a98[];
void f_8_mem_Actor_GetBribeAmount_Actor_GetBribeAmount();
extern const void* const DAT_142d95b78[];
void f_9_mem_Actor_GetCrimeFaction_Actor_GetCrimeFaction();
NativeFunction* BSScript_NativeFunction0_ctor(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_GetCombatState_2();
void GameScript_mem_Actor_GetCombatTarget();
NativeFunction* BSScript_NativeFunction0_ctor_2(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_GetCurrentPackage();
NativeFunction* BSScript_NativeFunction0_ctor_3(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_GetDialogueTarget();
void GameScript_mem_Actor_GetEquippedSpell();
NativeFunction* BSScript_NativeFunction1_ctor_4(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_GetEquippedWeapon();
NativeFunction* BSScript_NativeFunction1_ctor_5(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void f_10_mem_Actor_GetEquippedShield_Actor_GetEquippedShield();
NativeFunction* BSScript_NativeFunction0_ctor_4(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_GetEquippedItemType();
extern const void* const DAT_142d96158[];
void GameScript_mem_Actor_GetFactionRank();
NativeFunction* BSScript_NativeFunction1_ctor_6(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_GetFactionReaction();
NativeFunction* BSScript_NativeFunction1_ctor_7(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void f_11_mem_Actor_GetFlyingState_Actor_GetFlyingState();
void f_12_mem_Actor_GetGoldAmount_Actor_GetGoldAmount();
extern const void* const DAT_142d96398[];
void GameScript_mem_Actor_GetHighestRelationshipRank();
void GameScript_mem_Actor_GetKiller();
void GameScript_mem_Actor_GetForcedLandingMarker();
NativeFunction* BSScript_NativeFunction0_ctor_5(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void f_13_mem_Actor_GetLevel_Actor_GetLevel();
void GameScript_mem_Actor_GetLeveledActorBase();
NativeFunction* BSScript_NativeFunction0_ctor_6(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void f_14_mem_Actor_GetLightLevel_Actor_GetLightLevel();
extern const void* const DAT_142d96638[];
void GameScript_mem_Actor_GetLowestRelationshipRank();
void f_15_mem_Actor_GetNoBleedoutRecovery_Actor_GetNoBleedoutRecovery();
void GameScript_mem_Actor_GetPlayerControls();
void f_16_mem_Actor_GetRace_Actor_GetRace();
NativeFunction* BSScript_NativeFunction0_ctor_7(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_GetRelationshipRank();
NativeFunction* BSScript_NativeFunction1_ctor_8(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_GetSitState();
void GameScript_mem_Actor_GetSleepState();
void GameScript_mem_Actor_HasAssociation();
NativeFunction* BSScript_NativeFunction2_ctor_5(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_HasDetectionLOS();
NativeFunction* BSScript_NativeFunction1_ctor_9(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_HasFamilyRelationship();
NativeFunction* BSScript_NativeFunction1_ctor_10(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_HasMagicEffect();
NativeFunction* BSScript_NativeFunction1_ctor_11(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_HasMagicEffectWithKeyword();
void GameScript_mem_Actor_HasParentRelationship();
void GameScript_mem_Actor_HasPerk();
NativeFunction* BSScript_NativeFunction1_ctor_12(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_HasSpell();
NativeFunction* BSScript_NativeFunction1_ctor_13(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void f_17_mem_Actor_IsAIEnabled_Actor_IsAIEnabled();
void GameScript_mem_Actor_IsAlarmed();
void f_18_mem_Actor_IsAlerted_Actor_IsAlerted();
void GameScript_mem_Actor_IsAllowedToFly_2();
void GameScript_mem_Actor_IsArrested();
void f_19_mem_Actor_IsArrestingTarget_Actor_IsArrestingTarget();
void f_20_mem_Actor_IsBeingRidden_Actor_IsBeingRidden();
void f_21_mem_Actor_IsBeingRiddenBy_Actor_IsBeingRiddenBy();
void GameScript_mem_Actor_IsBleedingOut();
void f_22_mem_Actor_IsBribed_Actor_IsBribed();
void f_23_mem_Actor_IsChild_Actor_IsChild();
void f_24_mem_Actor_IsCommandedActor_Actor_IsCommandedActor();
void GameScript_mem_Actor_IsDead();
void GameScript_mem_Actor_IsDetectedBy();
void GameScript_mem_Actor_IsDismembered();
NativeFunction* BSScript_NativeFunction1_ctor_14(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void f_25_mem_Actor_IsDoingFavor_Actor_IsDoingFavor();
void GameScript_mem_Actor_IsEquipped();
void f_26_mem_Actor_IsEssential_Actor_IsEssential();
void f_27_mem_Actor_IsFlying_Actor_IsFlying();
void f_28_mem_Actor_IsGhost_Actor_IsGhost();
NativeFunction* BSScript_NativeFunction0_ctor_8(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void f_29_mem_Actor_IsGuard_Actor_IsGuard();
void f_30_mem_Actor_IsHostileToActor_Actor_IsHostileToActor();
void f_31_mem_Actor_IsInCombat_Actor_IsInCombat();
void f_32_mem_Actor_IsInFaction_Actor_IsInFaction();
NativeFunction* BSScript_NativeFunction1_ctor_15(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void f_33_mem_Actor_IsInIronSights_Actor_IsInIronSights();
void f_34_mem_Actor_IsInKillMove_Actor_IsInKillMove();
void f_35_mem_Actor_IsInScene_Actor_IsInScene();
void f_36_mem_Actor_IsIntimidated_Actor_IsIntimidated();
void f_37_mem_Actor_IsOnMount_Actor_IsOnMount();
void f_38_mem_Actor_IsOverEncumbered_Actor_IsOverEncumbered();
void GameScript_mem_Actor_IsPlayersLastRiddenHorse();
void f_39_mem_Actor_IsPlayerTeammate_Actor_IsPlayerTeammate();
void f_40_mem_Actor_IsRunning_Actor_IsRunning();
void f_41_mem_Actor_IsSeatOccupied_Actor_IsSeatOccupied();
void f_42_mem_Actor_IsSneaking_Actor_IsSneaking();
void f_43_mem_Actor_IsSprinting_Actor_IsSprinting();
void f_44_mem_Actor_IsTalking_Actor_IsTalking();
void f_45_mem_Actor_IsTrespassing_Actor_IsTrespassing();
void f_46_mem_Actor_IsUnconscious_Actor_IsUnconscious();
void f_47_mem_Actor_IsWeaponDrawn_Actor_IsWeaponDrawn();
void GameScript_mem_Actor_KillSilent();
NativeFunction* BSScript_NativeFunction1_ctor_16(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_Kill();
void GameScript_mem_Actor_MarkItemAsFavorite();
NativeFunction* BSScript_NativeFunction2_ctor_6(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_ModFactionRank();
NativeFunction* BSScript_NativeFunction2_ctor_7(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_latentMem_Actor_MoveToPackageLocation();
extern const void* const DAT_142d97318[];
void GameScript_mem_Actor_OpenInventory_2();
NativeFunction* BSScript_NativeFunction1_ctor_17(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_latentMem_Actor_PathToReference();
NativeFunction* BSScript_NativeFunction2_ctor_8(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
extern const void* const DAT_142d974c8[];
void GameScript_mem_Actor_PlayIdle();
NativeFunction* BSScript_NativeFunction1_ctor_18(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_PlayIdleAction();
NativeFunction* BSScript_NativeFunction2_ctor_9(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_PlayIdleWithTarget();
NativeFunction* BSScript_NativeFunction2_ctor_10(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_PlaySubGraphAnimation();
NativeFunction* BSScript_NativeFunction1_ctor_19(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void f_48_mem_Actor_RemoveFromFaction_Actor_RemoveFromFaction();
NativeFunction* BSScript_NativeFunction1_ctor_20(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_RemoveFromAllFactions();
NativeFunction* BSScript_NativeFunction0_ctor_9(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_RemovePerk();
NativeFunction* BSScript_NativeFunction1_ctor_21(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_RemoveSpell();
void f_49_mem_Actor_ResetHealthAndLimbs_Actor_ResetHealthAndLimbs();
void GameScript_latentMem_Actor_Resurrect();
void GameScript_mem_Actor_SendAssaultAlarm();
void GameScript_mem_Actor_SendTrespassAlarm();
void f_50_mem_Actor_SetAlert_Actor_SetAlert();
void GameScript_mem_Actor_SetAllowFlying();
NativeFunction* BSScript_NativeFunction3_ctor_3(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_SetAlpha();
NativeFunction* BSScript_NativeFunction2_ctor_11(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void f_51_mem_Actor_SetAttackActorOnSight_Actor_SetAttackActorOnSight();
void GameScript_mem_Actor_SetAvoidPlayer();
void f_52_mem_Actor_SetBribed_Actor_SetBribed();
void GameScript_mem_Actor_SetCommandState();
void f_53_mem_Actor_SetCanDoCommand_Actor_SetCanDoCommand();
void f_54_mem_Actor_SetCombatStyle_Actor_SetCombatStyle();
NativeFunction* BSScript_NativeFunction1_ctor_22(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void f_55_mem_Actor_SetCrimeFaction_Actor_SetCrimeFaction();
void GameScript_mem_Actor_SetCriticalStage();
NativeFunction* BSScript_NativeFunction1_ctor_23(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void f_56_mem_Actor_SetDoingFavor_Actor_SetDoingFavor();
NativeFunction* BSScript_NativeFunction2_ctor_12(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_ChangeAnimFaceArchetype();
NativeFunction* BSScript_NativeFunction1_ctor_24(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_SetEssential();
void GameScript_mem_Actor_SetEyeTexture();
NativeFunction* BSScript_NativeFunction1_ctor_25(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_SetFactionRank();
void f_57_mem_Actor_SetGhost_Actor_SetGhost();
void f_58_mem_Actor_SetHasChargenSkeleton_Actor_SetHasChargenSkeleton();
void GameScript_mem_Actor_SetHeadTracking_2();
void GameScript_mem_Actor_SetForcedLandingMarker();
NativeFunction* BSScript_NativeFunction1_ctor_26(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void f_59_mem_Actor_SetIntimidated_Actor_SetIntimidated();
void GameScript_mem_Actor_SetLookAt();
NativeFunction* BSScript_NativeFunction2_ctor_13(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void f_60_mem_Actor_SetNoBleedoutRecovery_Actor_SetNoBleedoutRecovery();
void f_61_mem_Actor_SetNotShowOnStealthMeter_Actor_SetNotShowOnStealthMeter();
void GameScript_mem_Actor_SetOutfit();
NativeFunction* BSScript_NativeFunction2_ctor_14(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_SetOverrideVoiceType();
NativeFunction* BSScript_NativeFunction1_ctor_27(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_SetPlayerControls();
void GameScript_mem_Actor_SetPlayerResistingArrest();
void f_62_mem_Actor_SetPlayerTeammate_Actor_SetPlayerTeammate();
void GameScript_mem_Actor_SetProtected();
void GameScript_mem_Actor_SetRace();
NativeFunction* BSScript_NativeFunction1_ctor_28(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_SetRelationshipRank();
NativeFunction* BSScript_NativeFunction2_ctor_15(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_SetRestrained();
NativeFunction* BSScript_NativeFunction1_ctor_29(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_SetSubGraphFloatVariable();
NativeFunction* BSScript_NativeFunction2_ctor_16(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_SetUnconscious();
void GameScript_mem_Actor_SetVehicle();
void GameScript_mem_Actor_ShowBarterMenu_2();
void GameScript_mem_Actor_SnapIntoInteraction();
void GameScript_mem_Actor_StartCannibal();
void GameScript_mem_Actor_StartCombat();
NativeFunction* BSScript_NativeFunction2_ctor_17(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_StartDeferredKill();
void GameScript_mem_Actor_StartFrenzyAttack();
NativeFunction* BSScript_NativeFunction2_ctor_18(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_StartVampireFeed();
void GameScript_mem_Actor_StopCombat();
void GameScript_mem_Actor_StopCombatAlarm();
void GameScript_mem_Actor_SwitchToPowerArmor();
void GameScript_mem_Actor_TrapSoul();
void GameScript_mem_Actor_UnequipAll_2();
void GameScript_mem_Actor_UnequipItem();
void GameScript_mem_Actor_UnequipItemSlot();
void GameScript_mem_Actor_UnequipSpell();
void GameScript_mem_Actor_UnlockOwnedDoorsInCell();
void f_63_mem_Actor_WillIntimidateSucceed_Actor_WillIntimidateSucceed();
void GameScript_mem_Actor_WornHasKeyword();
void GameScript_mem_Actor_WouldBeStealing();
void GameScript_mem_Actor_WouldRefuseCommand();
NativeFunction* BSScript_NativeFunction1_ctor_30(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_Actor_StartSneaking();
void GameScript_mem_Actor_DrawWeapon();
void GameScript_mem_Actor_DogPlaceInMouth();
void f_64_mem_Actor_DogDropItems_Actor_DogDropItems();

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    NF_util_NativeFunctionBase_ctor(function, name, scriptClass, false, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    NF_util_NativeFunctionBase_ctor(function, name, scriptClass, false, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructFunction2(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second)
{
    NF_util_NativeFunctionBase_ctor(function, name, scriptClass, false, 2);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    function->parameters[1].type = ScriptType(second);
    context.Leave();
    return function;
}

typedef NativeFunction* (*ObjectFunctionConstructor)(NativeFunction* function, const char* name,
                                                     const char* scriptClass, NativeCallback callback,
                                                     VirtualMachine*& machine);


inline NativeFunction* ConstructTypedResult(NativeFunction* function, const char* name, const char* scriptClass,
    NativeCallback callback, const void* dispatch, void (*resolve)(ScriptType*, VirtualMachine*), VirtualMachine*& machine)
{
    NF_util_NativeFunctionBase_ctor(function, name, scriptClass, false, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    ScriptType result;
    resolve(&result, machine);
    function->returnType = result;
    context.Leave();
    return function;
}

inline NativeFunction* ConstructLatentObjectFunction(NativeFunction *function, ObjectFunctionConstructor construct, const char* name,
    const char* scriptClass, NativeCallback callback, VirtualMachine*& machine, const void *dispatch, ScriptType::Kind result)
{
    construct(function, name, scriptClass, callback, machine);
        function->dispatch = dispatch;
        function->returnType = ScriptType(result);
        function->isLatent = true;
    return function;
}

void* op_new(size_t);
MemoryManager *MemoryManager_Instance();
void GameScript_BindActorToScript(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x17);
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction2_ctor(storage, "AddPerk", "Actor", GameScript_mem_Actor_AddPerk, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction2_ctor_2(storage, "AddSpell", "Actor", GameScript_mem_Actor_AddSpell, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction1(storage, "AllowBleedoutDialogue", "Actor", f_2_mem_Actor_AllowBleedoutDialogue_Actor_AllowBleedoutDialogue, DAT_142d95078, ScriptType::kNone, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction1(storage, "AllowPCDialogue", "Actor", GameScript_mem_Actor_AllowPCDialogue, DAT_142d95078, ScriptType::kNone, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor(storage, "AttachAshPile", "Actor", GameScript_mem_Actor_AttachAshPile, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "AttemptAnimationSetSwitch", "Actor", GameScript_mem_Actor_AttemptAnimationSetSwitch, DAT_142d95228, ScriptType::kNone) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "CanFlyHere", "Actor", f_3_mem_Actor_CanFlyHere_Actor_CanFlyHere, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_2(storage, "ChangeAnimArchetype", "Actor", GameScript_mem_Actor_ChangeAnimArchetype, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_2(storage, "ChangeAnimFlavor", "Actor", GameScript_mem_Actor_ChangeAnimFlavor, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction3_ctor(storage, "ChangeHeadPart", "Actor", GameScript_mem_Actor_ChangeHeadPart, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "ClearArrested", "Actor", GameScript_mem_Actor_ClearArrested, DAT_142d95228, ScriptType::kNone) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "ClearExpressionOverride", "Actor", GameScript_mem_Actor_ClearExpressionOverride, DAT_142d95228, ScriptType::kNone) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "ClearExtraArrows", "Actor", GameScript_mem_Actor_ClearExtraArrows_2, DAT_142d95228, ScriptType::kNone) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "ClearLookAt", "Actor", GameScript_mem_Actor_ClearLookAt, DAT_142d95228, ScriptType::kNone) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction4_ctor(storage, "Dismember", "Actor", GameScript_mem_Actor_Dismember, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "Dismount", "Actor", f_4_mem_Actor_Dismount_Actor_Dismount, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "DispelAllSpells", "Actor", f_5_mem_Actor_DispelAllSpells_Actor_DispelAllSpells, DAT_142d95228, ScriptType::kNone) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_3(storage, "DispelSpell", "Actor", GameScript_mem_Actor_DispelSpell, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction2_ctor_3(storage, "DoCombatSpellApply", "Actor", f_6_mem_Actor_DoCombatSpellApply_Actor_DoCombatSpellApply, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction2(storage, "EnableAI", "Actor", f_7_mem_Actor_EnableAI_Actor_EnableAI, DAT_142d95838, ScriptType::kNone, ScriptType::kBoolean, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "EndDeferredKill", "Actor", GameScript_mem_Actor_EndDeferredKill_2, DAT_142d95228, ScriptType::kNone) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction3_ctor_2(storage, "EquipItem", "Actor", GameScript_mem_Actor_EquipItem, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction2_ctor_4(storage, "EquipSpell", "Actor", GameScript_mem_Actor_EquipSpell, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction1(storage, "EvaluatePackage", "Actor", GameScript_mem_Actor_EvaluatePackage, DAT_142d95078, ScriptType::kNone, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructTypedResult(storage, "GetAllCombatTargets", "Actor", GameScript_mem_Actor_GetAllCombatTargets, DAT_142d95a98, BSScript_ArrayWrapper_QTypeInfo, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "GetBribeAmount", "Actor", f_8_mem_Actor_GetBribeAmount_Actor_GetBribeAmount, DAT_142d95b78, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor(storage, "GetCrimeFaction", "Actor", f_9_mem_Actor_GetCrimeFaction_Actor_GetCrimeFaction, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "GetCombatState", "Actor", GameScript_mem_Actor_GetCombatState_2, DAT_142d95b78, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_2(storage, "GetCombatTarget", "Actor", GameScript_mem_Actor_GetCombatTarget, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_3(storage, "GetCurrentPackage", "Actor", GameScript_mem_Actor_GetCurrentPackage, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_2(storage, "GetDialogueTarget", "Actor", GameScript_mem_Actor_GetDialogueTarget, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_4(storage, "GetEquippedSpell", "Actor", GameScript_mem_Actor_GetEquippedSpell, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_5(storage, "GetEquippedWeapon", "Actor", GameScript_mem_Actor_GetEquippedWeapon, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_4(storage, "GetEquippedShield", "Actor", f_10_mem_Actor_GetEquippedShield_Actor_GetEquippedShield, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction1(storage, "GetEquippedItemType", "Actor", GameScript_mem_Actor_GetEquippedItemType, DAT_142d96158, ScriptType::kInteger, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_6(storage, "GetFactionRank", "Actor", GameScript_mem_Actor_GetFactionRank, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_7(storage, "GetFactionReaction", "Actor", GameScript_mem_Actor_GetFactionReaction, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "GetFlyingState", "Actor", f_11_mem_Actor_GetFlyingState_Actor_GetFlyingState, DAT_142d95b78, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "GetGoldAmount", "Actor", f_12_mem_Actor_GetGoldAmount_Actor_GetGoldAmount, DAT_142d96398, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "GetHighestRelationshipRank", "Actor", GameScript_mem_Actor_GetHighestRelationshipRank, DAT_142d96398, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_2(storage, "GetKiller", "Actor", GameScript_mem_Actor_GetKiller, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_5(storage, "GetForcedLandingMarker", "Actor", GameScript_mem_Actor_GetForcedLandingMarker, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "GetLevel", "Actor", f_13_mem_Actor_GetLevel_Actor_GetLevel, DAT_142d95b78, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_6(storage, "GetLeveledActorBase", "Actor", GameScript_mem_Actor_GetLeveledActorBase, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "GetLightLevel", "Actor", f_14_mem_Actor_GetLightLevel_Actor_GetLightLevel, DAT_142d96638, ScriptType::kFloat) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "GetLowestRelationshipRank", "Actor", GameScript_mem_Actor_GetLowestRelationshipRank, DAT_142d96398, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "GetNoBleedoutRecovery", "Actor", f_15_mem_Actor_GetNoBleedoutRecovery_Actor_GetNoBleedoutRecovery, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "GetPlayerControls", "Actor", GameScript_mem_Actor_GetPlayerControls, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_7(storage, "GetRace", "Actor", f_16_mem_Actor_GetRace_Actor_GetRace, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_8(storage, "GetRelationshipRank", "Actor", GameScript_mem_Actor_GetRelationshipRank, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "GetSitState", "Actor", GameScript_mem_Actor_GetSitState, DAT_142d95b78, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "GetSleepState", "Actor", GameScript_mem_Actor_GetSleepState, DAT_142d95b78, ScriptType::kInteger) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction2_ctor_5(storage, "HasAssociation", "Actor", GameScript_mem_Actor_HasAssociation, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_9(storage, "HasDetectionLOS", "Actor", GameScript_mem_Actor_HasDetectionLOS, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_10(storage, "HasFamilyRelationship", "Actor", GameScript_mem_Actor_HasFamilyRelationship, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_11(storage, "HasMagicEffect", "Actor", GameScript_mem_Actor_HasMagicEffect, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_2(storage, "HasMagicEffectWithKeyword", "Actor", GameScript_mem_Actor_HasMagicEffectWithKeyword, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_10(storage, "HasParentRelationship", "Actor", GameScript_mem_Actor_HasParentRelationship, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_12(storage, "HasPerk", "Actor", GameScript_mem_Actor_HasPerk, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_13(storage, "HasSpell", "Actor", GameScript_mem_Actor_HasSpell, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsAIEnabled", "Actor", f_17_mem_Actor_IsAIEnabled_Actor_IsAIEnabled, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsAlarmed", "Actor", GameScript_mem_Actor_IsAlarmed, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsAlerted", "Actor", f_18_mem_Actor_IsAlerted_Actor_IsAlerted, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsAllowedToFly", "Actor", GameScript_mem_Actor_IsAllowedToFly_2, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsArrested", "Actor", GameScript_mem_Actor_IsArrested, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsArrestingTarget", "Actor", f_19_mem_Actor_IsArrestingTarget_Actor_IsArrestingTarget, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsBeingRidden", "Actor", f_20_mem_Actor_IsBeingRidden_Actor_IsBeingRidden, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_10(storage, "IsBeingRiddenBy", "Actor", f_21_mem_Actor_IsBeingRiddenBy_Actor_IsBeingRiddenBy, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsBleedingOut", "Actor", GameScript_mem_Actor_IsBleedingOut, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsBribed", "Actor", f_22_mem_Actor_IsBribed_Actor_IsBribed, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsChild", "Actor", f_23_mem_Actor_IsChild_Actor_IsChild, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsCommandedActor", "Actor", f_24_mem_Actor_IsCommandedActor_Actor_IsCommandedActor, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsDead", "Actor", GameScript_mem_Actor_IsDead, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_10(storage, "IsDetectedBy", "Actor", GameScript_mem_Actor_IsDetectedBy, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_14(storage, "IsDismembered", "Actor", GameScript_mem_Actor_IsDismembered, machine) : 0);
    }
    {
        MemoryManager *manager = MemoryManager_Instance();
        NativeFunction *storage = static_cast<NativeFunction*>(MemoryManager_Allocate(manager, sizeof(NativeFunction), 0, false));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsDoingFavor", "Actor", f_25_mem_Actor_IsDoingFavor_Actor_IsDoingFavor, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        MemoryManager *manager = MemoryManager_Instance();
        NativeFunction *storage = static_cast<NativeFunction*>(MemoryManager_Allocate(manager, sizeof(NativeFunction), 0, false));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_13(storage, "IsEquipped", "Actor", GameScript_mem_Actor_IsEquipped, machine) : 0);
    }
    {
        MemoryManager *manager = MemoryManager_Instance();
        NativeFunction *storage = static_cast<NativeFunction*>(MemoryManager_Allocate(manager, sizeof(NativeFunction), 0, false));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsEssential", "Actor", f_26_mem_Actor_IsEssential_Actor_IsEssential, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsFlying", "Actor", f_27_mem_Actor_IsFlying_Actor_IsFlying, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_8(storage, "IsGhost", "Actor", f_28_mem_Actor_IsGhost_Actor_IsGhost, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsGuard", "Actor", f_29_mem_Actor_IsGuard_Actor_IsGuard, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_10(storage, "IsHostileToActor", "Actor", f_30_mem_Actor_IsHostileToActor_Actor_IsHostileToActor, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_8(storage, "IsInCombat", "Actor", f_31_mem_Actor_IsInCombat_Actor_IsInCombat, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_15(storage, "IsInFaction", "Actor", f_32_mem_Actor_IsInFaction_Actor_IsInFaction, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsInIronSights", "Actor", f_33_mem_Actor_IsInIronSights_Actor_IsInIronSights, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_8(storage, "IsInKillMove", "Actor", f_34_mem_Actor_IsInKillMove_Actor_IsInKillMove, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsInScene", "Actor", f_35_mem_Actor_IsInScene_Actor_IsInScene, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_8(storage, "IsIntimidated", "Actor", f_36_mem_Actor_IsIntimidated_Actor_IsIntimidated, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_8(storage, "IsOnMount", "Actor", f_37_mem_Actor_IsOnMount_Actor_IsOnMount, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_8(storage, "IsOverEncumbered", "Actor", f_38_mem_Actor_IsOverEncumbered_Actor_IsOverEncumbered, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_8(storage, "IsPlayersLastRiddenHorse", "Actor", GameScript_mem_Actor_IsPlayersLastRiddenHorse, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsPlayerTeammate", "Actor", f_39_mem_Actor_IsPlayerTeammate_Actor_IsPlayerTeammate, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_8(storage, "IsRunning", "Actor", f_40_mem_Actor_IsRunning_Actor_IsRunning, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_2(storage, "IsSeatOccupied", "Actor", f_41_mem_Actor_IsSeatOccupied_Actor_IsSeatOccupied, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_8(storage, "IsSneaking", "Actor", f_42_mem_Actor_IsSneaking_Actor_IsSneaking, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_8(storage, "IsSprinting", "Actor", f_43_mem_Actor_IsSprinting_Actor_IsSprinting, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_8(storage, "IsTalking", "Actor", f_44_mem_Actor_IsTalking_Actor_IsTalking, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsTrespassing", "Actor", f_45_mem_Actor_IsTrespassing_Actor_IsTrespassing, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsUnconscious", "Actor", f_46_mem_Actor_IsUnconscious_Actor_IsUnconscious, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructFunction0(storage, "IsWeaponDrawn", "Actor", f_47_mem_Actor_IsWeaponDrawn_Actor_IsWeaponDrawn, DAT_142d95308, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_16(storage, "KillSilent", "Actor", GameScript_mem_Actor_KillSilent, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_16(storage, "Kill", "Actor", GameScript_mem_Actor_Kill, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction2_ctor_6(storage, "MarkItemAsFavorite", "Actor", GameScript_mem_Actor_MarkItemAsFavorite, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction2_ctor_7(storage, "ModFactionRank", "Actor", GameScript_mem_Actor_ModFactionRank, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructLatentObjectFunction(storage, BSScript_NativeFunction0_ctor_8, "MoveToPackageLocation", "Actor", GameScript_latentMem_Actor_MoveToPackageLocation, machine, DAT_142d97318, ScriptType::kNone) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_17(storage, "OpenInventory", "Actor", GameScript_mem_Actor_OpenInventory_2, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructLatentObjectFunction(storage, BSScript_NativeFunction2_ctor_8, "PathToReference", "Actor", GameScript_latentMem_Actor_PathToReference, machine, DAT_142d974c8, ScriptType::kBoolean) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_18(storage, "PlayIdle", "Actor", GameScript_mem_Actor_PlayIdle, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction2_ctor_9(storage, "PlayIdleAction", "Actor", GameScript_mem_Actor_PlayIdleAction, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction2_ctor_10(storage, "PlayIdleWithTarget", "Actor", GameScript_mem_Actor_PlayIdleWithTarget, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_19(storage, "PlaySubGraphAnimation", "Actor", GameScript_mem_Actor_PlaySubGraphAnimation, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_20(storage, "RemoveFromFaction", "Actor", f_48_mem_Actor_RemoveFromFaction_Actor_RemoveFromFaction, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_9(storage, "RemoveFromAllFactions", "Actor", GameScript_mem_Actor_RemoveFromAllFactions, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_21(storage, "RemovePerk", "Actor", GameScript_mem_Actor_RemovePerk, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_3(storage, "RemoveSpell", "Actor", GameScript_mem_Actor_RemoveSpell, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_9(storage, "ResetHealthAndLimbs", "Actor", f_49_mem_Actor_ResetHealthAndLimbs_Actor_ResetHealthAndLimbs, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? ConstructLatentObjectFunction(storage, BSScript_NativeFunction0_ctor_8, "Resurrect", "Actor", GameScript_latentMem_Actor_Resurrect, machine, DAT_142d97318, ScriptType::kNone) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_9(storage, "SendAssaultAlarm", "Actor", GameScript_mem_Actor_SendAssaultAlarm, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_16(storage, "SendTrespassAlarm", "Actor", GameScript_mem_Actor_SendTrespassAlarm, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_17(storage, "SetAlert", "Actor", f_50_mem_Actor_SetAlert_Actor_SetAlert, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction3_ctor_3(storage, "SetAllowFlying", "Actor", GameScript_mem_Actor_SetAllowFlying, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction2_ctor_11(storage, "SetAlpha", "Actor", GameScript_mem_Actor_SetAlpha, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_17(storage, "SetAttackActorOnSight", "Actor", f_51_mem_Actor_SetAttackActorOnSight_Actor_SetAttackActorOnSight, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_17(storage, "SetAvoidPlayer", "Actor", GameScript_mem_Actor_SetAvoidPlayer, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_17(storage, "SetBribed", "Actor", f_52_mem_Actor_SetBribed_Actor_SetBribed, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_17(storage, "SetCommandState", "Actor", GameScript_mem_Actor_SetCommandState, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_17(storage, "SetCanDoCommand", "Actor", f_53_mem_Actor_SetCanDoCommand_Actor_SetCanDoCommand, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_22(storage, "SetCombatStyle", "Actor", f_54_mem_Actor_SetCombatStyle_Actor_SetCombatStyle, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_20(storage, "SetCrimeFaction", "Actor", f_55_mem_Actor_SetCrimeFaction_Actor_SetCrimeFaction, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_23(storage, "SetCriticalStage", "Actor", GameScript_mem_Actor_SetCriticalStage, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction2_ctor_12(storage, "SetDoingFavor", "Actor", f_56_mem_Actor_SetDoingFavor_Actor_SetDoingFavor, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_24(storage, "ChangeAnimFaceArchetype", "Actor", GameScript_mem_Actor_ChangeAnimFaceArchetype, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_17(storage, "SetEssential", "Actor", GameScript_mem_Actor_SetEssential, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_25(storage, "SetEyeTexture", "Actor", GameScript_mem_Actor_SetEyeTexture, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction2_ctor_7(storage, "SetFactionRank", "Actor", GameScript_mem_Actor_SetFactionRank, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_17(storage, "SetGhost", "Actor", f_57_mem_Actor_SetGhost_Actor_SetGhost, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_17(storage, "SetHasChargenSkeleton", "Actor", f_58_mem_Actor_SetHasChargenSkeleton_Actor_SetHasChargenSkeleton, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_17(storage, "SetHeadTracking", "Actor", GameScript_mem_Actor_SetHeadTracking_2, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_26(storage, "SetForcedLandingMarker", "Actor", GameScript_mem_Actor_SetForcedLandingMarker, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_17(storage, "SetIntimidated", "Actor", f_59_mem_Actor_SetIntimidated_Actor_SetIntimidated, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction2_ctor_13(storage, "SetLookAt", "Actor", GameScript_mem_Actor_SetLookAt, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_17(storage, "SetNoBleedoutRecovery", "Actor", f_60_mem_Actor_SetNoBleedoutRecovery_Actor_SetNoBleedoutRecovery, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_17(storage, "SetNotShowOnStealthMeter", "Actor", f_61_mem_Actor_SetNotShowOnStealthMeter_Actor_SetNotShowOnStealthMeter, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction2_ctor_14(storage, "SetOutfit", "Actor", GameScript_mem_Actor_SetOutfit, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_27(storage, "SetOverrideVoiceType", "Actor", GameScript_mem_Actor_SetOverrideVoiceType, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_17(storage, "SetPlayerControls", "Actor", GameScript_mem_Actor_SetPlayerControls, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_9(storage, "SetPlayerResistingArrest", "Actor", GameScript_mem_Actor_SetPlayerResistingArrest, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction3_ctor_3(storage, "SetPlayerTeammate", "Actor", f_62_mem_Actor_SetPlayerTeammate_Actor_SetPlayerTeammate, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_17(storage, "SetProtected", "Actor", GameScript_mem_Actor_SetProtected, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_28(storage, "SetRace", "Actor", GameScript_mem_Actor_SetRace, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction2_ctor_15(storage, "SetRelationshipRank", "Actor", GameScript_mem_Actor_SetRelationshipRank, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_29(storage, "SetRestrained", "Actor", GameScript_mem_Actor_SetRestrained, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction2_ctor_16(storage, "SetSubGraphFloatVariable", "Actor", GameScript_mem_Actor_SetSubGraphFloatVariable, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_29(storage, "SetUnconscious", "Actor", GameScript_mem_Actor_SetUnconscious, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_16(storage, "SetVehicle", "Actor", GameScript_mem_Actor_SetVehicle, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_9(storage, "ShowBarterMenu", "Actor", GameScript_mem_Actor_ShowBarterMenu_2, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_9(storage, "SnapIntoInteraction", "Actor", GameScript_mem_Actor_SnapIntoInteraction, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_16(storage, "StartCannibal", "Actor", GameScript_mem_Actor_StartCannibal, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction2_ctor_17(storage, "StartCombat", "Actor", GameScript_mem_Actor_StartCombat, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_9(storage, "StartDeferredKill", "Actor", GameScript_mem_Actor_StartDeferredKill, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction2_ctor_18(storage, "StartFrenzyAttack", "Actor", GameScript_mem_Actor_StartFrenzyAttack, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_16(storage, "StartVampireFeed", "Actor", GameScript_mem_Actor_StartVampireFeed, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_9(storage, "StopCombat", "Actor", GameScript_mem_Actor_StopCombat, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_9(storage, "StopCombatAlarm", "Actor", GameScript_mem_Actor_StopCombatAlarm, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_26(storage, "SwitchToPowerArmor", "Actor", GameScript_mem_Actor_SwitchToPowerArmor, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_10(storage, "TrapSoul", "Actor", GameScript_mem_Actor_TrapSoul, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_9(storage, "UnequipAll", "Actor", GameScript_mem_Actor_UnequipAll_2, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction3_ctor_2(storage, "UnequipItem", "Actor", GameScript_mem_Actor_UnequipItem, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_23(storage, "UnequipItemSlot", "Actor", GameScript_mem_Actor_UnequipItemSlot, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction2_ctor_4(storage, "UnequipSpell", "Actor", GameScript_mem_Actor_UnequipSpell, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_9(storage, "UnlockOwnedDoorsInCell", "Actor", GameScript_mem_Actor_UnlockOwnedDoorsInCell, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_8(storage, "WillIntimidateSucceed", "Actor", f_63_mem_Actor_WillIntimidateSucceed_Actor_WillIntimidateSucceed, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_2(storage, "WornHasKeyword", "Actor", GameScript_mem_Actor_WornHasKeyword, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_9(storage, "WouldBeStealing", "Actor", GameScript_mem_Actor_WouldBeStealing, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor_30(storage, "WouldRefuseCommand", "Actor", GameScript_mem_Actor_WouldRefuseCommand, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_9(storage, "StartSneaking", "Actor", GameScript_mem_Actor_StartSneaking, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_9(storage, "DrawWeapon", "Actor", GameScript_mem_Actor_DrawWeapon, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction1_ctor(storage, "DogPlaceInMouth", "Actor", GameScript_mem_Actor_DogPlaceInMouth, machine) : 0);
    }
    {
        NativeFunction *storage = static_cast<NativeFunction*>(op_new(sizeof(NativeFunction)));
        machine->BindNativeMethod(storage ? BSScript_NativeFunction0_ctor_9(storage, "DogDropItems", "Actor", f_64_mem_Actor_DogDropItems_Actor_DogDropItems, machine) : 0);
    }
    context.Leave();
}
}   // namespace f4m_14138c960

// @f4 0x141390e80
// `GameScript::BindActorToScript'::`2'::mem_Actor_AllowBleedoutDialogue::Actor_AllowBleedoutDialogue   bgsactorbindings.cpp:3253
namespace f4m_141390e90 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_141390e90;

struct Object_141390e90
{
    uint8_t pad0[0x43c];
    int m43c; // +0x43c
};


void f_2_mem_Actor_AllowBleedoutDialogue_Actor_AllowBleedoutDialogue_2(void* apArg1, void* apArg2, Object_141390e90* apArg3, unsigned char apArg4)
{
    if (apArg4 != 0)
    {
        apArg3->m43c |= 0x200;
        return;
    }
    apArg3->m43c &= -0x201;
}
}   // namespace f4m_141390e90

// @f4 0x141390eb0
// `GameScript::BindActorToScript'::`3'::mem_Actor_CanFlyHere::Actor_CanFlyHere   bgsactorbindings.cpp:3257
namespace f4m_141390ec0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_CanFlyHere_f(void*, void*, void*);

void f_3_mem_Actor_CanFlyHere_Actor_CanFlyHere_2(void* apArg1, void* apArg2, void* apArg3)
{
    Actor_CanFlyHere_f(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141390ec0

// @f4 0x141390ec0
// `GameScript::BindActorToScript'::`4'::mem_Actor_Dismount::Actor_Dismount   bgsactorbindings.cpp:3266
namespace f4m_141390ed0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_InitiateDismountPackage(void*, void*, void*);

void f_4_mem_Actor_Dismount_Actor_Dismount_2(void* apArg1, void* apArg2, void* apArg3)
{
    Actor_InitiateDismountPackage(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141390ed0

// @f4 0x141390ed0
// `GameScript::BindActorToScript'::`5'::mem_Actor_DispelAllSpells::Actor_DispelAllSpells   bgsactorbindings.cpp:3267
namespace f4m_141390ee0 {
namespace BSScript {
class IVirtualMachine;
}

class MagicTarget
{
public:
    virtual ~MagicTarget();
    void DispelAllSpells(bool abIgnoreSaved);
};
class Actor : public TESObjectREFR, public MagicTarget
{
};

namespace GameScript {

// src: STRING "DispelAllSpells" (native function of the script class Actor)
void DispelAllSpells(BSScript::IVirtualMachine*, unsigned int, Actor* apActor)
{
    apActor->DispelAllSpells(false);
}

}
}   // namespace f4m_141390ee0

// @f4 0x141390ef0
// `GameScript::BindActorToScript'::`6'::mem_Actor_DoCombatSpellApply::Actor_DoCombatSpellApply   bgsactorbindings.cpp:3269
namespace f4m_141390f00 {
namespace BSScript {
class IVirtualMachine;
}

class TESObjectREFR;
class MagicItem
{
};
class SpellItem : public MagicItem
{
};

class Actor
{
public:
    void DoCombatSpellApply(MagicItem& arSpell, TESObjectREFR* apTarget);
};

namespace GameScript {

// src: STRING "DoCombatSpellApply" (native function of the script class Actor)
void DoCombatSpellApply(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, SpellItem& arSpell, TESObjectREFR* apTarget)
{
    apActor->DoCombatSpellApply(arSpell, apTarget);
}

}
}   // namespace f4m_141390f00

// @f4 0x141390f10
// `GameScript::BindActorToScript'::`7'::mem_Actor_EnableAI::Actor_EnableAI   bgsactorbindings.cpp:3270
namespace f4m_141390f20 {
namespace BSScript {
class IVirtualMachine;
}

class Actor
{
public:
    void SetProcessMe(bool abEnable, bool abPauseVoice);
};

namespace GameScript {

// src: STRING "EnableAI" (native function of the script class Actor)
void EnableAI(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, bool abEnable, bool abPauseVoice)
{
    apActor->SetProcessMe(abEnable, abPauseVoice);
}

}
}   // namespace f4m_141390f20

// @f4 0x141390f30
// `GameScript::BindActorToScript'::`8'::mem_Actor_GetBribeAmount::Actor_GetBribeAmount   bgsactorbindings.cpp:3276
namespace f4m_141390f40 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_CalculateBribeAmount(void*, void*, void*);

void f_8_mem_Actor_GetBribeAmount_Actor_GetBribeAmount_2(void* apArg1, void* apArg2, void* apArg3)
{
    Actor_CalculateBribeAmount(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141390f40

// @f4 0x141390f40
// `GameScript::BindActorToScript'::`9'::mem_Actor_GetCrimeFaction::Actor_GetCrimeFaction   bgsactorbindings.cpp:3277
namespace f4m_141390f50 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_GetCrimeTrackingFaction(void*, void*, void*);

void f_9_mem_Actor_GetCrimeFaction_Actor_GetCrimeFaction_2(void* apArg1, void* apArg2, void* apArg3)
{
    Actor_GetCrimeTrackingFaction(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141390f50

// @f4 0x141390f50
// `GameScript::BindActorToScript'::`10'::mem_Actor_GetEquippedShield::Actor_GetEquippedShield   bgsactorbindings.cpp:3284
namespace f4m_141390f60 {
struct CountedObject
{
    virtual void unknown000(int flags);
    long refCount;
};

struct LookupResult
{
    void* value;
};

struct LookupOutput
{
    void* unknown000;
    CountedObject* object;
};

struct LookupSource;

LookupResult* Actor_GetCurrentShield(LookupSource* source, LookupOutput* output);

void* f_10_mem_Actor_GetEquippedShield_Actor_GetEquippedShield(void* owner, void* context, LookupSource* source)
{
    LookupOutput output;
    LookupResult* result = Actor_GetCurrentShield(source, &output);
    CountedObject* object = output.object;
    void* value = result->value;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unknown000(1);
    }
    return value;
}
}   // namespace f4m_141390f60

// @f4 0x141390f90
// `GameScript::BindActorToScript'::`11'::mem_Actor_GetFlyingState::Actor_GetFlyingState   bgsactorbindings.cpp:3288
namespace f4m_141390fa0 {
struct Record_141390fa0
{
    unsigned char unknown[0x130];
    unsigned value;
};

unsigned f_11_mem_Actor_GetFlyingState_Actor_GetFlyingState_2(void*, void*, const Record_141390fa0* self)
{
    return (self->value >> 0xe) & 7;
}
}   // namespace f4m_141390fa0

// @f4 0x141390fb0
// `GameScript::BindActorToScript'::`12'::mem_Actor_GetGoldAmount::Actor_GetGoldAmount   bgsactorbindings.cpp:3289
namespace f4m_141390fc0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void TESObjectREFR_GetGoldAmount(void*, void*, void*);

void f_12_mem_Actor_GetGoldAmount_Actor_GetGoldAmount_2(void* apArg1, void* apArg2, void* apArg3)
{
    TESObjectREFR_GetGoldAmount(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141390fc0

// @f4 0x141390fc0
// `GameScript::BindActorToScript'::`13'::mem_Actor_GetLevel::Actor_GetLevel   bgsactorbindings.cpp:3293
namespace f4m_141390fd0 {
struct ScriptVM;
struct Actor;

uint16_t Actor_GetLevel_f(const Actor* actor);

uint32_t f_13_mem_Actor_GetLevel_Actor_GetLevel(ScriptVM* virtualMachine, uint32_t stackId, const Actor* actor)
{
    return Actor_GetLevel_f(actor);
}
}   // namespace f4m_141390fd0

// @f4 0x141390fe0
// `GameScript::BindActorToScript'::`14'::mem_Actor_GetLightLevel::Actor_GetLightLevel   bgsactorbindings.cpp:3295
namespace f4m_141390ff0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_CalculateNormalizedLightLevel(void*, void*, void*);

void f_14_mem_Actor_GetLightLevel_Actor_GetLightLevel_2(void* apArg1, void* apArg2, void* apArg3)
{
    Actor_CalculateNormalizedLightLevel(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141390ff0

// @f4 0x141390ff0
// `GameScript::BindActorToScript'::`15'::mem_Actor_GetNoBleedoutRecovery::Actor_GetNoBleedoutRecovery   bgsactorbindings.cpp:3297
namespace f4m_141391000 {
struct Record_141391000
{
    unsigned char unknown[0x43c];
    unsigned value;
};

unsigned char f_15_mem_Actor_GetNoBleedoutRecovery_Actor_GetNoBleedoutRecovery_2(void*, void*, const Record_141391000* self)
{
    return (self->value & 0x20u) != 0;
}
}   // namespace f4m_141391000

// @f4 0x141391010
// `GameScript::BindActorToScript'::`16'::mem_Actor_GetRace::Actor_GetRace   bgsactorbindings.cpp:3299
namespace f4m_141391020 {
struct Record_141391020
{
    unsigned char unknown[0x418];
    unsigned __int64 value;
};

unsigned __int64 f_16_mem_Actor_GetRace_Actor_GetRace_2(void*, void*, const Record_141391020* self)
{
    return self->value;
}
}   // namespace f4m_141391020

// @f4 0x141391020
// `GameScript::BindActorToScript'::`17'::mem_Actor_IsAIEnabled::Actor_IsAIEnabled   bgsactorbindings.cpp:3311
namespace f4m_141391030 {
namespace BSScript {
class IVirtualMachine;
}

namespace GameScript {

// src: STRING "IsAIEnabled" (native function of the script class Actor)
bool IsAIEnabled(BSScript::IVirtualMachine*, unsigned int, Actor* apActor)
{
    const unsigned int actorFlags = reinterpret_cast<const unsigned int&>(apActor->m_uFlags);
    return ((actorFlags >> 1) & 1) != 0;   // the actor is processed
}

}
}   // namespace f4m_141391030

// @f4 0x141391040
// `GameScript::BindActorToScript'::`18'::mem_Actor_IsAlerted::Actor_IsAlerted   bgsactorbindings.cpp:3313
namespace f4m_141391050 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_GetAlert(void*, void*, void*);

void f_18_mem_Actor_IsAlerted_Actor_IsAlerted_2(void* apArg1, void* apArg2, void* apArg3)
{
    Actor_GetAlert(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141391050

// @f4 0x141391050
// `GameScript::BindActorToScript'::`19'::mem_Actor_IsArrestingTarget::Actor_IsArrestingTarget   bgsactorbindings.cpp:3316
namespace f4m_141391060 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_IsArrestingActor(void*, void*, void*);

void f_19_mem_Actor_IsArrestingTarget_Actor_IsArrestingTarget_2(void* apArg1, void* apArg2, void* apArg3)
{
    Actor_IsArrestingActor(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141391060

// @f4 0x141391060
// `GameScript::BindActorToScript'::`20'::mem_Actor_IsBeingRidden::Actor_IsBeingRidden   bgsactorbindings.cpp:3317
namespace f4m_141391070 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_IsBeingRidden_f(void*, void*, void*);

void f_20_mem_Actor_IsBeingRidden_Actor_IsBeingRidden_2(void* apArg1, void* apArg2, void* apArg3)
{
    Actor_IsBeingRidden_f(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141391070

// @f4 0x141391070
// `GameScript::BindActorToScript'::`21'::mem_Actor_IsBeingRiddenBy::Actor_IsBeingRiddenBy   bgsactorbindings.cpp:3318
namespace f4m_141391080 {
namespace BSScript {
class IVirtualMachine;
}

class Actor
{
public:
    bool IsBeingRiddenBy(Actor* apRider) const;
};

namespace GameScript {

// src: STRING "IsBeingRiddenBy" (native function of the script class Actor)
bool IsBeingRiddenBy(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, Actor* apRider)
{
    return apActor->IsBeingRiddenBy(apRider);
}

}
}   // namespace f4m_141391080

// @f4 0x141391090
// `GameScript::BindActorToScript'::`22'::mem_Actor_IsBribed::Actor_IsBribed   bgsactorbindings.cpp:3320
namespace f4m_1413910a0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_GetBribedbyPlayer(void*, void*, void*);

void f_22_mem_Actor_IsBribed_Actor_IsBribed_2(void* apArg1, void* apArg2, void* apArg3)
{
    Actor_GetBribedbyPlayer(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1413910a0

// @f4 0x1413910a0
// `GameScript::BindActorToScript'::`23'::mem_Actor_IsChild::Actor_IsChild   bgsactorbindings.cpp:3321
namespace f4m_1413910b0 {
namespace BSScript {
class IVirtualMachine;
}

class ActorCause;
class BGSAnimationSequencer;
class BGSDialogueBranch;
class BGSEquipIndex;
class BGSEquipSlot;
class BGSLocation;
class BGSObjectInstance;
class BGSOutfit;
class BGSScene;
enum BIPED_OBJECT;
class DialogueResponse;
enum ITEM_REMOVE_REASON;
class MagicCaster;
class MagicTarget;
class NiPoint3;
enum RESET_3D_FLAGS;
class TESPackage;
class TESTopicInfo;
class TargetEntry;
class TrapData;
class TrapEntry;
class ExtraDataList;
class TESBoundObject;
namespace BGSInventoryItem
{
    class Stack;
}
namespace MagicSystem
{
    enum CastingSource;
}
template <class T0, class T1> class BSPointerHandle;
template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;
template <int I0, int I1> class BSUntypedPointerHandle;

// The virtual functions a reference adds to a form, in the order of its table
class TESObjectREFR : public TESForm
{
public:
    struct RemoveItemData;

    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3& arOriginalLocation, NiPoint3& arOriginalAngle, TESForm*& arpLocationForm, TESForm* apLocationForm);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation* apLocation);
    virtual void Update3DPosition(bool abWarp);
    virtual void UpdateSoundCallBack(bool abEndSceneAction);
    virtual bool SetDialoguewithPlayer(bool abFlag, bool, TESTopicInfo* apTopicInfo);
    virtual void AddDynamicIdleCRC(unsigned int auiCRC);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int* apCRCA, unsigned int auiRequestSize) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool abVal);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene* apScene);
    virtual bool UpdateInDialogue(DialogueResponse* apResponse, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch* apExclusiveBranch);
    virtual void StopCurrentDialogue(bool aForce);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause* apActorCause);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3& aposition);
    virtual void UpdateRefLight(float afDelta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(TESObjectREFR::RemoveItemData& arData);
    virtual void AddWornOutfitImpl(BGSOutfit* apOutfit, bool);
    virtual bool AddWornItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aiNumber, bool abForceEquip, BGSEquipIndex aEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject* apObject, bool abLock);
    virtual void SendContainerChangedEvent(const TESObjectREFR* apOldContainer, const TESObjectREFR* apNewContainer, const TESBoundObject* apBaseObject, int aiCount, unsigned int auiReferenceFormID, unsigned short ausUniqueID) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject* apObj, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aicount, TESObjectREFR* apOldContainer, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
};

class Actor : public TESObjectREFR
{
};

namespace GameScript {

// src: STRING "IsChild" (native function of the script class Actor)
bool IsChild(BSScript::IVirtualMachine*, unsigned int, Actor* apActor)
{
    return apActor->IsChild();
}

}
}   // namespace f4m_1413910b0

// @f4 0x1413910c0
// `GameScript::BindActorToScript'::`24'::mem_Actor_IsCommandedActor::Actor_IsCommandedActor   bgsactorbindings.cpp:3322
namespace f4m_1413910d0 {
struct Record_1413910d0
{
    unsigned char unknown[0x43e];
    unsigned char value;
};

unsigned char f_24_mem_Actor_IsCommandedActor_Actor_IsCommandedActor_2(void*, void*, const Record_1413910d0* self)
{
    return (self->value & 0x1u) != 0;
}
}   // namespace f4m_1413910d0

// @f4 0x1413910e0
// `GameScript::BindActorToScript'::`25'::mem_Actor_IsDoingFavor::Actor_IsDoingFavor   bgsactorbindings.cpp:3326
namespace f4m_1413910f0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_GetCommandState(void*, void*, void*);

void f_25_mem_Actor_IsDoingFavor_Actor_IsDoingFavor_2(void* apArg1, void* apArg2, void* apArg3)
{
    Actor_GetCommandState(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1413910f0

// @f4 0x1413910f0
// `GameScript::BindActorToScript'::`26'::mem_Actor_IsEssential::Actor_IsEssential   bgsactorbindings.cpp:3328
namespace f4m_141391100 {
struct Record_141391100
{
    unsigned char unknown[0x43c];
    unsigned value;
};

unsigned char f_26_mem_Actor_IsEssential_Actor_IsEssential_2(void*, void*, const Record_141391100* self)
{
    return (self->value & 0x40000u) != 0;
}
}   // namespace f4m_141391100

// @f4 0x141391110
// `GameScript::BindActorToScript'::`27'::mem_Actor_IsFlying::Actor_IsFlying   bgsactorbindings.cpp:3329
namespace f4m_141391120 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_141391120;

struct Object_141391120
{
    uint8_t pad0[0x130];
    int m130; // +0x130
};


bool f_27_mem_Actor_IsFlying_Actor_IsFlying_2(void* apArg1, void* apArg2, Object_141391120* apArg3)
{
    if ((((unsigned int)apArg3->m130 >> 0xe) & 7) != 0 && (((unsigned int)apArg3->m130 >> 0xe) & 7) != 5)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_141391120

// @f4 0x141391130
// `GameScript::BindActorToScript'::`28'::mem_Actor_IsGhost::Actor_IsGhost   bgsactorbindings.cpp:3330
namespace f4m_141391140 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_GetGhost(void*, void*, void*);

void f_28_mem_Actor_IsGhost_Actor_IsGhost_2(void* apArg1, void* apArg2, void* apArg3)
{
    Actor_GetGhost(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141391140

// @f4 0x141391140
// `GameScript::BindActorToScript'::`29'::mem_Actor_IsGuard::Actor_IsGuard   bgsactorbindings.cpp:3331
namespace f4m_141391150 {
struct Record_141391150
{
    unsigned char unknown[0x2d0];
    unsigned value;
};

unsigned f_29_mem_Actor_IsGuard_Actor_IsGuard_2(void*, void*, const Record_141391150* self)
{
    return (self->value >> 0x1e) & 1;
}
}   // namespace f4m_141391150

// @f4 0x141391160
// `GameScript::BindActorToScript'::`30'::mem_Actor_IsHostileToActor::Actor_IsHostileToActor   bgsactorbindings.cpp:3332
namespace f4m_141391170 {
namespace BSScript {
class IVirtualMachine;
}

class Actor
{
public:
    bool GetHostileToActor(Actor* apOther);
};

namespace GameScript {

// src: STRING "IsHostileToActor" (native function of the script class Actor)
bool IsHostileToActor(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, Actor* apOther)
{
    return apActor->GetHostileToActor(apOther);
}

}
}   // namespace f4m_141391170

// @f4 0x141391180
// `GameScript::BindActorToScript'::`31'::mem_Actor_IsInCombat::Actor_IsInCombat   bgsactorbindings.cpp:3333
namespace f4m_141391190 {
struct Object_141391190;
struct Operations_141391190
{
    void* preceding[254];
    void (*invoke)(Object_141391190*);
};
struct Object_141391190 { Operations_141391190* operations; };

void f_31_mem_Actor_IsInCombat_Actor_IsInCombat_2(void*, void*, Object_141391190* self)
{
    self->operations->invoke(self);
}
}   // namespace f4m_141391190

// @f4 0x1413911a0
// `GameScript::BindActorToScript'::`32'::mem_Actor_IsInFaction::Actor_IsInFaction   bgsactorbindings.cpp:3334
namespace f4m_1413911b0 {
namespace BSScript {
class IVirtualMachine;
}

enum ACTOR_LIFE_STATE;
class ActorCause;
class ActorValueInfo;
class BGSAnimationSequencer;
struct BGSBehaviorRootData;
class BGSDecalGroup;
class BGSDialogueBranch;
class BGSEquipIndex;
class BGSEquipSlot;
class BGSLocation;
class BGSObjectInstance;
class BGSOutfit;
class BGSScene;
enum BIPED_OBJECT;
struct BSAnimationUpdateData;
class BSFaceGenNiNode;
class BShkbAnimationGraph;
class BipedAnim;
class CombatGroup;
class DialogueResponse;
class Explosion;
enum IO_TASK_PRIORITY;
enum ITEM_REMOVE_REASON;
class MagicCaster;
class MagicTarget;
class NiNode;
class NiPoint3;
class NiPoint3A;
class NiTransform;
enum POWER_ATTACK_TYPE;
class PackageLocation;
class Projectile;
enum RESET_3D_FLAGS;
class TESActorBase;
class TESContainer;
class TESFaction;
class TESModel;
class TESObjectWEAP;
class TESPackage;
class TESRace;
class TESTopicInfo;
class TargetEntry;
class TrapData;
class TrapEntry;
class bhkCharacterController;
class hkVector4f;
struct hknpBodyId;
class Actor;
class ExtraDataList;
class NiAVObject;
class TESObjectCELL;
class TESBoundObject;
class BSFixedString;
namespace BGSInventoryItem
{
    class Stack;
}
namespace MagicSystem
{
    enum CastingSource;
}
template <class T0> class BGSObjectInstanceT;
template <class T0, class T1> class BSPointerHandle;
template <class T0> class BSScrapArray;
template <int I0> class BSStaticStringT;
template <class T0, int I1> class BSTSmallArray;
template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;
template <int I0, int I1> class BSUntypedPointerHandle;

// The virtual functions a reference adds to a form, in the order of its table
class TESObjectREFR : public TESForm
{
public:
    struct RemoveItemData;

    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3& arOriginalLocation, NiPoint3& arOriginalAngle, TESForm*& arpLocationForm, TESForm* apLocationForm);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation* apLocation);
    virtual void Update3DPosition(bool abWarp);
    virtual void UpdateSoundCallBack(bool abEndSceneAction);
    virtual bool SetDialoguewithPlayer(bool abFlag, bool, TESTopicInfo* apTopicInfo);
    virtual void AddDynamicIdleCRC(unsigned int auiCRC);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int* apCRCA, unsigned int auiRequestSize) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool abVal);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene* apScene);
    virtual bool UpdateInDialogue(DialogueResponse* apResponse, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch* apExclusiveBranch);
    virtual void StopCurrentDialogue(bool aForce);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause* apActorCause);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3& aposition);
    virtual void UpdateRefLight(float afDelta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(TESObjectREFR::RemoveItemData& arData);
    virtual void AddWornOutfitImpl(BGSOutfit* apOutfit, bool);
    virtual bool AddWornItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aiNumber, bool abForceEquip, BGSEquipIndex aEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject* apObject, bool abLock);
    virtual void SendContainerChangedEvent(const TESObjectREFR* apOldContainer, const TESObjectREFR* apNewContainer, const TESBoundObject* apBaseObject, int aiCount, unsigned int auiReferenceFormID, unsigned short ausUniqueID) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject* apObj, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aicount, TESObjectREFR* apOldContainer, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase* GetTemplateActorBase();
    virtual void SetTemplateActorBase(TESActorBase*);
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject* ap3d);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool abBackgroundLoading);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);
    virtual bool ShouldBackgroundClone() const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY&) const;
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
    virtual NiAVObject* GetFullyLoaded3D() const;
    virtual bool Is3rdPersonVisible() const;
    virtual bool PopulateGraphProjectsToLoad(const NiAVObject* ap3D, BSScrapArray<BSStaticStringT<260> >& arProjectFilenameA) const;
    virtual TESModel* GetTESModel() const;
    virtual TESRace* GetVisualsRace() const;
    virtual void GetPhysicsTransform(NiTransform& arOutTransform) const;
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
    virtual bool GetBehaviorRootNameOverrides(BSScrapArray<BSFixedString>&) const;
    virtual bool GetBehaviorRootNameReplacement(BSFixedString&) const;
    virtual bool GetBehaviorRootData(bool, BSScrapArray<BGSBehaviorRootData>& arBehaviorRootA) const;
    virtual void OnHeadInitialized();
    virtual bool InitNonNPCAnimation(NiNode& arNodeForAnim);
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode& arNodeToTest);
    virtual void ModifyAnimationUpdateData(BSAnimationUpdateData&);
    virtual bool ShouldSaveAnimationOnUnloading() const;
    virtual bool ShouldSaveAnimationOnSaving() const;
    virtual bool ShouldPerformRevert() const;
    virtual void UpdateAnimation(float afDelta);
    virtual void CollectPickNodes();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped() const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped(bool abFirstPerson) const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetCurrentBiped() const;
    virtual void SetBiped(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped);
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
    virtual void RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP>&, BGSEquipIndex, bool);
    virtual void CreateInventoryList(const TESContainer* apContainer);
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow(bool);
    virtual void SetObjectReference(TESBoundObject* apObject);
    virtual void MoveHavok(bool abForceRec);
    virtual void GetLinearVelocity(NiPoint3& arVelocity) const;
    virtual void ApplyMovementDelta(float afTimeDelta, const NiPoint3A& arDelta, const NiPoint3& arAngleDelta);
    virtual void SetActionComplete(bool);
    virtual void SetMovementComplete(bool);
    virtual void Disable();
    virtual void ResetInventory(bool abLeveledOnly);
    virtual NiAVObject* GetCurrent3D() const;
    virtual Explosion* IsExplosion();
    virtual const Explosion* IsExplosion() const;
    virtual Projectile* IsProjectile();
    virtual const Projectile* IsProjectile() const;
    virtual bool OnAddCellPerformQueueReference(TESObjectCELL&) const;
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual bool TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry(bool);
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual TESObjectCELL* GetSaveParentCell() const;
    virtual void SetParentCell(TESObjectCELL* apCell);
    virtual bool IsDead(bool) const;
    virtual bool ProcessInWater(hknpBodyId aBodyId, float afWaterHeight, float afDeltaTime);
    virtual bool ApplyCurrent(float, const hkVector4f&, const hkVector4f&);
    virtual BGSDecalGroup* GetDecalGroup() const;
    virtual void InitDefaultWornImpl(bool abWeapon, bool abAllowChanges);
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& aspAnimGraph);
};

// The virtual functions an actor adds, in the order of its table
class Actor : public TESObjectREFR
{
public:
    virtual void PlayPickUpSound(TESBoundObject* apBoundObj, bool abPickUp, bool abUse);
    virtual float GetHeading() const;
    virtual void SetAvoidanceDisabled(bool abTF);
    virtual void DrawWeaponMagicHands(bool abDraw);
    virtual void SetPosition(const NiPoint3& arPos, bool abUpdateCharController);
    virtual void KillDying();
    virtual void Resurrect(bool abResetInventory, bool abAttach3D);
    virtual bool PutActorInChairBedQuick(TESObjectREFR* apFurniture, unsigned int auiIndex);
    virtual bool PutActorOnMountQuick();
    virtual void Update(float afDelta);
    virtual void UpdateNoAI(float);
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings(bhkCharacterController& arCharController);
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe(float);
    virtual bool ShouldHandleEquipNow() const;
    virtual void SetCrimeGoldValue(TESFaction* apFaction, bool, unsigned int aiValue);
    virtual unsigned int ModCrimeGoldValue(TESFaction* apFaction, bool, int aiValue);
    virtual void RemoveCrimeGoldValue(TESFaction* apFaction, bool, int aiValue);
    virtual unsigned int GetCrimeGoldValue(const TESFaction* apFaction) const;
    virtual void GoToPrison(TESFaction*, bool, bool);
    virtual void ServePrisonTime();
    virtual void PayFine(TESFaction*, bool, bool);
    virtual float GetCurrentEyeLevel() const;
    virtual void SetInDialoguewithPlayer(bool abFlag);
    virtual bool GetCannibal();
    virtual void SetCannibal(bool);
    virtual bool GetVampireFeed();
    virtual void SetVampireFeed(bool);
    virtual void InitiateVampireFeedPackage(Actor* apTarget, TESObjectREFR* apFurniture);
    virtual void InitiateCannibalPackage(Actor* apTarget);
    virtual float GetEyeHeading() const;
    virtual void GetEyeAngles(float& arfEyeHeading, float& arfEyeLooking) const;
    virtual void GetEyeVector(NiPoint3& aOrigin, NiPoint3& aDirection, bool) const;
    virtual void SetRefraction(bool abEnable, float afRefractionPower);
    virtual float GetAcrobatics() const;
    virtual bool Get3DUpdateFlag(RESET_3D_FLAGS aeFlag) const;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DropObject(const BGSObjectInstance& arObject, BSTSmallArray<unsigned int, 4>*, int aiNumber, const NiPoint3* apPoint, const NiPoint3* apRotate);
    virtual void PickUpObject(TESObjectREFR* apObjREFR, int aiCount, bool abPlayPickUpSounds);
    virtual void AttachArrow(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped, BGSEquipIndex aEquipIndex);
    virtual void DetachArrow(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped, BGSEquipIndex aEquipIndex);
    virtual bool ReloadWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
    virtual unsigned int UseAmmo(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex, unsigned int auiShotCount);
    virtual bool CalculateCachedOwnerIsInCombatantFaction() const;
    virtual CombatGroup* GetCombatGroup() const;
    virtual void SetCombatGroup(CombatGroup* apGroup);
    virtual bool CheckValidTarget(TESObjectREFR& arRef) const;
    virtual bool InitiateDialogue(Actor* apTarget, PackageLocation* apPackLoc, PackageLocation* apPackSecondLoc);
    virtual void EndDialogue();
    virtual Actor* SetUpTalkingActivatorActor(Actor* apTarget, Actor*& aptalkingactivator);
    virtual void InitiateFlee(TESObjectREFR* apFleeRef, bool abrunonce, bool abknows, bool abCombatMode, TESObjectCELL* apcell, TESObjectREFR* apRef, float affleeFromDist, float affleeToDist);
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage(TESPackage* apPack, bool abTempPack, bool abIsaCreatedPackage, bool abAllowFromFurniture);
    virtual void UpdateAlpha();
    virtual void SetAlpha(float afNewAlpha);
    virtual float GetAlpha();
    virtual bool IsInCombat() const;
    virtual void UpdateCombat();
    virtual void StopCombat();
    virtual bool GetUsesAttackPercents();
    virtual unsigned char GetPowerAttackPercent(POWER_ATTACK_TYPE);
    virtual void WeaponSwingCallBack(BGSEquipIndex aEquipIndex);
    virtual void SetActorStartingPosition();
    virtual void SetLifeState(ACTOR_LIFE_STATE aeLifeState);
    virtual bool HasBeenAttacked();
    virtual void SetBeenAttacked(bool abFlag);
    virtual void UseSkill(const ActorValueInfo*, float, TESForm*);
    virtual bool IsAtPoint(const NiPoint3& aPoint, float afRadius, bool abExpandRadius, bool abAlwaysTestHeight);
    virtual bool IsInFaction(const TESFaction* apFaction) const;
};

namespace GameScript {

// src: STRING "IsInFaction" (native function of the script class Actor)
bool IsInFaction(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, TESFaction* apFaction)
{
    return apActor->IsInFaction(apFaction);
}

}
}   // namespace f4m_1413911b0

// @f4 0x1413911c0
// `GameScript::BindActorToScript'::`33'::mem_Actor_IsInIronSights::Actor_IsInIronSights   bgsactorbindings.cpp:3335
namespace f4m_1413911d0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1413911d0;

struct Object_1413911d0
{
    uint8_t pad0[0x134];
    int m134; // +0x134
};


bool f_33_mem_Actor_IsInIronSights_Actor_IsInIronSights_2(void* apArg1, void* apArg2, Object_1413911d0* apArg3)
{
    return ((((((unsigned int)apArg3->m134 >> 0xe) & 0xf) - 6) & 0xfffffffd) == 0);
}
}   // namespace f4m_1413911d0

// @f4 0x1413911e0
// `GameScript::BindActorToScript'::`34'::mem_Actor_IsInKillMove::Actor_IsInKillMove   bgsactorbindings.cpp:3336
namespace f4m_1413911f0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_InKillMove(void*, void*, void*);

void f_34_mem_Actor_IsInKillMove_Actor_IsInKillMove_2(void* apArg1, void* apArg2, void* apArg3)
{
    Actor_InKillMove(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1413911f0

// @f4 0x1413911f0
// `GameScript::BindActorToScript'::`35'::mem_Actor_IsInScene::Actor_IsInScene   bgsactorbindings.cpp:3337
namespace f4m_141391200 {
struct Record_141391200
{
    unsigned char unknown[0x2d0];
    unsigned value;
};

unsigned f_35_mem_Actor_IsInScene_Actor_IsInScene_2(void*, void*, const Record_141391200* self)
{
    return (self->value >> 3) & 1;
}
}   // namespace f4m_141391200

// @f4 0x141391210
// `GameScript::BindActorToScript'::`36'::mem_Actor_IsIntimidated::Actor_IsIntimidated   bgsactorbindings.cpp:3338
namespace f4m_141391220 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_GetIntimidatedbyPlayer(void*, void*, void*);

void f_36_mem_Actor_IsIntimidated_Actor_IsIntimidated_2(void* apArg1, void* apArg2, void* apArg3)
{
    Actor_GetIntimidatedbyPlayer(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141391220

// @f4 0x141391220
// `GameScript::BindActorToScript'::`37'::mem_Actor_IsOnMount::Actor_IsOnMount   bgsactorbindings.cpp:3339
namespace f4m_141391230 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_IsOnMount_f(void*, void*, void*);

void f_37_mem_Actor_IsOnMount_Actor_IsOnMount_2(void* apArg1, void* apArg2, void* apArg3)
{
    Actor_IsOnMount_f(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141391230

// @f4 0x141391230
// `GameScript::BindActorToScript'::`38'::mem_Actor_IsOverEncumbered::Actor_IsOverEncumbered   bgsactorbindings.cpp:3340
namespace f4m_141391240 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_IsOverEncumbered_f(void*, void*, void*);

void f_38_mem_Actor_IsOverEncumbered_Actor_IsOverEncumbered_2(void* apArg1, void* apArg2, void* apArg3)
{
    Actor_IsOverEncumbered_f(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141391240

// @f4 0x141391240
// `GameScript::BindActorToScript'::`39'::mem_Actor_IsPlayerTeammate::Actor_IsPlayerTeammate   bgsactorbindings.cpp:3342
namespace f4m_141391250 {
struct Record_141391250
{
    unsigned char unknown[0x2d0];
    unsigned value;
};

unsigned f_39_mem_Actor_IsPlayerTeammate_Actor_IsPlayerTeammate_2(void*, void*, const Record_141391250* self)
{
    return (self->value >> 0x1a) & 1;
}
}   // namespace f4m_141391250

// @f4 0x141391260
// `GameScript::BindActorToScript'::`40'::mem_Actor_IsRunning::Actor_IsRunning   bgsactorbindings.cpp:3343
namespace f4m_141391270 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_IsRunning_f(void*, void*, void*);

void f_40_mem_Actor_IsRunning_Actor_IsRunning_2(void* apArg1, void* apArg2, void* apArg3)
{
    Actor_IsRunning_f(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141391270

// @f4 0x141391270
// `GameScript::BindActorToScript'::`41'::mem_Actor_IsSeatOccupied::Actor_IsSeatOccupied   bgsactorbindings.cpp:3344
namespace f4m_141391280 {
void Actor_IsSeatOccupied_f(void*, void*);

void f_41_mem_Actor_IsSeatOccupied_Actor_IsSeatOccupied_2(void*, void*, void* object, void* value)
{
    Actor_IsSeatOccupied_f(object, value);
}
}   // namespace f4m_141391280

// @f4 0x141391290
// `GameScript::BindActorToScript'::`42'::mem_Actor_IsSneaking::Actor_IsSneaking   bgsactorbindings.cpp:3345
namespace f4m_1413912a0 {
struct ActorStateView {
    uint8_t reserved[0xC];
};

struct ActorView {
    uint8_t reserved[0x128];
    ActorStateView actorState;
    uint32_t moveFlags;
};

bool ActorState_DoGetMoveModeBits(const ActorStateView* state, unsigned int mode);
bool PowerArmor_QActorInPowerArmor(const ActorView* actor);
bool Actor_IsOnMount_f(const ActorView* actor);

bool f_42_mem_Actor_IsSneaking_Actor_IsSneaking(void*, void*, const ActorView* actor)
{
    if ((actor->moveFlags & 0x3800u) != 0x800u)
        goto fail;

    if (ActorState_DoGetMoveModeBits(&actor->actorState, 0x400u)) {
        if (!PowerArmor_QActorInPowerArmor(actor))
            goto fail;
    }

    if (Actor_IsOnMount_f(actor))
        goto fail;

    return true;

fail:
    return false;
}
}   // namespace f4m_1413912a0

// @f4 0x1413912f0
// `GameScript::BindActorToScript'::`43'::mem_Actor_IsSprinting::Actor_IsSprinting   bgsactorbindings.cpp:3346
namespace f4m_141391300 {
namespace BSScript {
class IVirtualMachine;
}

namespace Movement
{
    struct MaxSpeeds;
}

// The movement state of an actor: its virtual functions in the order of the table, up to the one called here
struct IMovementState : public IMovementInterface
{
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& arRetMaxSpeeds) const;
    virtual float DoGetMovementRadius() const;
    virtual float DoGetMovementWidth() const;
    virtual float DoGetMovementLength() const;
    virtual float DoGetMovementHeight() const;
    virtual void unresolved_vfunc_15();
    virtual float DoGetLookingHeight() const;
    virtual float DoGetPathingRadius() const;
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual float DoGetFlightAngleGain() const;
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual bool DoCanRotate() const;
    virtual void unresolved_vfunc_25();
    virtual void DoGetFaceTargetSource(NiPoint3& arLocation, NiPoint3& arOrientation) const;
    virtual void unresolved_vfunc_27();
    virtual bool DoShouldDecelerateToStop(float afCurrentSpeed, float& arfStopDistance) const;
    virtual void DoGetMaxAngles(NiPoint3& arMaxAngles) const;
    virtual void unresolved_vfunc_30();
    virtual bool DoGetSprinting() const;
};
class ActorState : public IMovementState
{
public:
    unsigned int uiMovementFlags;
    unsigned int uiWeaponFlags;
};
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

namespace GameScript {

// src: STRING "IsSprinting" (native function of the script class Actor)
bool IsSprinting(BSScript::IVirtualMachine*, unsigned int, Actor* apActor)
{
    return apActor->DoGetSprinting();
}

}
}   // namespace f4m_141391300

// @f4 0x141391310
// `GameScript::BindActorToScript'::`44'::mem_Actor_IsTalking::Actor_IsTalking   bgsactorbindings.cpp:3347
namespace f4m_141391320 {
struct Object_141391320;
struct Operations_141391320
{
    void* preceding[78];
    void (*invoke)(Object_141391320*);
};
struct Object_141391320 { Operations_141391320* operations; };

void f_44_mem_Actor_IsTalking_Actor_IsTalking_2(void*, void*, Object_141391320* self)
{
    self->operations->invoke(self);
}
}   // namespace f4m_141391320

// @f4 0x141391330
// `GameScript::BindActorToScript'::`45'::mem_Actor_IsTrespassing::Actor_IsTrespassing   bgsactorbindings.cpp:3348
namespace f4m_141391340 {
struct Record_141391340
{
    unsigned char unknown[0x43c];
    unsigned value;
};

unsigned char f_45_mem_Actor_IsTrespassing_Actor_IsTrespassing_2(void*, void*, const Record_141391340* self)
{
    return (self->value & 0x1000u) != 0;
}
}   // namespace f4m_141391340

// @f4 0x141391350
// `GameScript::BindActorToScript'::`46'::mem_Actor_IsUnconscious::Actor_IsUnconscious   bgsactorbindings.cpp:3349
namespace f4m_141391360 {
namespace BSScript {
class IVirtualMachine;
}

namespace GameScript {

// src: STRING "IsUnconscious" (native function of the script class Actor)
bool IsUnconscious(BSScript::IVirtualMachine*, unsigned int, Actor* apActor)
{
    const unsigned int unconsciousState = 3;
    return apActor->nLifeState == unconsciousState ? true : false;
}

}
}   // namespace f4m_141391360

// @f4 0x141391370
// `GameScript::BindActorToScript'::`47'::mem_Actor_IsWeaponDrawn::Actor_IsWeaponDrawn   bgsactorbindings.cpp:3350
namespace f4m_141391380 {
namespace BSScript {
class IVirtualMachine;
}

namespace GameScript {

// src: STRING "IsWeaponDrawn" (native function of the script class Actor)
bool IsWeaponDrawn(BSScript::IVirtualMachine*, unsigned int, Actor* apActor)
{
    const int drawnState = 3;
    const int weaponState = apActor->nWeaponState;
    return weaponState >= drawnState;
}

}
}   // namespace f4m_141391380

// @f4 0x141391390
// `GameScript::BindActorToScript'::`48'::mem_Actor_RemoveFromFaction::Actor_RemoveFromFaction   bgsactorbindings.cpp:3362
namespace f4m_1413913a0 {
namespace BSScript {
class IVirtualMachine;
}

class TESFaction;

class Actor
{
public:
    void RemoveFaction(TESFaction* apFaction);
};

namespace GameScript {

// src: STRING "RemoveFromFaction" (native function of the script class Actor)
void RemoveFromFaction(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, TESFaction* apFaction)
{
    apActor->RemoveFaction(apFaction);
}

}
}   // namespace f4m_1413913a0

// @f4 0x1413913b0
// `GameScript::BindActorToScript'::`49'::mem_Actor_ResetHealthAndLimbs::Actor_ResetHealthAndLimbs   bgsactorbindings.cpp:3366
namespace f4m_1413913c0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_RestoreFullHealthAndConditions(void*, void*, void*);

void f_49_mem_Actor_ResetHealthAndLimbs_Actor_ResetHealthAndLimbs_2(void* apArg1, void* apArg2, void* apArg3)
{
    Actor_RestoreFullHealthAndConditions(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1413913c0

// @f4 0x1413913c0
// `GameScript::BindActorToScript'::`50'::mem_Actor_SetAlert::Actor_SetAlert   bgsactorbindings.cpp:3370
namespace f4m_1413913d0 {
namespace BSScript {
class IVirtualMachine;
}

class Actor
{
public:
    void SetAlert(bool abAlerted);
};

namespace GameScript {

// src: STRING "SetAlert" (native function of the script class Actor)
void SetAlert(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, bool abAlerted)
{
    apActor->SetAlert(abAlerted);
}

}
}   // namespace f4m_1413913d0

// @f4 0x1413913e0
// `GameScript::BindActorToScript'::`51'::mem_Actor_SetAttackActorOnSight::Actor_SetAttackActorOnSight   bgsactorbindings.cpp:3373
namespace f4m_1413913f0 {
void SetDwordBitAt43CMask8000(unsigned*, bool);

void f_51_mem_Actor_SetAttackActorOnSight_Actor_SetAttackActorOnSight_2(void*, void*, unsigned* flags, bool enabled)
{
    SetDwordBitAt43CMask8000(flags, enabled);
}
}   // namespace f4m_1413913f0

// @f4 0x141391400
// `GameScript::BindActorToScript'::`52'::mem_Actor_SetBribed::Actor_SetBribed   bgsactorbindings.cpp:3375
namespace f4m_141391410 {
void Actor_SetBribedbyPlayer(void*, bool);

void f_52_mem_Actor_SetBribed_Actor_SetBribed_2(void*, void*, void* object, bool value)
{
    Actor_SetBribedbyPlayer(object, value);
}
}   // namespace f4m_141391410

// @f4 0x141391420
// `GameScript::BindActorToScript'::`53'::mem_Actor_SetCanDoCommand::Actor_SetCanDoCommand   bgsactorbindings.cpp:3377
namespace f4m_141391430 {
void Actor_SetCanDoFavor(void*, bool);

void f_53_mem_Actor_SetCanDoCommand_Actor_SetCanDoCommand_2(void*, void*, void* object, bool value)
{
    Actor_SetCanDoFavor(object, value);
}
}   // namespace f4m_141391430

// @f4 0x141391440
// `GameScript::BindActorToScript'::`54'::mem_Actor_SetCombatStyle::Actor_SetCombatStyle   bgsactorbindings.cpp:3378
namespace f4m_141391450 {
void Actor_SetCombatStyle_f(void*, void*);

void f_54_mem_Actor_SetCombatStyle_Actor_SetCombatStyle_2(void*, void*, void* object, void* value)
{
    Actor_SetCombatStyle_f(object, value);
}
}   // namespace f4m_141391450

// @f4 0x141391460
// `GameScript::BindActorToScript'::`55'::mem_Actor_SetCrimeFaction::Actor_SetCrimeFaction   bgsactorbindings.cpp:3379
namespace f4m_141391470 {
namespace BSScript {
class IVirtualMachine;
}

class TESFaction;

class Actor
{
public:
    void SetCrimeTrackingFaction(TESFaction* apFaction);
};

namespace GameScript {

// src: STRING "SetCrimeFaction" (native function of the script class Actor)
void SetCrimeFaction(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, TESFaction* apFaction)
{
    apActor->SetCrimeTrackingFaction(apFaction);
}

}
}   // namespace f4m_141391470

// @f4 0x141391480
// `GameScript::BindActorToScript'::`56'::mem_Actor_SetDoingFavor::Actor_SetDoingFavor   bgsactorbindings.cpp:3381
namespace f4m_141391490 {
namespace BSScript {
class IVirtualMachine;
}

class Actor
{
public:
    void SetCommandState(bool abCommanded, bool abWorkshopMode);
};

namespace GameScript {

// src: STRING "SetDoingFavor" (native function of the script class Actor)
void SetDoingFavor(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, bool abDoingFavor, bool abWorkshopMode)
{
    apActor->SetCommandState(abDoingFavor, abWorkshopMode);
}

}
}   // namespace f4m_141391490

// @f4 0x1413914a0
// `GameScript::BindActorToScript'::`57'::mem_Actor_SetGhost::Actor_SetGhost   bgsactorbindings.cpp:3386
namespace f4m_1413914b0 {
namespace BSScript {
class IVirtualMachine;
}

class Actor
{
public:
    void SetGhost(bool abGhost);
};

namespace GameScript {

// src: STRING "SetGhost" (native function of the script class Actor)
void SetGhost(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, bool abGhost)
{
    apActor->SetGhost(abGhost);
}

}
}   // namespace f4m_1413914b0

// @f4 0x1413914c0
// `GameScript::BindActorToScript'::`58'::mem_Actor_SetHasChargenSkeleton::Actor_SetHasChargenSkeleton   bgsactorbindings.cpp:3387
namespace f4m_1413914d0 {
namespace BSScript {
class IVirtualMachine;
}

class Actor
{
public:
    void SetHasChargenSkeleton(bool abHasSkeleton, bool abUpdate);
};

namespace GameScript {

// src: STRING "SetHasChargenSkeleton" (native function of the script class Actor)
void SetHasChargenSkeleton(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, bool abHasSkeleton)
{
    apActor->SetHasChargenSkeleton(abHasSkeleton, true);
}

}
}   // namespace f4m_1413914d0

// @f4 0x1413914e0
// `GameScript::BindActorToScript'::`59'::mem_Actor_SetIntimidated::Actor_SetIntimidated   bgsactorbindings.cpp:3390
namespace f4m_1413914f0 {
void Actor_SetIntimidatedbyPlayer(void*, bool);

void f_59_mem_Actor_SetIntimidated_Actor_SetIntimidated_2(void*, void*, void* object, bool value)
{
    Actor_SetIntimidatedbyPlayer(object, value);
}
}   // namespace f4m_1413914f0

// @f4 0x141391500
// `GameScript::BindActorToScript'::`60'::mem_Actor_SetNoBleedoutRecovery::Actor_SetNoBleedoutRecovery   bgsactorbindings.cpp:3392
namespace f4m_141391510 {
namespace BSScript {
class IVirtualMachine;
}

class Actor
{
public:
    void SetNoBleedoutRecovery(bool abNoRecovery);
};

namespace GameScript {

// src: STRING "SetNoBleedoutRecovery" (native function of the script class Actor)
void SetNoBleedoutRecovery(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, bool abNoRecovery)
{
    apActor->SetNoBleedoutRecovery(abNoRecovery);
}

}
}   // namespace f4m_141391510

// @f4 0x141391520
// `GameScript::BindActorToScript'::`61'::mem_Actor_SetNotShowOnStealthMeter::Actor_SetNotShowOnStealthMeter   bgsactorbindings.cpp:3393
namespace f4m_141391530 {
namespace BSScript {
class IVirtualMachine;
}

class Actor
{
public:
    void Actor_SetNotShowOnStealthMeter_f(bool abNotShown);   // sets or clears the flag
};

namespace GameScript {

// src: STRING "SetNotShowOnStealthMeter" (native function of the script class Actor)
void SetNotShowOnStealthMeter(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, bool abNotShown)
{
    apActor->Actor_SetNotShowOnStealthMeter_f(abNotShown);
}

}
}   // namespace f4m_141391530

// @f4 0x141391540
// `GameScript::BindActorToScript'::`62'::mem_Actor_SetPlayerTeammate::Actor_SetPlayerTeammate   bgsactorbindings.cpp:3398
namespace f4m_141391550 {
namespace BSScript {
class IVirtualMachine;
}

class Actor
{
public:
    void SetPlayerTeammate(bool abTeammate, bool abCanDoFavor, bool abGivePlayerXP);
};

namespace GameScript {

// src: STRING "SetPlayerTeammate" (native function of the script class Actor)
void SetPlayerTeammate(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, bool abTeammate, bool abCanDoFavor, bool abGivePlayerXP)
{
    apActor->SetPlayerTeammate(abTeammate, abCanDoFavor, abGivePlayerXP);
}

}
}   // namespace f4m_141391550

// @f4 0x141391560
// `GameScript::BindActorToScript'::`63'::mem_Actor_WillIntimidateSucceed::Actor_WillIntimidateSucceed   bgsactorbindings.cpp:3422
namespace f4m_141391570 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_CalculateIntimidateSuccess(void*, void*, void*);

void f_63_mem_Actor_WillIntimidateSucceed_Actor_WillIntimidateSucceed_2(void* apArg1, void* apArg2, void* apArg3)
{
    Actor_CalculateIntimidateSuccess(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141391570

// @f4 0x141391570
// `GameScript::BindActorToScript'::`64'::mem_Actor_DogDropItems::Actor_DogDropItems   bgsactorbindings.cpp:3429
namespace f4m_141391580 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Actor_DropDogItems(void*, void*, void*);

void f_64_mem_Actor_DogDropItems_Actor_DogDropItems_2(void* apArg1, void* apArg2, void* apArg3)
{
    Actor_DropDogItems(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141391580

// @f4 0x141391580
// GameScript::CleanupActorBindings   bgsactorbindings.cpp:3451
namespace f4m_141391590 {
// The thread's current allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// Switches the thread's allocation context until Restore.  src: reasoned name
struct AllocationContext {
    uint32_t saved;

    AllocationContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = saved; }
};

// A singleton destroyed at shutdown.  src: reasoned name
struct Singleton {
    virtual ~Singleton();
};

extern Singleton* DAT_145adcf30;

// Destroys the singleton (without freeing it) in allocation context 0x17 and clears the pointer.
void GameScript_CleanupActorBindings()
{
    AllocationContext context(0x17);
    if (DAT_145adcf30) {
        DAT_145adcf30->~Singleton();
        DAT_145adcf30 = 0;
    }
    context.Restore();
}
}   // namespace f4m_141391590

// @f4 0x141392ff0
// <lambda_16c8da74ebde66f40ec5bf77190664d2>::operator()   tesobjectrefr.h:1042
namespace f4m_141393000 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    char GetQuickkeyIndex() const;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, extra data at 0x18, count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int uiRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
        unsigned int iCount;
    };

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// Clears the quick key index when an extra data list holds it.
struct QuickkeyMatcher
{
    BSContainer::ForEachResult operator()(const ExtraDataList& arExtra) const
    {
        if (arExtra.GetQuickkeyIndex() == rcQuickkeyIndex)
            rcQuickkeyIndex = -1;
        return rcQuickkeyIndex != -1 ? BSContainer::Continue : BSContainer::Stop;
    }

    char& rcQuickkeyIndex;
};

// The user lambda: clears the quick key index once a stack of the item holds it.
struct QuickkeyInUseLambda
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        const QuickkeyMatcher kMatcher = { rcQuickkeyIndex };
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const BGSInventoryItem::Stack* pStack = arItem.pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = kMatcher(*pStack->spExtra);
        return rcQuickkeyIndex != -1 ? BSContainer::Continue : BSContainer::Stop;
    }

    char& rcQuickkeyIndex;
};

// src: PC_PDB_2019 (ContainerObject: the count, then the object)
struct ContainerObject
{
    unsigned int uiCount;
    TESBoundObject* pObject;
};

// The lambda of TESContainer::ForEachContainerObject used in BGSActorBindings.cpp: loads a base container entry into
// the scratch item and hands it to the user lambda.
class ContainerObjectLambda
{
public:
    BSContainer::ForEachResult lambda_16c8da74_op_call(const ContainerObject* apObject) const;

    BGSInventoryItem& rScratchItem;
    const QuickkeyInUseLambda& rFunctor;
};

// src: PC_PDB_2019 0x141393000
BSContainer::ForEachResult ContainerObjectLambda::lambda_16c8da74_op_call(const ContainerObject* apObject) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    if (apObject)
    {
        BGSInventoryItem& rItem = rScratchItem;
        const unsigned int uiCount = apObject->uiCount;
        rItem.pObject = apObject->pObject;
        if (rItem.pStackData)
            rItem.pStackData->iCount = uiCount < 1 ? 1 : uiCount;
        eResult = rFunctor(rScratchItem);
    }
    return eResult;
}
}   // namespace f4m_141393000

// @f4 0x141393b30
// TESContainer::ForEachContainerObject<<lambda_16c8da74ebde66f40ec5bf77190664d2> >   tescontainer.h:183
namespace f4m_141393b40 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    char GetQuickkeyIndex() const;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, extra data at 0x18, count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int uiRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
        unsigned int iCount;
    };

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// Clears the quick key index when an extra data list holds it.
struct QuickkeyMatcher
{
    BSContainer::ForEachResult operator()(const ExtraDataList& arExtra) const
    {
        if (arExtra.GetQuickkeyIndex() == rcQuickkeyIndex)
            rcQuickkeyIndex = -1;
        return rcQuickkeyIndex != -1 ? BSContainer::Continue : BSContainer::Stop;
    }

    char& rcQuickkeyIndex;
};

// The user lambda: clears the quick key index once a stack of the item holds it.
struct QuickkeyInUseLambda
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        const QuickkeyMatcher kMatcher = { rcQuickkeyIndex };
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const BGSInventoryItem::Stack* pStack = arItem.pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = kMatcher(*pStack->spExtra);
        return rcQuickkeyIndex != -1 ? BSContainer::Continue : BSContainer::Stop;
    }

    char& rcQuickkeyIndex;
};

// src: PC_PDB_2019 (ContainerObject: the count, then the object)
struct ContainerObject
{
    unsigned int uiCount;
    TESBoundObject* pObject;
};

// src: PC_PDB_2019 (TESContainer, 24 bytes)
class TESContainer : public BaseFormComponent
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);

    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

// The container lambda: loads a base container entry into the scratch item and hands it to the user lambda.
class lambda_16c8da74ebde66f40ec5bf77190664d2
{
public:
    BSContainer::ForEachResult operator()(const ContainerObject* apObject) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (apObject)
        {
            BGSInventoryItem& rItem = rScratchItem;
            const unsigned int uiCount = apObject->uiCount;
            rItem.pObject = apObject->pObject;
            if (rItem.pStackData)
                rItem.pStackData->iCount = uiCount < 1 ? 1 : uiCount;
            eResult = rFunctor(rScratchItem);
        }
        return eResult;
    }

    BGSInventoryItem& rScratchItem;
    const QuickkeyInUseLambda& rFunctor;
};

// Hands every object of the container to the functor until it stops.
// src: PC_PDB_2019 0x141393b40
template <class F>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const F& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        eResult = arFunc(pContainerObjectsA[i]);
        if (eResult != BSContainer::Continue)
            i = uiNumContainerObjects;
    }
    return eResult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<lambda_16c8da74ebde66f40ec5bf77190664d2>(const lambda_16c8da74ebde66f40ec5bf77190664d2& arFunc);
}   // namespace f4m_141393b40

// @f4 0x141393c20
// BGSListForm::ForEachInList<<lambda_56027774be6c5279955507f97fb249a4> >   bgslistform.h:75
namespace f4m_141393c30 {
class Actor {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual bool Check170();
};

extern "C" bool TESObjectREFR_WearingObject(void* a, Actor* b, int c);

struct Ctx {
    void** first;
    uint8_t* flag;
};

class ActorArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Actor** begin() const { return empty() ? 0 : static_cast<Actor**>(data); }
    Actor** end() const { return empty() ? 0 : static_cast<Actor**>(data) + size; }
};

class Holder {
public:
    void Visit(Ctx* ctx);

    uint8_t pad[0x20];
    ActorArray actors;
};

void Holder::Visit(Ctx* ctx)
{
    for (Actor* actor : actors) {
        if (actor->Check170()) {
            if (TESObjectREFR_WearingObject(*(void**)ctx->first, actor, 0)) {
                *ctx->flag = 1;
                break;
            }
        }
    }
}
}   // namespace f4m_141393c30

// @f4 0x141393cb0
// TESObjectREFR::ForEachInventoryItem<<lambda_8d3d776e83064d999a207615cffbdb36> >   tesobjectrefr.h:1031
namespace f4m_141393cc0 {
struct InventoryTemplate;
struct InventoryVisitor;
struct InventoryScratch;
struct InventoryItem;

struct InventoryEntries {
    InventoryItem* items;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
    uint32_t flags;
    float cachedWeight;
    uint32_t ownerHandle;
};

struct InventoryReadLock {
    uint64_t packedState;
};

struct InventoryCache {
    std::aligned_storage<0x58, 8>::type eventState;
    InventoryEntries entries;
    InventoryReadLock lock;
};

struct ObjectReference {
    std::aligned_storage<0xf8, 8>::type referenceState;
    InventoryCache* inventory;
    void TESObjectREFR_ForEachInventoryItem(InventoryVisitor* visitor, bool cachedOnly);
};

struct TemplateVisitor {
    InventoryScratch* scratch;
    InventoryVisitor* visitor;
};

InventoryTemplate* TESObjectREFR_HasContainer(ObjectReference* object);
InventoryScratch* BGSInventoryItem_GetScratchItem();
void BSTArray_ForEach(InventoryEntries* entries, InventoryVisitor* visitor);
void TESContainer_ForEachContainerObject(InventoryTemplate* inventory, TemplateVisitor* visitor);
void BSReadWriteLock_LockForRead(InventoryReadLock* lock);
void BSReadWriteLock_UnlockRead(InventoryReadLock* lock);

struct InventoryReadScope {
    InventoryReadLock* lock;

    void Enter(InventoryReadLock* readLock)
    {
        lock = readLock;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            return BSReadWriteLock_UnlockRead(lock);
    }
};

void ObjectReference::TESObjectREFR_ForEachInventoryItem(InventoryVisitor* visitor, bool cachedOnly)
{
    InventoryCache* cache = inventory;
    if (cache) {
        InventoryReadScope scope;
        scope.Enter(&cache->lock);
        BSTArray_ForEach(&cache->entries, visitor);
        return scope.Leave();
    }

    if (!cachedOnly) {
        InventoryTemplate* defaults = TESObjectREFR_HasContainer(this);
        if (defaults) {
            TemplateVisitor fallback = { BGSInventoryItem_GetScratchItem(), visitor };
            TESContainer_ForEachContainerObject(defaults, &fallback);
        }
    }
}
}   // namespace f4m_141393cc0

// @f4 0x141393d40
// BGSInventoryItem::ForEachStack<<lambda_7c024ea40152a4aacd174f533140d0e4> >   bgsinventoryitem.h:265
namespace f4m_141393d50 {
struct Node
{
    uint8_t unknown000[0x10];
    Node* next;
    void* unknown018;
};

struct Container
{
    uint8_t unknown000[8];
    Node* first;
};

struct SearchKey
{
    uint8_t* flag;
};

extern uint8_t ExtraDataList_GetQuickkeyIndex(void* item);

int BGSInventoryItem_ForEachStack(Container* object, SearchKey* key)
{
    Node* node = object->first;
    int result = 1;
    do
    {
        if (node == NULL)
            break;
        uint8_t value = ExtraDataList_GetQuickkeyIndex(node->unknown018);
        if (value == *key->flag)
            *key->flag = 0xff;
        node = node->next;
        result = (*key->flag != 0xff);
    } while (result == 1);
    return result;
}
}   // namespace f4m_141393d50

// @f4 0x141393ed0
// CombatGroup::ForEachTargetT<<lambda_55c84e4cfb9bb08b0f27189cc6af2b4b> const >   combatgroup.h:632
namespace f4m_141393ee0 {
struct ReferenceCount
{
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long packedCount;

    void Release()
    {
        if ((_InterlockedDecrement(&packedCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct WorldReference
{
    unsigned char formState[0x20];
    ReferenceCount references;
};

struct ReferenceHandle
{
    uint32_t value;
};

struct LinkedEntry
{
    ReferenceHandle handle;
    unsigned char entryState[0xcc];
};

struct ReferenceVisitor;

bool BSPointerHandleManagerInterface_GetSmartPointer_3(const ReferenceHandle* handle, WorldReference** result) throw();
uint32_t lambda_55c84e4c_op_call(ReferenceVisitor* visitor, WorldReference* reference) throw();

struct ReferenceLookup
{
    WorldReference* found;
    WorldReference* resolved;
};

struct LinkedReferences
{
    void* allocator;
    LinkedEntry* entries;
    uint32_t capacity;
    uint32_t storageFlags;
    uint32_t count;

    uint32_t CombatGroup_ForEachTargetT(ReferenceVisitor* visitor, WorldReference* excluded);
};

uint32_t LinkedReferences::CombatGroup_ForEachTargetT(ReferenceVisitor* visitor, WorldReference* excluded)
{
    uint32_t status = 1;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (status != 1)
            break;

        const ReferenceHandle handle = entries[index].handle;
        ReferenceLookup lookup;
        lookup.found = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_3(&handle, &lookup.found);
        WorldReference* reference = lookup.found;
        lookup.resolved = reference;
        if (reference)
        {
            if (reference != excluded)
                status = lambda_55c84e4c_op_call(visitor, reference);
            reference->references.Release();
        }
    }
    return status;
}
}   // namespace f4m_141393ee0

// @f4 0x141395270
// BSScript::NativeFunction0<Actor,int>::NativeFunction0<Actor,int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141395280 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d96398[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_ctor_10(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d96398;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_141395280

// @f4 0x1413952f0
// BSScript::NativeFunction0<Actor,unsigned int>::NativeFunction0<Actor,unsigned int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141395300 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d95b78[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_ctor_11(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d95b78;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_141395300

// @f4 0x141395370
// BSScript::NativeFunction0<Actor,float>::NativeFunction0<Actor,float>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141395380 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d96638[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_ctor_12(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d96638;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(4);
	}
	return apThis;
}
}   // namespace f4m_141395380

// @f4 0x1413953f0
// BSScript::NativeFunction0<Actor,Actor *>::NativeFunction0<Actor,Actor *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141395400 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

class BSFixedString;
class Actor;

namespace BSScript
{
    // src: RTTI (BSScript::ObjectTypeInfo, intrusively ref-counted)
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo() throw();

        volatile long refCount;  // 08
    };

    // The intrusive smart pointer the VM hands type info back through.  src: RTTI (BSTSmartPointer)
    template <class T>
    class BSTSmartPointer
    {
    public:
        BSTSmartPointer() : ptr(0) {}
        ~BSTSmartPointer() throw()
        {
            T* object = ptr;
            if (object && _InterlockedDecrement(&object->refCount) == 0)
                delete object;
        }

        T* ptr;
    };

    // src: RTTI (BSScript::TypeInfo)
    class TypeInfo
    {
    public:
        enum RawType { kNoneType = 0, kObject = 1 };

        TypeInfo() {}
        TypeInfo(RawType type) : data(0) { rawType = type; }

        union {
            uint64_t data;
            uint32_t rawType;
        };
    };

    // Builds the type info of an object type (or an array of it) in place; returns it.
    TypeInfo* BSScript_TypeInfo_ctor(TypeInfo* typeInfo, const BSTSmartPointer<ObjectTypeInfo>& objectType, bool isArray) throw();

    // src: RTTI (BSScript::IVirtualMachine)
    class IVirtualMachine
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& typeInfo) throw();
    };

    namespace NF_util
    {
        void NF_util_NativeFunctionBase_ctor(void* function, const BSFixedString& name, const BSFixedString& objectName, bool isStatic, uint32_t paramCount) throw();

        // src: RTTI (BSScript::NF_util::NativeFunctionBase)
        class __declspec(novtable) NativeFunctionBase
        {
        public:
            NativeFunctionBase(const BSFixedString& name, const BSFixedString& objectName, bool isStatic, uint32_t paramCount)
            {
                NF_util_NativeFunctionBase_ctor(this, name, objectName, isStatic, paramCount);
            }
            virtual ~NativeFunctionBase() throw();

            void* unknown08[4];
            TypeInfo returnType;  // 28
            void* unknown30[4];
        };
    }

    // The VM type of a form pointer: the object type registered for the form type, or None.
    inline TypeInfo GetFormTypeInfo(uint32_t formType, IVirtualMachine& vm) throw()
    {
        BSTSmartPointer<ObjectTypeInfo> objectType;
        TypeInfo objectTypeInfo;
        TypeInfo noneTypeInfo;
        TypeInfo result = *(vm.GetScriptObjectType(formType, objectType) ? BSScript_TypeInfo_ctor(&objectTypeInfo, objectType, false) : new (&noneTypeInfo) TypeInfo(TypeInfo::kObject));
        return result;
    }

    // src: RTTI (BSScript::NativeFunction0<Base, Result>)
    template <class Base, class Result>
    class NativeFunction0 : public NF_util::NativeFunctionBase
    {
    public:
        typedef Result (*Callback)(Base* self);

        NativeFunction0(const BSFixedString& name, const BSFixedString& objectName, Callback callback, IVirtualMachine*& vm)
            : NF_util::NativeFunctionBase(name, objectName, false, 0), callback(callback)
        {
            MemoryContextScope scope(0x12);
            returnType = GetFormTypeInfo(0x41, *vm);
        }

        virtual ~NativeFunction0() throw() {}

        Callback callback;  // 50
    };

    template NativeFunction0<::Actor, ::Actor*>::NativeFunction0(const BSFixedString&, const BSFixedString&, Callback, IVirtualMachine*&);
}
}   // namespace f4m_141395400

// @f4 0x1413954d0
// BSScript::NativeFunction0<Actor,TESFaction *>::NativeFunction0<Actor,TESFaction *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413954e0 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

class BSFixedString;
class Actor;
class TESFaction;

namespace BSScript
{
    // src: RTTI (BSScript::ObjectTypeInfo, intrusively ref-counted)
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo() throw();

        volatile long refCount;  // 08
    };

    // The intrusive smart pointer the VM hands type info back through.  src: RTTI (BSTSmartPointer)
    template <class T>
    class BSTSmartPointer
    {
    public:
        BSTSmartPointer() : ptr(0) {}
        ~BSTSmartPointer() throw()
        {
            T* object = ptr;
            if (object && _InterlockedDecrement(&object->refCount) == 0)
                delete object;
        }

        T* ptr;
    };

    // src: RTTI (BSScript::TypeInfo)
    class TypeInfo
    {
    public:
        enum RawType { kNoneType = 0, kObject = 1 };

        TypeInfo() {}
        TypeInfo(RawType type) : data(0) { rawType = type; }

        union {
            uint64_t data;
            uint32_t rawType;
        };
    };

    // Builds the type info of an object type (or an array of it) in place; returns it.
    TypeInfo* BSScript_TypeInfo_ctor(TypeInfo* typeInfo, const BSTSmartPointer<ObjectTypeInfo>& objectType, bool isArray) throw();

    // src: RTTI (BSScript::IVirtualMachine)
    class IVirtualMachine
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& typeInfo) throw();
    };

    namespace NF_util
    {
        void NF_util_NativeFunctionBase_ctor(void* function, const BSFixedString& name, const BSFixedString& objectName, bool isStatic, uint32_t paramCount) throw();

        // src: RTTI (BSScript::NF_util::NativeFunctionBase)
        class __declspec(novtable) NativeFunctionBase
        {
        public:
            NativeFunctionBase(const BSFixedString& name, const BSFixedString& objectName, bool isStatic, uint32_t paramCount)
            {
                NF_util_NativeFunctionBase_ctor(this, name, objectName, isStatic, paramCount);
            }
            virtual ~NativeFunctionBase() throw();

            void* unknown08[4];
            TypeInfo returnType;  // 28
            void* unknown30[4];
        };
    }

    // The VM type of a form pointer: the object type registered for the form type, or None.
    inline TypeInfo GetFormTypeInfo(uint32_t formType, IVirtualMachine& vm) throw()
    {
        BSTSmartPointer<ObjectTypeInfo> objectType;
        TypeInfo objectTypeInfo;
        TypeInfo noneTypeInfo;
        TypeInfo result = *(vm.GetScriptObjectType(formType, objectType) ? BSScript_TypeInfo_ctor(&objectTypeInfo, objectType, false) : new (&noneTypeInfo) TypeInfo(TypeInfo::kObject));
        return result;
    }

    // src: RTTI (BSScript::NativeFunction0<Base, Result>)
    template <class Base, class Result>
    class NativeFunction0 : public NF_util::NativeFunctionBase
    {
    public:
        typedef Result (*Callback)(Base* self);

        NativeFunction0(const BSFixedString& name, const BSFixedString& objectName, Callback callback, IVirtualMachine*& vm)
            : NF_util::NativeFunctionBase(name, objectName, false, 0), callback(callback)
        {
            MemoryContextScope scope(0x12);
            returnType = GetFormTypeInfo(0xe, *vm);
        }

        virtual ~NativeFunction0() throw() {}

        Callback callback;  // 50
    };

    template NativeFunction0<::Actor, ::TESFaction*>::NativeFunction0(const BSFixedString&, const BSFixedString&, Callback, IVirtualMachine*&);
}
}   // namespace f4m_1413954e0

// @f4 0x141395770
// BSScript::NativeFunction0<Actor,TESObjectREFR *>::NativeFunction0<Actor,TESObjectREFR *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141395780 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

class BSFixedString;
class Actor;
class TESObjectREFR;

namespace BSScript
{
    // src: RTTI (BSScript::ObjectTypeInfo, intrusively ref-counted)
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo() throw();

        volatile long refCount;  // 08
    };

    // The intrusive smart pointer the VM hands type info back through.  src: RTTI (BSTSmartPointer)
    template <class T>
    class BSTSmartPointer
    {
    public:
        BSTSmartPointer() : ptr(0) {}
        ~BSTSmartPointer() throw()
        {
            T* object = ptr;
            if (object && _InterlockedDecrement(&object->refCount) == 0)
                delete object;
        }

        T* ptr;
    };

    // src: RTTI (BSScript::TypeInfo)
    class TypeInfo
    {
    public:
        enum RawType { kNoneType = 0, kObject = 1 };

        TypeInfo() {}
        TypeInfo(RawType type) : data(0) { rawType = type; }

        union {
            uint64_t data;
            uint32_t rawType;
        };
    };

    // Builds the type info of an object type (or an array of it) in place; returns it.
    TypeInfo* BSScript_TypeInfo_ctor(TypeInfo* typeInfo, const BSTSmartPointer<ObjectTypeInfo>& objectType, bool isArray) throw();

    // src: RTTI (BSScript::IVirtualMachine)
    class IVirtualMachine
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& typeInfo) throw();
    };

    namespace NF_util
    {
        void NF_util_NativeFunctionBase_ctor(void* function, const BSFixedString& name, const BSFixedString& objectName, bool isStatic, uint32_t paramCount) throw();

        // src: RTTI (BSScript::NF_util::NativeFunctionBase)
        class __declspec(novtable) NativeFunctionBase
        {
        public:
            NativeFunctionBase(const BSFixedString& name, const BSFixedString& objectName, bool isStatic, uint32_t paramCount)
            {
                NF_util_NativeFunctionBase_ctor(this, name, objectName, isStatic, paramCount);
            }
            virtual ~NativeFunctionBase() throw();

            void* unknown08[4];
            TypeInfo returnType;  // 28
            void* unknown30[4];
        };
    }

    // The VM type of a form pointer: the object type registered for the form type, or None.
    inline TypeInfo GetFormTypeInfo(uint32_t formType, IVirtualMachine& vm) throw()
    {
        BSTSmartPointer<ObjectTypeInfo> objectType;
        TypeInfo objectTypeInfo;
        TypeInfo noneTypeInfo;
        TypeInfo result = *(vm.GetScriptObjectType(formType, objectType) ? BSScript_TypeInfo_ctor(&objectTypeInfo, objectType, false) : new (&noneTypeInfo) TypeInfo(TypeInfo::kObject));
        return result;
    }

    // src: RTTI (BSScript::NativeFunction0<Base, Result>)
    template <class Base, class Result>
    class NativeFunction0 : public NF_util::NativeFunctionBase
    {
    public:
        typedef Result (*Callback)(Base* self);

        NativeFunction0(const BSFixedString& name, const BSFixedString& objectName, Callback callback, IVirtualMachine*& vm)
            : NF_util::NativeFunctionBase(name, objectName, false, 0), callback(callback)
        {
            MemoryContextScope scope(0x12);
            returnType = GetFormTypeInfo(0x40, *vm);
        }

        virtual ~NativeFunction0() throw() {}

        Callback callback;  // 50
    };

    template NativeFunction0<::Actor, ::TESObjectREFR*>::NativeFunction0(const BSFixedString&, const BSFixedString&, Callback, IVirtualMachine*&);
}
}   // namespace f4m_141395780

// @f4 0x141395850
// BSScript::NativeFunction0<Actor,TESPackage *>::NativeFunction0<Actor,TESPackage *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141395860 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

class BSFixedString;
class Actor;
class TESPackage;

namespace BSScript
{
    // src: RTTI (BSScript::ObjectTypeInfo, intrusively ref-counted)
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo() throw();

        volatile long refCount;  // 08
    };

    // The intrusive smart pointer the VM hands type info back through.  src: RTTI (BSTSmartPointer)
    template <class T>
    class BSTSmartPointer
    {
    public:
        BSTSmartPointer() : ptr(0) {}
        ~BSTSmartPointer() throw()
        {
            T* object = ptr;
            if (object && _InterlockedDecrement(&object->refCount) == 0)
                delete object;
        }

        T* ptr;
    };

    // src: RTTI (BSScript::TypeInfo)
    class TypeInfo
    {
    public:
        enum RawType { kNoneType = 0, kObject = 1 };

        TypeInfo() {}
        TypeInfo(RawType type) : data(0) { rawType = type; }

        union {
            uint64_t data;
            uint32_t rawType;
        };
    };

    // Builds the type info of an object type (or an array of it) in place; returns it.
    TypeInfo* BSScript_TypeInfo_ctor(TypeInfo* typeInfo, const BSTSmartPointer<ObjectTypeInfo>& objectType, bool isArray) throw();

    // src: RTTI (BSScript::IVirtualMachine)
    class IVirtualMachine
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& typeInfo) throw();
    };

    namespace NF_util
    {
        void NF_util_NativeFunctionBase_ctor(void* function, const BSFixedString& name, const BSFixedString& objectName, bool isStatic, uint32_t paramCount) throw();

        // src: RTTI (BSScript::NF_util::NativeFunctionBase)
        class __declspec(novtable) NativeFunctionBase
        {
        public:
            NativeFunctionBase(const BSFixedString& name, const BSFixedString& objectName, bool isStatic, uint32_t paramCount)
            {
                NF_util_NativeFunctionBase_ctor(this, name, objectName, isStatic, paramCount);
            }
            virtual ~NativeFunctionBase() throw();

            void* unknown08[4];
            TypeInfo returnType;  // 28
            void* unknown30[4];
        };
    }

    // The VM type of a form pointer: the object type registered for the form type, or None.
    inline TypeInfo GetFormTypeInfo(uint32_t formType, IVirtualMachine& vm) throw()
    {
        BSTSmartPointer<ObjectTypeInfo> objectType;
        TypeInfo objectTypeInfo;
        TypeInfo noneTypeInfo;
        TypeInfo result = *(vm.GetScriptObjectType(formType, objectType) ? BSScript_TypeInfo_ctor(&objectTypeInfo, objectType, false) : new (&noneTypeInfo) TypeInfo(TypeInfo::kObject));
        return result;
    }

    // src: RTTI (BSScript::NativeFunction0<Base, Result>)
    template <class Base, class Result>
    class NativeFunction0 : public NF_util::NativeFunctionBase
    {
    public:
        typedef Result (*Callback)(Base* self);

        NativeFunction0(const BSFixedString& name, const BSFixedString& objectName, Callback callback, IVirtualMachine*& vm)
            : NF_util::NativeFunctionBase(name, objectName, false, 0), callback(callback)
        {
            MemoryContextScope scope(0x12);
            returnType = GetFormTypeInfo(0x52, *vm);
        }

        virtual ~NativeFunction0() throw() {}

        Callback callback;  // 50
    };

    template NativeFunction0<::Actor, ::TESPackage*>::NativeFunction0(const BSFixedString&, const BSFixedString&, Callback, IVirtualMachine*&);
}
}   // namespace f4m_141395860

// @f4 0x141395930
// BSScript::NativeFunction0<Actor,TESRace *>::NativeFunction0<Actor,TESRace *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141395940 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

class BSFixedString;
class Actor;
class TESRace;

namespace BSScript
{
    // src: RTTI (BSScript::ObjectTypeInfo, intrusively ref-counted)
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo() throw();

        volatile long refCount;  // 08
    };

    // The intrusive smart pointer the VM hands type info back through.  src: RTTI (BSTSmartPointer)
    template <class T>
    class BSTSmartPointer
    {
    public:
        BSTSmartPointer() : ptr(0) {}
        ~BSTSmartPointer() throw()
        {
            T* object = ptr;
            if (object && _InterlockedDecrement(&object->refCount) == 0)
                delete object;
        }

        T* ptr;
    };

    // src: RTTI (BSScript::TypeInfo)
    class TypeInfo
    {
    public:
        enum RawType { kNoneType = 0, kObject = 1 };

        TypeInfo() {}
        TypeInfo(RawType type) : data(0) { rawType = type; }

        union {
            uint64_t data;
            uint32_t rawType;
        };
    };

    // Builds the type info of an object type (or an array of it) in place; returns it.
    TypeInfo* BSScript_TypeInfo_ctor(TypeInfo* typeInfo, const BSTSmartPointer<ObjectTypeInfo>& objectType, bool isArray) throw();

    // src: RTTI (BSScript::IVirtualMachine)
    class IVirtualMachine
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& typeInfo) throw();
    };

    namespace NF_util
    {
        void NF_util_NativeFunctionBase_ctor(void* function, const BSFixedString& name, const BSFixedString& objectName, bool isStatic, uint32_t paramCount) throw();

        // src: RTTI (BSScript::NF_util::NativeFunctionBase)
        class __declspec(novtable) NativeFunctionBase
        {
        public:
            NativeFunctionBase(const BSFixedString& name, const BSFixedString& objectName, bool isStatic, uint32_t paramCount)
            {
                NF_util_NativeFunctionBase_ctor(this, name, objectName, isStatic, paramCount);
            }
            virtual ~NativeFunctionBase() throw();

            void* unknown08[4];
            TypeInfo returnType;  // 28
            void* unknown30[4];
        };
    }

    // The VM type of a form pointer: the object type registered for the form type, or None.
    inline TypeInfo GetFormTypeInfo(uint32_t formType, IVirtualMachine& vm) throw()
    {
        BSTSmartPointer<ObjectTypeInfo> objectType;
        TypeInfo objectTypeInfo;
        TypeInfo noneTypeInfo;
        TypeInfo result = *(vm.GetScriptObjectType(formType, objectType) ? BSScript_TypeInfo_ctor(&objectTypeInfo, objectType, false) : new (&noneTypeInfo) TypeInfo(TypeInfo::kObject));
        return result;
    }

    // src: RTTI (BSScript::NativeFunction0<Base, Result>)
    template <class Base, class Result>
    class NativeFunction0 : public NF_util::NativeFunctionBase
    {
    public:
        typedef Result (*Callback)(Base* self);

        NativeFunction0(const BSFixedString& name, const BSFixedString& objectName, Callback callback, IVirtualMachine*& vm)
            : NF_util::NativeFunctionBase(name, objectName, false, 0), callback(callback)
        {
            MemoryContextScope scope(0x12);
            returnType = GetFormTypeInfo(0x11, *vm);
        }

        virtual ~NativeFunction0() throw() {}

        Callback callback;  // 50
    };

    template NativeFunction0<::Actor, ::TESRace*>::NativeFunction0(const BSFixedString&, const BSFixedString&, Callback, IVirtualMachine*&);
}
}   // namespace f4m_141395940

// @f4 0x141395aa0
// BSScript::NativeFunction0<Actor,void>::NativeFunction0<Actor,void>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141395ab0 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d95228[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_ctor_9(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d95228;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_141395ab0

// @f4 0x141395b20
// BSScript::NativeFunction0<Actor,bool>::NativeFunction0<Actor,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141395b30 {
extern char DAT_142d95308;
extern __declspec(thread) int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* object, void* first, void* second, int third, int fourth);

struct TypeCode {
    struct Fields {
        uint32_t type;
        uint32_t field_04;
    };
    TypeCode() { raw = 0; }
    union {
        uint64_t raw;
        Fields fields;
    };
};

struct ScopedTag {
    int previous;
    ScopedTag(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~ScopedTag() { etMemContextS = previous; }
};

struct Function {
    void* vtable;
    char field_08[0x20];
    TypeCode returnType;
    char field_30[0x20];
    void* callback;
};

// Constructs a function object: base setup, vtable, callback and return type.
Function* BSScript_NativeFunction0_ctor_8(Function* object, void* first, void* second, void* callback) {
    NF_util_NativeFunctionBase_ctor(object, first, second, 0, 0);
    object->callback = callback;
    object->vtable = &DAT_142d95308;
    TypeCode code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace f4m_141395b30

// @f4 0x141395ba0
// BSScript::NativeFunction1<Actor,int,unsigned int>::NativeFunction1<Actor,int,unsigned int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141395bb0 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d96158[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_ctor_31(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d96158;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_141395bb0

// @f4 0x141396260
// BSScript::NativeFunction1<Actor,void,BSFixedString const &>::NativeFunction1<Actor,void,BSFixedString const &>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141396270 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d97808[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_ctor_19(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d97808;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace f4m_141396270

// @f4 0x141396300
// BSScript::NativeFunction1<Actor,void,unsigned int>::NativeFunction1<Actor,void,unsigned int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141396310 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d97d38[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_ctor_23(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d97d38;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_141396310

// @f4 0x141396da0
// BSScript::NativeFunction1<Actor,void,bool>::NativeFunction1<Actor,void,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141396db0 {
extern char DAT_142d95078;
extern __declspec(thread) int etMemContextS;

// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeDesc(uint32_t code) {
        raw = 0;
        value.type = code;
    }

    ~TypeDesc() { raw = 0; }
    TypeDesc& operator=(const TypeDesc& other) { raw = other.raw; return *this; }
};

struct SlotOwner {
    uint64_t field_00;
    TypeDesc type;
};

struct ScopeObject {
    void* vtable;
    uint8_t field_08[0x20];
    TypeDesc field_28;
    SlotOwner* field_30;
    uint8_t field_38[0x18];
    void* field_50;
};

struct AllocationTagScope {
    int previous;
    explicit AllocationTagScope(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~AllocationTagScope() { etMemContextS = previous; }
};

void NF_util_NativeFunctionBase_ctor(ScopeObject* object, void* first, void* second, void* third, int flag);

// Constructs the object, then fills two type descriptors under a tag scope.
ScopeObject* BSScript_NativeFunction1_ctor_17(ScopeObject* object, void* first, void* second, void* extra)
{
    NF_util_NativeFunctionBase_ctor(object, first, second, 0, 1);
    object->vtable = &DAT_142d95078;
    object->field_50 = extra;
    AllocationTagScope scope(0x12);
    object->field_28 = TypeDesc(0);
    SlotOwner* owner = object->field_30;
    owner->type = TypeDesc(5);
    return object;
}
}   // namespace f4m_141396db0

// @f4 0x141396e40
// BSScript::NativeFunction1<Actor,bool,BSFixedString const &>::NativeFunction1<Actor,bool,BSFixedString const &>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141396e50 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d96e18[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_ctor_14(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d96e18;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace f4m_141396e50

// @f4 0x1413977e0
// BSScript::NativeFunction1<Actor,bool,bool>::NativeFunction1<Actor,bool,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413977f0 {
// Base function object constructor in the script VM: name, doc string and the
// latent/native flags.
extern "C" void NF_util_NativeFunctionBase_ctor(void* self, const char* name, const char* docString, int isLatent, int isNative);

// Allocation tag of the calling thread.
extern "C" __declspec(thread) int etMemContextS;

// vtable of BSScript::NativeFunction1<Actor, bool, bool>
extern "C" char DAT_142d98508;

namespace BSScript {

enum Type {
    kType_None,
    kType_Object,
    kType_String,
    kType_Int,
    kType_Float,
    kType_Bool
};

// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeDesc(Type code) {
        raw = 0;
        value.type = code;
    }
};

// Tags the allocations made while the signatures of the new function are built.
struct AllocationTagScope {
    int previous;

    AllocationTagScope(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~AllocationTagScope() { etMemContextS = previous; }
};

struct NativeFunction1 {
    void* m_vtable;          // +0x00
    void* m_name;            // +0x08
    void* m_docString;       // +0x10
    void* m_parent;          // +0x18
    void* m_extra;           // +0x20
    TypeDesc m_returnType;   // +0x28
    TypeDesc* m_paramTypes;  // +0x30
    void* m_paramCount;      // +0x38
    void* m_flags;           // +0x40
    void* m_frameSize;       // +0x48
    void* m_function;        // +0x50
};

}  // namespace BSScript

BSScript::NativeFunction1* BSScript_NativeFunction1_ctor_29(BSScript::NativeFunction1* self, const char* name, const char* docString, void* function)
{
    NF_util_NativeFunctionBase_ctor(self, name, docString, 0, 1);
    self->m_function = function;
    self->m_vtable = &DAT_142d98508;
    BSScript::AllocationTagScope tag(0x12);
    BSScript::TypeDesc& returnSlot = self->m_returnType;
    returnSlot = BSScript::TypeDesc(BSScript::kType_Bool);
    BSScript::TypeDesc& paramSlot = self->m_paramTypes[1];
    paramSlot = BSScript::TypeDesc(BSScript::kType_Bool);
    return self;
}
}   // namespace f4m_1413977f0

// @f4 0x141397a10
// BSScript::NativeFunction2<Actor,void,BSFixedString const &,float>::NativeFunction2<Actor,void,BSFixedString const &,float>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141397a20 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d985c8[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_ctor_16(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d985c8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace f4m_141397a20

// @f4 0x141397ac0
// BSScript::NativeFunction2<Actor,void,float,float>::NativeFunction2<Actor,void,float,float>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141397ad0 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d987b8[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_ctor_18(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d987b8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
		kArray[1].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace f4m_141397ad0

// @f4 0x141397b70
// BSScript::NativeFunction2<Actor,void,float,bool>::NativeFunction2<Actor,void,float,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141397b80 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d97b58[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_ctor_11(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d97b58;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
		kArray[1].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace f4m_141397b80

// @f4 0x141398520
// BSScript::NativeFunction2<Actor,void,bool,bool>::NativeFunction2<Actor,void,bool,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141398530 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d95838[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_ctor_12(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d95838;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(5);
		kArray[1].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace f4m_141398530

// @f4 0x141398f50
// BSScript::NativeFunction3<Actor,void,bool,bool,bool>::NativeFunction3<Actor,void,bool,bool,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141398f60 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d97a98[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction3_ctor_3(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 3);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d97a98;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(5);
		kArray[1].kType = TypeInfo(5);
		kArray[2].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace f4m_141398f60

// @f4 0x141399020
// BSScript::NativeFunction4<Actor,void,BSFixedString const &,bool,bool,bool>::NativeFunction4<Actor,void,BSFixedString const &,bool,bool,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_141399030 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d955a8[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction4_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 4);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d955a8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(5);
		kArray[2].kType = TypeInfo(5);
		kArray[3].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace f4m_141399030

// @f4 0x141399110
// BSScript::NativeLatentFunction0<Actor,void>::NativeLatentFunction0<Actor,void>   bsscriptnativelatentfunctionimpl.inl:59
namespace f4m_141399120 {
extern const void* const DAT_142d97318; // ??_7?$NativeLatentFunction0@VActor@@X@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction0<Actor, void, ...> (vtable ??_7?$NativeLatentFunction0@VActor@@X@BSScript@@6B@): a latent native member function of Actor.
class ActorLatentNativeFunction0_141399120
{
public:
    typedef void* Callback;

    ActorLatentNativeFunction0_141399120(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction0_ctor_8(BSScript::ActorLatentNativeFunction0_141399120* function, const char* name, const char* className,
                   BSScript::ActorLatentNativeFunction0_141399120::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction0<Actor, void, ...> vtable); void is script type 0
ActorLatentNativeFunction0_141399120::ActorLatentNativeFunction0_141399120(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    BSScript_NativeFunction0_ctor_8(this, name, className, callback, extra);
    vtable = &DAT_142d97318;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_141399120

// @f4 0x141399160
// BSScript::NativeLatentFunction2<Actor,bool,TESObjectREFR *,float>::NativeLatentFunction2<Actor,bool,TESObjectREFR *,float>   bsscriptnativelatentfunctionimpl.inl:59
namespace f4m_141399170 {
extern const void* const DAT_142d974c8; // BSScript::NativeLatentFunction2<Actor, bool, TESObjectREFR*, float> vtable

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction2<Actor, bool, TESObjectREFR*, float>: a latent native member function of Actor.
class ActorLatentNativeFunction2
{
public:
    typedef void* Callback;

    ActorLatentNativeFunction2(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction2_ctor_8(BSScript::ActorLatentNativeFunction2* function, const char* name, const char* className,
                   BSScript::ActorLatentNativeFunction2::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction2<Actor, bool, TESObjectREFR*, float> vtable); bool is script type 5
ActorLatentNativeFunction2::ActorLatentNativeFunction2(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    BSScript_NativeFunction2_ctor_8(this, name, className, callback, extra);
    vtable = &DAT_142d974c8;
    extra = TypeInfo(5); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_141399170

// @f4 0x1413992e0
// GameScript::A0x930aebc0::`anonymous namespace'::SetSubGraphFloatVariableFunctor::SetSubGraphFloatVariableFunctor   bgsactorbindings.cpp:2522
namespace f4m_1413992f0 {
uint64_t BSFixedString_ctor_2();

uint64_t A0x930aebc0_SetSubGraphFloatVariableFunctor_ctor(uint64_t arg1, uint64_t arg2, float arg3)
{
    BSFixedString_ctor_2();
    *reinterpret_cast<uint8_t*>(arg1 + 0xc) = 1;
    *reinterpret_cast<float*>(arg1 + 0x8) = arg3;
    return arg1;
}
}   // namespace f4m_1413992f0

// @f4 0x141399320
// BSScrapArray<BGSEquipSlot const *>::~BSScrapArray<BGSEquipSlot const *>
namespace f4m_141399330 {
struct BGSEquipSlot;  // BGSEquipSlot
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BGSEquipSlot*, BSScrapArrayAllocator>
struct BGSEquipSlotPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSEquipSlotPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_141399330

// @f4 0x141399870
// GameScript::`anonymous namespace'::AttachAshPileFunctor::~AttachAshPileFunctor
namespace f4m_141399880 {
void GameScript_DelayFunctor_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_AttachAshPileFunctor_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x20));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    GameScript_DelayFunctor_dtor(arg0);
}
}   // namespace f4m_141399880

// @f4 0x1413998a0
// GameScript::`anonymous namespace'::MoveToPackLocFunctor::~MoveToPackLocFunctor
namespace f4m_1413998b0 {
// GameScript_MoveToPackLocFunctor_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (GameScript_DelayFunctor_dtor).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_1413998b0 {
public:
    virtual ~Shared_1413998b0();

    volatile long refCount;  // 08
};

struct Object_1413998b0 {
    void GameScript_DelayFunctor_dtor();  // the base destructor
    void GameScript_MoveToPackLocFunctor_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_1413998b0* shared;  // 18
};

void Object_1413998b0::GameScript_MoveToPackLocFunctor_dtor()
{
    Shared_1413998b0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    GameScript_DelayFunctor_dtor();
}
}   // namespace f4m_1413998b0

// @f4 0x1413998d0
// GameScript::`anonymous namespace'::ResurrectFunctor::~ResurrectFunctor
namespace f4m_1413998e0 {
// GameScript_ResurrectFunctor_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (GameScript_DelayFunctor_dtor).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_1413998e0 {
public:
    virtual ~Shared_1413998e0();

    volatile long refCount;  // 08
};

struct Object_1413998e0 {
    void GameScript_DelayFunctor_dtor();  // the base destructor
    void GameScript_ResurrectFunctor_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_1413998e0* shared;  // 18
};

void Object_1413998e0::GameScript_ResurrectFunctor_dtor()
{
    Shared_1413998e0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    GameScript_DelayFunctor_dtor();
}
}   // namespace f4m_1413998e0

// @f4 0x141399960
// GameScript::A0x930aebc0::`anonymous namespace'::SetSubGraphFloatVariableFunctor::operator()   bgsactorbindings.cpp:2523
namespace f4m_141399970 {
void BSAnimationGraphManager_ForEachAnimationGraph(void*, void*);

int A0x930aebc0_SetSubGraphFloatVariableFunctor_op_call(void* apArg1, void* apArg2)
{
    BSAnimationGraphManager_ForEachAnimationGraph(apArg2, apArg1);
    return 1;
}
}   // namespace f4m_141399970

// @f4 0x141399ad0
// BSScript::NativeFunction0<Actor,int>::`scalar deleting destructor'
namespace f4m_141399ae0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_scalar_deleting_destructor(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141399ae0

// @f4 0x141399b30
// BSScript::NativeFunction0<Actor,unsigned int>::`scalar deleting destructor'
namespace f4m_141399b40 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_scalar_deleting_destructor_2(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141399b40

// @f4 0x141399b90
// BSScript::NativeFunction0<Actor,float>::`scalar deleting destructor'
namespace f4m_141399ba0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_scalar_deleting_destructor_3(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141399ba0

// @f4 0x141399bf0
// BSScript::NativeFunction0<Actor,Actor *>::`scalar deleting destructor'
namespace f4m_141399c00 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_scalar_deleting_destructor_4(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141399c00

// @f4 0x141399c50
// BSScript::NativeFunction0<Actor,TESFaction *>::`scalar deleting destructor'
namespace f4m_141399c60 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_scalar_deleting_destructor_5(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141399c60

// @f4 0x141399cb0
// BSScript::NativeFunction0<Actor,TESNPC *>::`scalar deleting destructor'
namespace f4m_141399cc0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_scalar_deleting_destructor_6(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141399cc0

// @f4 0x141399d10
// BSScript::NativeFunction0<Actor,TESObjectARMO *>::`scalar deleting destructor'
namespace f4m_141399d20 {
// src: RTTI (?$NativeFunction0@VActor@@PEAVTESObjectARMO@@@BSScript, virtual slot 0 of its vtable).
// Deleting destructor of the script native-function wrapper that returns a TESObjectARMO* for an Actor:
// destroy the base function object, then remove it from the global function table.

extern "C" void NF_util_NativeFunctionBase_dtor(void* function);
extern "C" void MemoryManager_UpdateInitState(void* table, int* lockState);
extern "C" void MemoryManager_Deallocate(void* table, void* function, bool recurse);
extern "C" char DAT_1438cc980;
extern "C" int DAT_1438cce00;

void* NativeFunction0_VActor_TESObjectARMO_Delete(void* function, unsigned int flags)
{
    NF_util_NativeFunctionBase_dtor(function);
    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, function, false);
    }
    return function;
}
}   // namespace f4m_141399d20

// @f4 0x141399d70
// BSScript::NativeFunction0<Actor,TESObjectREFR *>::`scalar deleting destructor'
namespace f4m_141399d80 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_scalar_deleting_destructor_7(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141399d80

// @f4 0x141399dd0
// BSScript::NativeFunction0<Actor,TESPackage *>::`scalar deleting destructor'
namespace f4m_141399de0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_scalar_deleting_destructor_8(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141399de0

// @f4 0x141399e30
// BSScript::NativeFunction0<Actor,TESRace *>::`scalar deleting destructor'
namespace f4m_141399e40 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_scalar_deleting_destructor_9(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141399e40

// @f4 0x141399e90
// BSScript::NativeFunction0<Actor,BSScript::ArrayWrapper<Actor *> >::`scalar deleting destructor'
namespace f4m_141399ea0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_scalar_deleting_destructor_10(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141399ea0

// @f4 0x141399ef0
// BSScript::NativeFunction0<Actor,void>::`scalar deleting destructor'
namespace f4m_141399f00 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_scalar_deleting_destructor_11(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141399f00

// @f4 0x141399f50
// BSScript::NativeFunction0<Actor,bool>::`scalar deleting destructor'
namespace f4m_141399f60 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_scalar_deleting_destructor_12(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141399f60

// @f4 0x141399fb0
// BSScript::NativeFunction1<Actor,int,unsigned int>::`scalar deleting destructor'
namespace f4m_141399fc0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141399fc0

// @f4 0x14139a010
// BSScript::NativeFunction1<Actor,int,Actor *>::`scalar deleting destructor'
namespace f4m_14139a020 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_2(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a020

// @f4 0x14139a070
// BSScript::NativeFunction1<Actor,int,TESFaction *>::`scalar deleting destructor'
namespace f4m_14139a080 {
extern unsigned char DAT_1438cc980[];  // MemoryManager allocation buffer
extern unsigned DAT_1438cce00;         // MemoryManager initialization fence

extern void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);      // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool zero); // MemoryManager::Deallocate  // src: PDB 1.10.155
extern void NF_util_NativeFunctionBase_dtor(void* self);                          // NativeFunctionBase::~NativeFunctionBase  // src: PDB 1.10.155

// BSScript::NativeFunction1<Actor,int,TESFaction *>::`scalar deleting destructor'  // src: PDB 1.10.155
void* BSScript_NativeFunction1_scalar_deleting_destructor_3(void* thisPtr, int shouldDeallocate)
{
    NF_util_NativeFunctionBase_dtor(thisPtr);

    if (shouldDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, thisPtr, false);
    }

    return thisPtr;
}
}   // namespace f4m_14139a080

// @f4 0x14139a0d0
// BSScript::NativeFunction1<Actor,unsigned int,Actor *>::`scalar deleting destructor'
namespace f4m_14139a0e0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_4(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a0e0

// @f4 0x14139a130
// BSScript::NativeFunction1<Actor,unsigned int,TESObjectREFR *>::`scalar deleting destructor'
namespace f4m_14139a140 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_5(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a140

// @f4 0x14139a190
// BSScript::NativeFunction1<Actor,SpellItem *,unsigned int>::`scalar deleting destructor'
namespace f4m_14139a1a0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_6(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a1a0

// @f4 0x14139a1f0
// BSScript::NativeFunction1<Actor,TESObjectWEAP *,unsigned int>::`scalar deleting destructor'
namespace f4m_14139a200 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_7(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a200

// @f4 0x14139a250
// BSScript::NativeFunction1<Actor,void,BSFixedString const &>::`scalar deleting destructor'
namespace f4m_14139a260 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_8(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a260

// @f4 0x14139a2b0
// BSScript::NativeFunction1<Actor,void,unsigned int>::`scalar deleting destructor'
namespace f4m_14139a2c0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_9(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a2c0

// @f4 0x14139a310
// BSScript::NativeFunction1<Actor,void,Actor *>::`scalar deleting destructor'
namespace f4m_14139a320 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_10(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a320

// @f4 0x14139a370
// BSScript::NativeFunction1<Actor,void,BGSKeyword *>::`scalar deleting destructor'
namespace f4m_14139a380 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_11(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a380

// @f4 0x14139a3d0
// BSScript::NativeFunction1<Actor,void,BGSPerk *>::`scalar deleting destructor'
namespace f4m_14139a3e0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_12(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a3e0

// @f4 0x14139a430
// BSScript::NativeFunction1<Actor,void,BGSTextureSet *>::`scalar deleting destructor'
namespace f4m_14139a440 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_13(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a440

// @f4 0x14139a490
// BSScript::NativeFunction1<Actor,void,BGSVoiceType *>::`scalar deleting destructor'
namespace f4m_14139a4a0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_14(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a4a0

// @f4 0x14139a4f0
// BSScript::NativeFunction1<Actor,void,TESCombatStyle *>::`scalar deleting destructor'
namespace f4m_14139a500 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_15(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a500

// @f4 0x14139a550
// BSScript::NativeFunction1<Actor,void,TESFaction *>::`scalar deleting destructor'
namespace f4m_14139a560 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_16(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a560

// @f4 0x14139a5b0
// BSScript::NativeFunction1<Actor,void,TESForm *>::`scalar deleting destructor'
namespace f4m_14139a5c0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_17(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a5c0

// @f4 0x14139a610
// BSScript::NativeFunction1<Actor,void,TESObjectREFR *>::`scalar deleting destructor'
namespace f4m_14139a620 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_18(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a620

// @f4 0x14139a670
// BSScript::NativeFunction1<Actor,void,TESRace *>::`scalar deleting destructor'
namespace f4m_14139a680 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_19(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a680

// @f4 0x14139a6d0
// BSScript::NativeFunction1<Actor,void,bool>::`scalar deleting destructor'
namespace f4m_14139a6e0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_20(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a6e0

// @f4 0x14139a730
// BSScript::NativeFunction1<Actor,bool,BSFixedString const &>::`scalar deleting destructor'
namespace f4m_14139a740 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_21(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a740

// @f4 0x14139a790
// BSScript::NativeFunction1<Actor,bool,Actor *>::`scalar deleting destructor'
namespace f4m_14139a7a0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_22(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a7a0

// @f4 0x14139a7f0
// BSScript::NativeFunction1<Actor,bool,BGSKeyword *>::`scalar deleting destructor'
namespace f4m_14139a800 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_23(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a800

// @f4 0x14139a850
// BSScript::NativeFunction1<Actor,bool,BGSPerk *>::`scalar deleting destructor'
namespace f4m_14139a860 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_24(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a860

// @f4 0x14139a8b0
// BSScript::NativeFunction1<Actor,bool,EffectSetting *>::`scalar deleting destructor'
namespace f4m_14139a8c0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_25(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a8c0

// @f4 0x14139a910
// BSScript::NativeFunction1<Actor,bool,SpellItem *>::`scalar deleting destructor'
namespace f4m_14139a920 {
struct MemoryManager;
struct ManagedObject;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void NF_util_NativeFunctionBase_dtor(ManagedObject* object);

ManagedObject* BSScript_NativeFunction1_scalar_deleting_destructor_26(ManagedObject* object, uint32_t flags)
{
    NF_util_NativeFunctionBase_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14139a920

// @f4 0x14139a970
// BSScript::NativeFunction1<Actor,bool,TESFaction *>::`scalar deleting destructor'
namespace f4m_14139a980 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_27(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a980

// @f4 0x14139a9d0
// BSScript::NativeFunction1<Actor,bool,TESForm *>::`scalar deleting destructor'
namespace f4m_14139a9e0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_28(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139a9e0

// @f4 0x14139aa30
// BSScript::NativeFunction1<Actor,bool,TESIdleForm *>::`scalar deleting destructor'
namespace f4m_14139aa40 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_29(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139aa40

// @f4 0x14139aa90
// BSScript::NativeFunction1<Actor,bool,TESObjectREFR *>::`scalar deleting destructor'
namespace f4m_14139aaa0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_30(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139aaa0

// @f4 0x14139aaf0
// BSScript::NativeFunction1<Actor,bool,bool>::`scalar deleting destructor'
namespace f4m_14139ab00 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_destructor_31(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139ab00

// @f4 0x14139ab50
// BSScript::NativeFunction2<Actor,void,SpellItem &,TESObjectREFR *>::`scalar deleting destructor'
namespace f4m_14139ab60 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_scalar_deleting_destructor(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139ab60

// @f4 0x14139abb0
// BSScript::NativeFunction2<Actor,void,BSFixedString const &,float>::`scalar deleting destructor'
namespace f4m_14139abc0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_scalar_deleting_destructor_2(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139abc0

// @f4 0x14139ac10
// BSScript::NativeFunction2<Actor,void,float,float>::`scalar deleting destructor'
namespace f4m_14139ac20 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_scalar_deleting_destructor_3(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139ac20

// @f4 0x14139ac70
// BSScript::NativeFunction2<Actor,void,float,bool>::`scalar deleting destructor'
namespace f4m_14139ac80 {
struct MemoryManager;
struct Resource;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void NF_util_NativeFunctionBase_dtor(Resource* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t alignment);

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

struct Resource
{
    void* vtable;

    Resource* BSScript_NativeFunction2_scalar_deleting_destructor_4(uint32_t flags);
};

// Scalar deleting destructor: tears the object down and frees its memory when bit 0 of flags is set.
Resource* Resource::BSScript_NativeFunction2_scalar_deleting_destructor_4(uint32_t flags)
{
    NF_util_NativeFunctionBase_dtor(this);
    if (flags & 1)
    {
        FreeMemory(this);
    }
    return this;
}
}   // namespace f4m_14139ac80

// @f4 0x14139acd0
// BSScript::NativeFunction2<Actor,void,Actor *,int>::`scalar deleting destructor'
namespace f4m_14139ace0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_scalar_deleting_destructor_5(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139ace0

// @f4 0x14139ad30
// BSScript::NativeFunction2<Actor,void,Actor *,bool>::`scalar deleting destructor'
namespace f4m_14139ad40 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_scalar_deleting_destructor_6(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139ad40

// @f4 0x14139ad90
// BSScript::NativeFunction2<Actor,void,BGSOutfit *,bool>::`scalar deleting destructor'
namespace f4m_14139ada0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_scalar_deleting_destructor_7(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139ada0

// @f4 0x14139adf0
// BSScript::NativeFunction2<Actor,void,BGSPerk *,bool>::`scalar deleting destructor'
namespace f4m_14139ae00 {
struct MemoryManager;
struct ScriptObject;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void NF_util_NativeFunctionBase_dtor(ScriptObject* object);

struct ScriptObject
{
    ScriptObject* BSScript_NativeFunction2_scalar_deleting_destructor_8(uint32_t deletionFlags);
};

ScriptObject* ScriptObject::BSScript_NativeFunction2_scalar_deleting_destructor_8(uint32_t deletionFlags)
{
    NF_util_NativeFunctionBase_dtor(this);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14139ae00

// @f4 0x14139ae50
// BSScript::NativeFunction2<Actor,void,SpellItem *,unsigned int>::`scalar deleting destructor'
namespace f4m_14139ae60 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_scalar_deleting_destructor_9(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139ae60

// @f4 0x14139aeb0
// BSScript::NativeFunction2<Actor,void,TESFaction *,int>::`scalar deleting destructor'
namespace f4m_14139aec0 {
struct MemoryManager;
struct NativeFunctionBase
{
    NativeFunctionBase* BSScript_NativeFunction2_scalar_deleting_destructor_10(uint32_t flags);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void NF_util_NativeFunctionBase_dtor(NativeFunctionBase* function);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

NativeFunctionBase* NativeFunctionBase::BSScript_NativeFunction2_scalar_deleting_destructor_10(uint32_t flags)
{
    NF_util_NativeFunctionBase_dtor(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14139aec0

// @f4 0x14139af10
// BSScript::NativeFunction2<Actor,void,TESForm *,int>::`scalar deleting destructor'
namespace f4m_14139af20 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_scalar_deleting_destructor_11(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139af20

// @f4 0x14139af70
// BSScript::NativeFunction2<Actor,void,TESObjectREFR *,bool>::`scalar deleting destructor'
namespace f4m_14139af80 {
struct MemoryManager;
struct NativeFunction;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void NF_util_NativeFunctionBase_dtor(NativeFunction* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t alignment);

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

struct NativeFunction
{
    void* vtable;

    NativeFunction* BSScript_NativeFunction2_scalar_deleting_destructor_12(uint32_t flags);
};

// Scalar deleting destructor: tears the object down and frees its memory when bit 0 of flags is set.
NativeFunction* NativeFunction::BSScript_NativeFunction2_scalar_deleting_destructor_12(uint32_t flags)
{
    NF_util_NativeFunctionBase_dtor(this);
    if (flags & 1)
    {
        FreeMemory(this);
    }
    return this;
}
}   // namespace f4m_14139af80

// @f4 0x14139afd0
// BSScript::NativeFunction2<Actor,void,bool,bool>::`scalar deleting destructor'
namespace f4m_14139afe0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_scalar_deleting_destructor_13(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139afe0

// @f4 0x14139b030
// BSScript::NativeFunction2<Actor,bool,BGSAction *,TESObjectREFR *>::`scalar deleting destructor'
namespace f4m_14139b040 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_scalar_deleting_destructor_14(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139b040

// @f4 0x14139b090
// BSScript::NativeFunction2<Actor,bool,BGSAssociationType *,Actor *>::`scalar deleting destructor'
namespace f4m_14139b0a0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_scalar_deleting_destructor_15(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139b0a0

// @f4 0x14139b0f0
// BSScript::NativeFunction2<Actor,bool,SpellItem *,bool>::`scalar deleting destructor'
namespace f4m_14139b100 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_scalar_deleting_destructor_16(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139b100

// @f4 0x14139b150
// BSScript::NativeFunction2<Actor,bool,TESIdleForm *,TESObjectREFR *>::`scalar deleting destructor'
namespace f4m_14139b160 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_scalar_deleting_destructor_17(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139b160

// @f4 0x14139b1b0
// BSScript::NativeFunction2<Actor,bool,TESObjectREFR *,float>::`scalar deleting destructor'
namespace f4m_14139b1c0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction2_scalar_deleting_destructor_18(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139b1c0

// @f4 0x14139b210
// BSScript::NativeFunction3<Actor,void,BGSHeadPart *,bool,bool>::`scalar deleting destructor'
namespace f4m_14139b220 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction3_scalar_deleting_destructor(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139b220

// @f4 0x14139b270
// BSScript::NativeFunction3<Actor,void,TESForm *,bool,bool>::`scalar deleting destructor'
namespace f4m_14139b280 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction3_scalar_deleting_destructor_2(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139b280

// @f4 0x14139b2d0
// BSScript::NativeFunction3<Actor,void,bool,bool,bool>::`scalar deleting destructor'
namespace f4m_14139b2e0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction3_scalar_deleting_destructor_3(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139b2e0

// @f4 0x14139b330
// BSScript::NativeFunction4<Actor,void,BSFixedString const &,bool,bool,bool>::`scalar deleting destructor'
namespace f4m_14139b340 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction4_scalar_deleting_destructor(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14139b340

// @f4 0x14139b390
// BSScript::NativeLatentFunction0<Actor,void>::`scalar deleting destructor'
namespace f4m_14139b3a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction0_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_14139b3a0

// @f4 0x14139b3f0
// BSScript::NativeLatentFunction2<Actor,bool,TESObjectREFR *,float>::`scalar deleting destructor'
namespace f4m_14139b400 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction2_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_14139b400

// @f4 0x14139b450
// GameScript::`anonymous namespace'::AttachAshPileFunctor::`scalar deleting destructor'
namespace f4m_14139b460 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* GameScript_DelayFunctor_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* GameScript_AttachAshPileFunctor_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        if (_InterlockedDecrement((long*)&apArg1->m20->m8) == 0)
        {
            value->vf0(1);
        }
    }
    GameScript_DelayFunctor_dtor(apArg1);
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
}   // namespace f4m_14139b460

// @f4 0x14139b4d0
// GameScript::`anonymous namespace'::MoveToPackLocFunctor::`scalar deleting destructor'
namespace f4m_14139b4e0 {
extern "C" {
void GameScript_DelayFunctor_dtor(void* target);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
}

// A reference-counted object whose first virtual slot is invoked when the
// count reaches zero.  src: RTTI
struct RefCountedLock {
    virtual void releaseRef(int reason) = 0;
    long refCount;
};

// GameScript's deferred "move to pack location" functor.  src: RTTI
struct MoveToPackLocFunctor {
    void* gap[3];
    RefCountedLock* lock;

    // Virtual slot 0 of the functor's vtable.  src: RTTI
    MoveToPackLocFunctor* operator()(uint32_t move);
};

MoveToPackLocFunctor* MoveToPackLocFunctor::operator()(uint32_t move)
{
    RefCountedLock* lock = this->lock;
    if (lock) {
        if (_InterlockedDecrement(&lock->refCount) == 0) {
            lock->releaseRef(1);
        }
    }
    GameScript_DelayFunctor_dtor(this);
    if (move & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_14139b4e0

// @f4 0x14139b550
// GameScript::`anonymous namespace'::ResurrectFunctor::`scalar deleting destructor'
namespace f4m_14139b560 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void GameScript_DelayFunctor_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* GameScript_ResurrectFunctor_scalar_deleting_destructor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    GameScript_DelayFunctor_dtor(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14139b560

// @f4 0x14139ee20
// GameScript::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::AttachAshPileFunctor,13>::Create   bgsgamescriptdelayfunctor.h:136
namespace f4m_14139ee30 {
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern const void* const DAT_142d93b88[];

extern void MemoryManager_UpdateInitState(char* buffer, uint32_t* initFence);
extern void* MemoryManager_Allocate(char* buffer, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <typename T, typename RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;

    BSTSmartPointer(T* apObj)
        : pPtr(apObj)
    {
        if (pPtr != 0)
        {
            pPtr->IncRef();
        }
    }

    ~BSTSmartPointer()
    {
        if (pPtr != 0)
        {
            pPtr->DecRef();
        }
    }

    void Swap(BSTSmartPointer& other)
    {
        if (pPtr != other.pPtr)
        {
            T* pTemp = pPtr;
            pPtr = other.pPtr;
            other.pPtr = pTemp;
        }
    }

    BSTSmartPointer& operator=(T* apObj)
    {
        BSTSmartPointer tmp(apObj);
        Swap(tmp);
        return *this;
    }
};

namespace GameScript
{

struct FunctorMemberPtr
{
    void* pObject;

    FunctorMemberPtr()
        : pObject(0)
    {
    }
};

class ActorHandle
{
public:
    uint32_t uiHandle;

    ActorHandle()
        : uiHandle(0)
    {
    }
};

class DelayFunctor
{
public:
    const void* const* vtable;
    long iRefCount;
    uint32_t uiPad0C;

    DelayFunctor()
        : iRefCount(0)
        , uiPad0C(0)
    {
        vtable = DAT_142d93b88;
    }

    void IncRef()
    {
        _InterlockedIncrement(&iRefCount);
    }

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
        {
            typedef void (*DtorFn)(DelayFunctor*, uint32_t);
            reinterpret_cast<DtorFn>(vtable[0])(this, 1);
        }
    }
};

namespace
{

class AttachAshPileFunctor : public DelayFunctor
{
public:
    ActorHandle hActor;
    FunctorMemberPtr pAshPileBase;
    FunctorMemberPtr pAshPileRef;

    AttachAshPileFunctor()
        : DelayFunctor()
    {
    }

    static void* operator new(size_t size)
    {
        return AllocateMemory(size);
    }
};

}

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const = 0;
};

template <typename TFunctor, int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const;
};

// src: PC_PDB_2019 0x14139ee30
template <>
void ConcreteDelayFunctorFactory<AttachAshPileFunctor, 13>::Create(
    BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const
{
    apNewObj = new AttachAshPileFunctor();
}

}
}   // namespace f4m_14139ee30

// @f4 0x14139eec0
// GameScript::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::MoveToPackLocFunctor,10>::Create   bgsgamescriptdelayfunctor.h:136
namespace f4m_14139eed0 {
struct MemoryManager;
struct ClearDestructionFunctor;

struct FunctorDispatch
{
    void (*destroy)(ClearDestructionFunctor* functor, uint32_t flags);
};

extern const FunctorDispatch DAT_142d944c8;

struct FunctorReferenceState
{
    long count;
    uint32_t queueFlags;

    FunctorReferenceState() : count(0), queueFlags(0) {}
};

struct ClearDestructionFunctor
{
    const FunctorDispatch* dispatch;
    FunctorReferenceState references;
    uint32_t targetHandle;
    void* scriptContext;

    ClearDestructionFunctor()
        : references()
    {
        dispatch = &DAT_142d944c8;
        uint32_t& handle = targetHandle;
        handle = 0;
        scriptContext = 0;
    }
};

struct FunctorPointer
{
    ClearDestructionFunctor* value;

    explicit FunctorPointer(ClearDestructionFunctor* initial) : value(initial)
    {
        if (value)
            _InterlockedIncrement(&value->references.count);
    }

    void TransferTo(FunctorPointer& output)
    {
        ClearDestructionFunctor* previous = output.value;
        if (previous != value)
        {
            output.value = value;
            value = previous;
        }
    }

    ~FunctorPointer()
    {
        ClearDestructionFunctor* old = value;
        if (old && !_InterlockedDecrement(&old->references.count))
            old->dispatch->destroy(old, 1);
    }
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

void GameScript_ConcreteDelayFunctorFactory_Create(const void* factory, FunctorPointer* output)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ClearDestructionFunctor), 0, false);
    FunctorPointer temporary(new (storage) ClearDestructionFunctor);
    temporary.TransferTo(*output);
}
}   // namespace f4m_14139eed0

// @f4 0x14139ef60
// GameScript::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::ResurrectFunctor,20>::Create   bgsgamescriptdelayfunctor.h:136
namespace f4m_14139ef70 {
struct MemoryManager;
struct ClearDestructionFunctor;

struct FunctorDispatch
{
    void (*destroy)(ClearDestructionFunctor* functor, uint32_t flags);
};

extern const FunctorDispatch DAT_142d93c48;

struct FunctorReferenceState
{
    long count;
    uint32_t queueFlags;

    FunctorReferenceState() : count(0), queueFlags(0) {}
};

struct ClearDestructionFunctor
{
    const FunctorDispatch* dispatch;
    FunctorReferenceState references;
    uint32_t targetHandle;
    void* scriptContext;

    ClearDestructionFunctor()
        : references()
    {
        dispatch = &DAT_142d93c48;
        uint32_t& handle = targetHandle;
        handle = 0;
        scriptContext = 0;
    }
};

struct FunctorPointer
{
    ClearDestructionFunctor* value;

    explicit FunctorPointer(ClearDestructionFunctor* initial) : value(initial)
    {
        if (value)
            _InterlockedIncrement(&value->references.count);
    }

    void TransferTo(FunctorPointer& output)
    {
        ClearDestructionFunctor* previous = output.value;
        if (previous != value)
        {
            output.value = value;
            value = previous;
        }
    }

    ~FunctorPointer()
    {
        ClearDestructionFunctor* old = value;
        if (old && !_InterlockedDecrement(&old->references.count))
            old->dispatch->destroy(old, 1);
    }
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

void GameScript_ConcreteDelayFunctorFactory_Create_2(const void* factory, FunctorPointer* output)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ClearDestructionFunctor), 0, false);
    FunctorPointer temporary(new (storage) ClearDestructionFunctor);
    temporary.TransferTo(*output);
}
}   // namespace f4m_14139ef70

// @f4 0x142ad5dd0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142ad5de0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ad5de0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142ad5de0

// @f4 0x142ad5e70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142ad5e80 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_6();

void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142ad5e80

// @f4 0x142ad5e80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ad5e90 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_7();

void init_MaxKeyValue_7()
{
    atexit_f(destroy_MaxKeyValue_7);
}
}   // namespace f4m_142ad5e90

// @f4 0x142ad5e90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ad5ea0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_8();

void init_MaxKeyValue_8()
{
    atexit_f(destroy_MaxKeyValue_8);
}
}   // namespace f4m_142ad5ea0

// @f4 0x142ad5f90
// GameScript::`anonymous namespace'::`dynamic initializer for 'sAttachAshPileFunctorFactory''   bgsactorbindings.cpp:206
namespace f4m_142ad5fa0 {
extern unsigned char sAttachAshPileFunctorFactory_f[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_f(void (*)());
void GameScript_destroy_sAttachAshPileFunctorFactory();

void GameScript_init_sAttachAshPileFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(0xd, sAttachAshPileFunctorFactory_f);
    atexit_f(GameScript_destroy_sAttachAshPileFunctorFactory);
}
}   // namespace f4m_142ad5fa0

// @f4 0x142ad6020
// GameScript::`anonymous namespace'::`dynamic initializer for 'sMoveToPackLocFunctorFactory''   bgsactorbindings.cpp:1775
namespace f4m_142ad6030 {
extern unsigned char sMoveToPackLocFunctorFactory_f[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_f(void (*)());
void GameScript_destroy_sMoveToPackLocFunctorFactory();

void GameScript_init_sMoveToPackLocFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(0xa, sMoveToPackLocFunctorFactory_f);
    atexit_f(GameScript_destroy_sMoveToPackLocFunctorFactory);
}
}   // namespace f4m_142ad6030

// @f4 0x142ad6050
// GameScript::`anonymous namespace'::`dynamic initializer for 'sResurrectFunctorFactory''   bgsactorbindings.cpp:401
namespace f4m_142ad6060 {
extern unsigned char sResurrectFunctorFactory_f[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_f(void (*)());
void GameScript_destroy_sResurrectFunctorFactory();

void GameScript_init_sResurrectFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(0x14, sResurrectFunctorFactory_f);
    atexit_f(GameScript_destroy_sResurrectFunctorFactory);
}
}   // namespace f4m_142ad6060

// @f4 0x142bf8440
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bf8450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bf8450

// @f4 0x142bf8450
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bf8460 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bf8460

// @f4 0x142bf8460
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bf8470 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bf8470

// @f4 0x142bf8490
// GameScript::`anonymous namespace'::`dynamic atexit destructor for 'sAttachAshPileFunctorFactory''
namespace f4m_142bf84a0 {
// Dynamic atexit destructor for sAttachAshPileFunctorFactory // src: PDB 1.10.155
void GameScript_destroy_sAttachAshPileFunctorFactory();

extern const unsigned char DAT_142d93bc8[];
extern unsigned __int64 sAttachAshPileFunctorFactory_f;

extern void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorID);
extern void GameScript_DelayFunctorFactory_dtor(void* thisPtr);

void GameScript_destroy_sAttachAshPileFunctorFactory()
{
    sAttachAshPileFunctorFactory_f = (unsigned __int64)&DAT_142d93bc8;
    GameScript_DelayFunctorFactory_UnregisterFactory(0xd);
    GameScript_DelayFunctorFactory_dtor(&sAttachAshPileFunctorFactory_f);
}
}   // namespace f4m_142bf84a0

// @f4 0x142bf84e0
// GameScript::`anonymous namespace'::`dynamic atexit destructor for 'sMoveToPackLocFunctorFactory''
namespace f4m_142bf84f0 {
// GameScript::ConcreteDelayFunctorFactory<MoveToPackLocFunctor, 10>
struct MoveToPackLocFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142d94508[];  // ConcreteDelayFunctorFactory<MoveToPackLocFunctor, 10> vftable
extern MoveToPackLocFunctorFactory sMoveToPackLocFunctorFactory_f;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(MoveToPackLocFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<MoveToPackLocFunctor,10> (exit-time destructor of the global factory instance)
void MoveToPackLocFunctorFactory_DestroyGlobal()
{
    sMoveToPackLocFunctorFactory_f.vtable = DAT_142d94508;
    GameScript_DelayFunctorFactory_UnregisterFactory(0xa);
    GameScript_DelayFunctorFactory_dtor(&sMoveToPackLocFunctorFactory_f);
}
}   // namespace f4m_142bf84f0

// @f4 0x142bf8510
// GameScript::`anonymous namespace'::`dynamic atexit destructor for 'sResurrectFunctorFactory''
namespace f4m_142bf8520 {
// GameScript::ConcreteDelayFunctorFactory<ResurrectFunctor, 20>
struct ResurrectFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142d93c88[];  // ConcreteDelayFunctorFactory<ResurrectFunctor, 20> vftable
extern ResurrectFunctorFactory sResurrectFunctorFactory_f;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(ResurrectFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ResurrectFunctor,20> (exit-time destructor of the global factory instance)
void ResurrectFunctorFactory_DestroyGlobal()
{
    sResurrectFunctorFactory_f.vtable = DAT_142d93c88;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x14);
    GameScript_DelayFunctorFactory_dtor(&sResurrectFunctorFactory_f);
}
}   // namespace f4m_142bf8520
