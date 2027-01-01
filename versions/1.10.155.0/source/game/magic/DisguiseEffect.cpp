#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x140c5b1f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c5b200 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5b200

// @f4 0x140c5b240
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c5b250 {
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
}   // namespace f4m_140c5b250

// @f4 0x140c5b290
// DisguiseEffect::EvaluateActiveStatus   disguiseeffect.cpp:110
namespace f4m_140c5b2a0 {
// src: PC_PDB_2019 0x140c5b2a0

class DisguiseEffect;

class EffectListener
{
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void OnActiveStatusChanged(DisguiseEffect* apEffect);   // 11
};

struct EFFECT_STATUS
{
    unsigned int uiStatus : 15;          // 0x00  bits 0-14
    unsigned int bInactive : 1;          // bit 15
    unsigned int uiStatus2 : 16;         // bits 16-31
};

class ActiveEffect
{
public:
    virtual void Unused00();                                             // 0
    virtual void Unused01();                                             // 1
    virtual void Unused02();                                             // 2
    virtual void Unused03();                                             // 3
    virtual void Unused04();                                             // 4
    virtual void Unused05();                                             // 5
    virtual void Unused06();                                             // 6
    virtual void EvaluateActiveStatus(float afTimeDelta, bool abForceUpdate);   // 7

    uint8_t pad08[0x50];                 // 0x08
    EffectListener* pListener;           // 0x58
    uint8_t pad60[0x24];                 // 0x60
    EFFECT_STATUS status;                // 0x84
};

class DisguiseEffect : public ActiveEffect
{
public:
    virtual void EvaluateActiveStatus(float afTimeDelta, bool abForceUpdate);

    uint8_t pad88[0x10];                 // 0x88
    int eState;                          // 0x98
};

void DisguiseEffect::EvaluateActiveStatus(float afTimeDelta, bool abForceUpdate)
{
    bool bWasActive = !status.bInactive;

    ActiveEffect::EvaluateActiveStatus(afTimeDelta, abForceUpdate);

    bool bIsActive = !status.bInactive;
    if (bIsActive && eState == 2)
        status.bInactive = false;
    else
        status.bInactive = true;

    bool bNowActive = !status.bInactive;
    if (pListener != 0 && bNowActive != bWasActive)
        pListener->OnActiveStatusChanged(this);
}
}   // namespace f4m_140c5b2a0

// @f4 0x140c5b320
// DisguiseEffect::SaveGame   disguiseeffect.cpp:126
namespace f4m_140c5b330 {
// Saves the effect as any active effect, then the value at +0x98.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSSaveFormBuffer)
class BGSSaveFormBuffer
{
public:
    void BGSSaveGameBuffer_SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t option);   // writes data
};

// src: RTTI (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    void ActiveEffect_SaveGame(BGSSaveFormBuffer* buffer) const;   // the active effect's own SaveGame
};

// src: RTTI (DisguiseEffect); the value is named by its offset
class DisguiseEffect : public ActiveEffect
{
public:
    void DisguiseEffect_SaveGame(BGSSaveFormBuffer* buffer) const;   // SaveGame

    unsigned char unknown008[0x90];
    uint32_t unknown098;   // 098
};

void DisguiseEffect::DisguiseEffect_SaveGame(BGSSaveFormBuffer* buffer) const
{
    ActiveEffect::ActiveEffect_SaveGame(buffer);
    buffer->BGSSaveGameBuffer_SaveDataEndian(&unknown098, 4, 4, 0);
}
}   // namespace f4m_140c5b330

// @f4 0x140c5b370
// DisguiseEffect::LoadGame   disguiseeffect.cpp:134
namespace f4m_140c5b380 {
struct Object;

struct Member98_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x98];
	Member98_Object k98;
};

void ActiveEffect_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void DisguiseEffect_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	ActiveEffect_LoadGame();
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k98, 4, 4);
}
}   // namespace f4m_140c5b380

// @f4 0x140c5b3b0
// DisguiseEffect::FinishLoadGame   disguiseeffect.cpp:142
namespace f4m_140c5b3c0 {
void ActiveEffect_FinishLoadGame();
void DisguiseEffect_InitiateDetectionCheck(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void DisguiseEffect_FinishLoadGame(char* arg0)
{
    ActiveEffect_FinishLoadGame();
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x98));
    if (value2 <= 1) {
        DisguiseEffect_InitiateDetectionCheck(arg0);
    }
}
}   // namespace f4m_140c5b3c0

// @f4 0x140c5b3e0
// DisguiseEffect::InitiateDetectionCheck   disguiseeffect.cpp:210
namespace f4m_140c5b3f0 {
struct Object;
class Result2;
struct Local8;
struct Result5;

struct Object
{
	char pad00[0x48];
	unsigned __int64 u48;
	unsigned __int64 u50;
	char pad58[0x40];
	unsigned int u98;
};

class Result2
{

public:
	virtual void V0();
	virtual void V1();
	volatile long u8;
	char pad0c[0x24];
	unsigned __int64 u30;
};

struct Local8
{
	unsigned __int64 u0;
};

struct Member110_Result5
{
	char data[0x8];
};

struct Result5
{
	char pad00[0x110];
	Member110_Result5 k110;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 DAT_1458cee98;
extern unsigned __int64 pPlayer;
void MemoryManager_UpdateInitState(void*, void*);
Result2* DisguiseEffect_DetectionChecker_ctor(unsigned __int64, Object*);
void ProcessLists_ForHighProcessArray(unsigned __int64, void*);
void DetectionCollector_Start(Result2*);
Result5* PlayerCharacter_GetAssumedIdentity(unsigned __int64);
void MagicTarget_Dispel(void*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char);

void DisguiseEffect_InitiateDetectionCheck(Object* apThis)
{
	Local8 kLocal8;
	apThis->u98 = 0;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x40, 0, false);
	Result2* v0;
	if (r1)
	{
	Result2* r2 = DisguiseEffect_DetectionChecker_ctor(r1, apThis);
	if (r2)
	{
	_InterlockedIncrement(&r2->u8);
	}
	v0 = (Result2*)r2;
	}
	else
	{
	v0 = 0;
	}
	unsigned __int64 v1 = DAT_1458cee98;
	kLocal8.u0 = (unsigned __int64)v0;
	ProcessLists_ForHighProcessArray(v1, &kLocal8);
	DetectionCollector_Start(v0);
	v0->u30 = 0;
	Result5* r5 = PlayerCharacter_GetAssumedIdentity(pPlayer);
	if (r5)
	{
	MagicTarget_Dispel(&r5->k110, apThis->u50, apThis->u48, pPlayer, 0);
	}
	if (!apThis->u98)
	{
	apThis->u98 = 1;
	}
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V1();
	}
}
}   // namespace f4m_140c5b3f0

// @f4 0x140c5b4e0
// DisguiseEffect::Instantiate   disguiseeffect.cpp:154
namespace f4m_140c5b4f0 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142d2ec18[];
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall ActiveEffect_ctor(void* mem, void* a, void* b, void* c);
void __fastcall DisguiseEffect_InitiateDetectionCheck(void* obj);
}

struct AutoTag_140c5b4f0 {
    uint32_t prev;
    AutoTag_140c5b4f0(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~AutoTag_140c5b4f0() { etMemContextS = prev; }
};

struct Effect_140c5b4f0 {
    void* vtbl;
    uint8_t pad08[0x90];
    uint32_t f98;
};

// Allocates, constructs, and initializes an active effect instance under guarded TLS tag 0x5c.
// src: PC_PDB_2019 0x140c5b4f0
void* CreateEffect_140c5b4f0(void* a, void* b, void* c) {
    AutoTag_140c5b4f0 guard(0x5c);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Effect_140c5b4f0* obj = reinterpret_cast<Effect_140c5b4f0*>(MemoryManager_Allocate(DAT_1438cc980, 0xa0, 0, false));
    if (obj) {
        ActiveEffect_ctor(obj, a, b, c);
        obj->f98 = 0;
        obj->vtbl = DAT_142d2ec18;
    } else {
        obj = 0;
    }
    DisguiseEffect_InitiateDetectionCheck(obj);
    return obj;
}
}   // namespace f4m_140c5b4f0

// @f4 0x140c5b6a0
// DisguiseEffect::DetectionChecker::DetectionChecker   disguiseeffect.cpp:248
namespace f4m_140c5b6b0 {
extern "C" void DetectionCollector_ctor(void* self, int a);
extern "C" void* MagicTarget_GetTargetAsActor(void* self);
extern "C" void BSPointerHandleManagerInterface_CreateHandle(void* out, void* self);
extern "C" void* DAT_142d2ebd8;
extern "C" uint32_t BSUntypedPointerHandle_hNull;

struct Cls_140c5b6b0 {
    void* vftable;
    uint8_t unk08[0x28];
    void* unk30;
    uint32_t unk38;
};

extern "C" Cls_140c5b6b0* DisguiseEffect_DetectionChecker_ctor(Cls_140c5b6b0* self, void* arg)
{
    DetectionCollector_ctor(self, 8);
    self->unk30 = arg;
    self->vftable = &DAT_142d2ebd8;
    self->unk38 = 0;
    if (arg != nullptr) {
        void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg) + 0x58);
        if (rcx != nullptr) {
            void* rax = MagicTarget_GetTargetAsActor(rcx);
            if (rax != nullptr && (*(reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax) + 0x28)) & 0x3ff) == 0) {
                self->unk38 = BSUntypedPointerHandle_hNull;
                return self;
            }
            uint32_t out;
            BSPointerHandleManagerInterface_CreateHandle(&out, rax);
            self->unk38 = out;
        }
    }
    return self;
}
}   // namespace f4m_140c5b6b0

// @f4 0x140c5b730
// DisguiseEffect::DetectionChecker::DetectionFinished   disguiseeffect.cpp:256
namespace f4m_140c5b740 {
struct DetectionChecker;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct DetectionChecker
{
    uint8_t pad0[0x2c];
    unsigned int m2c; // +0x2c
    Object5* m30; // +0x30
    unsigned char m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    uint8_t pad0[0x48];
    Object6* m48; // +0x48
    uint8_t pad50[0x48];
    int m98; // +0x98
};

struct Object6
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
    virtual int vf103();
};


extern void* pPlayer;
void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* ActiveEffect_Dispel(void*, int);
void* MagicTarget_FindEffect(void*, int, unsigned char);
void PlayerCharacter_PlayMagicFailureSound(void*, int);

void DisguiseEffect_DetectionChecker_DetectionFinished(DetectionChecker* apThis)
{
    {
        Object2* tmp;
        if (apThis->m30 == 0)
        {
            tmp = 0;
            BSPointerHandleManagerInterface_GetSmartPointer(&apThis->m38, &tmp);
            void* value7 = tmp;
            if (tmp != 0)
            {
                Object3* value2 = (Object3*)tmp;
                void* result2 = MagicTarget_FindEffect(&tmp->m110, 0x2c, 1);
                apThis->m30 = (Object5*)result2;
                Object4* sub = (Object4*)&value2->m20;
                long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
                if (((result3 - 1) & 0x3ff) == 0)
                {
                    sub->vf1();
                }
                value7 = value2;
            }
        }
    }
    if (apThis->m30 != 0)
    {
        if ((((uint8_t)(apThis->m2c >> 2) & 1)) != 0)
        {
            if (apThis->m30->m98 == 1)
            {
                ActiveEffect_Dispel(apThis->m30, 0);
            }
            apThis->m30->m98 = 3;
            void* value10 = pPlayer;
            int result6 = apThis->m30->m48->vf103();
            PlayerCharacter_PlayMagicFailureSound(value10, result6);
            return;
        }
        apThis->m30->m98 = 2;
    }
}
}   // namespace f4m_140c5b740

// @f4 0x140c5b810
// DisguiseEffect::InitiatePlayerDetectionFunctor::operator()   disguiseeffect.cpp:298
namespace f4m_140c5b820 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* self, void** out);
extern "C" void Actor_AddDetectionListener(void* self, void* a, void* b, int c);
extern "C" void* pPlayer;

struct Cls_140c5b820 {
    void* unk00;
};

struct RefCounted_140c5b820 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool DisguiseEffect_InitiatePlayerDetectionFunctor_op_call(Cls_140c5b820* self, void* obj)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(obj, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(ptr);
        bool r = reinterpret_cast<bool(*)(void*, int)>(vtbl[0xc0])(ptr, 0);
        if (!r) {
            Actor_AddDetectionListener(ptr, pPlayer, self->unk00, 3);
        }
        RefCounted_140c5b820* rc = reinterpret_cast<RefCounted_140c5b820*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl2 = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
        }
    }
    return true;
}
}   // namespace f4m_140c5b820

// @f4 0x140c5b8a0
// DisguiseEffect::Start   disguiseeffect.cpp:183
namespace f4m_140c5b8b0 {
extern "C" void* MagicTarget_GetTargetAsActor(void* self);
extern "C" void PlayerCharacter_SetAssumedIdentity(void* a, void* b);
extern "C" bool Actor_IsInCombatWithActor(void* self, void* a);
extern "C" void* pPlayer;

struct Cls_140c5b8b0 {
    uint8_t unk00[0x58];
    void* unk58;
};

extern "C" void DisguiseEffect_Start(Cls_140c5b8b0* self)
{
    void* rcx = self->unk58;
    if (rcx == nullptr) {
        return;
    }
    void* rbx = MagicTarget_GetTargetAsActor(rcx);
    if (rbx == nullptr) {
        return;
    }
    PlayerCharacter_SetAssumedIdentity(pPlayer, rbx);
    if (!Actor_IsInCombatWithActor(rbx, pPlayer)) {
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(rbx);
    reinterpret_cast<void(*)(void*)>(vtbl[0x100])(rbx);
}
}   // namespace f4m_140c5b8b0

// @f4 0x140c5b910
// DisguiseEffect::Finish   disguiseeffect.cpp:200
namespace f4m_140c5b920 {
uint64_t MagicTarget_GetTargetAsActor(uint64_t);
uint64_t PlayerCharacter_ClearAssumedIdentity(uint64_t, uint64_t);

extern uint64_t pPlayer;

void DisguiseEffect_Finish(uint64_t arg1)
{
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    if (!(value41 == 0)) {
        const uint64_t value181 = pPlayer;
        const uint64_t callResult251 = MagicTarget_GetTargetAsActor(value41);
        PlayerCharacter_ClearAssumedIdentity(value181, callResult251);
    }
}
}   // namespace f4m_140c5b920

// @f4 0x140c5b970
// <lambda_fa607854cb150418e8faa4fe8d020bc0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c5b980 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_fa607854_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5b980

// @f4 0x140c5b9f0
// <lambda_ae603fb197b26b645079f0d74d67b069>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c5ba00 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ae603fb1_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5ba00

// @f4 0x140c5ba70
// <lambda_9ef6b57886aebf1955a521f7832ae31e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c5ba80 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_9ef6b578_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5ba80

// @f4 0x140c5bb00
// <lambda_0cb161a937aa57c7a15fb37491f37659>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c5bb10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0cb161a9_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c5bb10

// @f4 0x140c5bb50
// <lambda_0cb161a937aa57c7a15fb37491f37659>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c5bb60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0cb161a9(ManagedObject* const& object)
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
}   // namespace f4m_140c5bb60

// @f4 0x140c5bbd0
// <lambda_77bbf3150a81dd4ed03f27ac885ef6af>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c5bbe0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_77bbf315_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c5bbe0

// @f4 0x140c5bbf0
// <lambda_77bbf3150a81dd4ed03f27ac885ef6af>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c5bc00 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_77bbf315(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c5bc00

// @f4 0x140c5bc20
// <lambda_2b5345640b131663de2527eab4a27512>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c5bc30 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* DAT_1458cd0a0;
void BSResource_EntryDBBase_ForceLoadEntry(AssetRegistry* registry, Asset* asset);

bool lambda_2b534564_op_call(const void*, Asset* const& entry)
{
    Asset* asset = entry;
    AssetManager* manager = DAT_1458cd0a0;
    const uint32_t kindMask = 0x70000000u;
    const uint32_t kind = asset->referenceState & kindMask;
    // The first two reference states can be registered.
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace f4m_140c5bc30

// @f4 0x140c5bc70
// <lambda_2b5345640b131663de2527eab4a27512>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c5bc80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2b534564(ManagedObject* const& object)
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
}   // namespace f4m_140c5bc80

// @f4 0x140c5bdb0
// DisguiseEffect::DisguiseEffect   disguiseeffect.cpp:48
namespace f4m_140c5bdc0 {
// The constructor of DisguiseEffect: builds the base part, sets its own vtable and clears the 32-bit value at +0x98.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x140c4e360, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base_140c5bdc0 {
public:
    Base_140c5bdc0() { ActiveEffect_ctor(); }
    virtual ~Base_140c5bdc0();

    void ActiveEffect_ctor();  // the base part's constructor body

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
};

// src: RTTI
class DisguiseEffect : public Base_140c5bdc0 {
public:
    DisguiseEffect();
    virtual ~DisguiseEffect();

    uint32_t value;  // 98
};

DisguiseEffect::DisguiseEffect() : value(0)
{
}
}   // namespace f4m_140c5bdc0

// @f4 0x140c5be50
// DisguiseEffect::DetectionChecker::`scalar deleting destructor'
namespace f4m_140c5be60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void DetectionCollector_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* DisguiseEffect_DetectionChecker_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    DetectionCollector_dtor(apArg1, apArg2);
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
}   // namespace f4m_140c5be60

// @f4 0x140c5beb0
// DisguiseEffect::`scalar deleting destructor'
namespace f4m_140c5bec0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class DisguiseEffect;

void ActiveEffect_dtor(DisguiseEffect* object);  // DisguiseEffect's destructor

// src: RTTI (slot 0 of DisguiseEffect's vtable, .?AVDisguiseEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DisguiseEffect* object, unsigned int flags)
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
}   // namespace f4m_140c5bec0

// @f4 0x140c5bf20
// DetectionListener::DetectionListenerRemoved   detectionlistener.h:32
namespace f4m_140c5bf30 {
class DetectionListener;

// src: RTTI (slot 4 of DetectionListener's vtable, shared with 3 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void DetectionListener_DetectionListenerRemoved(DetectionListener* object)
{
}
}   // namespace f4m_140c5bf30

// @f4 0x140c5bf30
// DisguiseEffect::DetectionChecker::InvalidateStoredEffect   disguiseeffect.cpp:68
namespace f4m_140c5bf40 {
// DisguiseEffect_DetectionChecker_InvalidateStoredEffect: clears the pointer at +0x30.
// src: reasoned (name unknown)
struct Object_140c5bf40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    void*    value;  // 30

    void DisguiseEffect_DetectionChecker_InvalidateStoredEffect();
};

void Object_140c5bf40::DisguiseEffect_DetectionChecker_InvalidateStoredEffect()
{
    value = 0;
}
}   // namespace f4m_140c5bf40

// @f4 0x140c5bf40
// DetectionCollector::QFlag   detectionlistener.h:55
namespace f4m_140c5bf50 {
struct Record_140c5bf50
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
};
bool DetectionCollector_QFlag(const Record_140c5bf50* record, unsigned int mask)
{
    return (record->unk2c & mask) != 0;
}
}   // namespace f4m_140c5bf50

// @f4 0x140c5bf50
// NiPointer<DisguiseEffect::DetectionChecker>::Release   nismartpointer.h:82
namespace f4m_140c5bf60 {
// NiPointer_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_140c5bf60 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_140c5bf60 {
    uint64_t unk00;  // 00

    void NiPointer_Release(Inner_140c5bf60* a_object);
};

void Object_140c5bf60::NiPointer_Release(Inner_140c5bf60* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_140c5bf60

// @f4 0x142a95820
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a95830 {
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
}   // namespace f4m_142a95830

// @f4 0x142a95850
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a95860 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a95860

// @f4 0x142a95860
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a95870 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a95870

// @f4 0x142a95870
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a95880 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a95880

// @f4 0x142a95880
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a95890 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a95890

// @f4 0x142a95890
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a958a0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a958a0

// @f4 0x142a958b0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a958c0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a958c0

// @f4 0x142a958d0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a958e0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a958e0

// @f4 0x142a958e0
// `anonymous namespace'::`dynamic initializer for 'disguiseRegistrar''   disguiseeffect.cpp:99
namespace f4m_142a958f0 {
extern unsigned char DAT_145a6a230[];

void DisguiseEffect_Instantiate();
void DisguiseEffect_CheckTarget();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_disguiseRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a230, 44, DisguiseEffect_Instantiate, 0, DisguiseEffect_CheckTarget);
}
}   // namespace f4m_142a958f0

// @f4 0x142a95910
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a95920 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a95920

// @f4 0x142a95930
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a95940 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a95940

// @f4 0x142a95950
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a95960 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a95960

// @f4 0x142a95970
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a95980 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a95980

// @f4 0x142a95990
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a959a0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6a254;
extern float DAT_145a6a258;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6a254 = fBS2HkScaleSC_f;
	DAT_145a6a258 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a959a0

// @f4 0x142a959c0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a959d0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6a244;
extern float DAT_145a6a248;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6a244 = fHk2BSScaleSC;
	DAT_145a6a248 = fHk2BSScaleSC;
}
}   // namespace f4m_142a959d0

// @f4 0x142bd4ec0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd4ed0 {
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
void DestroyNiPtrArray_142bd4ed0() {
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
}   // namespace f4m_142bd4ed0

// @f4 0x142bd4f20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd4f30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd4f30

// @f4 0x142bd4f30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd4f40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd4f40

// @f4 0x142bd4f40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd4f50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd4f50
