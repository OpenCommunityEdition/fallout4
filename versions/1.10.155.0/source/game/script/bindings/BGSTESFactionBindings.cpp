#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <utility>
#include "MemoryManager.h"

// @f4 0x1413e9de0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413e9df0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413e9df0

// @f4 0x1413e9e30
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413e9e40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413e9e40

// @f4 0x1413e9e90
// <lambda_51b7987e6230d8c91310b65c50ee3bfb>::operator()   aiprocess.h:1380
namespace f4m_1413e9ea0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_51b7987e_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1413e9ea0

// @f4 0x1413e9ec0
// <lambda_a9e6a75aaf0a5a05bf1f6ea8489c0318>::operator()   aiprocess.h:1395
namespace f4m_1413e9ed0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_a9e6a75a_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1413e9ed0

// @f4 0x1413e9ee0
// GameScript::`anonymous namespace'::SendPlayerToJailFunctor::operator()   bgstesfactionbindings.cpp:79
namespace f4m_1413e9ef0 {
struct Form_1413e9ef0 {
    uint8_t unk00[0x1a];
    uint8_t type;
};

struct Dispatcher_1413e9ef0;

struct DispatcherVtable_1413e9ef0 {
    uint8_t unk00[0x6d0];
    void (*unk6d0)(Dispatcher_1413e9ef0* self, Form_1413e9ef0* form, bool flag0, bool flag1);
};

struct Dispatcher_1413e9ef0 {
    DispatcherVtable_1413e9ef0* vtbl;
};

struct Logger_1413e9ef0;

struct LoggerVtable_1413e9ef0 {
    uint8_t unk00[0x1e0];
    void (*unk1e0)(Logger_1413e9ef0* self, void* message, uint32_t id, uint32_t severity);
};

struct Logger_1413e9ef0 {
    LoggerVtable_1413e9ef0* vtbl;
};

struct ErrorMessage_1413e9ef0 {
    void* vtbl;
    const char* text;
};

struct LocalString_1413e9ef0 {
    void* unk00;
    uint64_t unk08;
};

struct Request_1413e9ef0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t count;
    uint32_t formId;
    uint8_t flags;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    void* data;
};

struct InitState_1413e9ef0 {
    union {
        uint64_t unk00;
        uint32_t unk00_32;
    };
    uint64_t unk08;
};

struct Out_1413e9ef0 {
    uint64_t unk00;
    uint64_t unk08;
};

struct OutNarrow_1413e9ef0 {
    uint32_t unk00;
};

extern "C" {
Form_1413e9ef0* TESForm_GetFormByNumericID(uint32_t formId);
void GameScript_LogFormError(Form_1413e9ef0* form, const char* name, void* data, uint32_t count, int mode);
void BSScript_ICachedErrorMessage_ctor(void* message);
void BSFixedString_ctor(void* str);
void BSFixedString_dtor(void* str);
void BSScript_ICachedErrorMessage_dtor(void* message);
void atexit_f(void* arg);
void BSScript_Variable_Assign(Out_1413e9ef0* out, InitState_1413e9ef0* state);

extern const char DAT_142da3df0[];
extern uint8_t DAT_142d8dce0;
extern const char DAT_142da3e30[];
extern uint8_t QNoneValue_2_destroy_noneVar;
extern Dispatcher_1413e9ef0* pPlayer;
extern InitState_1413e9ef0 DAT_145a69250;
extern uint32_t DAT_145a69260;
}

Out_1413e9ef0* GameScript_SendPlayerToJailFunctor_op_call(Request_1413e9ef0* request, Out_1413e9ef0* out)
{
    Form_1413e9ef0* form = TESForm_GetFormByNumericID(request->formId);
    if (form != 0) {
        if (form->type == 0xe) {
            uint8_t flags = request->flags;
            Dispatcher_1413e9ef0* dispatcher = pPlayer;
            DispatcherVtable_1413e9ef0* vtbl = dispatcher->vtbl;
            vtbl->unk6d0(dispatcher, form, (flags & 1) != 0, ((flags >> 1) & 1) != 0);
        } else {
            GameScript_LogFormError(form, DAT_142da3df0, request->data, request->count, 2);
        }
    } else {
        uint32_t id = request->count;
        Logger_1413e9ef0* logger = (Logger_1413e9ef0*)request->data;
        ErrorMessage_1413e9ef0 message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtbl = &DAT_142d8dce0;
        message.text = DAT_142da3e30;
        LocalString_1413e9ef0 str;
        BSFixedString_ctor(&str);
        logger->vtbl->unk1e0(logger, &message, id, 2);
        BSFixedString_dtor(&str);
        BSScript_ICachedErrorMessage_dtor(&message);
    }

    uint32_t globalFlags = DAT_145a69260;
    uint64_t zero = 0;
    if ((globalFlags & 1) == 0) {
        globalFlags |= 1;
        DAT_145a69250.unk00 = zero;
        void* initArg = &QNoneValue_2_destroy_noneVar;
        DAT_145a69250.unk00_32 = (uint32_t)zero;
        DAT_145a69250.unk08 = zero;
        DAT_145a69260 = globalFlags;
        atexit_f(initArg);
    }

    Out_1413e9ef0* wide = out;
    OutNarrow_1413e9ef0* narrow = (OutNarrow_1413e9ef0*)out;
    wide->unk00 = zero;
    (&narrow->unk00)[0] = (uint32_t)zero;
    InitState_1413e9ef0* state = &DAT_145a69250;
    wide->unk08 = zero;
    BSScript_Variable_Assign(out, state);
    return out;
}
}   // namespace f4m_1413e9ef0

// @f4 0x1413ea020
// GameScript::`anonymous namespace'::SendPlayerToJailFunctor::SaveImpl   bgstesfactionbindings.cpp:98
namespace f4m_1413ea030 {
struct Object_1413ea030
{
    uint64_t unk00;         
    uint64_t unk08;         
    uint8_t* writePtr;      
};

struct Target_1413ea030
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual int unk28(int arg, uint8_t* out) = 0;

    uint64_t unk08Data;                  
    Object_1413ea030* buffer;            
    uint8_t flag;                        
};

struct Source_1413ea030
{
    uint64_t unk00;         
    uint64_t unk08;         
    uint32_t id;            
    uint8_t byteValue;      
};

bool GameScript_WriteFormIDToSave(Target_1413ea030* target, uint32_t id);
int BSStorage_PrepareStreamBuffer(Target_1413ea030* target, int arg);

bool GameScript_SendPlayerToJailFunctor_SaveImpl(Source_1413ea030* source, Target_1413ea030* target)
{
    if (GameScript_WriteFormIDToSave(target, source->id))
    {
        uint8_t value = source->byteValue;
        if (target->flag && target->buffer)
        {
            if (BSStorage_PrepareStreamBuffer(target, 1) != 0)
                return false;
            Object_1413ea030* buffer = target->buffer;
            *buffer->writePtr = value;
            ++buffer->writePtr;
        }
        else
        {
            if (target->unk28(1, &value) != 0)
                return false;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1413ea030

// @f4 0x1413ea0c0
// GameScript::`anonymous namespace'::SendPlayerToJailFunctor::LoadImpl   bgstesfactionbindings.cpp:112
namespace f4m_1413ea0d0 {
uint64_t GameScript_ReadFormIDFromSave(uint64_t, uint64_t, uint64_t, uint64_t);
class DispatchInterface1413ea0d0_30 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint32_t, uint64_t) = 0;
};

uint8_t GameScript_SendPlayerToJailFunctor_LoadImpl(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint8_t outputValue1;
    const uint64_t callResult1 = GameScript_ReadFormIDFromSave(arg2, arg1 + 0x10, arg3, arg4);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t callResult2 = reinterpret_cast<DispatchInterface1413ea0d0_30*>(arg2)->Invoke(1, reinterpret_cast<uintptr_t>(&outputValue1));
        if (!(static_cast<uint32_t>(callResult2) != 0)) {
            const uint8_t value4 = outputValue1;
            *reinterpret_cast<uint8_t*>(arg1 + 0x14) = static_cast<uint8_t>(static_cast<uint32_t>(value4));
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_1413ea0d0

// @f4 0x1413ea120
// GameScript::`anonymous namespace'::mem_Faction_CanPayCrimeGold   bgstesfactionbindings.cpp:126
namespace f4m_1413ea130 {
uint32_t TESObjectREFR_GetGoldAmount(char*);
extern char* pPlayer;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool GameScript_mem_Faction_CanPayCrimeGold(char* arg0, char* arg1, char* arg2)
{
    char* value1 = pPlayer;
    char* value2 = *reinterpret_cast<char**>(value1);
    uint32_t result3 = (*reinterpret_cast<uint32_t (***)(char*, char*)>(value1))[217](value1, arg2);
    uint32_t result4 = TESObjectREFR_GetGoldAmount(value1);
    bool value5 = result4 >= result3;
    return value5;
}
}   // namespace f4m_1413ea130

// @f4 0x1413ea160
// GameScript::`anonymous namespace'::mem_Faction_GetCrimeGold   bgstesfactionbindings.cpp:138
namespace f4m_1413ea170 {
struct Service_1413ea170;
struct Operations_1413ea170
{
    void* preceding[217];
    void (*invoke)(Service_1413ea170*, void*);
};
struct Service_1413ea170 { Operations_1413ea170* operations; };
extern void* pPlayer;

void GameScript_mem_Faction_GetCrimeGold(void*, void*, void* value)
{
    Service_1413ea170* service = static_cast<Service_1413ea170*>(pPlayer);
    service->operations->invoke(service, value);
}
}   // namespace f4m_1413ea170

// @f4 0x1413ea180
// GameScript::`anonymous namespace'::mem_Faction_GetCrimeGoldNonViolent   bgstesfactionbindings.cpp:150
namespace f4m_1413ea190 {
struct Service_1413ea190;
struct Operations_1413ea190
{
    void* preceding[309];
    void (*invoke)(Service_1413ea190*, void*);
};
struct Service_1413ea190 { Operations_1413ea190* operations; };
extern void* pPlayer;

void GameScript_mem_Faction_GetCrimeGoldNonViolent(void*, void*, void* value)
{
    Service_1413ea190* service = static_cast<Service_1413ea190*>(pPlayer);
    service->operations->invoke(service, value);
}
}   // namespace f4m_1413ea190

// @f4 0x1413ea1a0
// GameScript::`anonymous namespace'::mem_Faction_GetCrimeGoldViolent   bgstesfactionbindings.cpp:162
namespace f4m_1413ea1b0 {
struct Service_1413ea1b0;
struct Operations_1413ea1b0
{
    void* preceding[308];
    void (*invoke)(Service_1413ea1b0*, void*);
};
struct Service_1413ea1b0 { Operations_1413ea1b0* operations; };
extern void* pPlayer;

void GameScript_mem_Faction_GetCrimeGoldViolent(void*, void*, void* value)
{
    Service_1413ea1b0* service = static_cast<Service_1413ea1b0*>(pPlayer);
    service->operations->invoke(service, value);
}
}   // namespace f4m_1413ea1b0

// @f4 0x1413ea1c0
// GameScript::`anonymous namespace'::mem_Faction_GetInfamy   bgstesfactionbindings.cpp:174
namespace f4m_1413ea1d0 {
// Same code as 0x1413b11e0 (matched). Original name unknown.

extern void* pPlayer;
void PlayerCharacter_GetTotalAccumulatedCrimeGold(void*, void*, void*);

void GameScript_mem_Faction_GetInfamy(void* apArg1, void* apArg2, void* apArg3)
{
    PlayerCharacter_GetTotalAccumulatedCrimeGold(pPlayer, apArg3, apArg3);
}
}   // namespace f4m_1413ea1d0

// @f4 0x1413ea1e0
// GameScript::`anonymous namespace'::mem_Faction_GetInfamyNonViolent   bgstesfactionbindings.cpp:186
namespace f4m_1413ea1f0 {
// Same code as 0x1413b11e0 (matched). Original name unknown.

extern void* pPlayer;
void PlayerCharacter_GetNonViolentAccumulatedCrimeGoldValue(void*, void*, void*);

void GameScript_mem_Faction_GetInfamyNonViolent(void* apArg1, void* apArg2, void* apArg3)
{
    PlayerCharacter_GetNonViolentAccumulatedCrimeGoldValue(pPlayer, apArg3, apArg3);
}
}   // namespace f4m_1413ea1f0

// @f4 0x1413ea200
// GameScript::`anonymous namespace'::mem_Faction_GetInfamyViolent   bgstesfactionbindings.cpp:198
namespace f4m_1413ea210 {
// Same code as 0x1413b11e0 (matched). Original name unknown.

extern void* pPlayer;
void PlayerCharacter_GetViolentAccumulatedCrimeGoldValue(void*, void*, void*);

void GameScript_mem_Faction_GetInfamyViolent(void* apArg1, void* apArg2, void* apArg3)
{
    PlayerCharacter_GetViolentAccumulatedCrimeGoldValue(pPlayer, apArg3, apArg3);
}
}   // namespace f4m_1413ea210

// @f4 0x1413ea220
// GameScript::`anonymous namespace'::mem_Faction_GetFactionReaction   bgstesfactionbindings.cpp:212
namespace f4m_1413ea230 {
class Actor;
class TESFaction;

extern const void* DAT_142d8dce0[];  // CachedErrorMessageImpl<const char*> vtable
extern const char DAT_142d942b8[];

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
uint32_t Actor_GetFactionFightReaction(Actor* actor, TESFaction* faction);

uint32_t GameScript_mem_Faction_GetFactionReaction(VirtualMachine* vm, uint32_t stackID, TESFaction* faction, Actor* actor)
{
    uint32_t result = 0;
    if (actor) {
        result = Actor_GetFactionFightReaction(actor, faction);
    } else {
        CachedStringMessage error;
        BSScript_ICachedErrorMessage_ctor(&error);
        error.vtable = DAT_142d8dce0;
        error.text = DAT_142d942b8;
        BSFixedString_ctor(&error.message);
        vm->PostError(&error, stackID, 2);
        BSFixedString_dtor(&error.message);
        BSScript_ICachedErrorMessage_dtor(&error);
    }
    return result;
}
}   // namespace f4m_1413ea230

// @f4 0x1413ea2c0
// GameScript::`anonymous namespace'::mem_Faction_GetStolenItemValueCrime   bgstesfactionbindings.cpp:226
namespace f4m_1413ea2d0 {
// Same code as 0x1413b11e0 (matched). Original name unknown.

extern void* pPlayer;
void PlayerCharacter_GetStolenItemValueCrime(void*, void*, void*);

void GameScript_mem_Faction_GetStolenItemValueCrime(void* apArg1, void* apArg2, void* apArg3)
{
    PlayerCharacter_GetStolenItemValueCrime(pPlayer, apArg3, apArg3);
}
}   // namespace f4m_1413ea2d0

// @f4 0x1413ea2e0
// GameScript::`anonymous namespace'::mem_Faction_GetStolenItemValueNoCrime   bgstesfactionbindings.cpp:238
namespace f4m_1413ea2f0 {
// Same code as 0x1413b11e0 (matched). Original name unknown.

extern void* pPlayer;
void PlayerCharacter_GetStolenItemValueNoCrime(void*, void*, void*);

void GameScript_mem_Faction_GetStolenItemValueNoCrime(void* apArg1, void* apArg2, void* apArg3)
{
    PlayerCharacter_GetStolenItemValueNoCrime(pPlayer, apArg3, apArg3);
}
}   // namespace f4m_1413ea2f0

// @f4 0x1413ea300
// GameScript::`anonymous namespace'::mem_Faction_ModCrimeGold   bgstesfactionbindings.cpp:251
namespace f4m_1413ea310 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1413ea310;

struct Object_1413ea310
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
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    virtual void vf197();
    virtual void vf198();
    virtual void vf199();
    virtual void vf200();
    virtual void vf201();
    virtual void vf202();
    virtual void vf203();
    virtual void vf204();
    virtual void vf205();
    virtual void vf206();
    virtual void vf207();
    virtual void vf208();
    virtual void vf209();
    virtual void vf210();
    virtual void vf211();
    virtual void vf212();
    virtual void vf213();
    virtual void vf214();
    virtual void vf215(void*, int, void*);
};

extern Object_1413ea310* pPlayer;

void GameScript_mem_Faction_ModCrimeGold(void* apArg1, void* apArg2, void* apArg3, void* apArg4, unsigned char apArg5)
{
    pPlayer->vf215(apArg3, apArg5, apArg4);
}
}   // namespace f4m_1413ea310

// @f4 0x1413ea320
// GameScript::`anonymous namespace'::mem_Faction_PlayerPayCrimeGold   bgstesfactionbindings.cpp:264
namespace f4m_1413ea330 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1413ea330;

struct Object_1413ea330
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
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    virtual void vf197();
    virtual void vf198();
    virtual void vf199();
    virtual void vf200();
    virtual void vf201();
    virtual void vf202();
    virtual void vf203();
    virtual void vf204();
    virtual void vf205();
    virtual void vf206();
    virtual void vf207();
    virtual void vf208();
    virtual void vf209();
    virtual void vf210();
    virtual void vf211();
    virtual void vf212();
    virtual void vf213();
    virtual void vf214();
    virtual void vf215();
    virtual void vf216();
    virtual void vf217();
    virtual void vf218();
    virtual void vf219();
    virtual void vf220(void*, int, void*);
};

extern Object_1413ea330* pPlayer;

void GameScript_mem_Faction_PlayerPayCrimeGold(void* apArg1, void* apArg2, void* apArg3, void* apArg4, unsigned char apArg5)
{
    pPlayer->vf220(apArg3, apArg5, apArg4);
}
}   // namespace f4m_1413ea330

// @f4 0x1413ea650
// GameScript::`anonymous namespace'::mem_Faction_SetCrimeGold   bgstesfactionbindings.cpp:333
namespace f4m_1413ea660 {
struct Service_1413ea660;
struct Operations_1413ea660 { void* preceding[214]; void (*set)(Service_1413ea660*, void*, bool); };
struct Service_1413ea660 { Operations_1413ea660* operations; };
extern void* pPlayer;

void GameScript_mem_Faction_SetCrimeGold(void*, void*, void* value)
{
    Service_1413ea660* service = static_cast<Service_1413ea660*>(pPlayer);
    service->operations->set(service, value, false);
}
}   // namespace f4m_1413ea660

// @f4 0x1413ea670
// GameScript::`anonymous namespace'::mem_Faction_SetCrimeGoldViolent   bgstesfactionbindings.cpp:345
namespace f4m_1413ea680 {
struct Service_1413ea680;
struct Operations_1413ea680 { void* preceding[214]; void (*set)(Service_1413ea680*, void*, bool); };
struct Service_1413ea680 { Operations_1413ea680* operations; };
extern void* pPlayer;

void GameScript_mem_Faction_SetCrimeGoldViolent(void*, void*, void* value)
{
    Service_1413ea680* service = static_cast<Service_1413ea680*>(pPlayer);
    service->operations->set(service, value, true);
}
}   // namespace f4m_1413ea680

// @f4 0x1413ea690
// GameScript::`anonymous namespace'::mem_Faction_SetEnemy   bgstesfactionbindings.cpp:360
namespace f4m_1413ea6a0 {
// Papyrus Faction.SetEnemy: records the relation from this faction to the other one, and from the
// other one back, then tells the process lists. A None other faction posts a Papyrus error.

struct FUN_1413ea6a0_Faction;
struct FUN_1413ea6a0_VM;
struct FUN_1413ea6a0_ProcessLists;

struct FUN_1413ea6a0_ErrorMessage {
    const void* vtable;
    const char* message;
};

struct FUN_1413ea6a0_String {
    const char* text;
};

struct FUN_1413ea6a0_ErrorState {
    FUN_1413ea6a0_ErrorMessage message;
    FUN_1413ea6a0_String text;
};

void TESFaction_SetFactionFightReaction(FUN_1413ea6a0_Faction* faction, FUN_1413ea6a0_Faction* other, uint32_t neutral);
void ProcessLists_ClearCachedFactionFightReactions(FUN_1413ea6a0_ProcessLists* lists);
void BSScript_ICachedErrorMessage_ctor(FUN_1413ea6a0_ErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(FUN_1413ea6a0_ErrorMessage* message);
void BSFixedString_ctor(FUN_1413ea6a0_String* text);
void BSFixedString_dtor(FUN_1413ea6a0_String* text);

extern const char DAT_142d8dce0[];
extern FUN_1413ea6a0_ProcessLists* DAT_1458cee98;

typedef void (*FUN_1413ea6a0_PostError)(FUN_1413ea6a0_VM* vm, FUN_1413ea6a0_ErrorMessage* message, uint32_t stackId, int severity);

void GameScript_mem_Faction_SetEnemy(FUN_1413ea6a0_VM* vm, uint32_t stackId, FUN_1413ea6a0_Faction* self, FUN_1413ea6a0_Faction* akOther, bool abSelfIsNeutralToOther, bool abOtherIsNeutralToSelf)
{
    if (akOther != 0) {
        if (!abSelfIsNeutralToOther) {
            TESFaction_SetFactionFightReaction(self, akOther, true);
        } else {
            TESFaction_SetFactionFightReaction(self, akOther, false);
        }
        if (!abOtherIsNeutralToSelf) {
            TESFaction_SetFactionFightReaction(akOther, self, true);
        } else {
            TESFaction_SetFactionFightReaction(akOther, self, false);
        }
        ProcessLists_ClearCachedFactionFightReactions(DAT_1458cee98);
    } else {
        FUN_1413ea6a0_ErrorState error;
        BSScript_ICachedErrorMessage_ctor(&error.message);
        error.message.vtable = DAT_142d8dce0;
        error.message.message = "Cannot be an ally of a None faction";
        BSFixedString_ctor(&error.text);
        FUN_1413ea6a0_PostError post = *reinterpret_cast<FUN_1413ea6a0_PostError*>(
            reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(vm)) + 0x1e0);
        post(vm, &error.message, stackId, 2);
        BSFixedString_dtor(&error.text);
        BSScript_ICachedErrorMessage_dtor(&error.message);
    }
}
}   // namespace f4m_1413ea6a0

// @f4 0x1413ea780
// GameScript::BindTESFactionTypeToScript   bgstesfactionbindings.cpp:382
namespace f4m_1413ea790 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 14 as "Faction".  src: STRING "Faction"
void GameScript_BindTESFactionTypeToScript(Holder* holder)
{
    holder->sink->Report(14, "Faction");
}
}   // namespace f4m_1413ea790

// @f4 0x1413ea7a0
// GameScript::BindTESFactionToScript   bgstesfactionbindings.cpp:389
namespace f4m_1413ea7b0 {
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
        kBoolean = 5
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
extern const void* const DAT_142da3ec8[];
void GameScript_mem_Faction_CanPayCrimeGold();
extern const void* const DAT_142da3f88[];
void GameScript_mem_Faction_GetCrimeGold_2();
void GameScript_mem_Faction_GetCrimeGoldNonViolent_2();
void GameScript_mem_Faction_GetCrimeGoldViolent_2();
void GameScript_mem_Faction_GetInfamy_2();
void GameScript_mem_Faction_GetInfamyNonViolent_2();
void GameScript_mem_Faction_GetInfamyViolent_2();
NativeFunction* BSScript_NativeFunction1_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void GameScript_mem_Faction_GetFactionReaction();
void GameScript_mem_Faction_GetStolenItemValueCrime_2();
void GameScript_mem_Faction_GetStolenItemValueNoCrime_2();
NativeFunction* BSScript_NativeFunction1_ctor_2(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void f_2_mem_Faction_IsFactionInCrimeGroup_Faction_IsFactionInCrimeGroup();
void f_3_mem_Faction_IsPlayerEnemy_Faction_IsPlayerEnemy();
void f_4_mem_Faction_IsPlayerExpelled_Faction_IsPlayerExpelled();
extern const void* const DAT_142da4248[];
void GameScript_mem_Faction_ModCrimeGold_2();
extern const void* const DAT_142da4308[];
void GameScript_mem_Faction_PlayerPayCrimeGold_2();
extern const void* const DAT_142da43e8[];
void GameScript_mem_Faction_SendAssaultAlarm();
extern const void* const DAT_142da44a8[];
extern const void* const DAT_142da4568[];
void GameScript_latentMem_Faction_SendPlayerToJail();
NativeFunction* BSScript_NativeFunction3_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void GameScript_mem_Faction_SetAlly();
extern const void* const DAT_142da4708[];
void GameScript_mem_Faction_SetCrimeGold_2();
void GameScript_mem_Faction_SetCrimeGoldViolent_2();
void GameScript_mem_Faction_SetEnemy();
extern const void* const DAT_142da47e8[];
void f_5_mem_Faction_SetPlayerEnemy_Faction_SetPlayerEnemy();
void f_6_mem_Faction_SetPlayerExpelled_Faction_SetPlayerExpelled();

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          bool isStatic, NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    NF_util_NativeFunctionBase_ctor(function, name, scriptClass, isStatic, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction0(const char* name, const char* scriptClass, bool isStatic, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction0(function, name, scriptClass, isStatic, callback, dispatch, result) : 0;
}

typedef NativeFunction* (*ObjectFunctionConstructor)(NativeFunction* function, const char* name,
                                                     const char* scriptClass, NativeCallback callback,
                                                     VirtualMachine*& machine);

inline NativeFunction* NewObjectFunction(ObjectFunctionConstructor construct, const char* name,
                                         const char* scriptClass, NativeCallback callback, VirtualMachine*& machine)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? construct(function, name, scriptClass, callback, machine) : 0;
}

inline NativeFunction* ConstructFunction2(NativeFunction* function, const char* name, const char* scriptClass,
                                          bool isStatic, NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second)
{
    NF_util_NativeFunctionBase_ctor(function, name, scriptClass, isStatic, 2);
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

inline NativeFunction* NewFunction2(const char* name, const char* scriptClass, bool isStatic, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction2(function, name, scriptClass, isStatic, callback, dispatch, result, first, second) : 0;
}

inline NativeFunction* ConstructLatentFunction2(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                                           NativeCallback callback, const void* base, const void* dispatch,
                                           ScriptType::Kind result, ScriptType::Kind first, ScriptType::Kind second)
{
    ConstructFunction2(function, name, scriptClass, isStatic, callback, base, ScriptType::kBoolean, first, second);
    function->dispatch = dispatch;
    function->returnType = ScriptType(result);
    function->isLatent = true;
    return function;
}

inline NativeFunction* NewLatentFunction2(const char* name, const char* scriptClass, bool isStatic,
                                           NativeCallback callback, const void* base, const void* dispatch,
                                           ScriptType::Kind result, ScriptType::Kind first, ScriptType::Kind second)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructLatentFunction2(function, name, scriptClass, isStatic, callback, base, dispatch, result, first, second) : 0;
}

inline NativeFunction* ConstructFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                          bool isStatic, NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    NF_util_NativeFunctionBase_ctor(function, name, scriptClass, isStatic, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction1(const char* name, const char* scriptClass, bool isStatic, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction1(function, name, scriptClass, isStatic, callback, dispatch, result, first) : 0;
}

void GameScript_BindTESFactionToScript(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x17);

    machine->BindNativeMethod(NewFunction0("CanPayCrimeGold", "Faction", false, GameScript_mem_Faction_CanPayCrimeGold, DAT_142da3ec8, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("GetCrimeGold", "Faction", false, GameScript_mem_Faction_GetCrimeGold_2, DAT_142da3f88, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("GetCrimeGoldNonViolent", "Faction", false, GameScript_mem_Faction_GetCrimeGoldNonViolent_2, DAT_142da3f88, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("GetCrimeGoldViolent", "Faction", false, GameScript_mem_Faction_GetCrimeGoldViolent_2, DAT_142da3f88, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("GetInfamy", "Faction", false, GameScript_mem_Faction_GetInfamy_2, DAT_142da3f88, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("GetInfamyNonViolent", "Faction", false, GameScript_mem_Faction_GetInfamyNonViolent_2, DAT_142da3f88, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("GetInfamyViolent", "Faction", false, GameScript_mem_Faction_GetInfamyViolent_2, DAT_142da3f88, ScriptType::kInteger));
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_ctor, "GetFactionReaction", "Faction", GameScript_mem_Faction_GetFactionReaction, machine));
    machine->BindNativeMethod(NewFunction0("GetStolenItemValueCrime", "Faction", false, GameScript_mem_Faction_GetStolenItemValueCrime_2, DAT_142da3f88, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("GetStolenItemValueNoCrime", "Faction", false, GameScript_mem_Faction_GetStolenItemValueNoCrime_2, DAT_142da3f88, ScriptType::kInteger));
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_ctor_2, "IsFactionInCrimeGroup", "Faction", f_2_mem_Faction_IsFactionInCrimeGroup_Faction_IsFactionInCrimeGroup, machine));
    machine->BindNativeMethod(NewFunction0("IsPlayerEnemy", "Faction", false, f_3_mem_Faction_IsPlayerEnemy_Faction_IsPlayerEnemy, DAT_142da3ec8, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsPlayerExpelled", "Faction", false, f_4_mem_Faction_IsPlayerExpelled_Faction_IsPlayerExpelled, DAT_142da3ec8, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction2("ModCrimeGold", "Faction", false, GameScript_mem_Faction_ModCrimeGold_2, DAT_142da4248, ScriptType::kNone, ScriptType::kInteger, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction2("PlayerPayCrimeGold", "Faction", false, GameScript_mem_Faction_PlayerPayCrimeGold_2, DAT_142da4308, ScriptType::kNone, ScriptType::kBoolean, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("SendAssaultAlarm", "Faction", false, GameScript_mem_Faction_SendAssaultAlarm, DAT_142da43e8, ScriptType::kNone));
    machine->BindNativeMethod(NewLatentFunction2("SendPlayerToJail", "Faction", false, GameScript_latentMem_Faction_SendPlayerToJail, DAT_142da44a8, DAT_142da4568, ScriptType::kNone, ScriptType::kBoolean, ScriptType::kBoolean));
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction3_ctor, "SetAlly", "Faction", GameScript_mem_Faction_SetAlly, machine));
    machine->BindNativeMethod(NewFunction1("SetCrimeGold", "Faction", false, GameScript_mem_Faction_SetCrimeGold_2, DAT_142da4708, ScriptType::kNone, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction1("SetCrimeGoldViolent", "Faction", false, GameScript_mem_Faction_SetCrimeGoldViolent_2, DAT_142da4708, ScriptType::kNone, ScriptType::kInteger));
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction3_ctor, "SetEnemy", "Faction", GameScript_mem_Faction_SetEnemy, machine));
    machine->BindNativeMethod(NewFunction1("SetPlayerEnemy", "Faction", false, f_5_mem_Faction_SetPlayerEnemy_Faction_SetPlayerEnemy, DAT_142da47e8, ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("SetPlayerExpelled", "Faction", false, f_6_mem_Faction_SetPlayerExpelled_Faction_SetPlayerExpelled, DAT_142da47e8, ScriptType::kNone, ScriptType::kBoolean));

    context.Leave();
}
}   // namespace f4m_1413ea7b0

// @f4 0x1413eb5e0
// `GameScript::BindTESFactionToScript'::`2'::mem_Faction_IsFactionInCrimeGroup::Faction_IsFactionInCrimeGroup   bgstesfactionbindings.cpp:401
namespace f4m_1413eb5f0 {
class TESFaction { public: bool IsFactionInCrimeGroup(TESFaction*) const; };

bool f_2_mem_Faction_IsFactionInCrimeGroup_Faction_IsFactionInCrimeGroup_2(void*, void*, const TESFaction* self, TESFaction* other)
{
    return self->IsFactionInCrimeGroup(other);
}
}   // namespace f4m_1413eb5f0

// @f4 0x1413eb600
// `GameScript::BindTESFactionToScript'::`3'::mem_Faction_IsPlayerEnemy::Faction_IsPlayerEnemy   bgstesfactionbindings.cpp:402
namespace f4m_1413eb610 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void TESFaction_GetPCAnEnemy(void*, void*, void*);

void f_3_mem_Faction_IsPlayerEnemy_Faction_IsPlayerEnemy_2(void* apArg1, void* apArg2, void* apArg3)
{
    TESFaction_GetPCAnEnemy(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1413eb610

// @f4 0x1413eb610
// `GameScript::BindTESFactionToScript'::`4'::mem_Faction_IsPlayerExpelled::Faction_IsPlayerExpelled   bgstesfactionbindings.cpp:403
namespace f4m_1413eb620 {
struct Record_1413eb620
{
    unsigned char unknown[0x58];
    unsigned value;
};

unsigned char f_4_mem_Faction_IsPlayerExpelled_Faction_IsPlayerExpelled_2(void*, void*, const Record_1413eb620* self)
{
    return (self->value & 0x4u) != 0;
}
}   // namespace f4m_1413eb620

// @f4 0x1413eb620
// `GameScript::BindTESFactionToScript'::`5'::mem_Faction_SetPlayerEnemy::Faction_SetPlayerEnemy   bgstesfactionbindings.cpp:412
namespace f4m_1413eb630 {
class TESFaction { public: void SetPCAnEnemy(bool, bool); };

void f_5_mem_Faction_SetPlayerEnemy_Faction_SetPlayerEnemy_2(void*, void*, TESFaction* faction, bool enabled)
{
    faction->SetPCAnEnemy(enabled, true);
}
}   // namespace f4m_1413eb630

// @f4 0x1413eb640
// `GameScript::BindTESFactionToScript'::`6'::mem_Faction_SetPlayerExpelled::Faction_SetPlayerExpelled   bgstesfactionbindings.cpp:413
namespace f4m_1413eb650 {
void TESFaction_SetFlag(void*, unsigned, bool);

void f_6_mem_Faction_SetPlayerExpelled_Faction_SetPlayerExpelled_2(void*, void*, void* faction, bool enabled)
{
    TESFaction_SetFlag(faction, 4, enabled);
}
}   // namespace f4m_1413eb650

// @f4 0x1413eb670
// <lambda_9ab90ed0b7bc99b7fe48bcb1807068f4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413eb680 {
struct Entry;

struct EntryDB {
    char pad[0x200];
    char EStreamer[1];
};

extern EntryDB* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* streamer, Entry* entry, unsigned int id);

// <lambda_9ab90ed0b7bc99b7fe48bcb1807068f4>::operator() // src: PDB 1.10.155
bool lambda_9ab90ed0_op_call(const unsigned int* aHandle, Entry** a2) {
    Entry* entry = *a2;
    if (entry != nullptr) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->EStreamer, entry, *aHandle);
    }
    return false;
}
}   // namespace f4m_1413eb680

// @f4 0x1413eb6f0
// <lambda_24ae73b91397def586aa6ac6610abc35>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413eb700 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_24ae73b9_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413eb700

// @f4 0x1413eb7a0
// <lambda_7335dc2d05bf7e1e4896eb2ea6bae737>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413eb7b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_7335dc2d_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413eb7b0

// @f4 0x1413eb7c0
// <lambda_7335dc2d05bf7e1e4896eb2ea6bae737>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413eb7d0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_7335dc2d(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1413eb7d0

// @f4 0x1413eb810
// <lambda_9b229e823f74ac3b4f6604b2377377cc>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413eb820 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9b229e82_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413eb820

// @f4 0x1413eb860
// <lambda_9b229e823f74ac3b4f6604b2377377cc>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413eb870 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9b229e82(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413eb870

// @f4 0x1413eb8e0
// <lambda_0814f81a288410d8703ebc6b8b42a19c>::operator()   aiprocess.h:1441
namespace f4m_1413eb8f0 {
struct EntryFilter1413eb8f0 { const uint8_t* acceptedType; void** receiver; };
void BSTArray_Add(void* receiver, const void* const* entry);

int lambda_0814f81a_op_call(const EntryFilter1413eb8f0* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_1413eb8f0

// @f4 0x1413eb920
// <lambda_f5fcbb33f7bd50452168e234004e566c>::operator()   aiprocess.h:1453
namespace f4m_1413eb930 {
void BSTArray_Add_2(void* apArg1);

int lambda_f5fcbb33_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1413eb930

// @f4 0x1413eb960
// <lambda_84840066a92ab8d9889d5709fd24190a>::operator()   aiprocess.h:1441
namespace f4m_1413eb970 {
struct Form_1413eb970
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1413eb970
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_1413eb970** form);

struct Functor_1413eb970
{
    const uint8_t* formType;
    Collector_1413eb970** collector;

    uint32_t operator()(Form_1413eb970** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_84840066_op_call(Functor_1413eb970* self, Form_1413eb970** form)
{
    return (*self)(form);
}
}   // namespace f4m_1413eb970

// @f4 0x1413eb9b0
// GameScript::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::SendPlayerToJailFunctor,18>::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::SendPlayerToJailFunctor,18>   bgsgamescriptdelayfunctor.h:131
namespace f4m_1413eb9c0 {
// GameScript::ConcreteDelayFunctorFactory<SendPlayerToJailFunctor, 18>
struct SendPlayerToJailFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da3dd8[];  // ConcreteDelayFunctorFactory<SendPlayerToJailFunctor, 18> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, SendPlayerToJailFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<SendPlayerToJailFunctor,18> (constructor: vtable store, then registers the factory)
SendPlayerToJailFunctorFactory* SendPlayerToJailFunctorFactory_Construct(SendPlayerToJailFunctorFactory* factory)
{
    factory->vtable = DAT_142da3dd8;
    GameScript_DelayFunctorFactory_RegisterFactory(0x12, factory);
    return factory;
}
}   // namespace f4m_1413eb9c0

// @f4 0x1413eb9e0
// BSScript::NativeFunction0<TESFaction,unsigned int>::NativeFunction0<TESFaction,unsigned int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413eb9f0 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da3f88[];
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

NativeFunction* BSScript_NativeFunction0_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da3f88;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1413eb9f0

// @f4 0x1413eba60
// BSScript::NativeFunction0<TESFaction,void>::NativeFunction0<TESFaction,void>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413eba70 {
class TESFaction;
struct NativeFactionFunction;
typedef void (*FactionCallback)(TESFaction*);

extern void* DAT_142da43e8;
extern __declspec(thread) int32_t etMemContextS;

NativeFactionFunction* NF_util_NativeFunctionBase_ctor(NativeFactionFunction* function, const char* name,
                                   const char* scriptClass, bool isStatic, uint32_t parameterCount);

struct ScriptType
{
    enum PrimitiveKind { kNone = 0 };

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

    explicit ScriptType(PrimitiveKind kind)
        : encoding(0)
    {
        primitive.kind = kind;
    }
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter() { previous = etMemContextS; }
    void Leave() { etMemContextS = previous; }
};

struct NativeFactionFunction
{
    void** dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    void* parameters;
    uint32_t parameterCount;
    uint32_t parameterCapacity;
    uint32_t flags;
    uint32_t callFlags;
    const char* documentation;
    FactionCallback callback;

    NativeFactionFunction* BSScript_NativeFunction0_ctor_2(const char* name, const char* scriptClass, FactionCallback invoke);
};

NativeFactionFunction* NativeFactionFunction::BSScript_NativeFunction0_ctor_2(const char* name, const char* scriptClass,
                                                           FactionCallback invoke)
{
    NF_util_NativeFunctionBase_ctor(this, name, scriptClass, false, 0);
    callback = invoke;
    dispatch = &DAT_142da43e8;

    AllocationContextScope scope;
    scope.Enter();
    returnType = ScriptType(ScriptType::kNone);
    scope.Leave();
    return this;
}
}   // namespace f4m_1413eba70

// @f4 0x1413ebae0
// BSScript::NativeFunction0<TESFaction,bool>::NativeFunction0<TESFaction,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413ebaf0 {
extern char DAT_142da3ec8;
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
Function* BSScript_NativeFunction0_ctor_3(Function* object, void* first, void* second, void* callback) {
    NF_util_NativeFunctionBase_ctor(object, first, second, 0, 0);
    object->callback = callback;
    object->vtable = &DAT_142da3ec8;
    TypeCode code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace f4m_1413ebaf0

// @f4 0x1413ebc60
// BSScript::NativeFunction1<TESFaction,void,unsigned int>::NativeFunction1<TESFaction,void,unsigned int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413ebc70 {
class TESFaction;
typedef void (*FactionCallback)(TESFaction*, uint32_t);

extern void* DAT_142da4708;
extern __declspec(thread) int32_t etMemContextS;

struct NativeFactionFunction;
void NF_util_NativeFunctionBase_ctor(NativeFactionFunction* function, const char* name,
                    const char* scriptClass, bool isStatic, uint32_t parameterCount);

struct ScriptType
{
    enum Kind { kNone = 0, kInteger = 3 };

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

    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }

    explicit ScriptType(Kind kind) : encoding(0)
    {
        primitive.kind = kind;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

struct NativeFactionFunction
{
    void** dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint32_t parameterCount;
    uint32_t parameterCapacity;
    uint32_t flags;
    uint32_t callFlags;
    const char* documentation;
    FactionCallback callback;

    NativeFactionFunction* BSScript_NativeFunction1_ctor_3(const char* name, const char* scriptClass, FactionCallback function);
};

NativeFactionFunction* NativeFactionFunction::BSScript_NativeFunction1_ctor_3(const char* name, const char* scriptClass,
                                                            FactionCallback function)
{
    NF_util_NativeFunctionBase_ctor(this, name, scriptClass, false, 1);
    callback = function;
    dispatch = &DAT_142da4708;

    AllocationContextScope scope;
    scope.Enter(0x12);
    returnType = ScriptType(ScriptType::kNone);
    parameters[0].type = ScriptType(ScriptType::kInteger);
    scope.Leave();
    return this;
}
}   // namespace f4m_1413ebc70

// @f4 0x1413ebd00
// BSScript::NativeFunction1<TESFaction,void,bool>::NativeFunction1<TESFaction,void,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413ebd10 {
extern char DAT_142da47e8;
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
ScopeObject* BSScript_NativeFunction1_ctor_4(ScopeObject* object, void* first, void* second, void* extra)
{
    NF_util_NativeFunctionBase_ctor(object, first, second, 0, 1);
    object->vtable = &DAT_142da47e8;
    object->field_50 = extra;
    AllocationTagScope scope(0x12);
    object->field_28 = TypeDesc(0);
    SlotOwner* owner = object->field_30;
    owner->type = TypeDesc(5);
    return object;
}
}   // namespace f4m_1413ebd10

// @f4 0x1413ebea0
// BSScript::NativeFunction2<TESFaction,void,int,bool>::NativeFunction2<TESFaction,void,int,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413ebeb0 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da4248[];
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

NativeFunction* BSScript_NativeFunction2_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da4248;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
		kArray[1].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace f4m_1413ebeb0

// @f4 0x1413ebf50
// BSScript::NativeFunction2<TESFaction,void,bool,bool>::NativeFunction2<TESFaction,void,bool,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413ebf60 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da4308[];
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

NativeFunction* BSScript_NativeFunction2_ctor_2(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da4308;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(5);
		kArray[1].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace f4m_1413ebf60

// @f4 0x1413ec000
// BSScript::NativeFunction2<TESFaction,bool,bool,bool>::NativeFunction2<TESFaction,bool,bool,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413ec010 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da44a8[];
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

NativeFunction* BSScript_NativeFunction2_ctor_3(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da44a8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(5);
		kArray[1].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace f4m_1413ec010

// @f4 0x1413ec210
// BSScript::NativeLatentFunction2<TESFaction,void,bool,bool>::NativeLatentFunction2<TESFaction,void,bool,bool>   bsscriptnativelatentfunctionimpl.inl:59
namespace f4m_1413ec220 {
extern const void* const DAT_142da4568; // ??_7?$NativeLatentFunction2@VTESFaction@@X_N_N@BSScript@@6B@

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

// NativeLatentFunction2<TESFaction, void, ...> (vtable ??_7?$NativeLatentFunction2@VTESFaction@@X_N_N@BSScript@@6B@): a latent native member function of TESFaction.
class TESFactionLatentNativeFunction2_1413ec220
{
public:
    typedef void* Callback;

    TESFactionLatentNativeFunction2_1413ec220(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction2_ctor_3(BSScript::TESFactionLatentNativeFunction2_1413ec220* function, const char* name, const char* className,
                   BSScript::TESFactionLatentNativeFunction2_1413ec220::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction2<TESFaction, void, ...> vtable); void is script type 0
TESFactionLatentNativeFunction2_1413ec220::TESFactionLatentNativeFunction2_1413ec220(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    BSScript_NativeFunction2_ctor_3(this, name, className, callback, extra);
    vtable = &DAT_142da4568;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_1413ec220

// @f4 0x1413ec2d0
// GameScript::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::SendPlayerToJailFunctor,18>::~ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::SendPlayerToJailFunctor,18>   bgsgamescriptdelayfunctor.h:132
namespace f4m_1413ec2e0 {
// GameScript::ConcreteDelayFunctorFactory<SendPlayerToJailFunctor, 18>
struct SendPlayerToJailFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da3dd8[];  // ConcreteDelayFunctorFactory<SendPlayerToJailFunctor, 18> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(SendPlayerToJailFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<SendPlayerToJailFunctor,18> (destructor: unregisters the type, then the base destructor)
void SendPlayerToJailFunctorFactory_Destruct(SendPlayerToJailFunctorFactory* factory)
{
    factory->vtable = DAT_142da3dd8;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x12);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace f4m_1413ec2e0

// @f4 0x1413ec3c0
// GameScript::`anonymous namespace'::SendPlayerToJailFunctor::~SendPlayerToJailFunctor
namespace f4m_1413ec3d0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x18.  src: reasoned name
struct Holder {
    char unknown000[0x18];
    RefObject* object;

    void GameScript_SendPlayerToJailFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::GameScript_SendPlayerToJailFunctor_dtor()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace f4m_1413ec3d0

// @f4 0x1413ec3f0
// GameScript::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::SendPlayerToJailFunctor,18>::`scalar deleting destructor'
namespace f4m_1413ec400 {
// GameScript::ConcreteDelayFunctorFactory<SendPlayerToJailFunctor, 18>
struct SendPlayerToJailFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da3dd8[];  // ConcreteDelayFunctorFactory<SendPlayerToJailFunctor, 18> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(SendPlayerToJailFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<SendPlayerToJailFunctor,18>, virtual slot 0 (scalar deleting destructor)
SendPlayerToJailFunctorFactory* SendPlayerToJailFunctorFactory_ScalarDeletingDestructor(SendPlayerToJailFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142da3dd8;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x12);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_1413ec400

// @f4 0x1413ec460
// BSScript::NativeFunction0<TESFaction,unsigned int>::`scalar deleting destructor'
namespace f4m_1413ec470 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_1413ec470

// @f4 0x1413ec4c0
// BSScript::NativeFunction0<TESFaction,void>::`scalar deleting destructor'
namespace f4m_1413ec4d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_destructor_2(void* apArg1, int apArg2)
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
}   // namespace f4m_1413ec4d0

// @f4 0x1413ec520
// BSScript::NativeFunction0<TESFaction,bool>::`scalar deleting destructor'
namespace f4m_1413ec530 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_destructor_3(void* apArg1, int apArg2)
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
}   // namespace f4m_1413ec530

// @f4 0x1413ec580
// BSScript::NativeFunction1<TESFaction,unsigned int,Actor *>::`scalar deleting destructor'
namespace f4m_1413ec590 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_1413ec590

// @f4 0x1413ec5e0
// BSScript::NativeFunction1<TESFaction,void,unsigned int>::`scalar deleting destructor'
namespace f4m_1413ec5f0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct NativeFunction;
void NF_util_NativeFunctionBase_dtor(NativeFunction* function);

struct NativeFunction
{
    NativeFunction* BSScript_NativeFunction1_scalar_deleting_destructor_2(uint32_t deletionFlags);
};

NativeFunction* NativeFunction::BSScript_NativeFunction1_scalar_deleting_destructor_2(uint32_t deletionFlags)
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
}   // namespace f4m_1413ec5f0

// @f4 0x1413ec640
// BSScript::NativeFunction1<TESFaction,void,bool>::`scalar deleting destructor'
namespace f4m_1413ec650 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor_3(void* apArg1, int apArg2)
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
}   // namespace f4m_1413ec650

// @f4 0x1413ec6a0
// BSScript::NativeFunction1<TESFaction,bool,TESFaction *>::`scalar deleting destructor'
namespace f4m_1413ec6b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor_4(void* apArg1, int apArg2)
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
}   // namespace f4m_1413ec6b0

// @f4 0x1413ec700
// BSScript::NativeFunction2<TESFaction,void,int,bool>::`scalar deleting destructor'
namespace f4m_1413ec710 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_1413ec710

// @f4 0x1413ec760
// BSScript::NativeFunction2<TESFaction,void,bool,bool>::`scalar deleting destructor'
namespace f4m_1413ec770 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor_2(void* apArg1, int apArg2)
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
}   // namespace f4m_1413ec770

// @f4 0x1413ec7c0
// BSScript::NativeFunction2<TESFaction,bool,bool,bool>::`scalar deleting destructor'
namespace f4m_1413ec7d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor_3(void* apArg1, int apArg2)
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
}   // namespace f4m_1413ec7d0

// @f4 0x1413ec820
// BSScript::NativeFunction3<TESFaction,void,TESFaction *,bool,bool>::`scalar deleting destructor'
namespace f4m_1413ec830 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction3_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_1413ec830

// @f4 0x1413ec880
// BSScript::NativeLatentFunction2<TESFaction,void,bool,bool>::`scalar deleting destructor'
namespace f4m_1413ec890 {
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
}   // namespace f4m_1413ec890

// @f4 0x1413ec8e0
// GameScript::`anonymous namespace'::SendPlayerToJailFunctor::`scalar deleting destructor'
namespace f4m_1413ec8f0 {
struct RefCounted
{
    void** vtable;
    long   count;
};

struct ManagedObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    RefCounted* ref;
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void*, int*);
void MemoryManager_Deallocate(void*, void*, bool);
void GameScript_DelayFunctor_dtor(ManagedObject*);

ManagedObject* GameScript_SendPlayerToJailFunctor_scalar_deleting_destructor(ManagedObject* object, uint32_t flags)
{
    RefCounted* ref = object->ref;
    if (ref != nullptr)
    {
        if (_InterlockedDecrement(&ref->count) == 0)
            ((void (*)(RefCounted*, int))ref->vtable[0])(ref, 1);
    }

    GameScript_DelayFunctor_dtor(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }

    return object;
}
}   // namespace f4m_1413ec8f0

// @f4 0x1413ecaf0
// BSScript::NativeFunction0<TESFaction,void>::StubHandler<void,0,BSScript::NativeFunction0<TESFaction,void>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413ecb00 {
union ScriptType
{
    uint64_t encoding;
    uint32_t tag;

    ScriptType() : encoding(0) { tag = 0; }
};

struct ScriptValue
{
    ScriptType type;
    uint64_t payload;

    ScriptValue() : type(), payload(0) {}
};

struct ScriptObject;
struct ScriptVm;

typedef void (*NativeCallback)(ScriptVm* vm, uint32_t stackId, ScriptObject* target);

extern ScriptValue DAT_145a69250;
extern uint32_t DAT_145a69260;

ScriptObject* BSScript_TypeTraits_ExtractFromVariable(const ScriptValue* receiver, ScriptVm* vm);
void QNoneValue_2_destroy_noneVar();
int atexit_f(void (*cleanup)());
void BSScript_Variable_Assign(ScriptValue* destination, const ScriptValue* source);
void BSScript_Variable_Cleanup(ScriptValue* value);

bool NativeFunction0_StubHandler_CallStub(const ScriptValue* receiver, NativeCallback callback,
    ScriptVm* vm, uint32_t stackId, ScriptValue* result)
{
    bool invoked = true;
    ScriptObject* target = BSScript_TypeTraits_ExtractFromVariable(receiver, vm);
    if (target)
        callback(vm, stackId, target);
    else
        invoked = false;

    const uint32_t flags = DAT_145a69260;
    if (!(static_cast<uint8_t>(flags) & 1))
    {
        DAT_145a69250.type.encoding = 0;
        DAT_145a69250.type.tag = 0;
        DAT_145a69250.payload = 0;
        DAT_145a69260 = flags | 1;
        atexit_f(QNoneValue_2_destroy_noneVar);
    }

    ScriptValue temporary;
    BSScript_Variable_Assign(&temporary, &DAT_145a69250);
    std::swap(result->type.encoding, temporary.type.encoding);
    std::swap(temporary.payload, result->payload);
    BSScript_Variable_Cleanup(&temporary);
    return invoked;
}
}   // namespace f4m_1413ecb00

// @f4 0x1413ecbd0
// BSScript::NativeFunction2<TESFaction,void,int,bool>::StubHandler<void,int,bool,0,BSScript::NativeFunction2<TESFaction,void,int,bool>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413ecbe0 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void QNoneValue_2_destroy_noneVar_2();
extern "C" int atexit_f(void (*func)());
extern "C" void* BSScript_TypeTraits_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413ecbe0)(void* vm, uint32_t stackID, void* object, uint32_t first, bool second);

// src: reasoned name (unpacks the object, calls the native function pointer with 2 more arguments, then resets the result to none)
bool CallNativeFunction_1413ecbe0(void* stack, NativeFunction1413ecbe0 function, uint32_t first, bool second, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = BSScript_TypeTraits_ExtractFromVariable(stack, vm);
    if (object)
        function(vm, stackID, object, first, second);
    else
        succeeded = false;
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        atexit_f(QNoneValue_2_destroy_noneVar_2);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace f4m_1413ecbe0

// @f4 0x1413eccd0
// BSScript::NativeFunction1<TESFaction,void,unsigned int>::StubHandler<void,unsigned int,0,BSScript::NativeFunction1<TESFaction,void,unsigned int>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413ecce0 {
// Native function call for a method with no return value: resolves the bound object, calls the native callback
// with the machine, stack and object, and leaves the none value in the result.

struct ScriptVariable1413ecce0
{
	ScriptVariable1413ecce0() :
		rawType(0)
	{
		type = 0;
		value = 0;
	}

	void BSScript_Variable_Assign(const ScriptVariable1413ecce0& a_rhs);
	void BSScript_Variable_Cleanup();

	void Swap(ScriptVariable1413ecce0& a_rhs)
	{
		uint64_t oldType = rawType;
		rawType = a_rhs.rawType;
		a_rhs.rawType = oldType;
		uint64_t otherValue = a_rhs.value;
		a_rhs.value = value;
		value = otherValue;
	}

	union
	{
		uint64_t rawType;  // 00
		uint32_t type;
	};
	uint64_t value;  // 08
};

extern ScriptVariable1413ecce0 DAT_145a69250;
extern uint32_t DAT_145a69260;

void QNoneValue_2_destroy_noneVar_2();
int atexit_f(void (*a_func)());

struct VirtualMachine1413ecce0;
struct BoundObject1413ecce0;

typedef void (*NativeCallback1413ecce0)(VirtualMachine1413ecce0* a_vm, uint32_t a_stackID, BoundObject1413ecce0* a_object,
	uint32_t a_extra);

struct NativeBinding1413ecce0
{
	BoundObject1413ecce0* BSScript_TypeTraits_ExtractFromVariable(VirtualMachine1413ecce0* a_vm);
	bool NativeFunction1_StubHandler_CallStub(NativeCallback1413ecce0 a_callback, uint32_t a_extra, VirtualMachine1413ecce0* a_vm,
		uint32_t a_stackID, ScriptVariable1413ecce0& a_result);

	uint64_t unk00;  // 00
};

bool NativeBinding1413ecce0::NativeFunction1_StubHandler_CallStub(NativeCallback1413ecce0 a_callback, uint32_t a_extra,
	VirtualMachine1413ecce0* a_vm, uint32_t a_stackID, ScriptVariable1413ecce0& a_result)
{
	bool succeeded = true;
	BoundObject1413ecce0* object = BSScript_TypeTraits_ExtractFromVariable(a_vm);
	if (object)
		a_callback(a_vm, a_stackID, object, a_extra);
	else
		succeeded = false;

	if (!(DAT_145a69260 & 1)) {
		DAT_145a69260 |= 1;
		new (&DAT_145a69250) ScriptVariable1413ecce0();
		atexit_f(QNoneValue_2_destroy_noneVar_2);
	}
	ScriptVariable1413ecce0 none;
	none.BSScript_Variable_Assign(DAT_145a69250);
	a_result.Swap(none);
	none.BSScript_Variable_Cleanup();
	return succeeded;
}
}   // namespace f4m_1413ecce0

// @f4 0x1413ecdb0
// BSScript::NativeFunction3<TESFaction,void,TESFaction *,bool,bool>::StubHandler<void,TESFaction *,bool,bool,0,BSScript::NativeFunction3<TESFaction,void,TESFaction *,bool,bool>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413ecdc0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// NativeFunction3_StubHandler_CallStub: looks up the item for a context and hands it to a callback with a value and two flags; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t DAT_145a69260;   // guard bit of the empty value
extern Variable DAT_145a69250;   // the empty value
void QNoneValue_2_destroy_noneVar_2();            // its destructor, run at exit
int atexit_f(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((DAT_145a69260 & 1) == 0)
    {
        DAT_145a69260 |= 1;
        new (&DAT_145a69250) Variable;
        atexit_f(QNoneValue_2_destroy_noneVar_2);
    }
    return DAT_145a69250;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, bool secondExtra, bool thirdExtra);

Item* BSScript_TypeTraits_ExtractFromVariable(ItemSource* source, void* context);

bool NativeFunction3_StubHandler_CallStub(ItemSource* source, ItemCallback callback, void* extra, bool secondExtra, bool thirdExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_ExtractFromVariable(source, context);
    if (item)
        callback(context, argument, item, extra, secondExtra, thirdExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1413ecdc0

// @f4 0x1413ecec0
// BSScript::NativeFunction1<TESFaction,void,bool>::StubHandler<void,bool,0,BSScript::NativeFunction1<TESFaction,void,bool>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413eced0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// NativeFunction1_StubHandler_CallStub_2: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t DAT_145a69260;   // guard bit of the empty value
extern Variable DAT_145a69250;   // the empty value
void QNoneValue_2_destroy_noneVar_2();            // its destructor, run at exit
int atexit_f(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((DAT_145a69260 & 1) == 0)
    {
        DAT_145a69260 |= 1;
        new (&DAT_145a69250) Variable;
        atexit_f(QNoneValue_2_destroy_noneVar_2);
    }
    return DAT_145a69250;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, bool extra);

Item* BSScript_TypeTraits_ExtractFromVariable(ItemSource* source, void* context);

bool NativeFunction1_StubHandler_CallStub_3(ItemSource* source, ItemCallback callback, bool extra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_ExtractFromVariable(source, context);
    if (item)
        callback(context, argument, item, extra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1413eced0

// @f4 0x1413ecfa0
// BSScript::NativeFunction2<TESFaction,void,bool,bool>::StubHandler<void,bool,bool,0,BSScript::NativeFunction2<TESFaction,void,bool,bool>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413ecfb0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// NativeFunction2_StubHandler_CallStub: looks up the item for a context and hands it to a callback with two extra flags; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t DAT_145a69260;   // guard bit of the empty value
extern Variable DAT_145a69250;   // the empty value
void QNoneValue_2_destroy_noneVar_2();            // its destructor, run at exit
int atexit_f(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((DAT_145a69260 & 1) == 0)
    {
        DAT_145a69260 |= 1;
        new (&DAT_145a69250) Variable;
        atexit_f(QNoneValue_2_destroy_noneVar_2);
    }
    return DAT_145a69250;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, bool extra, bool secondExtra);

Item* BSScript_TypeTraits_ExtractFromVariable(ItemSource* source, void* context);

bool NativeFunction2_StubHandler_CallStub(ItemSource* source, ItemCallback callback, bool extra, bool secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_ExtractFromVariable(source, context);
    if (item)
        callback(context, argument, item, extra, secondExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1413ecfb0

// @f4 0x1413ed0a0
// BSScript::NativeFunction0<TESFaction,bool>::StubHandler<bool,0,BSScript::NativeFunction0<TESFaction,bool>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_1413ed0b0 {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e0e0;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct Variable_14139e0e0;

namespace BSScript
{
	namespace Internal
	{
		class VirtualMachine;
	}
}

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1413ed0b0
{
	TypeInfo_1413ed0b0() {}
	explicit TypeInfo_1413ed0b0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413ed0b0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413ed0b0(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_1413ed0b0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413ed0b0() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413ed0b0& operator=(Variable_1413ed0b0&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_1413ed0b0 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool NativeFunction0_StubHandler_CallStub_2(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_1413ed0b0& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413ed0b0 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413ed0b0

// @f4 0x1413ed160
// BSScript::NativeFunction1<TESFaction,bool,TESFaction *>::StubHandler<bool,TESFaction *,0,BSScript::NativeFunction1<TESFaction,bool,TESFaction *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_1413ed170 {
// The object the native function is bound to.
struct Self_1413ed170;
// The native function's one argument; only passed on by reference here.
struct Param_1413ed170;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1413ed170;
struct VirtualMachine_1413ed170;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1413ed170
{
	TypeInfo_1413ed170() {}
	explicit TypeInfo_1413ed170(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413ed170
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413ed170(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_1413ed170(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413ed170() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413ed170& operator=(Variable_1413ed170&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413ed170 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool NativeFunction1_StubHandler_CallStub_4(Variable_1413ed170& arSelf,
	bool (*apStub)(IVirtualMachine_1413ed170*, unsigned int, Self_1413ed170*, const Param_1413ed170&), const Param_1413ed170& p1,
	VirtualMachine_1413ed170* apVM, unsigned int auiStackID, Variable_1413ed170& arRetValue)
{
	Self_1413ed170* pSelf = reinterpret_cast<Self_1413ed170*>(BSScript_TypeTraits_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413ed170 kResult(apStub(reinterpret_cast<IVirtualMachine_1413ed170*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413ed170

// @f4 0x1413ed310
// GameScript::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::SendPlayerToJailFunctor,18>::Create   bgsgamescriptdelayfunctor.h:136
namespace f4m_1413ed320 {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace BSScript { class Variable; }

namespace GameScript
{
class DelayFunctor : public BSIntrusiveRefCounted
{
public:
    DelayFunctor() : uiStackID(0) {}
    virtual ~DelayFunctor();
    virtual void Run(BSScript::Variable& arResult) = 0;
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    unsigned int uiStackID;
};

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const = 0;
};

template <class T, unsigned int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const;
};

template <class T, unsigned int ID>
void ConcreteDelayFunctorFactory<T, ID>::Create(BSTSmartPointer<DelayFunctor>& apNewObj) const
{
    apNewObj = new T();
}

// A pointer member whose default constructor clears it.
struct ObjectPointer
{
    ObjectPointer() : pObject(0) {}
    void* pObject;
};

namespace
{
class SendPlayerToJailFunctor : public DelayFunctor
{
public:
    SendPlayerToJailFunctor() : uiUnk10(0), bUnk14(false) {}
    virtual ~SendPlayerToJailFunctor();
    virtual void Run(BSScript::Variable& arResult);
    unsigned int uiUnk10;
    bool bUnk14;
    ObjectPointer kUnk18;
};
}

// src: PC_PDB_2019 0x1413ed320
template class ConcreteDelayFunctorFactory<SendPlayerToJailFunctor, 18>;
}
}   // namespace f4m_1413ed320

// @f4 0x1413ed3b0
// GameScript::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::SendPlayerToJailFunctor,18>::GetFunctorType   bgsgamescriptdelayfunctor.h:140
namespace f4m_1413ed3c0 {
namespace GameScript {
namespace {
class SendPlayerToJailFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kSendPlayerToJailFunctorTypeID = 18;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<SendPlayerToJailFunctor, kSendPlayerToJailFunctorTypeID>*)
{
    return kSendPlayerToJailFunctorTypeID;
}
}
}   // namespace f4m_1413ed3c0

// @f4 0x1413ed3c0
// GameScript::`anonymous namespace'::SendPlayerToJailFunctor::GetType   bgstesfactionbindings.cpp:55
namespace f4m_1413ed3d0 {
namespace GameScript {
namespace {
class SendPlayerToJailFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const SendPlayerToJailFunctor*)
{
    return 18;
}
}
}   // namespace f4m_1413ed3d0

// @f4 0x1413ed3d0
// BSScript::NativeFunction0<TESFaction,unsigned int>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413ed3e0 {
class TESFile {
public:
    bool BSScript_NativeFunction0_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction0_HasStub()
{
    return handle != 0;
}
}   // namespace f4m_1413ed3e0

// @f4 0x1413ed3e0
// BSScript::NativeFunction0<TESFaction,void>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413ed3f0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_HasStub_2(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413ed3f0

// @f4 0x1413ed3f0
// BSScript::NativeFunction0<TESFaction,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413ed400 {
class TESFile {
public:
    bool BSScript_NativeFunction0_HasStub_3();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction0_HasStub_3()
{
    return handle != 0;
}
}   // namespace f4m_1413ed400

// @f4 0x1413ed400
// BSScript::NativeFunction1<TESFaction,unsigned int,Actor *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413ed410 {
class TESFile {
public:
    bool BSScript_NativeFunction1_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction1_HasStub()
{
    return handle != 0;
}
}   // namespace f4m_1413ed410

// @f4 0x1413ed410
// BSScript::NativeFunction1<TESFaction,void,unsigned int>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413ed420 {
class TESFile {
public:
    bool BSScript_NativeFunction1_HasStub_2();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction1_HasStub_2()
{
    return handle != 0;
}
}   // namespace f4m_1413ed420

// @f4 0x1413ed420
// BSScript::NativeFunction1<TESFaction,void,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413ed430 {
class TESFile {
public:
    bool BSScript_NativeFunction1_HasStub_3();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction1_HasStub_3()
{
    return handle != 0;
}
}   // namespace f4m_1413ed430

// @f4 0x1413ed430
// BSScript::NativeFunction1<TESFaction,bool,TESFaction *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413ed440 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_4(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413ed440

// @f4 0x1413ed440
// BSScript::NativeFunction2<TESFaction,void,int,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413ed450 {
class TESFile {
public:
    bool BSScript_NativeFunction2_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction2_HasStub()
{
    return handle != 0;
}
}   // namespace f4m_1413ed450

// @f4 0x1413ed450
// BSScript::NativeFunction2<TESFaction,void,bool,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413ed460 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_2(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413ed460

// @f4 0x1413ed460
// BSScript::NativeFunction2<TESFaction,bool,bool,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413ed470 {
class TESFile {
public:
    bool BSScript_NativeFunction2_HasStub_3();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction2_HasStub_3()
{
    return handle != 0;
}
}   // namespace f4m_1413ed470

// @f4 0x1413ed470
// BSScript::NativeFunction3<TESFaction,void,TESFaction *,bool,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413ed480 {
class TESFile {
public:
    bool BSScript_NativeFunction3_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction3_HasStub()
{
    return handle != 0;
}
}   // namespace f4m_1413ed480

// @f4 0x1413ed480
// GameScript::`anonymous namespace'::SendPlayerToJailFunctor::IsLatent   bgstesfactionbindings.cpp:48
namespace f4m_1413ed490 {
// Always true (a trivial override).
bool GameScript_SendPlayerToJailFunctor_IsLatent()
{
    return true;
}
}   // namespace f4m_1413ed490

// @f4 0x1413ed490
// BSScript::SelfTraits<TESFaction>::IsValid   bsscripttypetraits.h:94
namespace f4m_1413ed4a0 {
class NiObject {
public:
    bool BSScript_SelfTraits_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_IsValid()
{
    return vtable != 0;
}
}   // namespace f4m_1413ed4a0

// @f4 0x1413ed4a0
// BSScript::NativeFunction0<TESFaction,unsigned int>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413ed4b0 {
class TESFaction;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool NativeFunction0_StubHandler_CallStub_3(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESFaction, unsigned int>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return NativeFunction0_StubHandler_CallStub_3(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESFaction, unsigned int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413ed4b0

// @f4 0x1413ed500
// BSScript::NativeFunction0<TESFaction,void>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413ed510 {
class TESFaction;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool NativeFunction0_StubHandler_CallStub(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESFaction, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return NativeFunction0_StubHandler_CallStub(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESFaction, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413ed510

// @f4 0x1413ed560
// BSScript::NativeFunction0<TESFaction,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413ed570 {
struct ScriptStackFrameArgs
{
    void* first;
};

struct ScriptNativeCall
{
    char pad00[0x50];
    void* callback;

    bool Run(void* vm, void* stack, uint32_t stackId, void* policy, ScriptStackFrameArgs* args);
};

void BSScript_Stack_GetPageForFrame(void* first, ScriptStackFrameArgs* args);
bool NativeFunction0_StubHandler_CallStub_2(void* vm, void* callback, void* stack, uint32_t stackId, void* policy);

// src: reasoned name (prepares the argument frame, then forwards to the callback dispatcher)
bool ScriptNativeCall::Run(void* vm, void* stack, uint32_t stackId, void* policy, ScriptStackFrameArgs* args)
{
    BSScript_Stack_GetPageForFrame(args->first, args);
    return NativeFunction0_StubHandler_CallStub_2(vm, callback, stack, stackId, policy);
}
}   // namespace f4m_1413ed570

// @f4 0x1413ed5c0
// BSScript::NativeFunction1<TESFaction,unsigned int,Actor *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413ed5d0 {
class Actor;
class TESFaction;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
Actor* BSScript_TypeTraits_ExtractFromVariable_2(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool NativeFunction1_StubHandler_CallStub_5(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESFaction, unsigned int, Actor*>::Callback callback, Actor* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_2(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : A1();
    return NativeFunction1_StubHandler_CallStub_5(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESFaction, unsigned int, Actor*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413ed5d0

// @f4 0x1413ed660
// BSScript::NativeFunction1<TESFaction,void,unsigned int>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413ed670 {
class TESFaction;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool NativeFunction1_StubHandler_CallStub(BSScript::Variable& baseValue, void* callback, unsigned int arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<TESFaction, void, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    uint32_t arg1 = 0 < frame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : 0u;
    return NativeFunction1_StubHandler_CallStub(baseValue, callback, arg1, vm, stackID, result);
}
}   // namespace f4m_1413ed670

// @f4 0x1413ed710
// BSScript::NativeFunction1<TESFaction,void,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413ed720 {
class TESFaction;

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline bool UnpackBool(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 5 ? variable->value.raw != 0 : false;
}

bool NativeFunction1_StubHandler_CallStub_3(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESFaction, void, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : A1();
    return NativeFunction1_StubHandler_CallStub_3(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESFaction, void, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413ed720

// @f4 0x1413ed7c0
// BSScript::NativeFunction1<TESFaction,bool,TESFaction *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413ed7d0 {
class TESFaction;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESFaction* BSScript_TypeTraits_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool NativeFunction1_StubHandler_CallStub_4(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESFaction, bool, TESFaction*>::Callback callback, TESFaction* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? BSScript_TypeTraits_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : A1();
    return NativeFunction1_StubHandler_CallStub_4(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESFaction, bool, TESFaction*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413ed7d0

// @f4 0x1413ed860
// BSScript::NativeFunction2<TESFaction,void,int,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413ed870 {
class TESFaction;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool NativeFunction2_StubHandler_CallStub_2(BSScript::Variable& baseValue, void* callback, int arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 5 ? (v->value.raw != 0) : false;
}

static inline int32_t UnpackInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? v->value.i : 0;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESFaction, void, int, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    int32_t arg1 = 0 < frame.size ? UnpackInt(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : 0;
    bool arg2 = 1 < frame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page)) : false;
    return NativeFunction2_StubHandler_CallStub_2(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413ed870

// @f4 0x1413ed950
// BSScript::NativeFunction2<TESFaction,void,bool,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413ed960 {
class TESFaction;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool NativeFunction2_StubHandler_CallStub(BSScript::Variable& baseValue, void* callback, bool arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 5 ? (v->value.raw != 0) : false;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESFaction, void, bool, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    bool arg1 = 0 < frame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : false;
    bool arg2 = 1 < frame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page)) : false;
    return NativeFunction2_StubHandler_CallStub(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413ed960

// @f4 0x1413eda50
// BSScript::NativeFunction2<TESFaction,bool,bool,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413eda60 {
class TESFaction;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool NativeFunction2_StubHandler_CallStub_3(BSScript::Variable& baseValue, void* callback, bool arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 5 ? (v->value.raw != 0) : false;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESFaction, bool, bool, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    bool arg1 = 0 < frame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : false;
    bool arg2 = 1 < frame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page)) : false;
    return NativeFunction2_StubHandler_CallStub_3(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413eda60

// @f4 0x1413edb50
// BSScript::NativeFunction3<TESFaction,void,TESFaction *,bool,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413edb60 {
class TESFaction;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
TESFaction* BSScript_TypeTraits_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool NativeFunction3_StubHandler_CallStub(BSScript::Variable& baseValue, void* callback, TESFaction* arg1, bool arg2, bool arg3, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 5 ? (v->value.raw != 0) : false;
}

namespace BSScript {

template <class Base, class R, class A1, class A2, class A3>
class NativeFunction3 {
public:
    virtual ~NativeFunction3() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction3<TESFaction, void, TESFaction*, bool, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    TESFaction* arg1 = 0 < frame.size ? BSScript_TypeTraits_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : nullptr;
    bool arg2 = 1 < frame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page)) : false;
    bool arg3 = 2 < frame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 2, page)) : false;
    return NativeFunction3_StubHandler_CallStub(baseValue, callback, arg1, arg2, arg3, vm, stackID, result);
}
}   // namespace f4m_1413edb60

// @f4 0x142ada470
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ada480 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;
// src: reasoned name; initializes a scaled floating-point setting.
void InitializeScaledFloatSetting()
{
    DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142ada480

// @f4 0x142ada490
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ada4a0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ada4a0

// @f4 0x142ada4b0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ada4c0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ada4c0

// @f4 0x142ada4c0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ada4d0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ada4d0

// @f4 0x142ada4e0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ada4f0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ada4f0

// @f4 0x142ada500
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ada510 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ada510

// @f4 0x142ada520
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ada530 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ada530

// @f4 0x142ada540
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ada550 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ada550

// @f4 0x142ada560
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ada570 {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_2(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ada570

// @f4 0x142ada590
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ada5a0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor_2(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ada5a0

// @f4 0x142ada5c0
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ada5d0 {
class BSFixedString;
extern BSFixedString sSelfVarNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_2(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ada5d0

// @f4 0x142ada5f0
// GameScript::`anonymous namespace'::`dynamic initializer for 'sSendPlayerToJailFunctorFactory''   bgstesfactionbindings.cpp:74
namespace f4m_142ada600 {
extern unsigned char sSendPlayerToJailFunctorFactory_f[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_f(void (*)());
void GameScript_destroy_sSendPlayerToJailFunctorFactory();

void GameScript_init_sSendPlayerToJailFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(0x12, sSendPlayerToJailFunctorFactory_f);
    atexit_f(GameScript_destroy_sSendPlayerToJailFunctorFactory);
}
}   // namespace f4m_142ada600

// @f4 0x142ada620
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ada630 {
class BSFixedString;
extern BSFixedString sStateVarNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_2(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ada630

// @f4 0x142ada650
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ada660 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor_2(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142ada660

// @f4 0x142ada680
// ScriptShared::`dynamic initializer for 'sUserFlagConditional''   bgsgamescriptutils.h:49
namespace f4m_142ada690 {
class BSFixedString;
extern BSFixedString sUserFlagConditional_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void ScriptShared_destroy_sUserFlagConditional();
int atexit_f(void (*cleanup)());

void ScriptShared_init_sUserFlagConditional()
{
    BSFixedString_ctor_2(&sUserFlagConditional_f, "conditional");
    atexit_f(ScriptShared_destroy_sUserFlagConditional);
}
}   // namespace f4m_142ada690

// @f4 0x142ada6b0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ada6c0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adea04;
extern float DAT_145adea08;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adea04 = fBS2HkScaleSC_f;
	DAT_145adea08 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ada6c0

// @f4 0x142ada6e0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ada6f0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ade9f4;
extern float DAT_145ade9f8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ade9f4 = fHk2BSScaleSC;
	DAT_145ade9f8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ada6f0

// @f4 0x142bf9e90
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf9ea0 {
namespace {

// A locked object whose release callback lives in its vtable's second slot.
struct SlotObject {
    void* vtable;
    volatile long useCount;
    uint32_t reserved;
};

// A table slot holding a pointer to the locked object.
struct Slot {
    SlotObject* object;
    uint64_t reserved;
};

// Slots are laid out backwards from this one-past-the-end address.
extern Slot DAT_1458cd038[1];

} // namespace

// Walks the slot table and releases every outstanding lock; when a slot's
// count reaches zero, its release callback runs.  // src: reasoned name
void ReleaseSlotLocks()
{
    int index = 0x1fffff;
    Slot* cursor = DAT_1458cd038;
    for (; index >= 0; --index) {
        Slot* slot = cursor - 1;
        SlotObject* object = slot->object;
        cursor = slot;
        if (!object) {
            continue;
        }
        long previous = _InterlockedExchangeAdd(&object->useCount, -1);
        if (((previous - 1) & 0x3ff) == 0) {
            void** vtable = static_cast<void**>(object->vtable);
            reinterpret_cast<void (__fastcall *)(SlotObject*)>(vtable[1])(object);
        }
    }
}
}   // namespace f4m_142bf9ea0

// @f4 0x142bf9f30
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf9f40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf9f40

// @f4 0x142bf9f40
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf9f50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf9f50

// @f4 0x142bf9f50
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf9f60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf9f60

// @f4 0x142bf9f60
// GameScript::`anonymous namespace'::`dynamic atexit destructor for 'sSendPlayerToJailFunctorFactory''
namespace f4m_142bf9f70 {
struct DelayFunctorFactory
{
    const void* vtable;
};

extern DelayFunctorFactory sSendPlayerToJailFunctorFactory_f;
extern const char DAT_142da3dd8;
void GameScript_DelayFunctorFactory_UnregisterFactory(int32_t functorType);
void GameScript_DelayFunctorFactory_dtor(DelayFunctorFactory* factory);

void GameScript_destroy_sSendPlayerToJailFunctorFactory()
{
    const int32_t sendPlayerToJail = 0x12;
    sSendPlayerToJailFunctorFactory_f.vtable = &DAT_142da3dd8;
    GameScript_DelayFunctorFactory_UnregisterFactory(sendPlayerToJail);
    return GameScript_DelayFunctorFactory_dtor(&sSendPlayerToJailFunctorFactory_f);
}
}   // namespace f4m_142bf9f70

// @f4 0x142bf9f90
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf9fa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf9fa0

// @f4 0x142bf9fa0
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf9fb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf9fb0

// @f4 0x142bf9fb0
// ScriptShared::`dynamic atexit destructor for 'sUserFlagConditional''
namespace f4m_142bf9fc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_f;
void BSFixedString_dtor(void *object);

void ScriptShared_destroy_sUserFlagConditional() { BSFixedString_dtor(&sUserFlagConditional_f); }
}   // namespace f4m_142bf9fc0
