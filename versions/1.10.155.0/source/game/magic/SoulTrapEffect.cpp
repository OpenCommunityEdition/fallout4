#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include "Setting.h"
#include <atomic>
#include "BSTArray.h"

// @f4 0x140c839c0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c839d0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c839d0

// @f4 0x140c83a10
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c83a20 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c83a20 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c83a20 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c83a20* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c83a20* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140c83a20** item)
{
    EntryManager140c83a20* manager = DAT_1458cd0a0;
    Entry140c83a20* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c83a20

// @f4 0x140c83a60
// SoulTrapEffect::Instantiate   soultrapeffect.cpp:81
namespace f4m_140c83a70 {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d324a8[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ActiveEffect_ctor(void* mem, void* a, void* b, void* c);
}

struct _140c83a70_Tls {
    uint32_t prev;
    _140c83a70_Tls(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~_140c83a70_Tls() { etMemContextS = prev; }
};

struct _140c83a70_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c83a70(void* a, void* b, void* c) {
    _140c83a70_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c83a70_Obj* obj = (_140c83a70_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0x98, 0, false);
    if (obj) {
        ActiveEffect_ctor(obj, a, b, c);
        obj->vtbl = DAT_142d324a8;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c83a70

// @f4 0x140c83b20
// SoulTrapEffect::CheckTarget   soultrapeffect.cpp:63
namespace f4m_140c83b30 {
// src: PC_PDB_2019 0x140c83b30 (SoulTrapEffect::CheckTarget); stand-in types are private.

struct Actor_140c83b30;
extern Actor_140c83b30* TESObjectREFR_pPlayerRefr;        // the player

struct ActorHandle_140c83b30 {
    ActorHandle_140c83b30() : handle(0) {}
    ActorHandle_140c83b30(const ActorHandle_140c83b30& other) : handle(other.handle) {}
    uint32_t handle;
};

struct MagicTarget_140c83b30 {
    uint64_t unk00;
};

struct HandleRefObject_140c83b30 {
    struct VTable { void* unk00; void (*DeleteThis)(HandleRefObject_140c83b30* self); };
    VTable* vtable;
    long refCount;
};

struct Actor_140c83b30 {
    bool IsPlayerRef() const { return this == TESObjectREFR_pPlayerRefr; }
    ActorHandle_140c83b30 Actor_GetActorHandle();   // Actor::GetActorHandle
    void** vtable;
    uint64_t unk08, unk10, unk18;
    HandleRefObject_140c83b30 handleRef;  // +0x20
    uint64_t unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128;
    uint32_t flags;                       // +0x130
};

struct CheckTargetArgs_140c83b30 {
    MagicTarget_140c83b30* target;
    Actor_140c83b30* caster;
};

struct NiPointer_140c83b30 {
    Actor_140c83b30* m_pObject;
    NiPointer_140c83b30() : m_pObject(0) {}
    operator Actor_140c83b30*() const { return m_pObject; }
};

typedef bool (*IsDead_140c83b30)(Actor_140c83b30* self, bool arg);

extern ActorHandle_140c83b30 BSUntypedPointerHandle_hNull;   // the invalid handle
extern Actor_140c83b30* TESObjectREFR_pPlayerRefr;        // the player

Actor_140c83b30* MagicTarget_GetTargetAsActor(MagicTarget_140c83b30* target);                 // MagicTarget::GetTargetAsActor
bool BSPointerHandleManagerInterface_GetSmartPointer(const ActorHandle_140c83b30& handle, NiPointer_140c83b30& out); // GetSmartPointer
bool Actor_GetEssential(Actor_140c83b30* actor, bool arg);                           // Actor::GetEssential
int Actor_GetSoulLevel(Actor_140c83b30* actor);                                      // Actor::GetSoulLevel

bool SoulTrapEffect_CheckTarget(CheckTargetArgs_140c83b30* args)
{
    Actor_140c83b30* target = args->target ? MagicTarget_GetTargetAsActor(args->target) : 0;
    ActorHandle_140c83b30 casterHandle = args->caster ? ActorHandle_140c83b30(args->caster->Actor_GetActorHandle()) : BSUntypedPointerHandle_hNull;

    NiPointer_140c83b30 found;
    BSPointerHandleManagerInterface_GetSmartPointer(casterHandle, found);
    NiPointer_140c83b30 caster = found;

    bool result = target != 0
        && caster != 0
        && target != TESObjectREFR_pPlayerRefr
        && !((IsDead_140c83b30)target->vtable[0xc0])(target, false)
        && (target->flags & 0x1e0000) != 0x20000
        && !Actor_GetEssential(target, !caster.m_pObject->IsPlayerRef())
        && Actor_GetSoulLevel(target) != 0;

    if (caster != 0) {
        HandleRefObject_140c83b30* ref = &caster.m_pObject->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->vtable->DeleteThis(ref);
    }

    return result;
}
}   // namespace f4m_140c83b30

// @f4 0x140c83c30
// SoulTrapEffect::Update   soultrapeffect.cpp:37
namespace f4m_140c83c40 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x38];
    int m38;
    uint8_t pad3c[0x1c];
    void* m58;
};

struct Object2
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
    virtual unsigned char vf192(int);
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
    virtual unsigned char vf192(int);
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* ActiveEffect_Dispel(void*, int);
Object2* MagicTarget_GetTargetAsActor(void*);

void SoulTrapEffect_Update(Object* apArg1, float delta)
{
    void* tmp;
    int tmp2;
    Object4* value10;
    Object2* result;
    int value3;
    void* result2;
    void* value8;
    Object3* value5;
    unsigned char result3;
    unsigned char result4;
    void* result5;
    Object5* sub;
    long result6;
    void* result7;
    Object2* value2;
    if (apArg1->m58 != 0)
    {
        result = (Object2*)MagicTarget_GetTargetAsActor(apArg1->m58);
        value2 = result;
    }
    else
    {
        value2 = 0;
    }
    tmp2 = apArg1->m38;
    value3 = apArg1->m38;
    tmp = 0;
    result2 = BSPointerHandleManagerInterface_GetSmartPointer(&tmp2, &tmp);
    value8 = tmp;
    if (value2 != 0)
    {
        value5 = (Object3*)tmp;
        result3 = value2->vf192(0);
        if (result3 == 0 && value5 != 0)
        {
            result4 = value5->vf192(0);
            if (result4 == 0)
            {
                value10 = (Object4*)value5;
                goto L_83;
            }
        }
        value8 = value5;
    }
    result5 = ActiveEffect_Dispel(apArg1, 0);
    value10 = (Object4*)value8;
L_83: ;
    if (value10 != 0)
    {
        sub = (Object5*)&value10->m20;
        result6 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result6 - 1) & 0x3ff) == 0)
        {
            result7 = sub->vf1();
        }
    }
}
}   // namespace f4m_140c83c40

// @f4 0x140c83cf0
// SoulTrapEffect::Finish   soultrapeffect.cpp:50
namespace f4m_140c83d00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    int m38; // +0x38
    uint8_t pad3c[0x1c];
    void* m58; // +0x58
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


void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* MagicTarget_GetTargetAsActor(void*);
void* Actor_TrapSoul(void*, void*);

void SoulTrapEffect_Finish(Object* apArg1)
{
    void* tmp;
    int tmp2;
    void* value2;
    if (apArg1->m58 != 0)
    {
        void* result = MagicTarget_GetTargetAsActor(apArg1->m58);
        value2 = result;
    }
    else
    {
        value2 = 0;
    }
    tmp2 = apArg1->m38;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&tmp2, &tmp);
    void* value11 = tmp;
    if (tmp != 0)
    {
        Object2* value7 = (Object2*)tmp;
        if (value2 != 0)
        {
            void* value5 = tmp;
            Actor_TrapSoul(tmp, value2);
            value7 = (Object2*)value5;
        }
        Object3* sub = (Object3*)&value7->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value11 = value7;
    }
}
}   // namespace f4m_140c83d00

// @f4 0x140c83d90
// <lambda_801d60e23ee45dcb5d4279cdca948df9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c83da0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_801d60e2_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c83da0

// @f4 0x140c83e10
// <lambda_e96c2e6e17b9e04e5c69f612c5fe784d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c83e20 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e96c2e6e_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c83e20

// @f4 0x140c83ea0
// <lambda_22611a03f5067aeb1b6f9e2d9bc00385>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c83eb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_22611a03_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c83eb0

// @f4 0x140c83ef0
// <lambda_22611a03f5067aeb1b6f9e2d9bc00385>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c83f00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_22611a03(ManagedObject* const& object)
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
}   // namespace f4m_140c83f00

// @f4 0x140c83f70
// <lambda_6d1ff493a91805dadc896d2560ad1ee0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c83f80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_6d1ff493_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c83f80

// @f4 0x140c83f90
// <lambda_6d1ff493a91805dadc896d2560ad1ee0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c83fa0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_6d1ff493(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c83fa0

// @f4 0x140c83fc0
// SoulTrapEffect::SoulTrapEffect   soultrapeffect.h:37
namespace f4m_140c83fd0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void ActiveEffect_ctor(ConstructedObject* object);

extern const char DAT_142d324a8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* SoulTrapEffect_ctor(ConstructedObject* object)
{
    ActiveEffect_ctor(object);
    object->vtable = &DAT_142d324a8;
    return object;
}
}   // namespace f4m_140c83fd0

// @f4 0x140c84000
// SoulTrapEffect::`scalar deleting destructor'
namespace f4m_140c84010 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class SoulTrapEffect;

void ActiveEffect_dtor(SoulTrapEffect* object);  // SoulTrapEffect's destructor

// src: RTTI (slot 0 of SoulTrapEffect's vtable, .?AVSoulTrapEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SoulTrapEffect* object, unsigned int flags)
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
}   // namespace f4m_140c84010

// @f4 0x142a986f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a98700 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a98700

// @f4 0x142a98720
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a98730 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a98730

// @f4 0x142a98730
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a98740 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a98740

// @f4 0x142a98740
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a98750 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a98750

// @f4 0x142a98750
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a98760 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a98760

// @f4 0x142a98760
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a98770 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a98770

// @f4 0x142a98780
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a98790 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a98790

// @f4 0x142a987a0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a987b0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a987b0

// @f4 0x142a987b0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a987c0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a987c0

// @f4 0x142a987d0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a987e0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a987e0

// @f4 0x142a987f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a98800 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a98800

// @f4 0x142a98810
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a98820 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a98820

// @f4 0x142a98830
// `anonymous namespace'::`dynamic initializer for 'soultrapRegistrar''   soultrapeffect.cpp:30
namespace f4m_142a98840 {
extern unsigned char DAT_145a6ae40[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void SoulTrapEffect_Instantiate();
void SoulTrapEffect_CheckTarget();

void init_soultrapRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6ae40, 23, SoulTrapEffect_Instantiate, 0, SoulTrapEffect_CheckTarget);
}
}   // namespace f4m_142a98840

// @f4 0x142a98860
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a98870 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6ae64;
extern float DAT_145a6ae68;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6ae64 = fBS2HkScaleSC_f;
	DAT_145a6ae68 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a98870

// @f4 0x142a98890
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a988a0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6ae54;
extern float DAT_145a6ae58;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6ae54 = fHk2BSScaleSC;
	DAT_145a6ae58 = fHk2BSScaleSC;
}
}   // namespace f4m_142a988a0

// @f4 0x142bd6070
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd6080 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bd6080() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd6080

// @f4 0x142bd60d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd60e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd60e0

// @f4 0x142bd60e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd60f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd60f0

// @f4 0x142bd60f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd6100 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd6100
