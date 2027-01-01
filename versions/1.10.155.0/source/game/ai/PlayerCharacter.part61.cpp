#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <time.h>
#include <xmmintrin.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include <new>
#include <stddef.h>
#include <emmintrin.h>
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "BSTArray_inst.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "Setting.h"
#include "BSFixedString.h"
#include "Actor.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <float.h>
#include <cstdint>
#include <atomic>
#include "BSScrapArray.h"
#include "BSTSmallArrayHeapAllocator_16.h"
#include "hkPlanarPrelude.h"
#include "BSSimpleList.h"
#include "BaseFormComponent.h"
#include "hkMultiMap.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140e95890
// time   time.inl:132
namespace f4m_140e958a0 {
// The linker folds every out-of-line copy of the VC++ 2012 CRT inline
// time() to this one thunk, a tail call on the CRT's _time64 entry.

__time64_t time_f(__time64_t *timer)
{
    return _time64(timer);
}
}   // namespace f4m_140e958a0

// @f4 0x140e99460
// PlayerCharacter::CreateJunkContainer   playercharacter.cpp:1183
namespace f4m_140e99470 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool a);
extern "C" void* TESObjectREFR_ctor(void* self);
extern "C" void TESForm_SetTemporary(void* self);
extern "C" void TESObjectREFR_MakeInventoryChanges(void* self);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" void* pDefLootBag;

struct Cls_140e99470 {
    uint8_t unk00[0xd80];
    void* unk_d80;
};

extern "C" void PlayerCharacter_CreateJunkContainer(Cls_140e99470* self)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x110, 0x10, true);
    void* obj;
    if (mem != nullptr) {
        obj = TESObjectREFR_ctor(mem);
    } else {
        obj = nullptr;
    }
    self->unk_d80 = obj;
    void** vtbl = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, uint32_t, bool)>(vtbl[0x41])(obj, 0x295, true);
    void* p = self->unk_d80;
    void** vtbl2 = *reinterpret_cast<void***>(p);
    reinterpret_cast<void(*)(void*, void*)>(vtbl2[0xaa])(p, pDefLootBag);
    TESForm_SetTemporary(self->unk_d80);
    TESObjectREFR_MakeInventoryChanges(self->unk_d80);
}
}   // namespace f4m_140e99470

// @f4 0x140e99860
// PlayerCharacter::PassTime   playercharacter.cpp:13275
namespace f4m_140e99870 {
struct Sky140e99870 {
    uint8_t pad000[0x394];
    uint32_t flags;
};

class PlayerCharacter {
public:
    void PassTime(int aiHours, bool abAllowAutoSave);
    uint8_t pad000[0xb6c];
    uint32_t sleepState;
    bool IsSleeping() const { if (sleepState) return true; return false; }
};

extern uint8_t DAT_1437825e0;
extern uint8_t DAT_1437825c8;
extern uint8_t bSaveOnWait;
extern uint8_t bSaveOnRest;
extern PlayerCharacter* pPlayer_f;

extern "C" void SettingHandlerMap_SettingUpdated(void* setting);
extern "C" void PlayerCharacter_Wait(PlayerCharacter* player, int hours);
extern "C" Sky140e99870* Sky_GetInstance();
extern "C" void PlayerCharacter_PlayerSleep(PlayerCharacter* player);

// src: PC_PDB_2019 0x140e99870
void PlayerCharacter::PassTime(int hours, bool allowAutoSave)
{
    PlayerCharacter* player = this;
    uint8_t savedWait = DAT_1437825e0;
    uint8_t savedRest = DAT_1437825c8;

    if (!allowAutoSave) {
        DAT_1437825e0 = 0;
        SettingHandlerMap_SettingUpdated(&bSaveOnWait);
        DAT_1437825c8 = 0;
        SettingHandlerMap_SettingUpdated(&bSaveOnRest);
    }

    PlayerCharacter_Wait(player, hours);

    DAT_1437825e0 = savedWait;
    SettingHandlerMap_SettingUpdated(&bSaveOnWait);
    DAT_1437825c8 = savedRest;
    SettingHandlerMap_SettingUpdated(&bSaveOnRest);

    Sky140e99870* sky = Sky_GetInstance();
    sky->flags &= ~0x20u;

    while (player->IsSleeping()) {
        PlayerCharacter_PlayerSleep(pPlayer_f);
    }
    sky = Sky_GetInstance();
    sky->flags |= 0x20u;
}
}   // namespace f4m_140e99870

// @f4 0x140e99930
// PlayerCharacter::HideShield   playercharacter.cpp:14613
namespace f4m_140e99940 {
struct TESForm
{
    char pad0[0x1a];
    unsigned char cFormType;
};

struct BGSObjectInstance
{
    TESForm* pObject;            // +0  // src: PDB 1.10.155
};

struct NiPointerAV
{
    NiAVObject* pObject;         // +0  // src: PDB 1.10.155
};

struct BIPOBJECT
{
    BGSObjectInstance Parent;    // +0
    char pad0[0x28];             // +8
    NiPointerAV spPartClone;     // +0x30
    char pad1[0x20];             // +0x38
};

struct BipedAnim
{
    volatile long refCount;      // BSIntrusiveRefCounted, +0  // src: PDB 1.10.155
    char pad0[4];
    void* pRoot;                 // +8  // src: PDB 1.10.155
    BIPOBJECT object[44];        // +0x10  // src: PDB 1.10.155
};

struct BipedSmartPtr
{
    BipedAnim* pPtr;
};

struct PlayerCharacter
{
    char pad0[0x134];
    unsigned int nWeaponState; // +0x134  // src: PDB 1.10.155
    void HideShield();
};

typedef BipedSmartPtr* (__fastcall *GetBipedFn)(void* self, bool firstPerson);
typedef void (__fastcall *SetAppCulledFn)(NiAVObject* self, bool culled);

struct PlayerCharacterVtbl
{
    void* pad0[0x508 / 8];
    GetBipedFn GetBiped;         // +0x508  // src: PDB 1.10.155
};

struct NiAVObjectVtbl
{
    void* pad0[0x168 / 8];
    SetAppCulledFn SetAppCulled; // +0x168  // src: PDB 1.10.155
};

extern "C" int TESObjectREFR_GetShieldObject(PlayerCharacter* self);
extern "C" void BipedAnim_dtor(BipedAnim* self);
extern "C" void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);
extern "C" void MemoryManager_Deallocate(void* buffer, void* ptr, bool freeMem);

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

static __forceinline bool AddRef(BipedAnim* biped)
{
    _InterlockedIncrement(&biped->refCount);
    return biped != nullptr;
}

static __forceinline void CullPart(TESForm* parent, NiAVObject* part)
{
    if (parent != nullptr)
    {
        unsigned char formType = parent->cFormType;
        if (formType == 29 || formType == 34)
            (*(NiAVObjectVtbl**)part)->SetAppCulled(part, true);
    }
}

static __forceinline BipedSmartPtr* GetBipedSmart(PlayerCharacter* self, bool firstPerson)
{
    return ((PlayerCharacterVtbl*)*(void**)self)->GetBiped(self, firstPerson);
}

static __forceinline BipedAnim* GetBipedPtr(PlayerCharacter* self, bool firstPerson)
{
    return GetBipedSmart(self, firstPerson)->pPtr;
}

static __forceinline void ReleaseBiped(BipedAnim* biped)
{
    BipedAnim_dtor(biped);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, biped, false);
}

void PlayerCharacter::HideShield() // src: PC_PDB_2019 0x140e99940
{
    int weaponState = (int)((nWeaponState >> 1) & 7);
    if (weaponState < 3)
        return;

    int shieldObject = TESObjectREFR_GetShieldObject(this);
    BipedSmartPtr* smart = GetBipedSmart(this, false);
    BipedAnim* pPtr = smart->pPtr;
    if (smart->pPtr != nullptr)
        _InterlockedIncrement(&pPtr->refCount);
    if (pPtr != nullptr)
    {
        TESForm* parent;
        unsigned char formType;
        __int64 objectOffset = (__int64)shieldObject * sizeof(BIPOBJECT);
        NiAVObject* part = pPtr->object[shieldObject].spPartClone.pObject;
        if (part != nullptr)
        {
            parent = pPtr->object[shieldObject].Parent.pObject;
            if (parent != nullptr)
            {
                formType = parent->cFormType;
                if (formType == 29 || formType == 34)
                    (*(NiAVObjectVtbl**)part)->SetAppCulled(part, true);
            }
        }
    }

    BipedAnim* newBiped = GetBipedPtr(this, true);
    if (newBiped != pPtr)
    {
        BipedAnim* oldBiped = pPtr;
        pPtr = newBiped;
        if (pPtr != nullptr)
            _InterlockedIncrement(&pPtr->refCount);
        if (oldBiped != nullptr && _InterlockedDecrement(&oldBiped->refCount) == 0)
            ReleaseBiped(oldBiped);
    }

    if (pPtr != nullptr)
    {
        NiAVObject* part = pPtr->object[shieldObject].spPartClone.pObject;
        if (part != nullptr)
        {
            CullPart(pPtr->object[shieldObject].Parent.pObject, part);
        }
        if (_InterlockedDecrement(&pPtr->refCount) == 0)
            ReleaseBiped(pPtr);
    }
}
}   // namespace f4m_140e99940

// @f4 0x140e99c50
// PlayerCharacter::CheckGetAwayFromGuards   playercharacter.cpp:10382
namespace f4m_140e99c60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    void* m10;
    uint8_t pad18[0x2];
    unsigned short m1a;
};

struct Object2
{
    unsigned char m0;
};

struct Object3
{
    uint8_t pad0[0xdfe];
    unsigned char : 3;
    unsigned char mdfe_b3 : 1;
};

extern Object* __restrict DAT_1459d9dc8;
extern Object3* pPlayer_f;
int CombatingAGuardFunctor_op_call(Object2*, void*);
unsigned char CombatGroup_IsTarget(void*, void*);

void PlayerCharacter_CheckGetAwayFromGuards(void* apArg1)
{
    Object* value10 = DAT_1459d9dc8;
    int value11 = 1;
    Object2 ftor;
    ftor.m0 = 0;
    int cur = 0;
    if (cur < (&value10->m1a)[0])
    {
        do
        {
            if (value11 != 1)
            {
                break;
            }
            void* value7 = *(void**)((uint8_t*)value10->m10 + ((unsigned __int64)(unsigned int)cur) * 8);
            if (value7 != 0)
            {
                unsigned char result2 = CombatGroup_IsTarget(value7, apArg1);
                if (result2 != 0)
                {
                    value11 = CombatingAGuardFunctor_op_call(&ftor, value7);
                }
                else
                {
                    value11 = 1;
                }
            }
            else
            {
                value11 = 1;
            }
            cur = cur + 1;
        } while (((unsigned int)cur) < (&value10->m1a)[0]);
    }
    unsigned char value12 = ftor.m0;
    pPlayer_f->mdfe_b3 = value12;
}
}   // namespace f4m_140e99c60

// @f4 0x140e99d80
// PlayerCharacter::InitiateWalkThroughDoor   playercharacter.cpp:11312
namespace f4m_140e99d90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x88];
    unsigned char m88; // +0x88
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
    virtual void vf220();
    virtual void vf221();
    virtual void vf222();
    virtual void vf223();
    virtual void vf224();
    virtual void vf225();
    virtual void vf226();
    virtual void vf227();
    virtual void vf228();
    virtual void vf229();
    virtual void vf230();
    virtual void vf231();
    virtual void vf232();
    virtual void vf233();
    virtual void vf234();
    virtual void vf235();
    virtual void vf236();
    virtual void vf237();
    virtual void vf238();
    virtual void vf239();
    virtual void vf240();
    virtual void vf241();
    virtual void vf242();
    virtual void vf243();
    virtual void vf244();
    virtual void vf245();
    virtual void vf246();
    virtual void vf247();
    virtual void vf248();
    virtual void vf249();
    virtual void* vf250(Object4*, int, unsigned char, unsigned char);
    uint8_t pad8[0x2f8];
    void* m300; // +0x300
    uint8_t pad308[0xa28];
    void* md30; // +0xd30
    uint8_t padd38[0xc6];
    unsigned char mdfe; // +0xdfe
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

extern Object2* DAT_1459da218;
void* BGSOpenCloseForm_SetOpenState(void*, unsigned char, int);
void* TESObjectREFR_SetNoCollision(void*, unsigned char);
Object4* TESPackage_CreatePackage(int);
void* TESPackage_SetPackageLocation(Object4*, void*);
void* TESPackage_SetPackageTarget(Object4*, void*);
void* PackageLocation_ctor(void*);
void* PackageLocation_dtor(void*);
void* PackageLocation_SetLocType(void*, int);
void* PackageLocation_SetLocReference(void*, void*);
void* PackageTarget_ctor(void*);
void* PackageTarget_dtor(void*);
void* Actor_StopSprinting(void*);
Object* Actor_QMovementControllerNPC(void*);
void* AIProcess_ComputeLastTimeProcessed(void*);
void* AIProcess_ClearActionHeadTrackTarget(void*, void*, int);
void* AIProcess_SetRunOncePackage(void*, int, void*);
void* MovementControllerNPC_SetAIDriven(void*);

void PlayerCharacter_InitiateWalkThroughDoor(Object3* apArg1, void* apArg2)
{
    unsigned char tmp[32];
    unsigned char tmp2[24];
    if (apArg2 != 0)
    {
        Object* result = (Object*)Actor_QMovementControllerNPC(apArg1);
        MovementControllerNPC_SetAIDriven(result->m0);
        Actor_StopSprinting(apArg1);
        DAT_1459da218->m88 = 0;
        apArg1->mdfe |= 2;
        apArg1->md30 = apArg2;
        TESObjectREFR_SetNoCollision(apArg1, 1);
        BGSOpenCloseForm_SetOpenState(apArg1->md30, 1, 0);
        AIProcess_SetRunOncePackage(apArg1->m300, 0, apArg1);
        AIProcess_ClearActionHeadTrackTarget(apArg1->m300, apArg1, 0);
        Object4* result8 = (Object4*)TESPackage_CreatePackage(6);
        result8->m20 |= 6;
        PackageLocation_ctor(tmp);
        PackageLocation_SetLocType(tmp, 0);
        PackageLocation_SetLocReference(tmp, apArg2);
        TESPackage_SetPackageLocation(result8, tmp);
        PackageTarget_ctor(tmp2);
        TESPackage_SetPackageTarget(result8, tmp2);
        AIProcess_ComputeLastTimeProcessed(apArg1->m300);
        apArg1->vf250(result8, 0, 1, 0);
        PackageTarget_dtor(tmp2);
        PackageLocation_dtor(tmp);
    }
}
}   // namespace f4m_140e99d90

// @f4 0x140e9a170
// PlayerCharacter::InitiateCannibalPackage   playercharacter.cpp:11393
namespace f4m_140e9a180 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
};

struct Object2
{
    uint8_t pad0[0x88];
    unsigned char m88;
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
    virtual void vf220();
    virtual void vf221();
    virtual void vf222();
    virtual void vf223();
    virtual void vf224();
    virtual void vf225();
    virtual void vf226();
    virtual void vf227();
    virtual void vf228();
    virtual void vf229();
    virtual void vf230();
    virtual void vf231();
    virtual void vf232();
    virtual void vf233();
    virtual void vf234();
    virtual void vf235();
    virtual void vf236();
    virtual void vf237();
    virtual void vf238();
    virtual void vf239();
    virtual void vf240();
    virtual void vf241();
    virtual void vf242();
    virtual void vf243();
    virtual void vf244();
    virtual void vf245();
    virtual void vf246();
    virtual void vf247();
    virtual void vf248();
    virtual void vf249();
    virtual void vf250(Object5*, int, uint8_t, unsigned char);
    uint8_t pad8[0xc8];
    __m128 md0;
    uint8_t pad230[0x21e];
    void* __restrict m300;
    uint8_t pad308[0xaf6];
    unsigned char mdfe;
    void PlayerCharacter_InitiateCannibalPackage(Object4* apArg2);
};

struct Object4
{
    uint8_t pad0[0xd0];
    __m128 md0;
};

struct Object5
{
    uint8_t pad0[0x20];
    int m20;
    uint8_t pad24[0x1c];
    void* m40;
    uint8_t pad48[0x78];
    int32_t mc0;
};

struct StackObj30
{
    void* __restrict m0;
    float m8;
};

extern Object2* DAT_1459da218;
extern void* DAT_1458ceb28;
void* TESObjectREFR_DisableInputForPlayer(void*, const char*, int);
void* TESObjectREFR_GetHandle(void*, void*);
Object5* TESPackage_CreatePackage(int);
void* TESPackage_SetPackageLocation(Object5*, void*);
void* TESPackage_SetPackageTarget(Object5*, void*);
void* PackageLocation_ctor(void*);
void* PackageLocation_dtor(void*);
void* PackageLocation_SetLocType(void*, int);
void* PackageLocation_SetLocReference(void*, void*);
void* PackageTarget_ctor(void*);
void* PackageTarget_dtor(void*);
void* PackageTarget_SetTargType(void*, int);
void* PackageTarget_SetTargReference(void*, void*);
void* PackageTarget_SetTargValue(void*, int);
void* Actor_StopSprinting(void*);
unsigned char Actor_GetHasBeenEaten(void*);
void* Actor_SetRotation(void*, void*);
Object* Actor_QMovementControllerNPC(void*);
void* AIProcess_ComputeLastTimeProcessed(void*);
void* AIProcess_ClearActionHeadTrackTarget(void*, void*, int);
void* AIProcess_SetRunOncePackage(void*, int, void*);
void* MovementControllerNPC_SetAIDriven(void*);
void* PlayerCamera_StartTempForced3rdPerson(void*);
float NiPoint3_GetZAngleFromVector(void*);

void Object3::PlayerCharacter_InitiateCannibalPackage(Object4* apArg2)
{
    __m128 tmp;
    StackObj30 tmp2;
    unsigned char tmp3[40];
    unsigned char tmp4[24];
    uint32_t tmp5;
    if (0 != apArg2)
    {
        unsigned char result = Actor_GetHasBeenEaten(apArg2);
        if (0 == result)
        {
            TESObjectREFR_DisableInputForPlayer(this, "InitiateCannibalPackage", 0xde5);
            Object* result3 = (Object*)Actor_QMovementControllerNPC(this);
            MovementControllerNPC_SetAIDriven(result3->m0);
            Actor_StopSprinting(this);
            DAT_1459da218->m88 = 0;
            this->mdfe |= 2;
            PlayerCamera_StartTempForced3rdPerson(DAT_1458ceb28);
            tmp = _mm_sub_ps(apArg2->md0, this->md0);
            float result7 = NiPoint3_GetZAngleFromVector(&tmp);
            tmp2.m0 = 0;
            tmp2.m8 = result7;
            Actor_SetRotation(this, &tmp2);
            AIProcess_SetRunOncePackage(this->m300, 0, this);
            AIProcess_ClearActionHeadTrackTarget(this->m300, this, 0);
            Object5* result11 = (Object5*)TESPackage_CreatePackage(0x26);
            result11->m20 |= 6;
            PackageLocation_ctor(tmp3);
            PackageLocation_SetLocType(tmp3, 0);
            PackageLocation_SetLocReference(tmp3, this);
            TESPackage_SetPackageLocation(result11, tmp3);
            PackageTarget_ctor(tmp4);
            TESPackage_SetPackageTarget(result11, tmp4);
            result11->mc0 = 0x2d;
            PackageTarget_SetTargType(result11->m40, 0);
            void* value21 = result11->m40;
            PackageTarget_SetTargReference(value21, (TESObjectREFR_GetHandle(apArg2, &tmp5)));
            auto t1 = result11->m40;
            PackageTarget_SetTargValue(t1, 0);
            AIProcess_ComputeLastTimeProcessed(this->m300);
            this->vf250(result11, 0, 1, 0);
            PackageTarget_dtor(tmp4);
            PackageLocation_dtor(tmp3);
        }
    }
}
}   // namespace f4m_140e9a180

// @f4 0x140e9a710
// PlayerCharacter::GetWaterCell   playercharacter.cpp:1294
namespace f4m_140e9a720 {
struct CellPoint {
  float x, y;
  CellPoint(float a, float b) : x(a), y(b) {}
  CellPoint operator+(const CellPoint &p) const {
    return CellPoint(x + p.x, y + p.y);
  }
};
extern const float CELL_WIDTH_FLOAT;
struct TESObjectCELL {
  char formData[0x40];
  unsigned short flags;
  bool interior() const { return (flags & 1) != 0; }
  bool hasWater() const { return ((flags >> 1) & 1) != 0; }
};
struct TESWorldSpace;
struct TES {
  TESWorldSpace *TES_GetWorldSpace() const;
  TESObjectCELL *TES_GetGridCellCell(int x, int y) const;
  TESObjectCELL **TES_FindFirstGridCellWithWater() const;
};
extern TES *tes_f;

static int cellCoordinate(float coordinate) {
  float whole = float(int(coordinate));
  if (!(coordinate - whole >= 0))
    whole -= 1.0f;
  return int(whole) >> 12;
}

struct TESObjectREFR {
  char referenceData[0xb8];
  TESObjectCELL *parentCell;
  char orientation[0x10];
  float x, y, z;
  TESObjectCELL *PlayerCharacter_GetWaterCell(float radius) const;
};

TESObjectCELL *TESObjectREFR::PlayerCharacter_GetWaterCell(float radius) const {
  bool wide = false;
  if (radius > 2048.0f) {
    radius = 2048.0f;
    wide = true;
  }
  TESObjectCELL *cell = parentCell;
  if (!cell || (!cell->interior() && !cell->hasWater() &&
                tes_f->TES_GetWorldSpace())) {
    float px = x, py = y;
    int cx = cellCoordinate(px), cy = cellCoordinate(py);
    CellPoint low(float(cx * 4096), float(cy * 4096));
    CellPoint span(CELL_WIDTH_FLOAT, CELL_WIDTH_FLOAT);
    CellPoint high = span + low;
    int dx = 0;
    if (!(px - radius > low.x))
      dx = -1;
    else if (px + radius >= high.x)
      dx = 1;
    if (dx)
      cell = tes_f->TES_GetGridCellCell(cx + dx, cy);
    if (!cell || !cell->hasWater()) {
      int dy = 0;
      if (!(py - radius > low.y))
        dy = -1;
      else if (py + radius >= high.y)
        dy = 1;
      if (dy)
        cell = tes_f->TES_GetGridCellCell(cx, cy + dy);
      if ((!cell || !cell->hasWater()) && dx && dy) {
        cell = tes_f->TES_GetGridCellCell(cx + dx, cy + dy);
        if ((!cell || !cell->hasWater()) && wide) {
          TESObjectCELL **found = tes_f->TES_FindFirstGridCellWithWater();
          if (found)
            cell = *found;
        }
      }
    }
  }
  if (cell && !cell->hasWater())
    cell = 0;
  return cell;
}
}   // namespace f4m_140e9a720

// @f4 0x140e9a980
// PlayerCharacter::CenterOnCell   playercharacter.cpp:2919
namespace f4m_140e9a990 {
class BGSEncounterZone;
class NiPoint3;
class TES;
class TESDataHandler;
class TESForm;
class TESObjectCELL;
class TESWorldSpace;
extern void Main_DoBeforeNewOrLoad();
extern class TESForm *TESForm_GetFormByEditorID(char const *apSearchID);
extern void TES_CancelMasterFileLoads(TES *self);
extern class TESWorldSpace *TESDataHandler_GetExtCellDataFromFileByEditorID(TESDataHandler *self,
                                          char const *apCellID, int &aiOutX,
                                          int &aiOutY);
extern class BGSEncounterZone *TESWorldSpace_GetEncounterZone(TESWorldSpace const *self);
extern void SetZoneAttachDetachTimes_f(class BGSEncounterZone *apNewZone);
extern class TESObjectCELL *TESWorldSpace_LoadCell(TESWorldSpace *self, int aiInX,
                                          int aiInY);
extern void TESObjectCELL_GetDataXandY(TESObjectCELL const *self, int &arX, int &arY);
extern void TES_ResumeMasterFileLoads(TES *self);
extern class BGSEncounterZone *TESObjectCELL_GetEncounterZone(TESObjectCELL const *self);
extern void TESObjectCELL_GetCOCPlacementInfo(TESObjectCELL *self, class NiPoint3 &aOutPos,
                          class NiPoint3 &aOutRot, bool abAllowCellLoad);
extern TES *tes_f;
extern TESDataHandler *DAT_1458cf080;
extern bool Main_bGameSystemsShouldUpdate;

extern const unsigned BSUntypedPointerHandle_hNull;
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
};
class TESForm {
public:
  char header[26];
  unsigned char type;
};
class TESObjectCELL : public TESForm {
public:
  char cellData[0x40 - sizeof(TESForm)];
  unsigned flags;
  char cellState[0xc8 - 0x44];
  TESWorldSpace *world;
  bool Interior() const { return (flags & 1) != 0; }
};
extern NiPoint3 const NiPoint3_ZERO;
struct ObjectRefHandle {
  unsigned value;
  ObjectRefHandle &operator=(const unsigned &id) {
    value = id;
    return *this;
  }
};
struct PLAYER_TARGET_LOC {
  TESWorldSpace *world;
  TESObjectCELL *interior;
  class DoorTeleportData *transitionTel;
  NiPoint3 location, angle;
  class TESObjectREFR *walkThroughDoor;
  void (*arrivalFunc)(void *);
  void *arrivalFuncData;
  ObjectRefHandle furnitureRef, fastTravelMarker;
  float fastTravelDist;
  bool resetWeather, allowAutoSave, preventLoadMenu, skyTransition, isValid;
  void Clear() {
    world = 0;
    interior = 0;
    transitionTel = 0;
    location = NiPoint3_ZERO;
    angle = NiPoint3_ZERO;
    walkThroughDoor = 0;
    arrivalFunc = 0;
    arrivalFuncData = 0;
    furnitureRef = BSUntypedPointerHandle_hNull;
    fastTravelMarker = BSUntypedPointerHandle_hNull;
    fastTravelDist = 0.0f;
    resetWeather = false;
    allowAutoSave = true;
    skyTransition = false;
    isValid = false;
    preventLoadMenu = false;
  }
};
class PlayerCharacter {
public:
  char actorData[0x8e8];
  PLAYER_TARGET_LOC kQueuedTargetLoc;
  bool CenterOnCell(const char *, TESObjectCELL *);
};
// src: PC_PDB_2019 0x140e9a990
bool PlayerCharacter::CenterOnCell(const char *apCellID,
                                   TESObjectCELL *apCellIn) {
  Main_DoBeforeNewOrLoad();
  if (!apCellIn) {
    TESForm *form = TESForm_GetFormByEditorID(apCellID);
    if (form && form->type == 63)
      apCellIn = static_cast<TESObjectCELL *>(form);
  }
  TES_CancelMasterFileLoads(tes_f);
  if (!apCellIn) {
    int ix = 0, iy = 0;
    TESWorldSpace *world = TESDataHandler_GetExtCellDataFromFileByEditorID(DAT_1458cf080, apCellID, ix, iy);
    if (world) {
      SetZoneAttachDetachTimes_f(TESWorldSpace_GetEncounterZone(world));
      apCellIn = TESWorldSpace_LoadCell(world, ix, iy);
    }
  } else if (!apCellIn->Interior()) {
    TESWorldSpace *world = apCellIn->world;
    if (world) {
      SetZoneAttachDetachTimes_f(TESWorldSpace_GetEncounterZone(world));
      int icellX, icellY;
      TESObjectCELL_GetDataXandY(apCellIn, icellX, icellY);
      TESWorldSpace_LoadCell(world, icellX, icellY);
    }
  }
  TES_ResumeMasterFileLoads(tes_f);
  bool found = false;
  if (apCellIn) {
    found = true;
    Main_bGameSystemsShouldUpdate = true;
    if (apCellIn->Interior())
      SetZoneAttachDetachTimes_f(TESObjectCELL_GetEncounterZone(apCellIn));
    NiPoint3 pos, rot;
    rot = NiPoint3_ZERO;
    TESObjectCELL_GetCOCPlacementInfo(apCellIn, pos, rot, true);
    kQueuedTargetLoc.Clear();
    kQueuedTargetLoc.location = pos;
    kQueuedTargetLoc.angle = rot;
    kQueuedTargetLoc.resetWeather = true;
    if (apCellIn->Interior())
      kQueuedTargetLoc.interior = apCellIn;
    else
      kQueuedTargetLoc.world = apCellIn->world;
    kQueuedTargetLoc.isValid = true;
  }
  return found;
}
}   // namespace f4m_140e9a990

// @f4 0x140e9bdf0
// PlayerCharacter::ReloadWeapon   playercharacter.cpp:14375
namespace f4m_140e9be00 {
struct Target_140e9be00
{
    uint8_t unk000[0x168];
    int32_t unk168;
};

struct Source_140e9be00
{
    uint8_t unk000[0x200];
    Target_140e9be00* target;
};

struct Holder_140e9be00
{
    uint8_t unk000[0x68];
    Target_140e9be00* target;
};

struct Handle_140e9be00
{
    Source_140e9be00* first;
    Holder_140e9be00* second;
};

struct Config_140e9be00
{
    uint8_t unk000[0x40];
    int32_t unk40;
};

struct BGSEquipIndex_140e9be00 { unsigned int uiIndex; };

struct Self_140e9be00
{
    uint8_t unk000[0xd80];
    void* callback;
    int32_t count;
};

extern void* DAT_1458d0898;
extern Config_140e9be00* DAT_1458e2a30;
extern Target_140e9be00* DAT_1458e3258;
extern int32_t BGSEquipIndex_DEFAULT;

extern "C" bool TESAmmo_GetReloadsWithAmmoRef(Target_140e9be00* target);
extern "C" void* InterfaceStrings_QVATSMenu();
extern "C" bool UI_GetMenuOpen(void* owner, void* item);
extern "C" void ContainerMenu_OpenContainerMenu(void* callback, int32_t mode, int32_t flags);
extern "C" bool Actor_ReloadWeapon(Self_140e9be00* self, Handle_140e9be00* handle, BGSEquipIndex_140e9be00 value);
extern "C" unsigned int Actor_GetCurrentAmmoCount(Self_140e9be00* self, int32_t id);
extern "C" void Actor_SetCurrentAmmoCount(Self_140e9be00* self, int32_t id, unsigned int count);
extern "C" void SendHUDMessage_OnPlayerReloaded();

bool PlayerCharacter_ReloadWeapon(Self_140e9be00* self, Handle_140e9be00* handle, BGSEquipIndex_140e9be00 value)
{
    Source_140e9be00* first = handle->first;
    bool result = false;
    Target_140e9be00* target = first != nullptr
        ? (handle->second != nullptr ? handle->second->target : first->target)
        : nullptr;

    if (TESAmmo_GetReloadsWithAmmoRef(target))
    {
        void* owner = DAT_1458d0898;
        void* item = InterfaceStrings_QVATSMenu();
        if (!UI_GetMenuOpen(owner, item) || DAT_1458e2a30->unk40 != 0)
        {
            int32_t mode = target == DAT_1458e3258 ? 5 : 7;
            ContainerMenu_OpenContainerMenu(self->callback, mode, 0);
            result = true;
        }
    }
    else
    {
        result = Actor_ReloadWeapon(self, handle, value);
        if (self->count >= 0 && target != nullptr && target->unk168 == 0)
        {
            unsigned int limit = Actor_GetCurrentAmmoCount(self, BGSEquipIndex_DEFAULT);
            int32_t count = self->count;
            Actor_SetCurrentAmmoCount(self, BGSEquipIndex_DEFAULT, limit < (unsigned int)count ? limit : (unsigned int)count);
            self->count = -1;
        }
    }

    SendHUDMessage_OnPlayerReloaded();
    return result;
}
}   // namespace f4m_140e9be00

// @f4 0x140e9bf20
// PlayerCharacter::CopyToInventoryActor   playercharacter.cpp:13885
#pragma push_macro("RESERVED_VIRTUAL")
#pragma push_macro("RESERVED_VIRTUALS_16")
#pragma push_macro("RESERVED_VIRTUALS_2")
#pragma push_macro("RESERVED_VIRTUALS_32")
#pragma push_macro("RESERVED_VIRTUALS_4")
#pragma push_macro("RESERVED_VIRTUALS_64")
#pragma push_macro("RESERVED_VIRTUALS_8")
namespace f4m_140e9bf30 {
class ExtraDataList;
class NiAVObject;
class TBO_InstanceData;

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pointer(nullptr) {}
    BSTSmartPointer(const BSTSmartPointer& other);
    ~BSTSmartPointer();

    operator bool() const { return pointer != nullptr; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

enum class ENUM_FORM_ID : uint8_t
{
    kArmor = 0x1D
};

enum class ITEM_REMOVE_REASON
{
    kRemove
};

// Unused vtable entries in these partial class declarations.
#define RESERVED_VIRTUAL(name) virtual void ReservedVirtual##name() = 0
#define RESERVED_VIRTUALS_2(name) RESERVED_VIRTUAL(name##0); RESERVED_VIRTUAL(name##1)
#define RESERVED_VIRTUALS_4(name) RESERVED_VIRTUALS_2(name##0); RESERVED_VIRTUALS_2(name##1)
#define RESERVED_VIRTUALS_8(name) RESERVED_VIRTUALS_4(name##0); RESERVED_VIRTUALS_4(name##1)
#define RESERVED_VIRTUALS_16(name) RESERVED_VIRTUALS_8(name##0); RESERVED_VIRTUALS_8(name##1)
#define RESERVED_VIRTUALS_32(name) RESERVED_VIRTUALS_16(name##0); RESERVED_VIRTUALS_16(name##1)
#define RESERVED_VIRTUALS_64(name) RESERVED_VIRTUALS_32(name##0); RESERVED_VIRTUALS_32(name##1)

class TESForm
{
public:
    RESERVED_VIRTUALS_16(a);
    RESERVED_VIRTUALS_8(b);
    RESERVED_VIRTUALS_4(c);
    RESERVED_VIRTUAL(d);
    virtual bool GetPlayable(const TBO_InstanceData* instanceData) const;
    RESERVED_VIRTUALS_16(e);
    virtual bool IsBoundObject() const;
    RESERVED_VIRTUALS_4(f);
    RESERVED_VIRTUALS_2(g);
    RESERVED_VIRTUAL(h);
    virtual void Copy(TESForm* source);

protected:
    uint8_t formData[0x12];

public:
    ENUM_FORM_ID formType;
};

class TESBoundObject : public TESForm {};
class TESObjectARMO : public TESBoundObject {};

class TESNPC : public TESBoundObject
{
public:
    TESObjectARMO* GetSkin() const;
};

class TESContainer
{
public:
    void FreeObjectList();
};

TESContainer* TESForm_GetFormComponent(TESForm* form, uint32_t componentType);

struct BGSObjectInstance
{
    TESForm* object;
    TBO_InstanceData* instanceData;
};

struct BIPOBJECT
{
    BGSObjectInstance item;
    uint8_t modelData[0x20];
    NiAVObject* partClone;
    uint8_t animationData[0x20];
};

class BipedAnim
{
public:
    static const unsigned kSlotCount = 44;

    uint8_t header[0x10];
    BIPOBJECT objects[kSlotCount];
};

class TESObjectREFR : public TESForm
{
protected:
    uint8_t referenceData[0xC0];
    TESBoundObject* baseObject;

public:
    RESERVED_VIRTUALS_64(i);
    RESERVED_VIRTUALS_2(j);
    RESERVED_VIRTUAL(k);
    virtual void AddObjecttoContainer(TESBoundObject* object, BSTSmartPointer<ExtraDataList> extraData, int count,
                                      TESObjectREFR* source, ITEM_REMOVE_REASON reason);
    RESERVED_VIRTUALS_32(l);
    RESERVED_VIRTUALS_4(m);
    RESERVED_VIRTUALS_2(n);
    virtual const BSTSmartPointer<BipedAnim>& GetBiped(bool firstPerson) const;
};

#undef RESERVED_VIRTUALS_64
#undef RESERVED_VIRTUALS_32
#undef RESERVED_VIRTUALS_16
#undef RESERVED_VIRTUALS_8
#undef RESERVED_VIRTUALS_4
#undef RESERVED_VIRTUALS_2
#undef RESERVED_VIRTUAL

class Actor : public TESObjectREFR
{
    friend class PlayerCharacter;

public:
    TESNPC* GetNPC() const;
};

class PlayerCharacter : public Actor
{
public:
    void CopyToInventoryActor(Actor* inventoryActor);
};

// src: PC_PDB_2019 0x140e9bf30
void PlayerCharacter::CopyToInventoryActor(Actor* inventoryActor)
{
    TESBoundObject* inventoryBase = inventoryActor->baseObject;
    inventoryBase->Copy(baseObject);
    TESForm_GetFormComponent(inventoryBase, 'TNCC')->FreeObjectList();

    const BSTSmartPointer<BipedAnim>& biped = GetBiped(false);
    if (biped) {
        TESObjectARMO* skin = GetNPC()->GetSkin();
        for (unsigned slotIndex = 0; slotIndex < BipedAnim::kSlotCount; ++slotIndex) {
            const BIPOBJECT& slot = biped->objects[slotIndex];
            if (slot.item.object && slot.item.object->IsBoundObject() && slot.partClone && skin != slot.item.object &&
                (slot.item.object->formType != ENUM_FORM_ID::kArmor ||
                 slot.item.object->GetPlayable(slot.item.instanceData))) {
                inventoryActor->AddObjecttoContainer(static_cast<TESBoundObject*>(slot.item.object),
                                                     BSTSmartPointer<ExtraDataList>(), 1, nullptr,
                                                     ITEM_REMOVE_REASON::kRemove);
            }
        }
    }
}
}   // namespace f4m_140e9bf30
#pragma pop_macro("RESERVED_VIRTUAL")
#pragma pop_macro("RESERVED_VIRTUALS_16")
#pragma pop_macro("RESERVED_VIRTUALS_2")
#pragma pop_macro("RESERVED_VIRTUALS_32")
#pragma pop_macro("RESERVED_VIRTUALS_4")
#pragma pop_macro("RESERVED_VIRTUALS_64")
#pragma pop_macro("RESERVED_VIRTUALS_8")

// @f4 0x140e9c0f0
// PlayerCharacter::RequestPositionPlayer   playercharacter.cpp:1370
namespace f4m_140e9c100 {
struct Settings_140e9c100 {
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint32_t unk18;
	uint32_t unk1c;
	uint32_t unk20;
	uint32_t unk24;
	uint32_t unk28;
	uint32_t unk2c;
	uint64_t unk30;
	uint64_t unk38;
	uint64_t unk40;
	uint32_t unk48;
	uint32_t unk4c;
	uint32_t unk50;
	uint8_t unk54;
	uint8_t unk55;
	uint8_t unk56;
	uint8_t unk57;
	uint8_t unk58;
};

struct Holder_140e9c100 {
	uint8_t unk000[0x8e8];
	uint64_t unk8e8;
	uint64_t unk8f0;
	uint64_t unk8f8;
	uint32_t unk900;
	uint32_t unk904;
	uint32_t unk908;
	uint32_t unk90c;
	uint32_t unk910;
	uint32_t unk914;
	uint64_t unk918;
	uint64_t unk920;
	uint64_t unk928;
	uint32_t unk930;
	uint32_t unk934;
	uint32_t unk938;
	uint8_t unk93c;
	uint8_t unk93d;
	uint8_t unk93e;
	uint8_t unk93f;
	uint8_t unk940;
};

void PlayerCharacter_RequestPositionPlayer(Holder_140e9c100* holder, const Settings_140e9c100* settings)
{
	holder->unk8e8 = settings->unk00;
	holder->unk8f0 = settings->unk08;
	holder->unk8f8 = settings->unk10;
	holder->unk900 = settings->unk18;
	holder->unk904 = settings->unk1c;
	holder->unk908 = settings->unk20;
	holder->unk90c = settings->unk24;
	holder->unk910 = settings->unk28;
	holder->unk914 = settings->unk2c;
	holder->unk918 = settings->unk30;
	holder->unk920 = settings->unk38;
	holder->unk928 = settings->unk40;
	holder->unk930 = settings->unk48;
	holder->unk934 = settings->unk4c;
	holder->unk938 = settings->unk50;
	holder->unk93c = settings->unk54;
	holder->unk93d = settings->unk55;
	holder->unk93e = settings->unk56;
	holder->unk93f = settings->unk57;
	holder->unk940 = settings->unk58;
}
}   // namespace f4m_140e9c100

// @f4 0x140e9d2b0
// PlayerCharacter::QueueFastTravel   playercharacter.cpp:2605
namespace f4m_140e9d2c0 {
struct TESWorldSpace;
struct TESObjectCELL;
struct DoorTeleportData;
struct TESObjectREFR;
struct PlayerCharacter;

struct __declspec(align(8)) NiPoint3A : NiPoint3 {
};

struct BSUntypedPointerHandle {
    unsigned int iBits;
};

template <class T>
struct BSPointerHandle : BSUntypedPointerHandle {
};

template <class T>
struct NiPointer {
    T* m_pObject;
};

struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    void* pObjectReference;
};

struct NiRefObject {
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct BSHandleRefObject : NiRefObject {
};

struct TESObjectREFR {
    char m_pad00[0x20];
    BSHandleRefObject handleRefObject;
    char m_pad30[0x88];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

struct TESObjectCELL {
    char m_pad00[0x40];
    unsigned short sCellFlags;
};

struct TES {
    char m_pad00[0xc5];
    bool bRunningCellTests;
    bool bRunningCellTests2;
};

struct PLAYER_TARGET_LOC {
    TESWorldSpace* pWorld;
    TESObjectCELL* pInterior;
    DoorTeleportData* pTransitionTel;
    NiPoint3 Location;
    NiPoint3 Angle;
    TESObjectREFR* pWalkThroughDoor;
    void(__fastcall* pfnArrivalFunc)(__int64);
    __int64 iArrivalFuncData;
    BSPointerHandle<TESObjectREFR> hFurnitureRef;
    BSPointerHandle<TESObjectREFR> hFastTravelMarker;
    float fFastTravelDist;
    bool bResetWeather;
    bool bAllowAutoSave;
    bool bPreventLoadMenu;
    bool bSkyTransition;
    bool bIsValid;
};

struct PlayerCharacter {
    void QueueFastTravel(BSPointerHandle<TESObjectREFR>* ahMarkerRef, bool abAllowAutoSave);
};

extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(BSPointerHandle<TESObjectREFR>* ahHandle, NiPointer<TESObjectREFR>* aspOut);
extern "C" TESWorldSpace* TESObjectREFR_GetWorldSpace(TESObjectREFR* apRefr);
extern "C" void PlayerCharacter_RequestPositionPlayer(PlayerCharacter* apPlayer, PLAYER_TARGET_LOC* apLoc);

extern unsigned int BSUntypedPointerHandle_hNull;
extern TES* tes_f;
extern PlayerCharacter* pPlayer_f;

// src: PC_PDB_2019 0x140e9d2c0
void PlayerCharacter::QueueFastTravel(BSPointerHandle<TESObjectREFR>* ahMarkerRef, bool abAllowAutoSave)
{
    NiPointer<TESObjectREFR> spref;
    spref.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(ahMarkerRef, &spref);
    TESObjectREFR* refr = spref.m_pObject;
    if (refr != nullptr)
    {
        TES* tes = tes_f;
        if (tes != nullptr && !tes->bRunningCellTests && !tes->bRunningCellTests2)
        {
            PLAYER_TARGET_LOC loc;
            float y = refr->data.Location.y;
            uint32_t hFurn = BSUntypedPointerHandle_hNull;
            loc.fFastTravelDist = 0.0f;
            float x = refr->data.Location.x;
            loc.Location.y = y;
            loc.hFurnitureRef.iBits = hFurn;
            TESObjectCELL* cell = refr->pParentCell;
            loc.pWorld = nullptr;
            loc.pTransitionTel = nullptr;
            loc.pWalkThroughDoor = nullptr;
            loc.pfnArrivalFunc = nullptr;
            float ax = refr->data.Angle.x;
            loc.Location.x = x;
            float z = refr->data.Location.z;
            loc.Angle.x = ax;
            float az = refr->data.Angle.z;
            loc.Location.z = z;
            float ay = refr->data.Angle.y;
            loc.Angle.z = az;
            loc.Angle.y = ay;
            loc.iArrivalFuncData = 0;
            *(uint16_t*)&loc.bPreventLoadMenu = 0;
            loc.bIsValid = true;
            loc.bResetWeather = true;
            loc.pInterior = cell;
            if (loc.pInterior == nullptr || (loc.pInterior->sCellFlags & 1) == 0)
            {
                loc.pInterior = nullptr;
                loc.pWorld = TESObjectREFR_GetWorldSpace(refr);
            }
            loc.hFastTravelMarker.iBits = ahMarkerRef->iBits;
            loc.bAllowAutoSave = abAllowAutoSave;
            PlayerCharacter_RequestPositionPlayer(pPlayer_f, &loc);
        }
        BSHandleRefObject* refObject = &refr->handleRefObject;
        if ((_InterlockedExchangeAdd(&refObject->m_uiRefCount, -1) - 1) & 0x3FF)
            return;
        refObject->DeleteThis();
    }
}
}   // namespace f4m_140e9d2c0

// @f4 0x140e9d420
// PlayerCharacter::ClearCellsIfTargetNotLoaded   playercharacter.cpp:2629
namespace f4m_140e9d430 {
extern "C" void* TESObjectCELL_Get3D(void* self);
extern "C" void TESObjectCELL_RemoveReference(void* self, void* arg);
extern "C" void TES_DetachAllCells(void* self);
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void MemoryLevelManager_BeginMemoryFree(void* self, void* arg2, uint32_t arg3, uint8_t arg4);
extern "C" void TES_ClearAllCells(void* self, uint32_t arg2, uint8_t arg3);
extern "C" void MemoryLevelManager_FreeReleasedObjects(void* self);
extern "C" void MemoryLevelManager_EndMemoryFree(void* self, void* flags);
extern "C" void* pPlayer_f;
extern "C" void* tes_f;

struct Cls_140e9d430 {
    uint8_t unk00[0xb8];
    void* unk_b8;
};

extern "C" void PlayerCharacter_ClearCellsIfTargetNotLoaded(Cls_140e9d430* self, void* arg)
{
    if (arg != nullptr) {
        void* r = TESObjectCELL_Get3D(arg);
        if (r != nullptr) {
            return;
        }
    }

    void* rdi = self->unk_b8;
    if (rdi != nullptr) {
        TESObjectCELL_RemoveReference(rdi, pPlayer_f);
        self->unk_b8 = rdi;
        TES_DetachAllCells(tes_f);
        self->unk_b8 = nullptr;
        void** vtbl = *reinterpret_cast<void***>(pPlayer_f);
        reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0x84])(pPlayer_f, 0);
    }

    void** vtbl2 = *reinterpret_cast<void***>(self);
    void* rbx = reinterpret_cast<void*(*)(void*, uint8_t)>(vtbl2[0x8b])(self, 1);
    if (rbx != nullptr) {
        void** vtbl3 = *reinterpret_cast<void***>(rbx);
        void* rax = reinterpret_cast<void*(*)(void*)>(vtbl3[4])(rbx);
        if (rax != nullptr) {
            void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x28);
            if (rcx != nullptr) {
                void** vtbl4 = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*, void*)>(vtbl4[0x3d])(rcx, rbx);
            }
        }
    }

    void* rax2 = BSTSingletonImplicit_QInstance();
    uint8_t flags[8];
    MemoryLevelManager_BeginMemoryFree(rax2, flags, 0, 1);
    TES_ClearAllCells(tes_f, 0, 1);
    MemoryLevelManager_FreeReleasedObjects(rax2);
    MemoryLevelManager_EndMemoryFree(rax2, flags);
}
}   // namespace f4m_140e9d430

// @f4 0x140e9e4c0
// PlayerCharacter::UpdateCamera   playercharacter.cpp:4059
namespace f4m_140e9e4d0 {
// src: Reasoned layout for subobjects outside the fields used here.
#pragma pack(push, 1)
template <size_t Size>
struct UnmappedLayout {
    UnmappedLayout<Size / 2> first;
    UnmappedLayout<Size - Size / 2> second;
};

template <>
struct UnmappedLayout<1> {
    unsigned char opaque;
};
#pragma pack(pop)

// src: PC_PDB_2019 camera and audio declarations.
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
};

struct NiMatrix3 {
    float entry[3][4];

    NiPoint3 GetRow(unsigned int row) const
    {
        return NiPoint3(entry[row][0], entry[row][1], entry[row][2]);
    }
};

class NiCamera {
public:
    UnmappedLayout<0x70> objectAndLocalTransform;
    NiMatrix3 worldRotate;
};

class SceneGraph {
public:
    UnmappedLayout<0x140> sceneRoot;
    NiCamera* camera;
};

class BGSCameraShot {
public:
    bool IsInitialized() const;
};

class VATS {
public:
    BGSCameraShot* GetCurrentCamera() const;
};

class PlayerCamera {
public:
    bool IsInVATSState() const;
    void UpdateCamera();
    bool GetCameraPosition(NiPoint3& position, bool includeOffset);
};

class BSAudioManager {
public:
    void PositionListener(const NiPoint3& position);
    void OrientListener(const NiPoint3& forward, const NiPoint3& up);
};

BSAudioManager* BSAudioManager_QInstance();
extern VATS* DAT_1458e2a30;
extern PlayerCamera* DAT_1458ceb28;
extern SceneGraph* Main_spWorldRoot;
extern float DAT_145b5b6d0;

class PlayerRegionState {
public:
    UnmappedLayout<0x58> regionData;
    float accurateOcclusionThreshold;  // src: Reasoned from the threshold setter.
};

extern PlayerRegionState* DAT_1458d3300;

class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

// src: PC_PDB_2019 allocation declarations.
class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence) throw();

public:
    void Deallocate(void* block, bool aligned) throw();

    static MemoryManager& GetSingleton() throw()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        return DAT_1438cc980;
    }
};

// src: PC_PDB_2019 visibility declarations.
namespace BSPrecomputedVisibility {
class CellVisibilityData {
public:
    long refCount;

    ~CellVisibilityData() throw();
    bool CheckPointInTome(const NiPoint3& position) const throw();

    void DecRef() throw()
    {
        if (_InterlockedDecrement(&refCount) == 0)
        {
            this->~CellVisibilityData();
            MemoryManager::GetSingleton().Deallocate(this, false);
        }
    }
};

class MultiCellVisibilityData {
public:
    void Update(bool force);
    void TrySwapTomes();
    bool IsCellVisibilityActive(unsigned int cellID) const;
};
}

void BSPrecomputedVisibility_SetAccurateOcclusionThreshold(float threshold);
extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;

// src: PC_PDB_2019 GetPrecomputedVisibilityData parameter.
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() throw()
    {
        if (ptr)
            ptr->DecRef();
    }
    operator bool() const { return ptr != 0; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

class TESObjectCELL;

class TESWorldSpace {
public:
    TESObjectCELL* GetCellFromWorldCoord(const NiPoint3& position) const;
};

// src: Modding community cell layout and PC_PDB_2019 visibility declaration.
class TESObjectCELL {
public:
    enum { kInterior = 1 };

    UnmappedLayout<0x14> formHeader;
    unsigned int formID;
    UnmappedLayout<0x28> formData;
    unsigned short cellFlags;
    UnmappedLayout<0x86> cellData;
    TESWorldSpace* worldSpace;
    UnmappedLayout<0x1c> exteriorData;
    unsigned short visibilityDataCount;  // src: Reasoned from the visibility data guard.

    void GetPrecomputedVisibilityData(BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData>& result) throw();
};

// src: Modding community handle reference count and deletion slot.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

// src: PC_PDB_2019 GetMount parameter.
template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

// src: Modding community reference layout and PC_PDB_2019 GetMount declaration.
class TESObjectREFR {
public:
    UnmappedLayout<0x20> form;
    BSHandleRefObject handleRefObject;
    UnmappedLayout<0x88> referenceData;
    TESObjectCELL* parentCell;

    void DecRefCount() throw() { handleRefObject.DecRefCount(); }
};

class Actor : public TESObjectREFR {
public:
    bool GetMount(NiPointer<Actor>& mount) const throw();
};

class PlayerCharacter : public Actor {
public:
    enum { kDisablePrecomputedVisibility = 0x10 };  // src: Reasoned from the visibility data guard.

    UnmappedLayout<0xba4 - 0xc0> actorAndPlayerData;
    float fPivotToFaceCamera;  // src: PC_PDB_2019 PlayerCharacter layout.
    UnmappedLayout<0xe00 - 0xba8> playerData;
    unsigned char playerFlags;  // src: Reasoned from the visibility data guard.

    void UpdateCamera();
};

// src: PC_PDB_2019 preculling declarations.
namespace BSPreCulledObjects {
bool QEnabled();
void SetTempDisabled(bool disabled, bool immediate);
}

bool BSPreCulledObjects_QWantEnabled();

// src: PC_PDB_2019 0x140e9e4d0
void PlayerCharacter::UpdateCamera()
{
    if (DAT_1458ceb28->IsInVATSState())
    {
        BGSCameraShot* shot = DAT_1458e2a30->GetCurrentCamera();
        if (!shot || !shot->IsInitialized())
            return;
    }

    const float pivotTime = fPivotToFaceCamera - DAT_145b5b6d0;
    fPivotToFaceCamera = pivotTime > 0.0f ? pivotTime : 0.0f;

    NiCamera* camera = Main_spWorldRoot->camera;
    DAT_1458ceb28->UpdateCamera();

    NiPoint3 cameraPos;
    DAT_1458ceb28->GetCameraPosition(cameraPos, true);
    BSAudioManager_QInstance()->PositionListener(cameraPos);

    BSAudioManager_QInstance()->OrientListener(camera->worldRotate.GetRow(0), camera->worldRotate.GetRow(1));
    BSPrecomputedVisibility_SetAccurateOcclusionThreshold(DAT_1458d3300->accurateOcclusionThreshold);

    TESObjectCELL* cell = parentCell;
    if (!cell)
        return;
    if (!(cell->cellFlags & TESObjectCELL::kInterior))
        cell = cell->worldSpace->GetCellFromWorldCoord(cameraPos);
    if (!cell || !BSPreCulledObjects_QWantEnabled())
        return;

    const bool wasEnabled = BSPreCulledObjects::QEnabled();
    bool enabled;
    if (cell->visibilityDataCount && !(playerFlags & kDisablePrecomputedVisibility))
    {
        BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData> spvis;
        cell->GetPrecomputedVisibilityData(spvis);
        if (spvis && spvis->CheckPointInTome(cameraPos))
        {
            NiPointer<Actor> spmount;
            enabled = !GetMount(spmount);
        }
        else
        {
            enabled = false;
        }
    }
    else
    {
        enabled = false;
    }

    if (enabled != wasEnabled)
    {
        if (enabled)
        {
            DAT_1458d0aa8->Update(false);
            DAT_1458d0aa8->TrySwapTomes();
            enabled = DAT_1458d0aa8->IsCellVisibilityActive(cell->formID);
        }
        BSPreCulledObjects::SetTempDisabled(!enabled, true);
    }
}
}   // namespace f4m_140e9e4d0

// @f4 0x140e9e900
// PlayerCharacter::ModifyMovementData   playercharacter.cpp:13837
namespace f4m_140e9e910 {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3& operator+=(const NiPoint3& other)
    {
        x = other.x + x;
        y = other.y + y;
        z = other.z + z;
        return *this;
    }
};

class NiPoint2 {
public:
    float x, y;
};

class BGSEquipIndex {
    unsigned int index;
};
class AimModel {
public:
    void ApplyAimAdjust(NiPoint2& adjustment);
};

class BSFixedString;
struct IMovementInterface {
    virtual ~IMovementInterface();
};

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface*) = 0;
    virtual const IMovementInterface* GetInterfaceConst(const BSFixedString&) const = 0;
    virtual IMovementInterface* GetInterface(const BSFixedString&) = 0;
};

class MovementControllerNPC : public IMovementControllerRegisterInterface {};

class IMovementMotionDrivenControl : public IMovementInterface {
public:
    virtual void SetAnimationDriven() = 0;
    virtual void SetMotionDriven() = 0;
    virtual void ResetMotionDrivenControls() = 0;
    virtual bool IsMotionDriven() const = 0;
    virtual bool IsAnimationRotationDriven() const = 0;
    virtual bool AllowsPitchAdjustment() const = 0;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

enum SIT_SLEEP_STATE { kNormal };

class ActorState {
public:
    SIT_SLEEP_STATE GetSitSleepState() const { return dispatch->doGetSitSleepState(this); }

private:
    struct Dispatch {
        const void* precedingEntries[36];
        SIT_SLEEP_STATE (*doGetSitSleepState)(const ActorState*);
    };
    const Dispatch* dispatch;
};

extern "C" const BGSEquipIndex BGSEquipIndex_DEFAULT;
extern "C" const NiPoint2 NiPoint2_ZERO;
extern "C" BSFixedString IMovementMotionDrivenControl_TypeString;

class Actor {
public:
    AimModel* GetAimModel(BGSEquipIndex) const;
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;

protected:
    virtual void ModifyMovementData(float, NiPoint3&, NiPoint3&);

    char beforeActorState[0x128 - sizeof(void*)];
    ActorState actorState;
    char actorFields[0x490 - 0x130];
};

class PlayerCharacter : public Actor {
public:
    NiPoint3 UpdateMagnetism(const NiPoint3& translation, const NiPoint3& rotation);
    virtual void ModifyMovementData(float, NiPoint3&, NiPoint3&);

private:
    enum { kRestPitchLock = 0x80, kPitchLock = 1, kSecondaryPitchLock = 2 };
    char playerFields[0xdfd - sizeof(Actor)];
    uint8_t restFlags;
    uint8_t movementFlags;
};

// src: PC_PDB_2019 0x140e9e910
void PlayerCharacter::ModifyMovementData(float deltaTime, NiPoint3& translation, NiPoint3& rotation)
{
    if ((movementFlags & kPitchLock) || (restFlags & kRestPitchLock) || (movementFlags & kSecondaryPitchLock)) {
        rotation.x = 0.0f;
    } else {
        if (actorState.GetSitSleepState() == kNormal)
            rotation += UpdateMagnetism(translation, rotation);

        if (AimModel* model = GetAimModel(BGSEquipIndex_DEFAULT)) {
            NiPoint2 adjustment = NiPoint2_ZERO;
            model->ApplyAimAdjust(adjustment);
            rotation.x = adjustment.y + rotation.x;
            rotation.z = adjustment.x + rotation.z;
        }

        IMovementMotionDrivenControl* control = static_cast<IMovementMotionDrivenControl*>(
            QMovementControllerNPC()->GetInterface(IMovementMotionDrivenControl_TypeString));
        if (control && control->IsAnimationRotationDriven() && !control->AllowsPitchAdjustment())
            rotation.x = 0.0f;
    }
    Actor::ModifyMovementData(deltaTime, translation, rotation);
}
}   // namespace f4m_140e9e910

// @f4 0x140e9eb60
// PlayerCharacter::SelectPerk   playercharacter.cpp:12490
namespace f4m_140e9eb70 {
struct Node_140e9eb70 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t unk1a;
    uint8_t unk1b;
    uint8_t unk1c;
    uint8_t unk1d;
    uint8_t unk1e;
    uint8_t unk1f;
    uint8_t unk20[0x60];
    Node_140e9eb70* unk80;
};

extern uint8_t* pPlayer_f;
extern uint8_t* DAT_145a69a68;
extern uint8_t* DAT_1458cec18;
extern uint8_t DAT_145a69a70;

Node_140e9eb70* TESForm_GetFormByNumericID(int id);
void Actor_AddPerk(void* a, Node_140e9eb70* node, int zero);
void* BSTGlobalEvent_EventSource_ctor(void* a, void* b);
void BSTEventSource_Notify_37(void* a, uint8_t* b);

void PlayerCharacter_SelectPerk(void* self, int id, uint32_t depth)
{
    Node_140e9eb70* node = TESForm_GetFormByNumericID(id);
    if (!node || node->unk1a != 0x5f)
        return;

    for (uint32_t i = 0; node && i < depth; ++i)
        node = node->unk80;

    if (!node)
        return;

    Actor_AddPerk(self, node, 0);

    uint8_t remaining = (uint8_t)(pPlayer_f[0xcf1] - 1);
    ((uint8_t*)self)[0xcf1] = remaining;

    uint8_t* cache = DAT_145a69a68;
    if (!cache) {
        cache = (uint8_t*)BSTGlobalEvent_EventSource_ctor(&DAT_145a69a70, DAT_1458cec18 + 0x10);
        DAT_145a69a68 = cache;
    }
    BSTEventSource_Notify_37(cache + 0x10, &remaining);
}
}   // namespace f4m_140e9eb70

// @f4 0x140e9f170
// PlayerCharacter::AddPlayerRemoveItemEvent   playercharacter.cpp:8139
namespace f4m_140e9f180 {
struct HitEvent {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Actor;
struct Weapon;
struct Projectile;
struct EventSource;
uint32_t TESValueForm_GetFormValue(Actor* actor, void* unused);
void BGSRemoveFromPlayerEvent_ctor(HitEvent* event, void* c, void* b, void* weapon, Actor* actor, uint32_t flags, uint32_t id);
EventSource* BSTSingletonImplicit_QInstance_2();
void BGSStoryEventManager_AddEvent(EventSource* source, uint32_t type, HitEvent* event);
extern uint32_t BGSRemoveFromPlayerEvent_uiIndex;

struct HitSource;
void* TESObjectREFR_GetCurrentLocation(HitSource* source);

struct HitSource {
    void PlayerCharacter_AddPlayerRemoveItemEvent(Actor* actor, void* b, void* c, uint32_t flags);
};

// Builds a hit event for the actor and dispatches it.
void HitSource::PlayerCharacter_AddPlayerRemoveItemEvent(Actor* actor, void* b, void* c, uint32_t flags) {
    uint32_t id = TESValueForm_GetFormValue(actor, 0);
    HitEvent event;
    BGSRemoveFromPlayerEvent_ctor(&event, c, b, TESObjectREFR_GetCurrentLocation(this), actor, flags, id);
    BGSStoryEventManager_AddEvent(BSTSingletonImplicit_QInstance_2(), BGSRemoveFromPlayerEvent_uiIndex, &event);
}
}   // namespace f4m_140e9f180

// @f4 0x140e9f360
// PlayerCharacter::CheckedAddRelationshipRankChangeEvent   playercharacter.cpp:8176
namespace f4m_140e9f370 {
// PlayerCharacter_CheckedAddRelationshipRankChangeEvent: reports a mismatch between the resolved identifiers of two
// arguments; when they match nothing is emitted.
extern void* Actor_GetNPC(void* obj);
extern unsigned int BGSRelationship_GetRelationshipLevel(void* a, void* b);
extern void* BGSRelationshipChangeRankEvent_ctor(void* out, void* a, void* b, int codeA, int codeB);
extern void* BSTSingletonImplicit_QInstance_2();
extern void* BGSStoryEventManager_AddEvent(void* sink, int level, void* msg);
extern void* RelationshipChange_QEventSource();
extern void  BSTEventSource_Notify_28(void* sink, void* info);

extern int BGSRelationship_iNumericValueForRelationShip[];
extern int BGSRelationshipChangeRankEvent_uiIndex;

struct MismatchInfo
{
    void* obj;       // +0x00
    int   expected;  // +0x08
    int   actual;    // +0x0c
};

void PlayerCharacter_CheckedAddRelationshipRankChangeEvent(void* a1, void* a2, unsigned int expected)
{
    void* gotA = Actor_GetNPC(a2);
    void* gotB = Actor_GetNPC(a1);
    unsigned int actual = BGSRelationship_GetRelationshipLevel(gotB, gotA);
    if (actual == expected)
        return;

    MismatchInfo info;
    BGSRelationshipChangeRankEvent_ctor(&info, a1, a2, BGSRelationship_iNumericValueForRelationShip[expected], BGSRelationship_iNumericValueForRelationShip[actual]);
    void* sink = BSTSingletonImplicit_QInstance_2();
    BGSStoryEventManager_AddEvent(sink, BGSRelationshipChangeRankEvent_uiIndex, &info);

    MismatchInfo report;
    report.obj = gotA;
    report.expected = expected;
    report.actual = actual;
    BSTEventSource_Notify_28(RelationshipChange_QEventSource(), &report);
}
}   // namespace f4m_140e9f370

// @f4 0x140e9fd50
// PlayerCharacter::Generate1stTo3rdBoneMap   playercharacter.cpp:6806
namespace f4m_140e9fd60 {
class BSFixedString {
    const char* data;
};

class NiCollisionObject;
class NiNode;
struct NiRTTI;

template <class T>
class NiPointer {
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    const BSFixedString& GetName() const { return name; }

    uint32_t refCount;
    BSFixedString name;
    unsigned char sceneData[0xe8];
    NiPointer<NiCollisionObject> collisionObject;
    uint64_t flags;
    unsigned char updateData[0x10];
};

template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* data;
    uint16_t capacity;
    uint16_t freeIndex;
    uint16_t size;
    uint16_t growBy;
};

namespace BSContainer {
enum class ForEachResult {
    kStop,
    kContinue
};
}

class NiNode : public NiAVObject {
public:
    template <class Func>
    BSContainer::ForEachResult ForEachChild(const Func& visit) const {
        auto result = BSContainer::ForEachResult::kContinue;
        for (uint32_t index = 0; result == BSContainer::ForEachResult::kContinue && index < children.freeIndex; ++index) {
            NiAVObject* child = children.data[index].get();
            if (child) {
                result = visit(child);
            }
        }
        return result;
    }

    NiTObjectArray<NiPointer<NiAVObject> > children;
    unsigned char nodeData[8];
};

class BSFlattenedBoneTree : public NiNode {
public:
    int GetBoneIndex(const BSFixedString& name) const;

    int boneCount;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <class A, class B>
    void emplace_back(const A& first, const B& second) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t index = AddUninitialized(allocator, capacity, sizeof(T));
        new (static_cast<T*>(data) + index) T(first, second);
    }
};

class PlayerCharacter {
public:
    void Generate1stTo3rdBoneMap(NiAVObject* object, BSFlattenedBoneTree* firstPersonTree, BSFlattenedBoneTree* thirdPersonTree,
        NiAVObject* excludedObject);

private:
    struct BoneMapEntry {
        BoneMapEntry(const int& first, const int& third) : firstPersonIndex(first), thirdPersonIndex(third) {}

        int firstPersonIndex;
        int thirdPersonIndex;
    };

    unsigned char playerData[0xdc8];
    BSTArray<BoneMapEntry> firstToThirdBoneMap;
};

// src: PC_PDB_2019 (symbol name)
void PlayerCharacter::Generate1stTo3rdBoneMap(NiAVObject* object, BSFlattenedBoneTree* firstPersonTree,
    BSFlattenedBoneTree* thirdPersonTree, NiAVObject* excludedObject) {
    if (object->collisionObject.get() && object != excludedObject) {
        const int thirdPersonIndex = thirdPersonTree->GetBoneIndex(object->GetName());
        const int firstPersonIndex = firstPersonTree->GetBoneIndex(object->GetName());
        if (thirdPersonIndex >= 0 && thirdPersonIndex < thirdPersonTree->boneCount &&
            firstPersonIndex >= 0 && firstPersonIndex < firstPersonTree->boneCount) {
            firstToThirdBoneMap.emplace_back(firstPersonIndex, thirdPersonIndex);
        }
    }

    if (NiNode* node = object->IsNode()) {
        node->ForEachChild([&](NiAVObject* child) -> BSContainer::ForEachResult {
            Generate1stTo3rdBoneMap(child, firstPersonTree, thirdPersonTree, excludedObject);
            return BSContainer::ForEachResult::kContinue;
        });
    }
}
}   // namespace f4m_140e9fd60

// @f4 0x140e9ff20
// PlayerCharacter::Set3D   playercharacter.cpp:5898
namespace f4m_140e9ff30 {
// src: PC_PDB_2019 0x140e9ff30
// PlayerCharacter::Set3D

extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* manager, int32_t* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool alignedPool);

inline void DeallocateFromHeap(void* apMemory)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, apMemory, false);
}

class NiNode;

class NiAVObject
{
public:
	virtual ~NiAVObject();
	virtual void DeleteThis();
	virtual void Unk002();
	virtual void Unk003();
	virtual void Unk004();
	virtual void Unk005();
	virtual NiAVObject* GetAsFadeNode();
	virtual void Unk007();
	virtual void Unk008();
	virtual void Unk009();
	virtual void Unk00A();
	virtual void Unk00B();
	virtual void Unk00C();
	virtual void Unk00D();
	virtual void Unk00E();
	virtual void Unk00F();
	virtual void Unk010();
	virtual void Unk011();
	virtual void Unk012();
	virtual void Unk013();
	virtual void Unk014();
	virtual void Unk015();
	virtual void Unk016();
	virtual void Unk017();
	virtual void Unk018();
	virtual void Unk019();
	virtual void Unk01A();
	virtual void Unk01B();
	virtual void Unk01C();
	virtual void Unk01D();
	virtual void Unk01E();
	virtual void Unk01F();
	virtual void Unk020();
	virtual void Unk021();
	virtual void Unk022();
	virtual void Unk023();
	virtual void Unk024();
	virtual void Unk025();
	virtual void Unk026();
	virtual void Unk027();
	virtual void Unk028();
	virtual void Unk029();
	virtual void Unk02A();
	virtual void Unk02B();
	virtual void Unk02C();
	virtual void Unk02D();
	virtual void Unk02E();
	virtual void Unk02F();
	virtual void Unk030();
	virtual void Unk031();
	virtual void Unk032();
	virtual void Unk033();
	virtual void Unk034();
	virtual void Unk035();
	virtual void Unk036();
	virtual void Unk037();
	virtual void Unk038();
	virtual void Unk039();
	virtual void Unk03A();
	virtual void Unk03B();
	virtual void Unk03C();
	virtual void DetachChildFromScene(NiAVObject* apChild);

	bool IsFadeNodeFlagSet() const { return ((m_uFlags >> 14) & 1) != 0; }

	volatile long m_uiRefCount;
	void* m_name;
	void* m_controllers;
	void* m_extra;
	NiNode* m_pkParent;
	uint8_t m_localTransform[0xd8];
	uint64_t m_uFlags;
};

class NiNode : public NiAVObject
{
public:
	void ClearPlayerAudioOverrides_f(NiAVObject* apThirdPerson3D);
	void SetupPlayerAudioOverrides(NiAVObject* apThirdPerson3D, const void* apPosition);
};

class BipedAnim
{
public:
	~BipedAnim();

	uint32_t DecRef()
	{
		uint32_t uiCount = _InterlockedDecrement(&uiRefCount);
		if (uiCount == 0)
		{
			this->~BipedAnim();
			DeallocateFromHeap(this);
		}
		return uiCount;
	}

	volatile long uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
	void Release()
	{
		if (pObject)
		{
			T* pOld = pObject;
			pObject = 0;
			pOld->DecRef();
		}
	}

	T* pObject;
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
				pOld->DeleteThis();
		}
		return *this;
	}

	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

struct Main
{
	uint8_t unk00[0x100d];
	bool bQuitGame;
};

struct MiscSettings
{
	uint8_t unk00[0x360];
	uint32_t uiFlags;
};

class TESObjectCELL
{
public:
	uint8_t unk00[0x44];
	uint8_t cCellState;
};

namespace BSPrecomputedVisibility {
class MultiCellVisibilityData
{
public:
	void UnregisterDynamicObject(NiAVObject* apObject);
};
}

class PlayerCamera
{
public:
	void Clear1stPersonCamera3D();
};

class TaskQueueInterface
{
public:
	void QueueNodeDetach(NiAVObject* __restrict apNode);
};

void UpdateManagedByteProperty(void* apOwner, unsigned char aucValue);
void ShadowSceneNode_RemoveObject(void* apScene, NiAVObject* apObject, bool abFirst, bool abSecond);

extern Main* DAT_1458cf080;
extern void* BSShaderManager_St;
extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;
extern PlayerCamera* DAT_1458ceb28;
extern MiscSettings* pSaveLoadGame;
extern TaskQueueInterface* TaskQueueInterface_pInstance;

class TESObjectREFR
{
public:
	virtual ~TESObjectREFR();
	virtual void Unk001();
	virtual void Unk002();
	virtual void Unk003();
	virtual void Unk004();
	virtual void Unk005();
	virtual void Unk006();
	virtual void Unk007();
	virtual void Unk008();
	virtual void Unk009();
	virtual void Unk00A();
	virtual void Unk00B();
	virtual void Unk00C();
	virtual void Unk00D();
	virtual void Unk00E();
	virtual void Unk00F();
	virtual void Unk010();
	virtual void Unk011();
	virtual void Unk012();
	virtual void Unk013();
	virtual void Unk014();
	virtual void Unk015();
	virtual void Unk016();
	virtual void Unk017();
	virtual void Unk018();
	virtual void Unk019();
	virtual void Unk01A();
	virtual void Unk01B();
	virtual void Unk01C();
	virtual void Unk01D();
	virtual void Unk01E();
	virtual void Unk01F();
	virtual void Unk020();
	virtual void Unk021();
	virtual void Unk022();
	virtual void Unk023();
	virtual void Unk024();
	virtual void Unk025();
	virtual void Unk026();
	virtual void Unk027();
	virtual void Unk028();
	virtual void Unk029();
	virtual void Unk02A();
	virtual void Unk02B();
	virtual void Unk02C();
	virtual void Unk02D();
	virtual void Unk02E();
	virtual void Unk02F();
	virtual void Unk030();
	virtual void Unk031();
	virtual void Unk032();
	virtual void Unk033();
	virtual void Unk034();
	virtual void Unk035();
	virtual void Unk036();
	virtual void Unk037();
	virtual void Unk038();
	virtual void Unk039();
	virtual void Unk03A();
	virtual void Unk03B();
	virtual void Unk03C();
	virtual void Unk03D();
	virtual void Unk03E();
	virtual void Unk03F();
	virtual void Unk040();
	virtual void Unk041();
	virtual void Unk042();
	virtual void Unk043();
	virtual void Unk044();
	virtual void Unk045();
	virtual void Unk046();
	virtual void Unk047();
	virtual void Unk048();
	virtual void Unk049();
	virtual void Unk04A();
	virtual void Unk04B();
	virtual void Unk04C();
	virtual void Unk04D();
	virtual void Unk04E();
	virtual void Unk04F();
	virtual void Unk050();
	virtual void Unk051();
	virtual void Unk052();
	virtual void Unk053();
	virtual void Unk054();
	virtual void Unk055();
	virtual void Unk056();
	virtual void Unk057();
	virtual void Unk058();
	virtual void Unk059();
	virtual void Unk05A();
	virtual void Unk05B();
	virtual void Unk05C();
	virtual void Unk05D();
	virtual void Unk05E();
	virtual void Unk05F();
	virtual void Unk060();
	virtual void Unk061();
	virtual void Unk062();
	virtual void Unk063();
	virtual void Unk064();
	virtual void Unk065();
	virtual void Unk066();
	virtual void Unk067();
	virtual void Unk068();
	virtual void Unk069();
	virtual void Unk06A();
	virtual void Unk06B();
	virtual void Unk06C();
	virtual void Unk06D();
	virtual void Unk06E();
	virtual void Unk06F();
	virtual void Unk070();
	virtual void Unk071();
	virtual void Unk072();
	virtual void Unk073();
	virtual void Unk074();
	virtual void Unk075();
	virtual void Unk076();
	virtual void Unk077();
	virtual void Unk078();
	virtual void Unk079();
	virtual void Unk07A();
	virtual void Unk07B();
	virtual void Unk07C();
	virtual void Unk07D();
	virtual void Unk07E();
	virtual void Unk07F();
	virtual void Unk080();
	virtual void Unk081();
	virtual void Unk082();
	virtual void Unk083();
	virtual void Unk084();
	virtual void Unk085();
	virtual void Unk086();
	virtual void Unk087();
	virtual void Unk088();
	virtual void Unk089();
	virtual NiAVObject* Get3D(bool abFirstPerson) const;
	virtual NiAVObject* Get3D() const;

	uint8_t unk08[0xb0];
	TESObjectCELL* parentCell;
	uint8_t unkC0[0x10];
	float position[3];
};

class Actor : public TESObjectREFR
{
public:
	virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);
};

struct CellArray
{
	void Clear()
	{
		if (kAllocator.data)
		{
			kAllocator.Deallocate();
			kBase.size = 0;
		}
	}

	BSTArrayHeapAllocator kAllocator;
	BSTArrayBase kBase;
};

class PlayerCharacter : public Actor
{
public:
	virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);

	uint8_t unkE0[0x348];
	BSTSmartPointer<BipedAnim> spBiped;
	uint8_t unk430[0x740];
	BSTSmartPointer<BipedAnim> sp1stPersonBipedAnim;
	NiPointer<NiNode> sp1stPerson3D;
	NiAVObject* p1stPersonTorso;
	NiAVObject* p1stPersonEye;
	uint8_t unkB90[0x238];
	CellArray kCells;
};

void PlayerCharacter::Set3D(NiAVObject* apObject, bool abQueue3DTasks)
{
	if (!apObject)
	{
		if (!DAT_1458cf080->bQuitGame)
		{
			if (sp1stPerson3D)
				ShadowSceneNode_RemoveObject(BSShaderManager_St, sp1stPerson3D->IsFadeNodeFlagSet() ? sp1stPerson3D->GetAsFadeNode() : 0, true, true);
			if (Get3D(false))
			{
				NiAVObject* p3D = Get3D(false);
				ShadowSceneNode_RemoveObject(BSShaderManager_St, p3D->IsFadeNodeFlagSet() ? p3D->GetAsFadeNode() : 0, true, true);
			}
		}

		sp1stPersonBipedAnim.Release();
		spBiped.Release();

		if (Get3D(true))
		{
			BSPrecomputedVisibility::MultiCellVisibilityData* pVisibility = DAT_1458d0aa8;
			pVisibility->UnregisterDynamicObject(Get3D(true));
		}
		if (Get3D(false))
		{
			BSPrecomputedVisibility::MultiCellVisibilityData* pVisibility = DAT_1458d0aa8;
			pVisibility->UnregisterDynamicObject(Get3D(false));
		}

		sp1stPerson3D->ClearPlayerAudioOverrides_f(TESObjectREFR::Get3D());
	}

	Actor::Set3D(apObject, abQueue3DTasks);

	if (!apObject)
	{
		DAT_1458ceb28->Clear1stPersonCamera3D();
		if (!(static_cast<uint8_t>(pSaveLoadGame->uiFlags >> 1) & 1))
			UpdateManagedByteProperty(DAT_1458ceb28, 0);

		if (sp1stPerson3D)
		{
			if (sp1stPerson3D->m_pkParent)
			{
				if (parentCell && parentCell->cCellState == 8 && abQueue3DTasks)
					TaskQueueInterface_pInstance->QueueNodeDetach(sp1stPerson3D);
				else
					sp1stPerson3D->m_pkParent->DetachChildFromScene(sp1stPerson3D);
			}
			sp1stPerson3D = 0;
			p1stPersonTorso = 0;
			p1stPersonEye = 0;
		}

		kCells.Clear();
	}
	else
	{
		sp1stPerson3D->SetupPlayerAudioOverrides(TESObjectREFR::Get3D(), position);
	}
}
}   // namespace f4m_140e9ff30

// @f4 0x140ea0d20
// PlayerCharacter::RemoveWeapon   playercharacter.cpp:14085
namespace f4m_140ea0d30 {
class NiAVObject;
class BipedAnim;

class TESForm {
public:
    virtual ~TESForm();
};

class TESObjectWEAP : public TESForm {
public:
    uint8_t GetWeaponType() const { return *((const uint8_t*)this + 0x2cf); }
};

template <class T>
class BGSObjectInstanceT {
public:
    T* pObject;
    void* pInstanceData;
};

class BGSEquipIndex {
public:
    uint32_t uiIndex;
};

enum BIPED_OBJECT { BIPED_OBJECT_NONE = 0 };

class BipedHolder {
public:
    BipedAnim* pBiped;
};

class VATS;
extern VATS* DAT_1458e2a30;
class VATS {
public:
    void QuitVATSPlayback(bool a, bool b, bool c);
    int GetMode() const { return *(const int*)((const char*)this + 0x40); }
};

class TESObjectREFR : public TESForm {
public:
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
    virtual BipedHolder* GetBiped(bool abFirstPerson);
    virtual NiAVObject* Get3D() const;
};

class BipedAnim {
public:
    static BIPED_OBJECT GetBipedObject(TESObjectREFR* arRef, TESForm* apObject, BGSEquipIndex aEquipIndex);
    void RemoveBipedWeapon(BIPED_OBJECT aeObject, bool abQueue3DTasks);
};

namespace PerkUtilities { void RemoveGrenadeTrajectory(); }

class Actor : public TESObjectREFR {
public:
    virtual void RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex, bool abQueue3DTasks);
};

class PlayerCharacter : public Actor {
public:
    virtual void RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex, bool abQueue3DTasks);
};

// src: PC_PDB_2019 0x140ea0d30
void PlayerCharacter::RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex, bool abQueue3DTasks)
{
    if (TESObjectREFR::Get3D()) {
        BipedHolder* holder = GetBiped(true);
        if (DAT_1458e2a30 && DAT_1458e2a30->GetMode() == 1)
            DAT_1458e2a30->QuitVATSPlayback(false, true, false);
        BipedAnim* biped = holder->pBiped;
        if (biped) {
            BIPED_OBJECT slot = BipedAnim::GetBipedObject(this, arWeapon.pObject, aEquipIndex);
            biped->RemoveBipedWeapon(slot, abQueue3DTasks);
        }
        Actor::RemoveWeapon(arWeapon, aEquipIndex, abQueue3DTasks);
        if (arWeapon.pObject) {
            uint8_t t = arWeapon.pObject->GetWeaponType();
            if ((uint8_t)(t - 10) <= 1)
                PerkUtilities::RemoveGrenadeTrajectory();
        }
    }
}
}   // namespace f4m_140ea0d30

// @f4 0x140ea0e30
// PlayerCharacter::CheckPoisonWeapon   playercharacter.cpp:9427
namespace f4m_140ea0e40 {
extern int BGSEquipIndex_DEFAULT;
extern const char* DAT_143731d38;
extern const char* DAT_14372e840;
extern const char* DAT_14372e828;
extern const char* DAT_14372e858;
extern void* DAT_1458d0ae8;
extern char DAT_142c4bb83[];
extern char DAT_142d45538[];
extern void* DAT_142c9a440[];

struct Session_140ea0e40
{
    uint8_t unk00[0xf8];          
    void* unkF8;                   
    uint8_t unk100[0xb00];        
    void* unkC00;                  
};

struct RefCounted_140ea0e40
{
    virtual void unk00(uint32_t flags) = 0;

    uint32_t refCount;             
};

struct CellInterface_140ea0e40
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual const char* unk40();
};

struct Record_140ea0e40
{
    uint8_t unk00[0x68];                  
    CellInterface_140ea0e40 unk68;        
    uint8_t unk70[0x25f];                 
    uint8_t kind;                         
};

struct Holder_140ea0e40
{
    Record_140ea0e40* record;             
    RefCounted_140ea0e40* owner;          
};

struct Object_140ea0e40
{
    void** vtable;                        
    uint32_t unk08;                       
    void (*unk10)();                      
};

struct Locals_140ea0e40
{
    Holder_140ea0e40 holder;              
    char formatBuffer[0x100];             
};

extern "C" void Actor_GetCurrentWeapon(Session_140ea0e40* session, Holder_140ea0e40* holder, int context);
extern "C" void* Actor_GetCurrentWeaponPoison(Session_140ea0e40* session, int context);
extern "C" const char* BGSInventoryList_GetDisplayFullName(void* target, Record_140ea0e40* record, uint32_t flags);
extern "C" void MessageMenuManager_CreateOKMessage(void* ui, const char* title, const char* message, void* callback, uint32_t flags, uint8_t extra);
extern "C" void MessageMenuManager_CreateYesNoMessage(void* ui, const char* title, const char* message, void* callback, uint32_t flags, uint8_t extra, uint8_t extra2);
extern "C" void PlayerCharacter_PoisonWeapon();

int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);
void* AllocateDefaultAlignedBytes(uint64_t size);

void PlayerCharacter_CheckPoisonWeapon(Session_140ea0e40* session, void* argument)
{
    Locals_140ea0e40 locals;

    Actor_GetCurrentWeapon(session, &locals.holder, BGSEquipIndex_DEFAULT);

    Record_140ea0e40* record = locals.holder.record;
    RefCounted_140ea0e40* owner = locals.holder.owner;

    if (owner != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&owner->refCount)) == 0)
        owner->unk00(1);

    if (argument == 0)
        return;

    const char* message;
    if (record == 0 || record->kind == 0)
    {
        message = DAT_14372e828;
    }
    else if (record->kind == 8)
    {
        message = DAT_143731d38;
    }
    else if (Actor_GetCurrentWeaponPoison(session, BGSEquipIndex_DEFAULT) != 0)
    {
        message = DAT_14372e840;
    }
    else
    {
        void* target = session->unkF8;
        session->unkC00 = argument;

        const char* detail;
        if (target != 0)
            detail = BGSInventoryList_GetDisplayFullName(target, record, 0);
        else
            detail = record->unk68.unk40();

        FormatTextBuffer(locals.formatBuffer, 0x100, DAT_142d45538, DAT_14372e858, detail);

        Object_140ea0e40* callback = static_cast<Object_140ea0e40*>(AllocateDefaultAlignedBytes(0x18));
        if (callback != 0)
        {
            void** callbackVtable = DAT_142c9a440;
            callback->unk08 = 0;
            callback->vtable = callbackVtable;
            callback->unk10 = PlayerCharacter_PoisonWeapon;
        }

        MessageMenuManager_CreateYesNoMessage(DAT_1458d0ae8, DAT_142c4bb83, locals.formatBuffer, callback, 0x1a, 0, 0);
        return;
    }

    MessageMenuManager_CreateOKMessage(DAT_1458d0ae8, DAT_142c4bb83, message, 0, 0x1a, 0);
}
}   // namespace f4m_140ea0e40

// @f4 0x140ea1900
// PlayerCharacter::GetLevelProgressPct   playercharacter.cpp:6423
namespace f4m_140ea1910 {
// A provider object embedded in the owner: the requested value is its vtable's
// second entry.  src: reasoned name
struct ProviderVtbl {
    char pad00[0x08];
    float (__fastcall* get)(void* self, void* argument);  // +0x08
};

struct Provider {
    ProviderVtbl* vtbl;  // +0x00
};

// The global manager whose field at +0xd0 is the provider argument.
// src: reasoned name
struct GameManager {
    char pad00[0xd0];
    void* argument;  // +0xd0
};

// The owner: an embedded provider at +0x58.  src: reasoned name
struct Owner {
    char pad00[0x58];
    Provider provider;  // +0x58
};

extern "C" uint16_t Actor_GetLevel(Owner* self);
extern "C" float GamePlayFormulas_GetRequiredExperiencePoints(int index);
extern "C" GameManager* BSTSingletonImplicit_QInstance_3();

// Returns the normalised position of a point along the indexed timeline; a
// negative input is resolved through the provider first.  src: reasoned name
extern "C" float PlayerCharacter_GetLevelProgressPct(Owner* self, float value)
{
    uint16_t index = Actor_GetLevel(self);
    float high = GamePlayFormulas_GetRequiredExperiencePoints(index + 1);
    float low = GamePlayFormulas_GetRequiredExperiencePoints(index);
    float span = high - low;
    if (span > 0.0f) {
        if (!(value >= 0.0f)) {
            GameManager* manager = BSTSingletonImplicit_QInstance_3();
            Provider* provider = &self->provider;
            value = provider->vtbl->get(provider, manager->argument);

            int current = Actor_GetLevel(self);
            value = value - GamePlayFormulas_GetRequiredExperiencePoints(current);
        }

        float result = value / span;
        if (result > 1.0f)
            return 1.0f;
        if (!(result >= 0.0f))
            return 0.0f;
        return result;
    }
    return 0.0f;
}
}   // namespace f4m_140ea1910

// @f4 0x140ea1a60
// PlayerCharacter::BeginLevelUp   playercharacter.cpp:6462
namespace f4m_140ea1a70 {
struct Object;
struct PlayerCharacter;

struct Object
{
    uint8_t unknown000[0x68];
    uint8_t unknown068[0x70];
    void* unknown0d8;
};

struct PlayerCharacter
{
    void BeginLevelUp();

    uint8_t unknown000[0x338];
    uint8_t unknown338[0x8];
};

extern uint32_t BGSIncreaseLevelEvent_uiIndex;
Object* BSTSingletonImplicit_QInstance_3();
void TESActorBaseData_SetLevel(uint8_t*, uint16_t);  // SetFormComponentWord7 (src: f4decomp symbol map)
Object* BSTSingletonImplicit_QInstance_2();
void BGSIncreaseLevelEvent_ctor(uint8_t*, uint32_t);  // BGSIncreaseLevelEvent::BGSIncreaseLevelEvent (src: PDB 1.10.155)
uint32_t BGSStoryEventManager_AddEvent(Object*, uint32_t, uint8_t*);  // BGSStoryEventManager::AddEvent (src: PDB 1.10.155)
void nsLevelUpMenu_TriggerLevelUpSound();  // nsLevelUpMenu::TriggerLevelUpSound (src: PDB 1.10.155)
Object* Actor_GetActorBase(PlayerCharacter*);  // Actor::GetActorBase (src: PDB 1.10.155)
uint16_t Actor_GetLevel(PlayerCharacter*);  // Actor::GetLevel (src: PDB 1.10.155)
void ActorValueStorage_RemoveBaseActorValue(uint8_t*, void*);  // ActorValueStorage::RemoveBaseActorValue (src: PDB 1.10.155)
Object* LevelIncrease_QEventSource();  // LevelIncrease::`anonymous namespace'::QEventSource (src: PDB 1.10.155)
void BSTEventSource_Notify_19(Object*, uint32_t*);
Object* BSAudioManager_QInstance();  // BSAudioManager::QInstance (src: PDB 1.10.155)
void BSAudioManager_Precache(Object*, char*, float, uint32_t);  // BSAudioManager::Precache (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, class names)
void PlayerCharacter::BeginLevelUp()
{
    uint16_t value;
    Object* object;
    uint8_t count[8];
    uint32_t index[2];

    value = Actor_GetLevel(this);
    value = value + 1;
    object = BSAudioManager_QInstance();
    BSAudioManager_Precache(object, "UILevelUp", 18.0, 0);
    BGSIncreaseLevelEvent_ctor(count, (uint32_t)value);
    object = BSTSingletonImplicit_QInstance_2();
    BGSStoryEventManager_AddEvent(object, BGSIncreaseLevelEvent_uiIndex, count);
    index[0] = (uint32_t)value;
    object = LevelIncrease_QEventSource();
    BSTEventSource_Notify_19(object, index);
    object = Actor_GetActorBase(this);
    TESActorBaseData_SetLevel(object->unknown068, value);
    object = BSTSingletonImplicit_QInstance_3();
    ActorValueStorage_RemoveBaseActorValue(this->unknown338, object->unknown0d8);
    nsLevelUpMenu_TriggerLevelUpSound();
}
}   // namespace f4m_140ea1a70

// @f4 0x140ea1b70
// PlayerCharacter::FinishLevelUp   playercharacter.cpp:6517
namespace f4m_140ea1b80 {
class PlayerCharacter;
class ProcessLists;
class TESDataHandler;
class PlayerCharacter {
public:
    void FinishLevelUp();
};
class ProcessLists {
public:
    void InitActorLeveledItems();
};
class TESDataHandler {
public:
    void UpdateAutoCalcNPCs();
};

extern uint8_t * DAT_1458cee98;
extern uint8_t * DAT_1458cf080;
uint8_t * BSTSingletonImplicit_QInstance_3();

uint32_t ProcessLists_ForAllActors(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x140ea1b80
void PlayerCharacter::FinishLevelUp()
{
    uint8_t *self = (uint8_t *)this;
    uint64_t v1;
    int64_t v2;
    uint64_t v3;
    uint8_t *v4;
    float v5;
    uint64_t home_8;

    ((TESDataHandler *)(DAT_1458cf080))->UpdateAutoCalcNPCs();
    ((ProcessLists *)(DAT_1458cee98))->InitActorLeveledItems();
    ProcessLists_ForAllActors(DAT_1458cee98,(uint8_t *)(&home_8));
    v4 = BSTSingletonImplicit_QInstance_3();
    v1 = *(uint64_t *)(v4 + 0xd8);
    v4 = BSTSingletonImplicit_QInstance_3();
    v2 = *(int64_t *)(self + 0x58);
    v3 = *(uint64_t *)(v4 + 0xd8);
    v5 = (*(float (**)(uint8_t *, uint64_t, uint64_t))(v2 + 0x38))(self + 0x58,2,v1);
    (*(void (**)(uint8_t *, uint64_t, float))(v2 + 0x40))(self + 0x58,v3,-v5);
    v4 = BSTSingletonImplicit_QInstance_3();
    v1 = *(uint64_t *)(v4 + 8);
    v4 = BSTSingletonImplicit_QInstance_3();
    v2 = *(int64_t *)(self + 0x58);
    v3 = *(uint64_t *)(v4 + 8);
    v5 = (*(float (**)(uint8_t *, uint64_t, uint64_t))(v2 + 0x38))(self + 0x58,2,v1);
    (*(void (**)(uint8_t *, uint64_t, float))(v2 + 0x40))(self + 0x58,v3,-v5);
    v4 = BSTSingletonImplicit_QInstance_3();
    v1 = *(uint64_t *)(v4 + 0x240);
    v4 = BSTSingletonImplicit_QInstance_3();
    v2 = *(int64_t *)(self + 0x58);
    v3 = *(uint64_t *)(v4 + 0x240);
    v5 = (*(float (**)(uint8_t *, uint64_t, uint64_t))(v2 + 0x38))(self + 0x58,2,v1);
    (*(void (**)(uint8_t *, uint64_t, float))(v2 + 0x40))(self + 0x58,v3,-v5);
    *(uint32_t *)(self + 0xbd0) = 0;
    return;
}
}   // namespace f4m_140ea1b80

// @f4 0x140ea1d50
// PlayerCharacter::RaiseLevelTo   playercharacter.cpp:6574
namespace f4m_140ea1d60 {
class ActorValueInfo;
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
    virtual void SetBaseActorValue(const ActorValueInfo&, float);
    virtual void ModBaseActorValue(const ActorValueInfo&, float);
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

private:
    unsigned char referenceData[0x50];
};

class Actor : public TESObjectREFR, public ActorValueOwner {
public:
    unsigned short GetLevel() const;

};

class PlayerCharacter : public Actor {
public:
    void RaiseLevelTo(unsigned int level);
    void SynchronizePlayerLevelAndExperience();
};

class ActorValue {
public:
    unsigned char precedingExperience[0xd0];
    ActorValueInfo* experience;
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ConsoleLog {
public:
    void PrintLine(const char* format, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

namespace GamePlayFormulas {
float GetRequiredExperiencePoints(unsigned int level);
}

// src: PC_PDB_2019 0x140ea1d60
void PlayerCharacter::RaiseLevelTo(unsigned int level)
{
    const unsigned int currentLevel = GetLevel();
    const float minimumXP = GamePlayFormulas::GetRequiredExperiencePoints(currentLevel);
    const float nextLevelXP = GamePlayFormulas::GetRequiredExperiencePoints(currentLevel + 1);
    const ActorValueInfo& experience = *BSTSingletonImplicit<ActorValue>::QInstance().experience;
    const float currentXP = GetActorValue(experience);
    if (!(currentXP >= minimumXP) || currentXP >= nextLevelXP) {
        DAT_1458e0ae0->PrintLine("Fixing Experience/Level Mismatch.  Please see warnings.txt logfile for information.");
        SynchronizePlayerLevelAndExperience();
    }

    if (level < currentLevel) {
        DAT_1458e0ae0->PrintLine("Player Level is not changed.  Player is currently at level %u.  Level was requested to be changed to %u.   We do not support leveling the player down.", currentLevel, level);
    } else if (level == currentLevel) {
        DAT_1458e0ae0->PrintLine("Player Level is not changed.  Player is already at the requested level of %u.", level);
    } else {
        const float award = GamePlayFormulas::GetRequiredExperiencePoints(level) - currentXP + 1.0f;
        DAT_1458e0ae0->PrintLine("Current Level is %u, Current XP is %0.f", currentLevel, currentXP);
        DAT_1458e0ae0->PrintLine("Awarding %0.f XP", award);
        const ActorValueInfo& experienceToAward = *BSTSingletonImplicit<ActorValue>::QInstance().experience;
        ModBaseActorValue(experienceToAward, award);
        DAT_1458e0ae0->PrintLine("Player level has been raised from %u to %u", currentLevel, level);
    }
}
}   // namespace f4m_140ea1d60

// @f4 0x140ea1ec0
// PlayerCharacter::Resurrect   playercharacter.cpp:6626
namespace f4m_140ea1ed0 {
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
    uint8_t pad8[0x2f8];
    void* m300;
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30;
};

struct Object3
{
    uint8_t pad0[0x428];
    void* m428;
};

extern int DAT_1438cce00;
extern int hPlayer;
extern unsigned char DAT_1438cc980[];
extern void* DAT_1458cee98;
void TESObjectREFR_InitAnimation(Object*);
int Actor_GetCurrentProcessType(Object*);
void Actor_Resurrect(Object*, int, int);
void* AIProcess_ctor(void*);
void* AIProcess_dtor(void*);
void* AIProcess_MoveToHigh(void*, Object*);
void* ProcessLists_RemoveReference(void*, void*, int);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void PlayerCharacter_Resurrect(Object* apArg1)
{
    void* value5 = apArg1->m300;
    if (apArg1->m300 != 0)
    {
        void* value = apArg1->m300;
        AIProcess_dtor(apArg1->m300);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value, 0);
        value5 = value;
    }
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result5 = MemoryManager_Allocate(DAT_1438cc980, 0xe8, 0, 0);
    void* value9 = result5;
    if (result5 != 0)
    {
        void* result6 = AIProcess_ctor(result5);
        value9 = result6;
    }
    apArg1->m300 = value9;
    {
        int tmp;
        tmp = hPlayer;
        void* value10 = DAT_1458cee98;
        int result7 = Actor_GetCurrentProcessType(apArg1);
        ProcessLists_RemoveReference(value10, &tmp, result7);
        AIProcess_MoveToHigh(apArg1->m300, apArg1);
        tmp = hPlayer;
        value10 = DAT_1458cee98;
        int result10 = Actor_GetCurrentProcessType(apArg1);
        ProcessLists_RemoveReference(value10, &tmp, result10);
    }
    ((Object3*)apArg1)->m428;
    apArg1->vf133();
    Actor_Resurrect(apArg1, 0, 0);
    TESObjectREFR_InitAnimation(apArg1);
}
}   // namespace f4m_140ea1ed0

// @f4 0x140ea2030
// PlayerCharacter::IsActorFollowingEscortingPlayer   playercharacter.cpp:8234
namespace f4m_140ea2040 {
class Actor;
class TESBoundObject;

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() throw() {
        long count = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if ((count & 0x3ff) == 0) DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceState[0xe0 - 0x30];
    TESBoundObject* pObjectReference;
};
extern unsigned int BSUntypedPointerHandle_hNull;
template<class T> class NiPointer;
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() throw() : iBits(BSUntypedPointerHandle_hNull) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) throw() : iBits(aRhs.iBits) {}
    unsigned int iBits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
};

template <class T>
class NiPointer {
public:
    NiPointer() throw() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& rhs) throw() : m_pObject(rhs.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() throw()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject) throw()
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    T* operator->() const throw() { return m_pObject; }
    operator T*() const throw() { return m_pObject; }
    T* m_pObject;
};

template <class Handle>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


class Actor;
class AIProcess;
class PackageTarget;
typedef BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > RefHandle;
struct PACKAGE_DATA {
    unsigned iPackFlags;
    unsigned char cPackType;
};
class TESPackage : public TESForm {
public:
    PACKAGE_DATA PackData;
    char packageState[0x40-0x28];
    PackageTarget* pPackTarg;
};
struct ActorPackage {
    char state[0x18];
    RefHandle hTarget;
};
class AIProcess {
public:
    char processLevels[0x18];
    ActorPackage CurrentPackage;
    bool GetEndAlarm() const throw();
    bool CheckforNewPackage(Actor*, bool) throw();
};
extern bool AIProcess_QTalkingtoPC(const AIProcess* self) throw();
extern TESPackage* AIProcess_GetPackageThatIsRunning(AIProcess* self) throw();
extern TESPackage* AIProcess_GetRunOncePackage(AIProcess* self) throw();
extern TESBoundObject* PackageTarget_GetTargObject(const PackageTarget* self) throw();
struct ReferenceMethods {
    void* preceding[192];
    bool (*IsDead)(const TESObjectREFR*, bool);
};
class Actor : public TESObjectREFR {
public:
    char actorState[0x130-0xe8];
    unsigned movementState;
    char actorValues[0x2d0-0x134];
    unsigned m_uFlags;
    char processState[0x300-0x2d4];
    AIProcess* pCurrentProcess;
    bool IsDead(bool abNotEssential) const {
        return (*reinterpret_cast<ReferenceMethods* const*>(this))->IsDead(this,abNotEssential);
    }
    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }
    bool TestActorFlag(unsigned bit) const { return (m_uFlags >> bit) & 1; }
    bool IsFollowing(Actor*) throw();
    bool IsEscortingPlayer() throw();
    void EndInterruptPackage(bool) throw();
    TESPackage* GetPackageSetAsPcurrent() throw();
};
class PlayerCharacter : public Actor {
public:
    bool IsActorFollowingEscortingPlayer(Actor* apActor);
};
extern PlayerCharacter* pPlayer_f;
extern RefHandle hPlayer;
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
public:
    unsigned previous;
    explicit MemoryContext(unsigned context) throw() : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() throw() { etMemContextS = previous; }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> RefManager;
// src: PC_PDB_2019 0x140ea2040
bool PlayerCharacter::IsActorFollowingEscortingPlayer(Actor* apActor)
{
    bool follows = false;
    if (!apActor->IsDead(false) && !apActor->IsDisabled() && !apActor->TestActorFlag(31) &&
        (apActor->movementState & 0x1e0000) != 0xc0000) {
        if (pCurrentProcess->GetEndAlarm() && !AIProcess_QTalkingtoPC(apActor->pCurrentProcess))
            apActor->EndInterruptPackage(false);
        TESPackage* running = AIProcess_GetPackageThatIsRunning(apActor->pCurrentProcess);
        TESPackage* runOnce = AIProcess_GetRunOncePackage(apActor->pCurrentProcess);
        if ((!runOnce || runOnce->PackData.cPackType != 32) && (!running || running->PackData.cPackType != 1))
            apActor->pCurrentProcess->CheckforNewPackage(apActor, true);
        TESPackage* current = apActor->GetPackageSetAsPcurrent();
        if (current) {
            MemoryContext scope(112);
            if (current->PackData.cPackType == 1 || current->PackData.cPackType == 7) {
                if (current->pPackTarg) {
                    NiPointer<TESObjectREFR> spref;
                    const RefHandle target = apActor->pCurrentProcess->CurrentPackage.hTarget;
                    RefManager::GetSmartPointer(target, spref);
                    if (!spref) {
                        TESBoundObject* object = PackageTarget_GetTargObject(current->pPackTarg);
                        if (object && object == pPlayer_f->pObjectReference) {
                            const RefHandle player = hPlayer;
                            RefManager::GetSmartPointer(player, spref);
                        }
                    }
                    if (spref == pPlayer_f) follows = !(current->PackData.iPackFlags & 0x10000);
                }
            } else {
                follows = apActor->IsFollowing(pPlayer_f) || apActor->IsEscortingPlayer();
            }
        }
    }
    return follows;
}
}   // namespace f4m_140ea2040

// @f4 0x140ea2260
// PlayerCharacter::IsActorFollowingPlayer   playercharacter.cpp:8216
namespace f4m_140ea2270 {
class Reference_140ea2270
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual bool Query600(int flag);
    char pad[0x10 - 8];
    uint32_t flags10;
    char pad14[0x130 - 0x14];
    uint32_t flags130;
    char pad134[0x2d0 - 0x134];
    uint32_t flags2d0;
    char pad2d4[0x300 - 0x2d4];
    void* process;

    bool IsFlag10() const { return (flags10 >> 11) & 1; }
    bool IsFlag2d0() const { return (flags2d0 >> 31) & 1; }
};

extern uint32_t hPlayer;

bool Actor_IsWaiting(Reference_140ea2270* ref);
uint32_t* AIProcess_GetFollowTarget(void* process, uint32_t* out);

struct Checker_140ea2270
{
    bool PlayerCharacter_IsActorFollowingPlayer(Reference_140ea2270* ref);
};

bool Checker_140ea2270::PlayerCharacter_IsActorFollowingPlayer(Reference_140ea2270* ref)
{
    bool result = false;
    if (!Actor_IsWaiting(ref) && !ref->Query600(0)
        && !ref->IsFlag10()
        && !ref->IsFlag2d0()
        && (ref->flags130 & 0x1e0000) != 0xc0000) {
        uint32_t tmp;
        if (*AIProcess_GetFollowTarget(ref->process, &tmp) == hPlayer) {
            if (!Actor_IsWaiting(ref))
                result = true;
        }
    }
    return result;
}
}   // namespace f4m_140ea2270

// @f4 0x140ea38a0
// PlayerCharacter::StopDialogueCamera   playercharacter.cpp:11851
namespace f4m_140ea38b0 {
struct GameSettings;
extern GameSettings* DAT_1458ceb28;
extern float DAT_143795f80;
struct PlayerCharacter;
extern PlayerCharacter* pPlayer_f;

bool PlayerCamera_QCameraEquals(GameSettings* settings, uint32_t id);
void PlayerCamera_StopDialogueMode(GameSettings* settings, bool value);

struct ActorProcess;
void AIProcess_ClearDialogHeadTrackTarget(ActorProcess* process, PlayerCharacter* player, uint32_t flags);

struct Hud;
Hud* PlayerInDialogueChanged_QEventSource();
void BSTEventSource_Notify_25(Hud* hud, bool* flag);

struct PlayerControls {
    void PlayerCharacter_StopDialogueCamera(bool enable, bool silent);
    void Actor_ClearPath();

    uint8_t unk000[0x2d0];
    uint32_t flags;
    uint8_t unk2d4[0x2c];
    ActorProcess* process;
    uint8_t unk308[0xa84];
    float timer;
    uint8_t unkd90[0x64];
    uint8_t mode;
    uint8_t unkdf5[0xc];
    uint8_t unke01Low : 6;
    uint8_t enabled : 1;
    uint8_t unke01High : 1;
};

// Switches the control mode on or off.
void PlayerControls::PlayerCharacter_StopDialogueCamera(bool enable, bool silent) {
    if (!PlayerCamera_QCameraEquals(DAT_1458ceb28, 0xc)) {
        return;
    }
    if (process) {
        AIProcess_ClearDialogHeadTrackTarget(process, pPlayer_f, 0);
    }
    if (enable && !silent) {
        timer = DAT_143795f80;
    }
    this->enabled = enable;
    PlayerCamera_StopDialogueMode(DAT_1458ceb28, silent);
    Actor_ClearPath();
    flags &= ~0x400000u;
    mode = 2;
    bool refresh = false;
    BSTEventSource_Notify_25(PlayerInDialogueChanged_QEventSource(), &refresh);
}
}   // namespace f4m_140ea38b0

// @f4 0x140ea3980
// PlayerCharacter::StartDialogueCameraOrCenterOnTarget   playercharacter.cpp:11876
namespace f4m_140ea3990 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class HandleManager;
template <unsigned int IndexBits, unsigned int GenerationBits> class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
    const uint32_t& GetNativeHandle() const { return value; }

private:
    uint32_t value;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

struct SmartPtr_14000ac90 {
    TESObjectREFR* object;
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& result);

static void ResolveDialogueTarget(const uint32_t& handle, SmartPtr_14000ac90& result)
{
    result.object = nullptr;
    ResolveHandle_14000ac90(&handle, result);
}

class MenuTopicManager {
public:
    char beforeDialogueActor[0x14];
    BSPointerHandle<TESObjectREFR> dialogueActorHandle;
    char beforeDialogueRotation[0x56 - 0x18];
    bool bCenterOnDialogueTarget;
};

class PlayerCharacter {
public:
    void StartDialogueCameraOrCenterOnTarget(TESObjectREFR* target);
    void StartDialogueRotation(TESObjectREFR* target, bool force);
};

extern "C" MenuTopicManager* DAT_1458ceb30;
extern "C" PlayerCharacter* pPlayer_f;
extern "C" TESObjectREFR* DAT_145ac7ba0;

// src: PC_PDB_2019 0x140ea3990
void PlayerCharacter::StartDialogueCameraOrCenterOnTarget(TESObjectREFR* target)
{
    const uint32_t dialogueHandle = DAT_1458ceb30->dialogueActorHandle.GetNativeHandle();
    SmartPtr_14000ac90 dialogueTarget;
    ResolveDialogueTarget(dialogueHandle, dialogueTarget);
    if (target) {
        SmartPtr_14000ac90 explicitTarget;
        ResolveDialogueTarget(target->GetHandle().GetNativeHandle(), explicitTarget);
        if (dialogueTarget.object != explicitTarget.object) {
            TESObjectREFR* oldTarget = dialogueTarget.object;
            if (explicitTarget.object)
                explicitTarget.object->IncRefCount();
            dialogueTarget.object = explicitTarget.object;
            if (oldTarget)
                oldTarget->DecRefCount();
        }
        if (explicitTarget.object)
            explicitTarget.object->DecRefCount();
    }
    if (TESObjectREFR* reference = dialogueTarget.object) {
        DAT_145ac7ba0 = reference;
        DAT_1458ceb30->bCenterOnDialogueTarget = true;
        pPlayer_f->StartDialogueRotation(reference, true);
        reference->DecRefCount();
    }
}
}   // namespace f4m_140ea3990

// @f4 0x140ea3ad0
// PlayerCharacter::StopRotation   playercharacter.cpp:11510
namespace f4m_140ea3ae0 {
struct NiPoint2
{
    float x, y;
    NiPoint2(float ax, float ay) : x(ax), y(ay) {}
};

struct PlayerCamera
{
    char pad00[0x194];
    float fRotation;    // 0x194
};

class MenuTopicManager
{
public:
    void ResetInputLayer();
};

extern PlayerCamera* DAT_1458ceb28;
extern MenuTopicManager* DAT_1458ceb30;
extern uint64_t DAT_145b5b6d8;
extern NiPoint2 DAT_1437960b4;
extern NiPoint2 DAT_1437960bc;
extern float DAT_1437960c8;
extern bool DAT_1437960cc;
extern float DAT_1437960c4;

class Actor
{
public:
    float GetLooking() const;
};

class PlayerCharacter : public Actor
{
public:
    void StopRotation();
};

// src: PC_PDB_2019 0x140ea3ae0
void PlayerCharacter::StopRotation()
{
    float yaw = DAT_1458ceb28->fRotation;
    NiPoint2 currRotation(yaw, GetLooking());
    DAT_1437960b4 = currRotation;
    DAT_1437960bc = currRotation;
    DAT_1437960c8 = (float)DAT_145b5b6d8;
    DAT_1437960cc = false;
    DAT_1437960c4 = 0.0f;
    DAT_1458ceb30->ResetInputLayer();
}
}   // namespace f4m_140ea3ae0

// @f4 0x140ea3d80
// PlayerCharacter::GetEyeVector   playercharacter.cpp:13728
namespace f4m_140ea3d90 {
extern void DirectX_XMScalarSinCos(float *sine, float *cosine, float radians);
extern const __m128 DirectX_g_XMIdentityR2, DirectX_g_XMIdentityR0, DirectX_g_XMNegateX, DirectX_g_XMNegateY;
struct RotationMatrix {
  __m128 x, y, z, w;
  static RotationMatrix aroundZ(float angle) {
    RotationMatrix matrix;
    float sinAngle, cosAngle;
    DirectX_XMScalarSinCos(&sinAngle, &cosAngle, angle);
    __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
    matrix.x = _mm_unpacklo_ps(c, s);
    matrix.y =
        _mm_mul_ps(_mm_shuffle_ps(matrix.x, matrix.x, 0xe1), DirectX_g_XMNegateX);
    matrix.z = DirectX_g_XMIdentityR2;
    matrix.w = _mm_set_ps(1, 0, 0, 0);
    return matrix;
  }
  static RotationMatrix aroundX(float angle) {
    RotationMatrix matrix;
    float sinAngle, cosAngle;
    DirectX_XMScalarSinCos(&sinAngle, &cosAngle, angle);
    __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
    matrix.x = DirectX_g_XMIdentityR0;
    matrix.y = _mm_shuffle_ps(c, s, 0xc3);
    matrix.z =
        _mm_mul_ps(_mm_shuffle_ps(matrix.y, matrix.y, 0xd8), DirectX_g_XMNegateY);
    matrix.w = _mm_set_ps(1, 0, 0, 0);
    return matrix;
  }
};

struct PackedRow {
  __m128 lanes;
  PackedRow() {}
  PackedRow(__m128 v) : lanes(v) {}
  template <int N> PackedRow splat() const {
    return _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(N, N, N, N));
  }
};

struct NiMatrix3 {
  __declspec(align(16)) float rows[3][4];
};
struct CameraMatrix {
  PackedRow x, y, z;
  void set(const RotationMatrix &basis) {
    x = basis.x;
    y = basis.y;
    z = basis.z;
  }
  __m128 transform(PackedRow v) const {
    __m128 a[3] = {_mm_mul_ps(v.splat<0>().lanes, x.lanes),
                   _mm_mul_ps(v.splat<1>().lanes, y.lanes),
                   _mm_mul_ps(v.splat<2>().lanes, z.lanes)};
    return _mm_add_ps(_mm_add_ps(a[0], a[1]), a[2]);
  }
  NiMatrix3 operator*(const CameraMatrix &right) const {
    NiMatrix3 r;
    __m128 vx = right.transform(x);
    _mm_store_ps(r.rows[0], vx);
    __m128 vy = right.transform(y);
    _mm_store_ps(r.rows[1], vy);
    __m128 vz = right.transform(z);
    _mm_store_ps(r.rows[2], vz);
    return r;
  }
};

struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  void set(__m128 row) {
    x = row.m128_f32[0];
    y = row.m128_f32[1];
    z = row.m128_f32[2];
  }
  float NiPoint3_Unitize();
};
struct PlayerCharacter;
struct PlayerMethods {
  void *operations[199];
  float (*heading)(PlayerCharacter *);
};
struct PlayerCharacter {
  PlayerMethods *methods;
  char formState[0xd0 - 8];
  NiPoint3 position;
  float Actor_GetLooking();
};
struct CameraState {
  char cameraState[32];
  unsigned id;
};
struct PlayerCamera {
  char cameraData[0x28];
  CameraState *state;
  bool offsetState() const { return state ? state->id >= 8 : false; }
  void PlayerCamera_Get1stPersonCameraPosition(NiPoint3 &result);
  void PlayerCamera_Get3rdPersonShoulderOffset(NiPoint3 &result, bool option);
};
extern PlayerCamera *DAT_1458ceb28;
// src: REASONED, player camera origin and normalized forward direction.
void PlayerCharacter_GetEyeVector(PlayerCharacter *actor, NiPoint3 &origin,
                   NiPoint3 &direction, bool includeOffset) {
  DAT_1458ceb28->PlayerCamera_Get1stPersonCameraPosition(origin);
  origin += actor->position;
  if (includeOffset) {
    PlayerCamera *cam = DAT_1458ceb28;
    if (cam->offsetState()) {
      NiPoint3 offset;
      cam->PlayerCamera_Get3rdPersonShoulderOffset(offset, false);
      origin += offset;
    }
  }
  CameraMatrix yaw;
  yaw.set(RotationMatrix::aroundZ(-actor->methods->heading(actor)));
  CameraMatrix pitch;
  pitch.set(RotationMatrix::aroundX(-actor->Actor_GetLooking()));
  NiMatrix3 rotation;
  rotation = pitch * yaw;
  __m128 f = _mm_load_ps(rotation.rows[1]);
  direction.set(f);
  direction.NiPoint3_Unitize();
}
}   // namespace f4m_140ea3d90

// @f4 0x140ea4190
// PlayerCharacter::OnQuestCompleted   playercharacter.cpp:14268
namespace f4m_140ea41a0 {
class TESObjectREFR;
class TESObjectWEAP;

class TESQuest
{
public:
    float QCompletionXP() const;
    bool QShowsCompletion() const { return ((usFlags >> 5) & 1) != 0; }
    char pad000[0xf4];
    unsigned short usFlags;   // +0xf4
};

void SendHUDMessage_DisplayQuestComplete(TESQuest* apQuest, void* apData);

class Actor
{
public:
    void RewardExperience(float afExperience, bool abDirect, TESObjectREFR* apTarget, TESObjectWEAP* apWeapon);
};

struct QuestCompleteData { int iUnk0; int iUnk4; int iUnk8; int iUnkC; bool bPending; };

class PlayerCharacter : public Actor
{
public:
    void OnQuestCompleted(TESQuest& arQuest);
    char pad000[0xde0];
    QuestCompleteData kQuestCompleteData;   // +0xde0
    char padDF4[0x8];
    unsigned char bFlag0 : 1;
    unsigned char bQuestCompleting : 1;     // +0xdfc bit 1
};

// src: PC_PDB_2019 0x140ea41a0
void PlayerCharacter::OnQuestCompleted(TESQuest& arQuest)
{
    float fExperience = arQuest.QCompletionXP();
    if (!arQuest.QShowsCompletion())
    {
        RewardExperience(fExperience, false, 0, 0);
        return;
    }
    QuestCompleteData& rData = kQuestCompleteData;
    bQuestCompleting = true;
    RewardExperience(fExperience, false, 0, 0);
    SendHUDMessage_DisplayQuestComplete(&arQuest, &rData);
    bQuestCompleting = false;
    if (rData.bPending)
        rData.bPending = false;
}
}   // namespace f4m_140ea41a0

// @f4 0x140ea4a60
// PlayerCharacter::HasActiveQuests   playercharacter.cpp:7502
namespace f4m_140ea4a70 {
// src: PC_PDB_2019 (TESQuest: QUEST_DATA at 0xf0, quest type byte at 0xf7)
enum QUEST_TYPE
{
    QTYPE_NONE = 0,
    QTYPE_MAINQUEST = 1,
    QTYPE_BROTHERHOOD = 2,
    QTYPE_INSTITUTE = 3,
    QTYPE_MINUTEMEN = 4,
    QTYPE_RAILROAD = 5,
    QTYPE_MISCELLANEOUS = 6
};

struct QUEST_DATA
{
    float fQuestDelayTime;
    unsigned short usFlags;
    unsigned char ucPriority;
    unsigned char ucQuestType;
};

class TESQuest
{
public:
    bool GetActive() const;

    unsigned char unknown000[0xf0];
    QUEST_DATA data;
};

class BGSQuestObjective
{
public:
    unsigned char unknown000[8];
    TESQuest* pOwnerQuest;
};

enum QUEST_OBJECTIVE_STATE
{
    QOS_DORMANT = 0,
    QOS_DISPLAYED = 1,
    QOS_COMPLETED = 2,
    QOS_COMPLETED_DISPLAYED = 3,
    QOS_FAILED = 4,
    QOS_FAILED_DISPLAYED = 5
};

class BGSInstancedQuestObjective
{
public:
    BGSQuestObjective* pObjective;
    unsigned int uiInstanceID;
    QUEST_OBJECTIVE_STATE eInstanceState;

    TESQuest* GetOwnerQuest() const { return pObjective->pOwnerQuest; }

    bool QDisplayed() const
    {
        return eInstanceState == QOS_DISPLAYED || eInstanceState == QOS_COMPLETED_DISPLAYED || eInstanceState == QOS_FAILED_DISPLAYED;
    }

    bool QCompleted() const
    {
        return eInstanceState == QOS_COMPLETED || eInstanceState == QOS_COMPLETED_DISPLAYED;
    }

    bool QFailed() const
    {
        return eInstanceState == QOS_FAILED || eInstanceState == QOS_FAILED_DISPLAYED;
    }
};

// src: PC_PDB_2019 (PlayerCharacter, 3600 bytes: listObjectives at 0x7d8)
class PlayerCharacter
{
public:
    bool HasActiveQuests() const;

    unsigned char unknown000[0x7d8];
    BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> listObjectives;
    unsigned char unknown7f0[0xe10 - 0x7f0];
};

// Returns true if any instanced objective belongs to an active quest (for miscellaneous quests, requiring an active displayed objective).
// src: PC_PDB_2019 0x140ea4a70
bool PlayerCharacter::HasActiveQuests() const
{
    bool bHasActiveQuests = false;
    const BGSInstancedQuestObjective* iter = listObjectives.size == 0 ? 0 : static_cast<const BGSInstancedQuestObjective*>(listObjectives.data);
    const BGSInstancedQuestObjective* iterEnd = listObjectives.size == 0 ? 0 : static_cast<const BGSInstancedQuestObjective*>(listObjectives.data) + listObjectives.size;
    for (; iter != iterEnd; ++iter)
    {
        if (iter->GetOwnerQuest()->GetActive() &&
            (iter->GetOwnerQuest()->data.ucQuestType != QTYPE_MISCELLANEOUS ||
             (iter->QDisplayed() && !iter->QCompleted() && !iter->QFailed())))
        {
            bHasActiveQuests = true;
        }
    }
    return bHasActiveQuests;
}
}   // namespace f4m_140ea4a70

// @f4 0x140ea4d60
// PlayerCharacter::RemoveQuestObjectives   playercharacter.cpp:7400
namespace f4m_140ea4d70 {
// addr: 0x140ea4d70
// src: public symbol name, PC_PDB_2019 0x140ea4d70
// PlayerCharacter::RemoveQuestObjectives
//
// Drops every tracked objective instance that belongs to the given quest.

struct BGSQuestObjective_140ea4d70
{
    char pad00[8];
    void* pQuest;                               // 08
};

// One tracked objective instance, 0x10 bytes.
struct BGSInstancedQuestObjective_140ea4d70
{
    BGSQuestObjective_140ea4d70* pObjective;    // 00
    uint32_t uiInstanceID;                      // 08
};

struct TESQuest_140ea4d70;

class QuestObjectiveArray_140ea4d70 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator_140ea4d70
    {
    public:
        iterator_140ea4d70(QuestObjectiveArray_140ea4d70& arArray, uint32_t auiIndex)
        {
            BGSInstancedQuestObjective_140ea4d70* pResult = arArray.size == 0 ? 0 : (BGSInstancedQuestObjective_140ea4d70*)arArray.data + auiIndex;
            pItem = pResult;
        }
        ~iterator_140ea4d70() {}

        bool operator!=(const iterator_140ea4d70& arRHS) const { return pItem != arRHS.pItem; }
        iterator_140ea4d70& operator++() { ++pItem; return *this; }
        BGSInstancedQuestObjective_140ea4d70* operator->() const { return pItem; }

        BGSInstancedQuestObjective_140ea4d70* pItem;
    };

    // BSTArray::Remove, single element
    void Remove(uint32_t auiIndex)
    {
        if (size == 1)
        {
            if (data)
            {
                size = 0;
            }
        }
        else
        {
            MoveItems(data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(BGSInstancedQuestObjective_140ea4d70));
            --size;
        }
    }
};

class PlayerCharacter_140ea4d70
{
public:
    void PlayerCharacter_RemoveQuestObjectives(TESQuest_140ea4d70* apQuest);

    char pad00[0x7d8];
    QuestObjectiveArray_140ea4d70 listObjectives;   // 7d8
};

void PlayerCharacter_140ea4d70::PlayerCharacter_RemoveQuestObjectives(TESQuest_140ea4d70* apQuest)
{
    QuestObjectiveArray_140ea4d70& rArray = listObjectives;
    QuestObjectiveArray_140ea4d70::iterator_140ea4d70 iter(rArray, 0);
    while (true && iter != QuestObjectiveArray_140ea4d70::iterator_140ea4d70(rArray, rArray.size))
    {
        if (iter->pObjective->pQuest == apQuest)
        {
            uint32_t uiIndex = (uint32_t)(iter.pItem - (BGSInstancedQuestObjective_140ea4d70*)rArray.data);
            rArray.Remove(uiIndex);
            iter = QuestObjectiveArray_140ea4d70::iterator_140ea4d70(rArray, uiIndex);
        }
        else
        {
            ++iter;
        }
    }
}
}   // namespace f4m_140ea4d70

// @f4 0x140ea6590
// PlayerCharacter::PopulateGraphProjectsToLoad   playercharacter.cpp:5602
namespace f4m_140ea65a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c49db8[];
void* BSTArray_Add(void*, void*);
unsigned char AnimationSystemUtils_GetPotentialFirstPersonProject(void*, void*);
unsigned char Actor_PopulateGraphProjectsToLoad(void*, void*, void*);
void* BGSAnimationSystemUtils_GetProjectForActor(void*);
void* BSTArrayBase_SetAllocSize(void*, void*, int, int, int);
void* BSFixedString_ctor(void*);
void* BSFixedString_dtor(void*);

int PlayerCharacter_PopulateGraphProjectsToLoad(void* apArg1, void* apArg2, Object* apArg3)
{
    StackObj30 tmp;
    int tmp2;
    tmp.m8 = apArg3;
    int value = apArg3->m10;
    tmp.m0 = DAT_142c49db8;
    BSTArrayBase_SetAllocSize(&apArg3->m18, &tmp, value, 2, 0x118);
    unsigned char result2 = Actor_PopulateGraphProjectsToLoad(apArg1, apArg2, apArg3);
    BSFixedString_ctor(&tmp2);
    void* result4 = BGSAnimationSystemUtils_GetProjectForActor(apArg1);
    unsigned char result5 = AnimationSystemUtils_GetPotentialFirstPersonProject(result4, &tmp2);
    unsigned char value8 = result2;
    if (result5 != 0)
    {
        BSTArray_Add(apArg3, &tmp2);
        value8 = 1;
    }
    BSFixedString_dtor(&tmp2);
    return value8;
}
}   // namespace f4m_140ea65a0

// @f4 0x140ea6640
// PlayerCharacter::Get1stPersonSkeletonModelName   playercharacter.cpp:5686
namespace f4m_140ea6650 {
class Actor;
class TESObjectREFR;
namespace BGSAnimationSystemUtils { char const * GetProjectForActor(Actor const &); }
bool PlayerCharacter_Get1stPersonSkeletonModelName(uint8_t *self,uint8_t *a1);
class TESObjectREFR {
public:
    char const * GetModel() const;
};

extern uint8_t * DAT_14374b4a0;
bool BSStringT_Set(uint8_t *, char *, uint64_t);

uint8_t BSFixedString_ctor(uint8_t *);
uint64_t BSFixedString_ctor_2(uint8_t *, char *);
void BSFixedString_dtor(uint8_t *);
uint8_t * BSFixedString_op_assign(uint8_t *, uint8_t *);
bool FilePathUtilities_Join(char *, char *, uint8_t *);
bool FilePathUtilities_SplitPath(char *, uint8_t *, uint8_t *);
bool FilePathUtilities_NormPath(char *, uint8_t *, bool);

bool PlayerCharacter_Get1stPersonSkeletonModelName(uint8_t *self,uint8_t *a1)
{
    bool v1;
    int v2;
    char *v3;
    uint64_t v4;
    uint8_t *v5;
    char *v6;
    bool v7;
    uint64_t home_18;
    uint64_t home_20;
    struct { uint8_t f0[264]; char *f1; uint32_t f2; } m_s4a8;
    struct { uint8_t f0[264]; char *f1; uint32_t f2; } m_s388;
    struct { uint8_t f0[264]; char *f1; uint32_t f2; } m_s268;
    struct { uint8_t f0[264]; char *f1; uint32_t f2; } m_s148;

    v7 = false;
    v3 = ((char *)(((TESObjectREFR *)((uint8_t *)self))->GetModel()));
    m_s388.f1 = (char *)0x0;
    m_s388.f2 = 0;
    BSStringT_Set(m_s388.f0,v3,0);
    m_s268.f1 = (char *)0x0;
    m_s268.f2 = 0;
    m_s148.f1 = (char *)0x0;
    m_s148.f2 = 0;
    if (m_s388.f1 != (char *)0x0) {
        _strlwr_s(m_s388.f1,(int64_t)(int)((m_s388.f2 & 0xffff) + 1));
    }
    BSFixedString_ctor((uint8_t *)(&home_20));
    if ((uint16_t)m_s388.f2 == 0xffff) {
        v4 = strlen((const char *)m_s388.f1);
    }
    else {
        v4 = (uint64_t)(uint16_t)m_s388.f2;
    }
    if ((int)v4 != 0) {
        v3 = ((char *)(BGSAnimationSystemUtils::GetProjectForActor(*(Actor const *)((uint8_t *)self))));
        v1 = FilePathUtilities_SplitPath(v3,m_s268.f0,m_s148.f0);
        if (v1) {
            if (m_s268.f1 != (char *)0x0) {
                _strlwr_s(m_s268.f1,(int64_t)(int)((m_s268.f2 & 0xffff) + 1));
            }
            m_s4a8.f1 = (char *)0x0;
            m_s4a8.f2 = 0;
            v1 = true;
            do {
                v3 = "";
                if (m_s388.f1 != (char *)0x0) {
                    v3 = m_s388.f1;
                }
                v6 = "";
                if (m_s268.f1 != (char *)0x0) {
                    v6 = m_s268.f1;
                }
                if (v3 != (char *)0x0) {
                    v2 = _stricmp(v6,v3);
                    if (v2 == 0) {
LAB_140ea6873:
                        if (v1 != false) {
                            v3 = "";
                            if (m_s4a8.f1 != (char *)0x0) {
                                v3 = m_s4a8.f1;
                            }
                            FilePathUtilities_Join((char *)(DAT_14374b4a0),v3,(uint8_t *)m_s4a8.f0);
                            v3 = "";
                            if (m_s4a8.f1 != (char *)0x0) {
                                v3 = m_s4a8.f1;
                            }
                            v6 = "";
                            if (m_s268.f1 != (char *)0x0) {
                                v6 = m_s268.f1;
                            }
                            FilePathUtilities_Join(v6,v3,(uint8_t *)m_s4a8.f0);
                            v3 = "";
                            if (m_s4a8.f1 != (char *)0x0) {
                                v3 = m_s4a8.f1;
                            }
                            FilePathUtilities_NormPath(v3,(uint8_t *)m_s4a8.f0,true);
                            v3 = "";
                            if (m_s4a8.f1 != (char *)0x0) {
                                v3 = m_s4a8.f1;
                            }
                            v5 = (uint8_t *)BSFixedString_ctor_2((uint8_t *)(&home_18),v3);
                            BSFixedString_op_assign(a1,v5);
                            BSFixedString_dtor((uint8_t *)(&home_18));
                            v7 = true;
                        }
                        break;
                    }
                }
                else {
                    if (m_s268.f1 == (char *)0x0) goto LAB_140ea6873;
                }
                if (v1 == false) break;
                v3 = "";
                if (m_s388.f1 != (char *)0x0) {
                    v3 = m_s388.f1;
                }
                v1 = FilePathUtilities_SplitPath(v3,(uint8_t *)m_s388.f0,m_s148.f0);
                if (v1) {
                    if ((uint16_t)m_s4a8.f2 == 0xffff) {
                        v4 = strlen((const char *)m_s4a8.f1);
                    }
                    else {
                        v4 = (uint64_t)(uint16_t)m_s4a8.f2;
                    }
                    if ((int)v4 == 0) {
                        v3 = "";
                        if (m_s148.f1 != (char *)0x0) {
                            v3 = m_s148.f1;
                        }
                        BSStringT_Set(m_s4a8.f0,v3,0);
                    }
                    else {
                        v3 = "";
                        if (m_s4a8.f1 != (char *)0x0) {
                            v3 = m_s4a8.f1;
                        }
                        v6 = "";
                        if (m_s148.f1 != (char *)0x0) {
                            v6 = m_s148.f1;
                        }
                        FilePathUtilities_Join(v6,v3,(uint8_t *)m_s4a8.f0);
                    }
                }
            } while(true);
        }
    }
    BSFixedString_dtor((uint8_t *)(&home_20));
    return v7;
}
}   // namespace f4m_140ea6650

// @f4 0x140ea69f0
// PlayerCharacter::GetCanForceGreet   playercharacter.cpp:13873
namespace f4m_140ea6a00 {
class BSFixedString;

namespace InterfaceStrings
{
    const BSFixedString& QVATSMenu() throw();
}

class UI
{
public:
    bool GetMenuOpen(const BSFixedString& name) throw();
};

class MenuTopicManager
{
public:
    bool IsCraftingMenuOpen() throw();
    char pad00[0x4c];
    bool flag4c;            // 0x4c
};

extern UI* DAT_1458d0898;
extern MenuTopicManager* DAT_1458ceb30;

struct HandleRefObject_140ea6a00
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;
};

struct Reference_140ea6a00
{
    char pad00[0x20];
    HandleRefObject_140ea6a00 handleRefObject;
};

struct SmartPtr_14000ac90
{
    Reference_140ea6a00* ptr;
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);
uint32_t* AIProcess_GetCurrentFurnitureHandle(void* process, uint32_t* out);

class Actor
{
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Slot188();
    virtual void Slot189();
    virtual void Slot190();
    virtual void Slot191();
    virtual void Slot192();
    virtual void Slot193();
    virtual void Slot194();
    virtual void Slot195();
    virtual void Slot196();
    virtual void Slot197();
    virtual void Slot198();
    virtual void Slot199();
    virtual void Slot200();
    virtual void Slot201();
    virtual void Slot202();
    virtual void Slot203();
    virtual void Slot204();
    virtual void Slot205();
    virtual void Slot206();
    virtual void Slot207();
    virtual void Slot208();
    virtual void Slot209();
    virtual void Slot210();
    virtual void Slot211();
    virtual void Slot212();
    virtual void Slot213();
    virtual void Slot214();
    virtual void Slot215();
    virtual void Slot216();
    virtual void Slot217();
    virtual void Slot218();
    virtual void Slot219();
    virtual void Slot220();
    virtual void Slot221();
    virtual void Slot222();
    virtual bool Slot223();
    virtual void Slot224();
    virtual bool Slot225();
    bool IsAlarmed();

    char pad08[0x2d0 - 8];
    uint32_t flags2d0;      // 0x2d0
    char pad2d4[0x300 - 0x2d4];
    void* process;          // 0x300
};

class PlayerCharacter : public Actor
{
public:
    bool GetCanForceGreet();
};

// src: PC_PDB_2019 0x140ea6a00
bool PlayerCharacter::GetCanForceGreet()
{
    bool result = false;
    uint32_t tmp;
    const uint32_t* handle = AIProcess_GetCurrentFurnitureHandle(process, &tmp);
    SmartPtr_14000ac90 spfur;
    spfur.ptr = 0;
    ResolveHandle_14000ac90(handle, spfur);
    UI* ui = DAT_1458d0898;
    if ((!ui->GetMenuOpen(InterfaceStrings::QVATSMenu())
         && !DAT_1458ceb30->IsCraftingMenuOpen()
         && !Slot225()
         && !Slot223()
         && DAT_1458ceb30->flag4c == false)
        || ((bool)((flags2d0 >> 30) & 1) && IsAlarmed()))
    {
        result = true;
    }
    if (spfur.ptr)
    {
        HandleRefObject_140ea6a00* o = &spfur.ptr->handleRefObject;
        if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
            o->DeleteThis();
    }
    return result;
}
}   // namespace f4m_140ea6a00

// @f4 0x140ea7240
// PlayerCharacter::RemovePlayerMapMarker   playercharacter.cpp:7589
namespace f4m_140ea7250 {
class HandleManager;
class TESObjectREFR;
class Actor;
class TeleportPath
{
public:
    void Clear();
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : uiHandle(ahHandle.uiHandle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& ahHandle)
    {
        uiHandle = ahHandle.uiHandle;
        return *this;
    }

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class BSHandleRefObject : public NiRefObject
{
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];
extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_hNull;   // the null handle

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static void Destroy(BSPointerHandle<T>& ahHandle);

    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool IsValid(const BSPointerHandle<T>& ahHandle)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiIndex = ahHandle.uiHandle & Handle::INDEX_MASK;
        HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
        if (!(rEntry.uiBits & Handle::IN_USE_BIT) || ((ahHandle.uiHandle ^ rEntry.uiBits) & Handle::AGE_MASK) != 0)
            return false;
        return (rEntry.pObject->m_uiRefCount >> 11) == uiIndex;
    }
};

namespace CustomMarkerUpdate { struct Event {}; }

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& akEvent);
};

// CustomMarkerUpdate::`anonymous namespace'::QEventSource in the symbols (no bound decorated name).
BSTEventSource<CustomMarkerUpdate::Event>* CustomMarkerUpdate_QEventSource();

class PlayerCharacter
{
public:
    void RemovePlayerMapMarker();

    // Partial layout: the members before 0xBC4 are placeholders (meaning unknown).
    uint64_t uiUnknown0, uiUnknown8, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;
    uint64_t uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58;
    uint64_t uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88;
    uint64_t uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8;
    uint64_t uiUnknownC0, uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8;
    uint64_t uiUnknownF0, uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110, uiUnknown118;
    uint64_t uiUnknown120, uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148;
    uint64_t uiUnknown150, uiUnknown158, uiUnknown160, uiUnknown168, uiUnknown170, uiUnknown178;
    uint64_t uiUnknown180, uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0, uiUnknown1A8;
    uint64_t uiUnknown1B0, uiUnknown1B8, uiUnknown1C0, uiUnknown1C8, uiUnknown1D0, uiUnknown1D8;
    uint64_t uiUnknown1E0, uiUnknown1E8, uiUnknown1F0, uiUnknown1F8, uiUnknown200, uiUnknown208;
    uint64_t uiUnknown210, uiUnknown218, uiUnknown220, uiUnknown228, uiUnknown230, uiUnknown238;
    uint64_t uiUnknown240, uiUnknown248, uiUnknown250, uiUnknown258, uiUnknown260, uiUnknown268;
    uint64_t uiUnknown270, uiUnknown278, uiUnknown280, uiUnknown288, uiUnknown290, uiUnknown298;
    uint64_t uiUnknown2A0, uiUnknown2A8, uiUnknown2B0, uiUnknown2B8, uiUnknown2C0, uiUnknown2C8;
    uint64_t uiUnknown2D0, uiUnknown2D8, uiUnknown2E0, uiUnknown2E8, uiUnknown2F0, uiUnknown2F8;
    uint64_t uiUnknown300, uiUnknown308, uiUnknown310, uiUnknown318, uiUnknown320, uiUnknown328;
    uint64_t uiUnknown330, uiUnknown338, uiUnknown340, uiUnknown348, uiUnknown350, uiUnknown358;
    uint64_t uiUnknown360, uiUnknown368, uiUnknown370, uiUnknown378, uiUnknown380, uiUnknown388;
    uint64_t uiUnknown390, uiUnknown398, uiUnknown3A0, uiUnknown3A8, uiUnknown3B0, uiUnknown3B8;
    uint64_t uiUnknown3C0, uiUnknown3C8, uiUnknown3D0, uiUnknown3D8, uiUnknown3E0, uiUnknown3E8;
    uint64_t uiUnknown3F0, uiUnknown3F8, uiUnknown400, uiUnknown408, uiUnknown410, uiUnknown418;
    uint64_t uiUnknown420, uiUnknown428, uiUnknown430, uiUnknown438, uiUnknown440, uiUnknown448;
    uint64_t uiUnknown450, uiUnknown458, uiUnknown460, uiUnknown468, uiUnknown470, uiUnknown478;
    uint64_t uiUnknown480, uiUnknown488, uiUnknown490, uiUnknown498, uiUnknown4A0, uiUnknown4A8;
    uint64_t uiUnknown4B0, uiUnknown4B8, uiUnknown4C0, uiUnknown4C8, uiUnknown4D0, uiUnknown4D8;
    uint64_t uiUnknown4E0, uiUnknown4E8, uiUnknown4F0, uiUnknown4F8, uiUnknown500, uiUnknown508;
    uint64_t uiUnknown510, uiUnknown518, uiUnknown520, uiUnknown528, uiUnknown530, uiUnknown538;
    uint64_t uiUnknown540, uiUnknown548, uiUnknown550, uiUnknown558, uiUnknown560, uiUnknown568;
    uint64_t uiUnknown570, uiUnknown578, uiUnknown580, uiUnknown588, uiUnknown590, uiUnknown598;
    uint64_t uiUnknown5A0, uiUnknown5A8, uiUnknown5B0, uiUnknown5B8, uiUnknown5C0, uiUnknown5C8;
    uint64_t uiUnknown5D0, uiUnknown5D8, uiUnknown5E0, uiUnknown5E8, uiUnknown5F0, uiUnknown5F8;
    uint64_t uiUnknown600, uiUnknown608, uiUnknown610, uiUnknown618, uiUnknown620, uiUnknown628;
    uint64_t uiUnknown630, uiUnknown638, uiUnknown640, uiUnknown648, uiUnknown650, uiUnknown658;
    uint64_t uiUnknown660, uiUnknown668, uiUnknown670, uiUnknown678, uiUnknown680, uiUnknown688;
    uint64_t uiUnknown690, uiUnknown698, uiUnknown6A0, uiUnknown6A8, uiUnknown6B0, uiUnknown6B8;
    uint64_t uiUnknown6C0, uiUnknown6C8, uiUnknown6D0, uiUnknown6D8, uiUnknown6E0, uiUnknown6E8;
    uint64_t uiUnknown6F0, uiUnknown6F8, uiUnknown700, uiUnknown708, uiUnknown710, uiUnknown718;
    uint64_t uiUnknown720, uiUnknown728, uiUnknown730, uiUnknown738, uiUnknown740, uiUnknown748;
    uint64_t uiUnknown750, uiUnknown758, uiUnknown760, uiUnknown768, uiUnknown770, uiUnknown778;
    uint64_t uiUnknown780, uiUnknown788, uiUnknown790, uiUnknown798, uiUnknown7A0, uiUnknown7A8;
    uint64_t uiUnknown7B0, uiUnknown7B8, uiUnknown7C0, uiUnknown7C8, uiUnknown7D0, uiUnknown7D8;
    uint64_t uiUnknown7E0, uiUnknown7E8, uiUnknown7F0, uiUnknown7F8, uiUnknown800, uiUnknown808;
    uint64_t uiUnknown810, uiUnknown818, uiUnknown820, uiUnknown828, uiUnknown830, uiUnknown838;
    uint64_t uiUnknown840, uiUnknown848, uiUnknown850, uiUnknown858, uiUnknown860, uiUnknown868;
    uint64_t uiUnknown870, uiUnknown878, uiUnknown880, uiUnknown888, uiUnknown890, uiUnknown898;
    uint64_t uiUnknown8A0, uiUnknown8A8, uiUnknown8B0, uiUnknown8B8, uiUnknown8C0, uiUnknown8C8;
    uint64_t uiUnknown8D0, uiUnknown8D8, uiUnknown8E0, uiUnknown8E8, uiUnknown8F0, uiUnknown8F8;
    uint64_t uiUnknown900, uiUnknown908, uiUnknown910, uiUnknown918, uiUnknown920, uiUnknown928;
    uint64_t uiUnknown930, uiUnknown938, uiUnknown940, uiUnknown948, uiUnknown950, uiUnknown958;
    uint64_t uiUnknown960, uiUnknown968, uiUnknown970, uiUnknown978, uiUnknown980, uiUnknown988;
    uint64_t uiUnknown990, uiUnknown998, uiUnknown9A0, uiUnknown9A8, uiUnknown9B0, uiUnknown9B8;
    uint64_t uiUnknown9C0, uiUnknown9C8, uiUnknown9D0, uiUnknown9D8, uiUnknown9E0, uiUnknown9E8;
    uint64_t uiUnknown9F0, uiUnknown9F8, uiUnknownA00, uiUnknownA08, uiUnknownA10, uiUnknownA18;
    uint64_t uiUnknownA20, uiUnknownA28, uiUnknownA30, uiUnknownA38, uiUnknownA40, uiUnknownA48;
    uint64_t uiUnknownA50, uiUnknownA58, uiUnknownA60, uiUnknownA68, uiUnknownA70, uiUnknownA78;
    uint64_t uiUnknownA80, uiUnknownA88, uiUnknownA90, uiUnknownA98, uiUnknownAA0, uiUnknownAA8;
    uint64_t uiUnknownAB0, uiUnknownAB8, uiUnknownAC0, uiUnknownAC8, uiUnknownAD0, uiUnknownAD8;
    uint64_t uiUnknownAE0, uiUnknownAE8, uiUnknownAF0, uiUnknownAF8, uiUnknownB00, uiUnknownB08;
    uint64_t uiUnknownB10, uiUnknownB18, uiUnknownB20, uiUnknownB28, uiUnknownB30, uiUnknownB38;
    uint64_t uiUnknownB40, uiUnknownB48, uiUnknownB50, uiUnknownB58, uiUnknownB60, uiUnknownB68;
    uint64_t uiUnknownB70, uiUnknownB78, uiUnknownB80, uiUnknownB88, uiUnknownB90, uiUnknownB98;
    uint64_t uiUnknownBA0, uiUnknownBA8;
    unsigned int uiValueStolen;                 // +0xBB0
    BSPointerHandle<Actor> hLastRiddenMount;    // +0xBB4
    BSPointerHandle<Actor> hLightTarget;        // +0xBB8
    float fSortActorDistanceTimer;              // +0xBBC
    float fSitHeadingDelta;                     // +0xBC0
    BSPointerHandle<TESObjectREFR> hPlayerMapMarker;  // +0xBC4
    TeleportPath* pPlayerMarkerPath;                  // +0xBC8
};

// src: PC_PDB_2019 0x140ea7250
void PlayerCharacter::RemovePlayerMapMarker()
{
    if (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::IsValid(hPlayerMapMarker))
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(hPlayerMapMarker);
    hPlayerMapMarker = BSUntypedPointerHandle_hNull;
    pPlayerMarkerPath->Clear();
    CustomMarkerUpdate::Event kEvent;
    CustomMarkerUpdate_QEventSource()->Notify(kEvent);
}
}   // namespace f4m_140ea7250

// @f4 0x140eacf20
// PlayerCharacter::ActivatePickRef   playercharacter.cpp:4525
namespace f4m_140eacf30 {
class TESFileArray;
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        const long remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
        if ((remaining & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    void SetOwner(TESForm* owner);
};

class TESNPC : public TESForm {};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
protected:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
    bool operator==(const BSPointerHandle& other) const { return this->value == other.value; }
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
extern const ObjectRefHandle BSUntypedPointerHandle_hNull;

class Actor : public TESObjectREFR {
public:
    ObjectRefHandle GetInteractionHandle() const;
    TESNPC* GetNPC() const;
};

template <class T>
class NiPointer {
public:
    NiPointer() : pointer(nullptr) {}

    T* get() const { return pointer; }

private:
    NiPointer(const NiPointer&);
    NiPointer& operator=(const NiPointer&);
    T* pointer;
};

class HandleManager;

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T> Handle;

    static bool GetSmartPointer(Handle& handle, NiPointer<T>& result);
};

template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType> {
public:
    explicit BSPointerHandleSmartPointer(typename Interface::Handle& handle)
    {
        Interface::GetSmartPointer(handle, *this);
    }
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR>> ObjectRefPtr;

class ViewCasterBase {
public:
    ObjectRefHandle QActivatePickRef() const;
};

extern ViewCasterBase* DAT_1458e2b30;

namespace UIUtils {
void PlayMenuSound(const char* name);
}

class PlayerCharacter : public Actor {
public:
    bool ActivatePickRef();
    bool ActivateReference(ObjectRefPtr& reference);
    ObjectRefHandle FindTravelCommandLocation();

    Actor* GetActorDoingPlayerCommand()
    {
        NiPointer<Actor> actor;
        BSPointerHandleManagerInterface<Actor>::GetSmartPointer(hActorDoingPlayerCommand, actor);
        Actor* const commandActor = actor.get();
        if (commandActor)
            commandActor->DecRefCount();
        return commandActor;
    }

private:
    unsigned char beforePlayerCommand[0xb1c - sizeof(Actor)];
    BSPointerHandle<Actor> hActorDoingPlayerCommand;
};

extern PlayerCharacter* pPlayer_f;

// src: PC_PDB_2019 0x140eacf30
bool PlayerCharacter::ActivatePickRef()
{
    ObjectRefHandle handle = DAT_1458e2b30->QActivatePickRef();
    bool travelCommand = false;
    if (handle == BSUntypedPointerHandle_hNull) {
        if (GetActorDoingPlayerCommand()) {
            handle = FindTravelCommandLocation();
            travelCommand = true;
        } else {
            handle = GetInteractionHandle();
        }
        if (handle == BSUntypedPointerHandle_hNull)
            UIUtils::PlayMenuSound("UIVATSNoTarget");
    }

    ObjectRefPtr reference(handle);
    TESObjectREFR* const target = reference.get();
    if (target) {
        if (travelCommand)
            target->SetOwner(pPlayer_f->GetNPC());

        const bool activated = ActivateReference(reference);
        target->DecRefCount();
        return activated;
    }
    return false;
}
}   // namespace f4m_140eacf30

// @f4 0x140eb02b0
// PlayerCharacter::SetPlayerStartSpells   playercharacter.cpp:4683
namespace f4m_140eb02c0 {
class TESForm;
class TESLevSpell;
class TESShout;

// A magic item; its virtual functions before GetData are not used here.
class MagicItem
{
public:
    // The data block shared by spells, potions and enchantments.
    struct Data
    {
        int32_t iCostOverride;
        uint32_t iFlags;
    };

    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual Data* GetData();
};

class SpellItem : public MagicItem
{
};

class TESSpellList
{
public:
    struct SpellData
    {
        SpellItem** pSpells;
        TESLevSpell** pLevSpells;
        TESShout** pShouts;
        uint32_t iNumSpells;
        uint32_t iNumLevSpells;
        uint32_t iNumShouts;
    };

    virtual void Unk_00();

    void RemoveSpell(SpellItem* apSpell, bool abNoClear);

    uint32_t GetSpellCount() const { return pSpellData ? pSpellData->iNumSpells : 0; }
    SpellItem* GetNthSpell(uint32_t auiIndex) const { return pSpellData ? pSpellData->pSpells[auiIndex] : 0; }

    SpellData* pSpellData;
};

class TESActorBase
{
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    TESSpellList spellList;  // +0xe8
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool empty() const { return size == 0; }
    T* begin() const { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() const { return empty() ? 0 : static_cast<T*>(this->data) + size; }
};

class TESDataHandler
{
public:
    uint8_t unk00[0x2c0];
    BSTArray<TESForm*> spellArray;  // +0x2c0 (the SPEL forms)
};

extern TESDataHandler* DAT_1458cf080;

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

BSContainer::ForEachResult SetStartSpellFunctor_f(TESForm* apForm);

class EffectSettingCollection
{
public:
    static void ClearKnownEffects();
};

class Actor
{
public:
    TESActorBase* GetActorBase() const;
};

class PlayerCharacter : public Actor
{
public:
    void SetPlayerStartSpells();
};

// src: PC_PDB_2019 0x140eb02c0
void PlayerCharacter::SetPlayerStartSpells()
{
    TESActorBase* pBase = GetActorBase();
    if (pBase)
    {
        EffectSettingCollection::ClearKnownEffects();
        uint32_t i = 0;
        while (i < pBase->spellList.GetSpellCount())
        {
            SpellItem* pSpell = pBase->spellList.GetNthSpell(i);
            if (pSpell->GetData()->iFlags & 0x20000)
                pBase->spellList.RemoveSpell(pSpell, false);
            else
                ++i;
        }

        for (TESForm* pForm : DAT_1458cf080->spellArray)
        {
            if (pForm && SetStartSpellFunctor_f(pForm) == BSContainer::FER_STOP)
                break;
        }
    }
}
}   // namespace f4m_140eb02c0

// @f4 0x140eb03c0
// PlayerCharacter::CheckBorderRegion   playercharacter.cpp:3964
namespace f4m_140eb03d0 {
// src: PC_PDB_2019 0x140eb03d0

namespace SendHUDMessage {
void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
}

// The world state: two flags that suspend border checks.
struct TES140eb03d0 {
    uint8_t unk00[0xc5];
    bool bSuspendA;
    bool bSuspendB;
};

extern bool DAT_143795e18;
extern TES140eb03d0* tes_f;
extern const char* DAT_14372f0b0;

class PlayerCharacter {
public:
    bool CheckInBorderRegion(bool* apbShowMessage) const;
    void ReturnToLastKnownGoodPosition(bool abForce);
    void SetLastKnownGoodPosition();
    void CheckBorderRegion();
};

// Keeps the player inside the world border: inside, remember the position; outside, move back. Warns when asked.
void PlayerCharacter::CheckBorderRegion()
{
    if (!DAT_143795e18)
        return;
    if (tes_f->bSuspendA || tes_f->bSuspendB)
        return;
    bool bShowMessage;
    {
        bool bShow = false;
        if (!CheckInBorderRegion(&bShow))
            ReturnToLastKnownGoodPosition(false);
        else
            SetLastKnownGoodPosition();
        bShowMessage = bShow;
    }
    if (bShowMessage)
        SendHUDMessage::ShowHUDMessage(DAT_14372f0b0, 0, true, true);
}
}   // namespace f4m_140eb03d0

// @f4 0x140eb0440
// PlayerCharacter::CheckInBorderRegion   playercharacter.cpp:3986
namespace f4m_140eb0450 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
class HandleRef {
public:
  virtual ~HandleRef();
  virtual void DeleteThis();
  long count;
  void release() {
    long remaining = _InterlockedDecrement(&count);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR {
public:
  char form[32];
  HandleRef handle;
  char referenceState[160];
  NiPoint3 location;
};
class Actor : public TESObjectREFR {
public:
  char processState[80];
  unsigned movementFlags;
  unsigned flying() const { return (movementFlags >> 14) & 7; }
  bool grounded() const { return !flying() || flying() == 5; }
};
class PlayerCharacter : public Actor {
public:
  bool CheckInBorderRegion(bool *apbOutClose) const;
};
class TESWorldSpace;
class PlayerRegionState {
public:
  char regionData[96];
  bool ignoreBorders;
};
struct BorderSettings {
  char state[197];
  bool disabled, suspended;
};
struct CameraNode {
  char localTransform[112];
  NiPoint3 forward;
  char worldRotation[36];
  NiPoint3 origin;
  void GetForward(NiPoint3 &out) const {
    out.x = forward.x;
    out.y = forward.y;
    out.z = forward.z;
  }
  NiPoint3 direction() const {
    NiPoint3 out;
    GetForward(out);
    return out;
  }
};
struct CameraState {
  char data[320];
  CameraNode *node;
};
extern SettingT<INISettingCollection> bEnableBorderRegion;
extern BorderSettings *tes_f;
extern PlayerRegionState *DAT_1458d3300;
extern CameraState *Main_spWorldRoot;
extern SettingT<INISettingCollection> fTooCloseToBorderDistance;
extern TESWorldSpace *TESObjectREFR_GetWorldSpace(TESObjectREFR const *);
extern bool TESWorldSpace_GetHasBorderRegion(TESWorldSpace const *);
extern bool Actor_GetMount(Actor const *, void *);
extern bool PlayerRegionState_CurrentBorderRegionPointTest(PlayerRegionState *, NiPoint3 const &);
extern void NiPoint3_Unitize(NiPoint3 *);
struct ActorPtr {
  Actor *ptr;
  ActorPtr() : ptr(0) {}
};
// src: PC_PDB_2019 0x140eb0450
bool PlayerCharacter::CheckInBorderRegion(bool *apbOutClose) const {
  if (!bEnableBorderRegion.uValue.b || tes_f->disabled ||
      tes_f->suspended || DAT_1458d3300->ignoreBorders ||
      !TESObjectREFR_GetWorldSpace(this) || !TESWorldSpace_GetHasBorderRegion(TESObjectREFR_GetWorldSpace(this)))
    return true;
  ActorPtr spmount;
  unsigned mounted = Actor_GetMount(this, &spmount);
  Actor *mount = spmount.ptr;
  NiPoint3 loc(static_cast<unsigned char>(mounted) ? mount->location
                                                   : location);

  bool inside;
  if (mount && !mount->grounded()) {
    inside = true;
  } else {
    inside = PlayerRegionState_CurrentBorderRegionPointTest(DAT_1458d3300, loc);
    if (apbOutClose) {
      CameraNode *camera = Main_spWorldRoot->node;
      NiPoint3 origin(camera->origin);
      const NiPoint3 start(origin);
      NiPoint3 dir;
      dir = camera->direction();
      dir.z = 0;
      NiPoint3_Unitize(&dir);
      const float distance = fTooCloseToBorderDistance.uValue.f;
      float x = dir.x * distance;
      float y = dir.y * distance;
      float z = dir.z * distance;
      origin = NiPoint3(start.x + x, start.y + y, start.z + z);
      *apbOutClose = !(PlayerRegionState_CurrentBorderRegionPointTest(DAT_1458d3300, origin) && inside);
    }
  }
  Actor *held = spmount.ptr;
  if (held)
    held->handle.release();
  return inside;
}
}   // namespace f4m_140eb0450

// @f4 0x140eb06d0
// PlayerCharacter::SetDifficultyLevel   playercharacter.cpp:17329
namespace f4m_140eb06e0 {
// enumerator names: src: reasoned name
enum DifficultyLevel
{
    DIFFICULTY_VERY_EASY = 0,
    DIFFICULTY_EASY = 1,
    DIFFICULTY_NORMAL = 2,
    DIFFICULTY_HARD = 3,
    DIFFICULTY_VERY_HARD = 4,
    DIFFICULTY_SURVIVAL = 5,
    DIFFICULTY_TRUE_SURVIVAL = 6
};

namespace MiscStatManager
{
    // src: PC_PDB_2019 0x1401e11e0
    int SetVal(const BSFixedString& name, int value);
}

struct PlayerDifficultySettingChanged
{
    struct Event
    {
        DifficultyLevel oldDifficulty;
        DifficultyLevel newDifficulty;
    };
};

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& event);
};

extern bool DAT_143795de0;
extern DifficultyLevel DAT_143795c60;
extern BSFixedString TESTrackedEvents_strGameDifficulty;

BSTEventSource<PlayerDifficultySettingChanged::Event>* PlayerDifficultySettingChanged_QEventSource();

// src: reasoned name
inline DifficultyLevel ValidateDifficultyLevel(DifficultyLevel level)
{
    DifficultyLevel result;
    if (level > DIFFICULTY_TRUE_SURVIVAL)
    {
        result = DIFFICULTY_TRUE_SURVIVAL;
    }
    else if (level < DIFFICULTY_VERY_EASY)
    {
        result = DIFFICULTY_VERY_EASY;
    }
    else
    {
        result = level;
    }
    if (result >= DIFFICULTY_SURVIVAL)
    {
        result = DAT_143795de0 ? DIFFICULTY_TRUE_SURVIVAL : DIFFICULTY_SURVIVAL;
    }
    return result;
}

class PlayerCharacter
{
public:
    void SetDifficultyLevel(DifficultyLevel level, bool force, bool updateForms);

private:
    void UpdateHardcoreSettingsFormList() const;
};

// src: PC_PDB_2019 0x140eb06e0
void PlayerCharacter::SetDifficultyLevel(DifficultyLevel level, bool force, bool updateForms)
{
    DifficultyLevel newLevel = ValidateDifficultyLevel(level);
    DifficultyLevel oldLevel = ValidateDifficultyLevel(DAT_143795c60);
    if (oldLevel != newLevel || force)
    {
        DAT_143795c60 = ValidateDifficultyLevel(newLevel);
        MiscStatManager::SetVal(TESTrackedEvents_strGameDifficulty, DAT_143795c60 + 1);
        if (updateForms)
        {
            UpdateHardcoreSettingsFormList();
        }
        PlayerDifficultySettingChanged::Event event;
        event.oldDifficulty = oldLevel;
        event.newDifficulty = newLevel;
        PlayerDifficultySettingChanged_QEventSource()->Notify(event);
    }
}
}   // namespace f4m_140eb06e0

// @f4 0x140eb0800
// PlayerCharacter::ApplyDifficultyForNewGame   playercharacter.cpp:17312
namespace f4m_140eb0810 {
// PlayerCharacter::ApplyDifficultyForNewGame
// src: PC_PDB_2019 0x140eb0810 (Game/AI/PlayerCharacter.cpp)

extern SettingT<INIPrefSettingCollection> iDifficultySetting_G;   // iDifficulty:GamePlay
extern SettingT<INISettingCollection> bStroud;                    // survival mode
extern BSFixedString TESTrackedEvents_strGameDifficulty;                               // difficulty misc stat name

namespace MiscStatManager
{
    int SetVal(const BSFixedString& name, int value);
}

// src: reasoned (game difficulty levels; 6 is Survival, 5 the level it falls back to outside survival mode)
enum DIFFICULTY_LEVEL
{
    DIFFICULTY_VERY_EASY = 0,
    DIFFICULTY_EASY = 1,
    DIFFICULTY_NORMAL = 2,
    DIFFICULTY_HARD = 3,
    DIFFICULTY_VERY_HARD = 4,
    DIFFICULTY_SURVIVAL_LEGACY = 5,
    DIFFICULTY_SURVIVAL = 6
};

namespace PlayerDifficultySettingChanged
{
    struct Event
    {
        Event(DIFFICULTY_LEVEL eOld, DIFFICULTY_LEVEL eNew) : eOldDifficulty(eOld), eNewDifficulty(eNew) {}

        DIFFICULTY_LEVEL eOldDifficulty;   // 00
        DIFFICULTY_LEVEL eNewDifficulty;   // 04
    };
}

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& event);
};

// PlayerDifficultySettingChanged::`anonymous namespace'::QEventSource
BSTEventSource<PlayerDifficultySettingChanged::Event>* PlayerDifficultySettingChanged_QEventSource();

// src: reasoned name. Survival difficulties only exist in their own mode: the top two levels follow the survival setting.
inline DIFFICULTY_LEVEL GetValidDifficulty(int iDifficulty)
{
    DIFFICULTY_LEVEL eDifficulty;
    if (iDifficulty > DIFFICULTY_SURVIVAL)
        eDifficulty = DIFFICULTY_SURVIVAL;
    else if (iDifficulty < DIFFICULTY_VERY_EASY)
        eDifficulty = DIFFICULTY_VERY_EASY;
    else
        eDifficulty = (DIFFICULTY_LEVEL)iDifficulty;

    if (eDifficulty >= DIFFICULTY_SURVIVAL_LEGACY)
        eDifficulty = bStroud.uValue.b ? DIFFICULTY_SURVIVAL : DIFFICULTY_SURVIVAL_LEGACY;
    return eDifficulty;
}

class PlayerCharacter
{
public:
    void ApplyDifficultyForNewGame();

private:
    void UpdateHardcoreSettingsFormList() const;
};

void PlayerCharacter::ApplyDifficultyForNewGame()
{
    DIFFICULTY_LEVEL eNew = GetValidDifficulty(iDifficultySetting_G.uValue.i);
    DIFFICULTY_LEVEL eOld = GetValidDifficulty(iDifficultySetting_G.uValue.i);
    iDifficultySetting_G.uValue.i = GetValidDifficulty(eNew);
    MiscStatManager::SetVal(TESTrackedEvents_strGameDifficulty, iDifficultySetting_G.uValue.i + 1);
    UpdateHardcoreSettingsFormList();
    PlayerDifficultySettingChanged::Event event(eOld, eNew);
    PlayerDifficultySettingChanged_QEventSource()->Notify(event);
}
}   // namespace f4m_140eb0810

// @f4 0x140eb0910
// PlayerCharacter::LoadGameDifficultyLevel   playercharacter.cpp:17386
namespace f4m_140eb0920 {
namespace MiscStatManager
{
    bool QueryStat(const BSFixedString& arName, int& ariValue) throw();
    int SetVal(const BSFixedString& arName, int aiValue) throw();
}

// src: PC_PDB_2019 (BSTEventSource<T>)
template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent) throw();
};

namespace BSTGlobalEvent
{
    // src: PC_PDB_2019 (BSTGlobalEvent::EventSource<T>: the event source at 0x10)
    template <class T>
    class EventSource
    {
    public:
        EventSource(void* apEventSourceList) throw();

        void* pVTable;            // 0x00
        void* pEventSourceList;   // 0x08
        BSTEventSource<T> kSource;  // 0x10
    };
}

// src: PC_PDB_2019 (QueueSurvivalBumpDownMessage, 1 byte)
struct QueueSurvivalBumpDownMessage
{
    bool bFromLoad;
};

// The global event manager: its list of event sources at 0x10
class GlobalEventManager
{
public:
    char cData00[0x10];
    char cEventSourceList[1];   // 0x10
};

extern GlobalEventManager* DAT_1458cec18;
extern BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage>* DAT_145a64310;
extern char DAT_145a64550[];

extern int DAT_143795c60;
extern bool DAT_143795de0;
extern BSFixedString TESTrackedEvents_strGameDifficulty;

enum DifficultyLevel
{
    DIFFICULTY_VERY_EASY = 0,
    DIFFICULTY_VERY_HARD = 4,
    DIFFICULTY_HARDEST = 5,
    DIFFICULTY_HIGH = 6,
};

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter
{
private:
    void LoadGameDifficultyLevel();
};

// PlayerCharacter::ConstrainDifficultyLevel, with the survival flag passed in.
// Q14: the clamped value goes into a separate result, the parameter itself is only read: the survival mapping then
// tests a value of its own, which keeps the `>= DIFFICULTY_HARDEST` test on the bump-down path.
inline int ConstrainDifficulty(int aiDifficulty, bool abTrueSurvival)
{
    int iResult;
    if (aiDifficulty > DIFFICULTY_HIGH)
        iResult = DIFFICULTY_HIGH;
    else if (aiDifficulty < DIFFICULTY_VERY_EASY)
        iResult = DIFFICULTY_VERY_EASY;
    else
        iResult = aiDifficulty;
    if (iResult >= DIFFICULTY_HARDEST)
        iResult = abTrueSurvival ? DIFFICULTY_HIGH : DIFFICULTY_HARDEST;
    return iResult;
}

inline void SendSurvivalBumpDown(const QueueSurvivalBumpDownMessage& kMessage)
{
    if (!DAT_145a64310)
        DAT_145a64310 = new (DAT_145a64550) BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage>(DAT_1458cec18->cEventSourceList);
    DAT_145a64310->kSource.Notify(kMessage);
}

// src: PC_PDB_2019 0x140eb0920
void PlayerCharacter::LoadGameDifficultyLevel()
{
    int iDifficulty = ConstrainDifficulty(DAT_143795c60, DAT_143795de0);
    int igameDifficulty = 0;
    MiscStatManager::QueryStat(TESTrackedEvents_strGameDifficulty, igameDifficulty);
    bool bTrueSurvival = DAT_143795de0;
    if (igameDifficulty > 0)
        iDifficulty = ConstrainDifficulty(igameDifficulty - 1, bTrueSurvival);
    else if (iDifficulty == DIFFICULTY_HIGH)
    {
        // Q14: the new level is set before the message is sent, so its store comes before the message is built
        iDifficulty = DIFFICULTY_VERY_HARD;
        QueueSurvivalBumpDownMessage kMessage = QueueSurvivalBumpDownMessage();
        SendSurvivalBumpDown(kMessage);
        bTrueSurvival = DAT_143795de0;
    }
    iDifficulty = ConstrainDifficulty(iDifficulty, bTrueSurvival);
    DAT_143795c60 = iDifficulty;
    MiscStatManager::SetVal(TESTrackedEvents_strGameDifficulty, iDifficulty + 1);
}
}   // namespace f4m_140eb0920

// @f4 0x140eb0a10
// PlayerCharacter::UpdateHardcoreSettingsFormList   playercharacter.cpp:17415
namespace f4m_140eb0a20 {
extern SettingT<INIPrefSettingCollection> iDifficultySetting_G;
extern SettingT<INISettingCollection> bStroud;

class TESForm {
public:
    virtual ~TESForm();

    uint8_t pad08[0x1a - 0x08];
    uint8_t formType;   // +0x1a
    uint8_t pad1b[0x20 - 0x1b];
};

// A global variable form (GLOB).
class TESGlobal : public TESForm {
public:
    uint8_t pad20[0x30 - 0x20];
    float value;   // +0x30
};

// A form list (FLST).
class BGSListForm : public TESForm {
public:
    class const_iterator {
    public:
        const_iterator(TESForm** item) : item(item) {}
        bool operator!=(const const_iterator& other) const { return item != other.item; }
        const_iterator& operator++() {
            ++item;
            return *this;
        }
        TESForm* operator*() const { return *item; }

        TESForm** item;
    };

    bool empty() const { return count == 0; }
    const_iterator begin() const { return const_iterator(empty() ? 0 : forms); }
    const_iterator end() const { return const_iterator(empty() ? 0 : forms + count); }

    TESForm** forms;      // +0x20
    uint32_t capacity;    // +0x28
    uint32_t pad2c;
    uint32_t count;       // +0x30
};

enum DIFFICULTY_LEVEL {
    DIFFICULTY_VERY_EASY,
    DIFFICULTY_EASY,
    DIFFICULTY_NORMAL,
    DIFFICULTY_HARD,
    DIFFICULTY_VERY_HARD,
    DIFFICULTY_SURVIVAL,
    DIFFICULTY_SURVIVAL_HARDCORE,
};

// The difficulty setting, clamped; survival counts as hardcore only while hardcore mode is on.
inline int GetDifficultyLevel() {
    int level = iDifficultySetting_G.uValue.i;
    if (level > DIFFICULTY_SURVIVAL_HARDCORE) {
        level = DIFFICULTY_SURVIVAL_HARDCORE;
    } else if (level < DIFFICULTY_VERY_EASY) {
        level = DIFFICULTY_VERY_EASY;
    }
    if (level >= DIFFICULTY_SURVIVAL) {
        level = bStroud.uValue.b ? DIFFICULTY_SURVIVAL_HARDCORE : DIFFICULTY_SURVIVAL;
    }
    return level;
}

extern BGSListForm* DAT_1459dde10;

class PlayerCharacter {
private:
    void UpdateHardcoreSettingsFormList() const;
};

// Sets every global in the hardcore settings list to 1 in hardcore survival, else to 0.
// src: PC_PDB_2019 0x140eb0a20
void PlayerCharacter::UpdateHardcoreSettingsFormList() const {
    BGSListForm* list = DAT_1459dde10;
    if (list) {
        float value = GetDifficultyLevel() == DIFFICULTY_SURVIVAL_HARDCORE ? 1.0f : 0.0f;
        for (TESForm* form : *list) {
            if (form && form->formType == 0xb) {
                static_cast<TESGlobal*>(form)->value = value;
            }
        }
    }
}
}   // namespace f4m_140eb0a20

// @f4 0x140eb0ea0
// PlayerCharacter::Update1stPersonLights   playercharacter.cpp:13610
namespace f4m_140eb0eb0 {
struct Point3_140eb0eb0
{
    Point3_140eb0eb0 operator+(const Point3_140eb0eb0& other) const
    {
        Point3_140eb0eb0 result = { x + other.x, y + other.y, z + other.z };
        return result;
    }

    float x;
    float y;
    float z;
};

struct Node_140eb0eb0
{
    char pad000[0xa0];
    Point3_140eb0eb0 worldTranslate;    // 0xa0
};

// An attached node and whether it follows its owner.
struct Attachment_140eb0eb0
{
    Node_140eb0eb0* node;
    bool follows;                       // 0x08
};

// A position in the attachment array.
struct AttachmentIterator_140eb0eb0
{
    AttachmentIterator_140eb0eb0(Attachment_140eb0eb0* position) : position(position) {}

    bool operator!=(const AttachmentIterator_140eb0eb0& other) const { return position != other.position; }
    AttachmentIterator_140eb0eb0& operator++() { ++position; return *this; }
    Attachment_140eb0eb0* operator->() const { return position; }

    Attachment_140eb0eb0* position;
};

class Owner_140eb0eb0
{
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual bool Slot142();             // 0x470: true when attachments must not be moved

    void PlayerCharacter_Update1stPersonLights(const Point3_140eb0eb0& offset);

    char pad008[0x7b0 - 0x8];
    Attachment_140eb0eb0* attachments;  // 0x7b0
    uint32_t attachmentCapacity;        // 0x7b8
    uint32_t pad7bc;
    uint32_t attachmentCount;           // 0x7c0
};

// Moves the world position of every following attachment by offset.
void Owner_140eb0eb0::PlayerCharacter_Update1stPersonLights(const Point3_140eb0eb0& offset)
{
    if (Slot142())
        return;
    Attachment_140eb0eb0* final = 0;
    Attachment_140eb0eb0* first = 0;
    if (attachmentCount)
    {
        first = attachments;
        final = attachments + attachmentCount;
    }
    for (AttachmentIterator_140eb0eb0 it(first), last(final); it != last; ++it)
    {
        if (it->follows)
            it->node->worldTranslate = it->node->worldTranslate + offset;
    }
}
}   // namespace f4m_140eb0eb0

// @f4 0x140eb0f50
// PlayerCharacter::EnableTorchLight   playercharacter.cpp:13625
namespace f4m_140eb0f60 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }
        T* operator->() const { return pItem; }

    private:
        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

class NiLight;
class PlayerCharacter;

// src: Gamebryo (NiAVObject: slot 45 sets whether the object is culled)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void Unknown008();
    virtual void Unknown010();
    virtual void Unknown018();
    virtual void Unknown020();
    virtual void Unknown028();
    virtual void Unknown030();
    virtual void Unknown038();
    virtual void Unknown040();
    virtual void Unknown048();
    virtual void Unknown050();
    virtual void Unknown058();
    virtual void Unknown060();
    virtual void Unknown068();
    virtual void Unknown070();
    virtual void Unknown078();
    virtual void Unknown080();
    virtual void Unknown088();
    virtual void Unknown090();
    virtual void Unknown098();
    virtual void Unknown0a0();
    virtual void Unknown0a8();
    virtual void Unknown0b0();
    virtual void Unknown0b8();
    virtual void Unknown0c0();
    virtual void Unknown0c8();
    virtual void Unknown0d0();
    virtual void Unknown0d8();
    virtual void Unknown0e0();
    virtual void Unknown0e8();
    virtual void Unknown0f0();
    virtual void Unknown0f8();
    virtual void Unknown100();
    virtual void Unknown108();
    virtual void Unknown110();
    virtual void Unknown118();
    virtual void Unknown120();
    virtual void Unknown128();
    virtual void Unknown130();
    virtual void Unknown138();
    virtual void Unknown140();
    virtual void Unknown148();
    virtual void Unknown150();
    virtual void Unknown158();
    virtual void Unknown160();
    virtual void SetAppCulled(bool abCulled);   // slot 45 (+0x168)
};

// src: PC_PDB_2019 (BipedAnim: the first-person flag in bit 0 at 0x108)
class BipedAnim
{
public:
    static bool FadeNodeOrParentCulled(NiAVObject* apObject);

    char cBipedData[0x108];
    unsigned char ucFlags;   // 0x108
};

// src: PC_PDB_2019 (BSLight: its NiLight at 0xb8)
class BSLight
{
public:
    char cLightData[0xb8];
    NiLight* pLight;   // 0xb8
};

// The torch light's equipped nodes (one per view).
struct TorchNode
{
    NiAVObject* pNode;     // 0x0
    bool bFirstPerson;     // 0x8
};

// Hands the torch light the lit equipment of one view.
struct TorchLightFunctor
{
    PlayerCharacter* pPlayer;
    const bool* pbFirstPerson;
};

// The player's equipment (names assumed).
class EquippedItems
{
public:
    void AIProcess_ForEachEquippedItem(char acEquipSlot, TorchLightFunctor& arFunctor);
};

// src: PC_PDB_2019 (TESObjectREFR::SetLight)
class TESObjectREFR
{
public:
    void SetLight(NiLight* apLight, BSLight* apBSLight);
};

// src: PC_PDB_2019 (SIT_SLEEP_STATE: 3 and up is sitting or sleeping in place)
enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0,
    SIT_SLEEP_STATE_IS_SITTING = 3,
};

// src: PC_PDB_2019 (PlayerCharacter: the torch lights at 0xc28 (first person) and 0xc30, the torch nodes at 0x7b0)
class PlayerCharacter
{
public:
    virtual ~PlayerCharacter();
    virtual void Unknown008();
    virtual void Unknown010();
    virtual void Unknown018();
    virtual void Unknown020();
    virtual void Unknown028();
    virtual void Unknown030();
    virtual void Unknown038();
    virtual void Unknown040();
    virtual void Unknown048();
    virtual void Unknown050();
    virtual void Unknown058();
    virtual void Unknown060();
    virtual void Unknown068();
    virtual void Unknown070();
    virtual void Unknown078();
    virtual void Unknown080();
    virtual void Unknown088();
    virtual void Unknown090();
    virtual void Unknown098();
    virtual void Unknown0a0();
    virtual void Unknown0a8();
    virtual void Unknown0b0();
    virtual void Unknown0b8();
    virtual void Unknown0c0();
    virtual void Unknown0c8();
    virtual void Unknown0d0();
    virtual void Unknown0d8();
    virtual void Unknown0e0();
    virtual void Unknown0e8();
    virtual void Unknown0f0();
    virtual void Unknown0f8();
    virtual void Unknown100();
    virtual void Unknown108();
    virtual void Unknown110();
    virtual void Unknown118();
    virtual void Unknown120();
    virtual void Unknown128();
    virtual void Unknown130();
    virtual void Unknown138();
    virtual void Unknown140();
    virtual void Unknown148();
    virtual void Unknown150();
    virtual void Unknown158();
    virtual void Unknown160();
    virtual void Unknown168();
    virtual void Unknown170();
    virtual void Unknown178();
    virtual void Unknown180();
    virtual void Unknown188();
    virtual void Unknown190();
    virtual void Unknown198();
    virtual void Unknown1a0();
    virtual void Unknown1a8();
    virtual void Unknown1b0();
    virtual void Unknown1b8();
    virtual void Unknown1c0();
    virtual void Unknown1c8();
    virtual void Unknown1d0();
    virtual void Unknown1d8();
    virtual void Unknown1e0();
    virtual void Unknown1e8();
    virtual void Unknown1f0();
    virtual void Unknown1f8();
    virtual void Unknown200();
    virtual void Unknown208();
    virtual void Unknown210();
    virtual void Unknown218();
    virtual void Unknown220();
    virtual void Unknown228();
    virtual void Unknown230();
    virtual void Unknown238();
    virtual void Unknown240();
    virtual void Unknown248();
    virtual void Unknown250();
    virtual void Unknown258();
    virtual void Unknown260();
    virtual void Unknown268();
    virtual void Unknown270();
    virtual void Unknown278();
    virtual void Unknown280();
    virtual void Unknown288();
    virtual void Unknown290();
    virtual void Unknown298();
    virtual void Unknown2a0();
    virtual void Unknown2a8();
    virtual void Unknown2b0();
    virtual void Unknown2b8();
    virtual void Unknown2c0();
    virtual void Unknown2c8();
    virtual void Unknown2d0();
    virtual void Unknown2d8();
    virtual void Unknown2e0();
    virtual void Unknown2e8();
    virtual void Unknown2f0();
    virtual void Unknown2f8();
    virtual void Unknown300();
    virtual void Unknown308();
    virtual void Unknown310();
    virtual void Unknown318();
    virtual void Unknown320();
    virtual void Unknown328();
    virtual void Unknown330();
    virtual void Unknown338();
    virtual void Unknown340();
    virtual void Unknown348();
    virtual void Unknown350();
    virtual void Unknown358();
    virtual void Unknown360();
    virtual void Unknown368();
    virtual void Unknown370();
    virtual void Unknown378();
    virtual void Unknown380();
    virtual void Unknown388();
    virtual void Unknown390();
    virtual void Unknown398();
    virtual void Unknown3a0();
    virtual void Unknown3a8();
    virtual void Unknown3b0();
    virtual void Unknown3b8();
    virtual void Unknown3c0();
    virtual void Unknown3c8();
    virtual void Unknown3d0();
    virtual void Unknown3d8();
    virtual void Unknown3e0();
    virtual void Unknown3e8();
    virtual void Unknown3f0();
    virtual void Unknown3f8();
    virtual void Unknown400();
    virtual void Unknown408();
    virtual void Unknown410();
    virtual void Unknown418();
    virtual void Unknown420();
    virtual void Unknown428();
    virtual void Unknown430();
    virtual void Unknown438();
    virtual void Unknown440();
    virtual void Unknown448();
    virtual void Unknown450();
    virtual BipedAnim* GetBiped(bool abFirstPerson) const;   // slot 139 (+0x458)

    void EnableTorchLight();
    SIT_SLEEP_STATE GetSitSleepState() const { return static_cast<SIT_SLEEP_STATE>(uiSitSleepState); }

    char cPlayerData08[0x134 - 0x8];
    unsigned int uiActorFlags0 : 1;      // 0x134
    unsigned int uiSitSleepState : 3;
    unsigned int uiActorFlags1 : 28;
    char cPlayerData138[0x300 - 0x138];
    EquippedItems* pEquippedItems;       // 0x300
    char cPlayerData308[0x7b0 - 0x308];
    BSTArray<TorchNode> kTorchNodes;     // 0x7b0
    char cPlayerData7c8[0xc28 - 0x7c8];
    BSLight* pFirstPersonTorchLight;     // 0xc28
    BSLight* pThirdPersonTorchLight;     // 0xc30
};

// Turns on the torch light of the current view and shows the torch nodes of that view only.
// src: PC_PDB_2019 0x140eb0f60
void PlayerCharacter::EnableTorchLight()
{
    bool bFirstPerson = GetBiped(false)->ucFlags & 1;
    if (pFirstPersonTorchLight || pThirdPersonTorchLight)
    {
        TorchLightFunctor kFunctor = { this, &bFirstPerson };
        pEquippedItems->AIProcess_ForEachEquippedItem(0x22, kFunctor);
        BSLight* pLight = bFirstPerson ? pFirstPersonTorchLight : pThirdPersonTorchLight;
        reinterpret_cast<TESObjectREFR*>(this)->SetLight(pLight ? pLight->pLight : 0, pLight);
    }
    for (BSTArray<TorchNode>::iterator it = kTorchNodes.begin(), itEnd = kTorchNodes.end(); it != itEnd; ++it)
    {
        it->pNode->SetAppCulled(!(bFirstPerson == it->bFirstPerson && !BipedAnim::FadeNodeOrParentCulled(it->pNode) && GetSitSleepState() >= SIT_SLEEP_STATE_IS_SITTING));
    }
}
}   // namespace f4m_140eb0f60

// @f4 0x140eb12d0
// PlayerCharacter::ReAddLights   playercharacter.cpp:13489
namespace f4m_140eb12e0 {
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class NiLight : public NiRefObject
{
};

class BSLight : public NiRefObject
{
};

class ShadowSceneNode
{
public:
    BSLight* GetLight(NiLight* apLight);
    void AddLight(BSLight* apLight);
    BSLight* AddLight(NiLight* apLight, bool abStatic);
};

extern ShadowSceneNode* BSShaderManager_St;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        T* operator->() const { return pItem; }
        T& operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }
        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }
};

struct Block64
{
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    uint64_t q3;
    uint64_t q4;
    uint64_t q5;
    uint64_t q6;
    uint64_t q7;
};

struct Block256
{
    Block64 b0;
    Block64 b1;
    Block64 b2;
    Block64 b3;
};

struct ActorBaseLayout
{
    Block256 b000;
    Block256 b100;
    Block256 b200;
    Block256 b300;
    Block64 b400;
    Block64 b440;
    uint64_t q480;
    uint64_t q488;
};

class Actor
{
public:
    ActorBaseLayout kActorData;
};

extern "C" void Actor_ReAddCasterLights(Actor* apActor, ShadowSceneNode* apSceneNode);

struct PlayerPreLightsFields
{
    Block256 b490;
    Block256 b590;
    Block256 b690;
    uint64_t q790;
    uint64_t q798;
    uint64_t q7A0;
    uint64_t q7A8;
};

struct PlayerPostLightsFields
{
    Block256 b7C8;
    Block256 b8C8;
    Block256 b9C8;
    Block256 bAC8;
    Block64 bBC8;
    uint64_t qC08;
    uint64_t qC10;
    uint64_t qC18;
    uint64_t qC20;
};

class PlayerCharacter : public Actor
{
public:
    void ReAddLights();

    PlayerPreLightsFields kPreLights;
    BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator> PlayerLights;
    PlayerPostLightsFields kPostLights;
    NiPointer<BSLight> sp1stPersonLight;
    NiPointer<BSLight> sp3rdPersonLight;
    NiPointer<BSLight> spPipboyLight;
    NiPointer<NiLight> spNiPipboyLight;
};

// src: PC_PDB_2019 0x140eb12e0
void PlayerCharacter::ReAddLights()
{
    ShadowSceneNode* pShadowSceneNode = BSShaderManager_St;
    if (!pShadowSceneNode)
        return;

    if (spPipboyLight && spNiPipboyLight && !pShadowSceneNode->GetLight(spNiPipboyLight))
        pShadowSceneNode->AddLight(spPipboyLight);

    if (sp1stPersonLight)
        pShadowSceneNode->AddLight(sp1stPersonLight);

    if (sp3rdPersonLight)
        pShadowSceneNode->AddLight(sp3rdPersonLight);

    for (BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>::iterator it = PlayerLights.begin(), itEnd = PlayerLights.end(); it != itEnd; ++it)
    {
        if (!pShadowSceneNode->GetLight(it->first))
            pShadowSceneNode->AddLight(it->first, false);
    }

    Actor_ReAddCasterLights(this, pShadowSceneNode);
}
}   // namespace f4m_140eb12e0

// @f4 0x140eb1550
// PlayerCharacter::OnPlayerAction   playercharacter.cpp:12629
namespace f4m_140eb1560 {
enum DEFAULT_OBJECT {
    kActionLeftAttack = 0x21,
    kActionRightAttack = 0x25,
    kActionRightRelease = 0x27,
    kActionLeftPowerAttack = 0x3a,
    kActionRightPowerAttack = 0x3b,
    kActionDualPowerAttack = 0x3c,
    kActionReload = 0x6c,
    kActionFireSingle = 0x71,
    kActionFireCharge = 0x72,
    kActionFireAuto = 0x74
};
enum PLAYER_ACTION {};
enum ATTACK_STATE_ENUM {};
class BGSEquipIndex {
public:
    unsigned uiIndex;
    BGSEquipIndex(unsigned index) : uiIndex(index) {}
};
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long refCount;
};
class TESObjectWEAP {
public:
    char baseData[0x198];
    struct Data {
        char instanceData[0x137];
        signed char eType;
    } WeaponData;
    bool IsMelee() const { return unsigned(WeaponData.eType + 1) <= 7; }
    bool IsGun() const { return WeaponData.eType >= 7 && WeaponData.eType <= 9; }
};
template<class T> class BGSObjectInstanceT {
public:
    T* object;
    TBO_InstanceData* instanceData;
    void Release() {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0)
            delete data;
    }
};
class AIProcess;
class TESObjectREFR {};
class Actor : public TESObjectREFR {
public:
    struct VTable {
        void* precedingMethods[254];
        bool (*IsInCombat)(const Actor*);
    };
    const VTable* methods;
    char actorData[0x300 - 8];
    AIProcess* pCurrentProcess;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex index) const;
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex index) const;
};
class TESActionData {
public:
    char actionData[0x10];
    TESObjectREFR* spTargetRef;
    char animationData[0x18];
    BSFixedString TargetAnimEvent;
};
class PlayerCharacter : public Actor {
public:
    char playerData[0xce4 - 0x308];
    DEFAULT_OBJECT aeAnimationObjectAction;
    void AddPlayerAction(PLAYER_ACTION action, TESObjectREFR* object);
    void OnPlayerAction(DEFAULT_OBJECT aeAction, TESActionData* apActionData);
};
class CombatDialogueManager {
public:
    bool StartDialogue(Actor*, TESObjectREFR*, int, int, bool, float) const;
};
class VATS {
public:
    void ProcessAttack(bool, TESObjectREFR*);
};
class AIProcess {
public:
    void SetupFireSounds(const Actor&, const BGSObjectInstanceT<TESObjectWEAP>&, BGSEquipIndex) const;
};
namespace WeaponAttack { struct Event { TESObjectWEAP* weapon; }; }
template<class T> class BSTEventSource {
public:
    void Notify(const T&);
};
extern BSTEventSource<WeaponAttack::Event>& WeaponAttack_QEventSource();
extern unsigned BSFixedString_QLength(const BSFixedString*);
extern const float DAT_142c4b1f0;
extern const BGSEquipIndex BGSEquipIndex_DEFAULT;
extern CombatDialogueManager* DAT_145a5c978;
extern VATS* DAT_1458e2a30;

// src: PC_PDB_2019 0x140eb1560
void PlayerCharacter::OnPlayerAction(DEFAULT_OBJECT aeAction, TESActionData* apActionData) {
    bool secondary = aeAction == kActionLeftAttack || aeAction == kActionLeftPowerAttack;
    BGSEquipIndex index(static_cast<unsigned char>(secondary));
    BGSObjectInstanceT<TESObjectWEAP> weapon = GetCurrentWeapon(index);
    int type = weapon.object ? weapon.object->WeaponData.eType : 0;
    switch (aeAction) {
    case kActionLeftPowerAttack:
    case kActionRightPowerAttack:
    case kActionDualPowerAttack:
        if (GetAttackState(BGSEquipIndex_DEFAULT) == 6)
            DAT_145a5c978->StartDialogue(this, 0, 3, 27, false, DAT_142c4b1f0);
    case kActionLeftAttack:
    case kActionRightAttack:
        if (GetAttackState(BGSEquipIndex_DEFAULT) >= 1 && GetAttackState(BGSEquipIndex_DEFAULT) <= 2 &&
            ((weapon.object && weapon.object->IsMelee()) || (type == 0 && aeAction == kActionRightAttack))) {
            TESObjectREFR* target = apActionData->spTargetRef;
            VATS* vats = DAT_1458e2a30;
            vats->ProcessAttack(BSFixedString_QLength(&apActionData->TargetAnimEvent) != 0, target);
        }
        break;
    case kActionRightRelease:
        if (weapon.object && weapon.object->IsGun()) {
            if (!methods->IsInCombat(this))
                AddPlayerAction(static_cast<PLAYER_ACTION>(3), 0);
            TESObjectREFR* target = apActionData->spTargetRef;
            VATS* vats = DAT_1458e2a30;
            vats->ProcessAttack(BSFixedString_QLength(&apActionData->TargetAnimEvent) != 0, target);
            WeaponAttack::Event event = {weapon.object};
            WeaponAttack_QEventSource().Notify(event);
        }
        break;
    case kActionFireSingle:
    case kActionFireCharge:
    case kActionFireAuto:
        if (weapon.object) {
            DAT_1458e2a30->ProcessAttack(false, 0);
            WeaponAttack::Event event = {weapon.object};
            WeaponAttack_QEventSource().Notify(event);
        }
        break;
    case kActionReload:
        if (weapon.object)
            pCurrentProcess->SetupFireSounds(*this, weapon, BGSEquipIndex_DEFAULT);
        break;
    }
    aeAnimationObjectAction = aeAction;
    weapon.Release();
}
}   // namespace f4m_140eb1560

// @f4 0x140eb1830
// PlayerCharacter::GetNumberOfFollowers   playercharacter.cpp:10446
namespace f4m_140eb1840 {
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForWrite();
    void UnlockWrite();
    uint64_t data;
};

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : lock(l) {
        lock->BSReadWriteLock_LockForWrite();
    }
    void Release() {
        if (lock) {
            lock->UnlockWrite();
        }
    }
    BSReadWriteLock* lock;
};

class ExtraDataList {
public:
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    BSReadWriteLock lock;
};

class BSExtraData;
BSExtraData* GetFollowerExtraData(const ExtraDataList* list);

struct TESObjectREFR {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    ExtraDataList* extraList;
};

extern TESObjectREFR* pPlayer_f;

struct FollowerList;
struct CountContext {
    void* owner;
    uint32_t* count;
};
void BSTArray_ConditionalRemove(FollowerList* list, CountContext& context, bool flag);

struct FollowerCounter {
    uint32_t PlayerCharacter_GetNumberOfFollowers();
};

// Counts the player's followers matching this counter.
uint32_t FollowerCounter::PlayerCharacter_GetNumberOfFollowers() {
    uint32_t count = 0;
    AutoWriteLock locker(&pPlayer_f->extraList->lock);
    ExtraDataList* list = pPlayer_f->extraList;
    BSExtraData* extra = GetFollowerExtraData(list);
    if (extra) {
        CountContext context;
        context.owner = this;
        context.count = &count;
        BSTArray_ConditionalRemove(reinterpret_cast<FollowerList*>(reinterpret_cast<uint8_t*>(extra) + 0x18), context, true);
    }
    uint32_t result = count;
    locker.Release();
    return result;
}
}   // namespace f4m_140eb1840

// @f4 0x140eb1d40
// PlayerCharacter::ModWarnToLeave   playercharacter.cpp:10910
namespace f4m_140eb1d50 {
extern float DAT_143719450;
extern float AITimer_fTimer;

struct Owner {
    uint8_t pad0[0xa18];
    uint32_t value;
};

void PlayerCharacter_ModWarnToLeave(Owner* obj)
{
    float sum = AITimer_fTimer + DAT_143719450;
    obj->value = *(uint32_t*)&sum;
}
}   // namespace f4m_140eb1d50

// @f4 0x140eb1f90
// PlayerCharacter::GetBumpedActor   playercharacter.cpp:11008
namespace f4m_140eb1fa0 {
class Actor;
class NiAVObject;
class PlayerCharacter;
class TESObjectREFR;
class bhkCharacterController;
class Actor {
public:
    bhkCharacterController * GetCharController() const;
};
class PlayerCharacter {
public:
    Actor * GetBumpedActor();
};
class TESObjectREFR {
public:
    static TESObjectREFR * FindReferenceFor3D(NiAVObject *);
};
class bhkCharacterController {
public:
    bhkCharacterController * GetBumpedCharacterController() const;
};

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

// src: PC_PDB_2019 0x140eb1fa0
Actor * PlayerCharacter::GetBumpedActor()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v3;
    uint8_t *v4;
    struct { uint8_t *v; } w_v5;

    w_v5.v = (uint8_t *)0x0;
    v3 = ((uint8_t *)(((Actor *)((uint8_t *)self))->GetCharController()));
    if (v3 != (uint8_t *)0x0) {
        v3 = ((uint8_t *)(((bhkCharacterController *)(v3))->GetBumpedCharacterController()));
        if (v3 != (uint8_t *)0x0) {
            v4 = ((uint8_t *)(TESObjectREFR::FindReferenceFor3D((NiAVObject *)(*(uint8_t **)(v3 + 0x10)))));
            if (v4 != (uint8_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v4 + 0x28));
                if (v4[0x1a] == (uint8_t)0x41) {
                    w_v5.v = v4;
                }
                DecRefCount(v4 + 0x20);
            }
        }
    }
    return (Actor *)((uint8_t *)w_v5.v);
}
}   // namespace f4m_140eb1fa0

// @f4 0x140eb33f0
// PlayerCharacter::AddPlayerAction   playercharacter.cpp:10759
namespace f4m_140eb3400 {
class TESObjectREFR {
public:
    void TESObjectREFR_SetTargeted(bool referenced);

    unsigned char formAndHandleBase[0x28];
    uint32_t handleRefCount;
};

class HandleManager;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class UntypedHandle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle();

private:
    UntypedHandle handle;
};

extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_hNull;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* object);

    static BSPointerHandle<T> GetHandle(T* object)
    {
        if (object && !(object->handleRefCount & 0x3ff)) {
            return BSUntypedPointerHandle_hNull;
        }
        return CreateHandle(object);
    }
};

class ProcessLists {
public:
    unsigned char processData[0x200];
    float playerActionCommentTimer;
};

extern ProcessLists* DAT_1458cee98;
extern float DAT_14371abb0;

enum PLAYER_ACTION {
    kNoPlayerAction = 15,
    kUnusedPlayerAction = 16
};

struct PlayerActionEntry {
    float duration;
    BSPointerHandle<TESObjectREFR> object;
    PLAYER_ACTION next;
};

class PlayerCharacter {
public:
    void AddPlayerAction(PLAYER_ACTION action, TESObjectREFR* object);

private:
    struct VTable {
        void (*precedingSlots[0x7f0 / sizeof(void*)])();
        bool (*IsInCombat)(const PlayerCharacter* player);
    };

    const VTable* vtable;
    unsigned char actorAndPlayerData[0xa64 - sizeof(VTable*)];
    PlayerActionEntry playerActions[kNoPlayerAction];
    PLAYER_ACTION recentAction;
};

// src: PC_PDB_2019 0x140eb3400
void PlayerCharacter::AddPlayerAction(PLAYER_ACTION action, TESObjectREFR* object)
{
    if (vtable->IsInCombat(this)) {
        return;
    }

    if (DAT_1458cee98->playerActionCommentTimer < 0.1f) {
        DAT_1458cee98->playerActionCommentTimer = 0.1f;
    }

    PLAYER_ACTION current = recentAction;
    PLAYER_ACTION previous = kNoPlayerAction;
    PlayerActionEntry& entry = playerActions[action];
    while (current < kNoPlayerAction) {
        if (current == action) {
            if (recentAction == current) {
                recentAction = entry.next == kUnusedPlayerAction ? kNoPlayerAction : entry.next;
            } else {
                playerActions[previous].next = entry.next == kUnusedPlayerAction ? kNoPlayerAction : entry.next;
            }
            break;
        }
        const PlayerActionEntry& currentEntry = playerActions[current];
        previous = current;
        current = currentEntry.next;
    }

    entry.duration = DAT_14371abb0;
    if (object) {
        object->TESObjectREFR_SetTargeted(true);
    }
    entry.object = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(object);
    entry.next = recentAction;
    recentAction = action;
}
}   // namespace f4m_140eb3400

// @f4 0x140eb3670
// PlayerCharacter::RemoveAllActionsForObject   playercharacter.cpp:10708
namespace f4m_140eb3680 {
class TESObjectREFR;
class HandleManager;

template <int ABits, int AShift>
class BSUntypedPointerHandle {};

template <class T, class H>
class BSPointerHandle {
public:
    int handle;
};

template <class T>
class NiPointer {
public:
    T* ptr;
};

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& aOutPointer);
};

class TESForm {
public:
    virtual void FormVirtual() {}
    char reserved[24];
};

class BSHandleRefObject {
public:
    virtual void FirstVirtual() {}
    virtual void DecRefCountImpl() {}

    void DecRefCount() {
        long previous = _InterlockedExchangeAdd((long*)&uiRefCount, -1L);
        long remaining = previous - 1;
        if ((remaining & 0x3ff) == 0)
            DecRefCountImpl();
    }

    volatile unsigned long uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char reserved[240];
};

class PlayerActionObject {
public:
    float timer;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle;
    int nextIndex;
};

class PlayerCharacter {
public:
    // src: PC_PDB_2019 0x140eb3680
    void RemoveAllActionsForObject(TESObjectREFR* apActObject);

private:
    char reserved[2660];
    PlayerActionObject PlayerActionObjectsA[15];
    int eMostRecentAction;
};

// src: PC_PDB_2019 0x140eb3680
void PlayerCharacter::RemoveAllActionsForObject(TESObjectREFR* apActObject) {
    int previous = 15;
    int index = eMostRecentAction;
    if (index >= 15)
        return;
    while (index < 15) {
        PlayerActionObject* action = &PlayerActionObjectsA[index];
        NiPointer<TESObjectREFR> smartPointer;
        smartPointer.ptr = 0;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
            action->handle, smartPointer);
        TESObjectREFR* referenced = smartPointer.ptr;
        bool sameObject = (apActObject == referenced);
        if (referenced)
            referenced->DecRefCount();
        if (sameObject) {
            if (index == eMostRecentAction)
                eMostRecentAction = action->nextIndex;
            else
                PlayerActionObjectsA[previous].nextIndex = action->nextIndex;
            int following = action->nextIndex;
            action->timer = -1.0f;
            action->nextIndex = 16;
            index = following;
        } else {
            previous = index;
            index = action->nextIndex;
        }
    }
}
}   // namespace f4m_140eb3680

// @f4 0x140eb3df0
// PlayerCharacter::SetCrimeGoldValue   playercharacter.cpp:12789
namespace f4m_140eb3e00 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

extern BSReadWriteLock DAT_145ac7c20;           // guards the player's crime gold map

class TESFaction;

// src: PC_PDB_2019
struct CrimeGoldStruct
{
    CrimeGoldStruct() : iViolent(0), iNonViolent(0), iTotalNonViolentAccumulated(0), iTotalViolentAccumulated(0) {}
    uint32_t iViolent;                      // 00
    uint32_t iNonViolent;                   // 04
    uint32_t iTotalNonViolentAccumulated;   // 08
    uint32_t iTotalViolentAccumulated;      // 0c
};

typedef BSTScatterTableTraits<const TESFaction*, CrimeGoldStruct, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESFaction*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESFaction*, CrimeGoldStruct,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    CrimeGoldTraits;

// src: PC_PDB_2019 (BSTHashMap<const TESFaction*, CrimeGoldStruct, BSTDefaultScatterTable>; layout from the code)
struct CrimeGoldHashMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<CrimeGoldTraits> m_table;       // 08
};

// src: PC_PDB_2019
namespace Bounty
{
    struct Event
    {
        Event(const TESFaction* apFaction, int32_t aiCurrent, int32_t aiOld)
            : pInFaction(apFaction), iCurrentBounty(aiCurrent), iOldBounty(aiOld)
        {
        }
        const TESFaction* pInFaction;   // 00
        int32_t iCurrentBounty;         // 08
        int32_t iOldBounty;             // 0c
    };
}

// src: PC_PDB_2019
template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

BSTEventSource<Bounty::Event>* Bounty_QEventSource();     // the bounty event source

// src: PC_PDB_2019
class PlayerCharacter
{
public:
    virtual void SetCrimeGoldValue(TESFaction* apFaction, bool abViolent, uint32_t aiValue);

    uint8_t pad08[0x638 - 0x08];
    CrimeGoldHashMap CrimeGoldMap;                  // 638
};

// src: PC_PDB_2019 0x140eb3e00
void PlayerCharacter::SetCrimeGoldValue(TESFaction* apFaction, bool abViolent, uint32_t aiValue)
{
    if (apFaction) {
        CrimeGoldStruct goldstruct;
        DAT_145ac7c20.LockForWrite();
        CrimeGoldMap.m_table.GetAt(apFaction, goldstruct);
        const uint32_t iOldBounty = goldstruct.iViolent + goldstruct.iNonViolent;
        if (abViolent) {
            goldstruct.iViolent = aiValue;
            if (aiValue)
                goldstruct.iTotalViolentAccumulated += aiValue;
        } else {
            goldstruct.iNonViolent = aiValue;
            if (aiValue)
                goldstruct.iTotalNonViolentAccumulated += aiValue;
        }
        CrimeGoldMap.m_table.SetAt(apFaction, goldstruct);
        DAT_145ac7c20.UnlockWrite();
        Bounty_QEventSource()->Notify(Bounty::Event(apFaction, goldstruct.iViolent + goldstruct.iNonViolent, iOldBounty));
    }
}
}   // namespace f4m_140eb3e00

// @f4 0x140eb4050
// PlayerCharacter::RemoveCrimeGoldValue   playercharacter.cpp:12847
namespace f4m_140eb4060 {
// src: PC_PDB_2019 (BSIntToType and BSCRC32::CRC)
template <int N>
struct BSIntToType {};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);

    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiSeed, BSIntToType<8>)
    {
        unsigned int uiHash;
        GenerateCRC(uiHash, reinterpret_cast<const unsigned __int64&>(arData), auiSeed);
        return uiHash;
    }

    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiSeed = 0)
    {
        return CRC(arData, auiSeed, BSIntToType<sizeof(T)>());
    }
}

// src: PC_PDB_2019 (BSTScatterTable template family)
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& arKey) const
    {
        return BSCRC32::CRC(arKey);
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& arKey, const Value& arValue)
        : key(arKey), value(arValue), pNext(apNext)
    {
    }

    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    size_t uiAllocatorHeader;
    Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename Traits::hash_policy hash_policy;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const mapped_type&) {}
    };

    unsigned int uiPad00;
    unsigned int uiSize;
    unsigned int uiFreeCount;
    unsigned int uiLastFree;
    entry_type* pSentinel;

    entry_type* GetNewEntry(entry_type* apEntries);

    static void ConstructEntry(entry_type* apEntry, entry_type* apNext, const key_type& arKey, const mapped_type& arValue)
    {
        new (apEntry) entry_type(apNext, arKey, arValue);
    }

    template <class Functor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        entry_type* pBucket = &apEntries[auiHash & (uiSize - 1)];
        if (!pBucket->pNext)
        {
            ConstructEntry(pBucket, pSentinel, arKey, arValue);
            --uiFreeCount;
            return true;
        }
        entry_type* pEntry = pBucket;
        do
        {
            if (pEntry->key == arKey)
            {
                arFunctor(pEntry->value);
                pEntry->value = arValue;
                return true;
            }
            pEntry = pEntry->pNext;
        } while (pEntry != pSentinel);

        entry_type* pFree = GetNewEntry(apEntries);
        if (!pFree)
            return false;

        const unsigned int uiHomeHash = hash_policy()(pBucket->key);
        entry_type* pHome = &apEntries[uiHomeHash & (uiSize - 1)];
        if (pBucket == pHome)
        {
            ConstructEntry(pFree, pBucket->pNext, arKey, arValue);
            pBucket->pNext = pFree;
        }
        else
        {
            entry_type* pPrev = pHome;
            while (pPrev->pNext != pBucket)
                pPrev = pPrev->pNext;
            memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
            pPrev->pNext = pFree;
            ConstructEntry(pBucket, pSentinel, arKey, arValue);
        }
        return true;
    }

    const entry_type* GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& arKey) const
    {
        const entry_type* pResult = 0;
        if (apEntries)
        {
            const entry_type* pEntry = &apEntries[(uiSize - 1) & auiHash];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    // Q14: identical arms raise pEntry/this register-coloring weights so pEntry takes rax and hash ecx;
                    // post-RA branch optimization tail-merges both arms and removes the pointer comparison.
                    if (pEntry < reinterpret_cast<const entry_type*>(this))
                    {
                        if (pEntry->key == arKey)
                        {
                            pResult = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                    }
                    else
                    {
                        if (pEntry->key == arKey)
                        {
                            pResult = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                    }
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    template <class OutputValue>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& arKey, OutputValue& arValue) const
    {
        const entry_type* pEntry = GetAt(apEntries, auiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::allocator_type allocator_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    allocator_type kAllocator;

    bool GetAtImpl(const key_type& arKey, mapped_type& arValue) const
    {
        const unsigned int uiHash = hash_policy()(arKey);
        return this->GetAt(kAllocator.pEntries, uiHash, arKey, arValue);
    }

    void SetAtImpl(const key_type& arKey, const mapped_type& arValue)
    {
        const unsigned int uiHash = hash_policy()(arKey);
        NoOpPreviousValueFunctor kNoOp;
        if (!BSTScatterTableKernel<Traits>::SetAt(kAllocator.pEntries, uiHash, arKey, arValue, kNoOp))
        {
            do
            {
                // Q14: identical arms balance uiHash/uiOldBounty weights during coloring (keeping 0/uiHash in rsi
                // and uiOldBounty in r14) and give Kernel::SetAt multiple callsites so it stays out of line;
                // post-RA branch optimization tail-merges both arms back into the single Rehash/SetAt loop.
                if (this->uiSize)
                {
                    Rehash();
                    if (BSTScatterTableKernel<Traits>::SetAt(kAllocator.pEntries, uiHash, arKey, arValue, kNoOp))
                        break;
                }
                else
                {
                    Rehash();
                    if (BSTScatterTableKernel<Traits>::SetAt(kAllocator.pEntries, uiHash, arKey, arValue, kNoOp))
                        break;
                }
            } while (true);
        }
    }

private:
    void Rehash();
};

template <class Key, class Value>
struct BSTDefaultScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<
    Key,
    Value,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
    8> >
{
};

template <class Key, class Value, template <class, class> class TableType = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    uint64_t uiBaseHeader;
    TableType<Key, Value> kTable;

    bool GetAt(const Key& arKey, Value& arValue) const
    {
        return kTable.GetAtImpl(arKey, arValue);
    }

    void SetAt(const Key& arKey, const Value& arValue)
    {
        kTable.SetAtImpl(arKey, arValue);
    }
};

// src: PC_PDB_2019 (CrimeGoldStruct, 16 bytes)
struct CrimeGoldStruct
{
    CrimeGoldStruct()
        : iViolent(0), iNonViolent(0), iTotalNonViolentAccumulated(0), iTotalViolentAccumulated(0)
    {
    }

    unsigned int iViolent;
    unsigned int iNonViolent;
    unsigned int iTotalNonViolentAccumulated;
    unsigned int iTotalViolentAccumulated;
};

// src: PC_PDB_2019 (Bounty::Event)
namespace Bounty
{
    struct Event
    {
        Event(const TESFaction* apFaction, int aiCurrent, int aiOld)
            : pInFaction(apFaction), iCurrentBounty(aiCurrent), iOldBounty(aiOld)
        {
        }

        const TESFaction* pInFaction;
        int iCurrentBounty;
        int iOldBounty;
    };
}

template <>
class BSTEventSource<Bounty::Event>
{
public:
    void Notify(const Bounty::Event& arEvent);

    BSSpinLock mLock;
    BSTArray<BSTEventSink<Bounty::Event>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<Bounty::Event>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<Bounty::Event>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

extern "C" BSReadWriteLock DAT_145ac7c20;
BSTEventSource<Bounty::Event>& Bounty_QEventSource();

struct MenuOpenCloseEvent;
struct MenuModeChangeEvent;
struct UserEventEnabledEvent;
struct OtherEventEnabledEvent;
struct TESHitEvent;
struct BGSActorCellEvent;
struct BGSActorDeathEvent;
struct PositionPlayerEvent;
struct PickRefUpdateEvent;

class IMovementPlayerControlsFilter
{
public:
    virtual ~IMovementPlayerControlsFilter();
};

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter
    : public Actor
    , public BSTEventSink<MenuOpenCloseEvent>
    , public BSTEventSink<MenuModeChangeEvent>
    , public BSTEventSink<UserEventEnabledEvent>
    , public BSTEventSink<OtherEventEnabledEvent>
    , public BSTEventSink<TESHitEvent>
    , public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>
    , public IMovementPlayerControlsFilter
    , public BSTEventSource<BGSActorCellEvent>
    , public BSTEventSource<BGSActorDeathEvent>
    , public BSTEventSource<PositionPlayerEvent>
    , public BSTEventSource<PickRefUpdateEvent>
{
public:
    virtual void RemoveCrimeGoldValue(TESFaction* apFaction, bool abViolent, int aiValue);

    BSSpinLock ActorToDisplayOnHUDLock;
    BSSpinLock QuestTargetLock;
    BSTHashMap<const TESFaction*, CrimeGoldStruct, BSTDefaultScatterTable> CrimeGoldMap;
};

// src: PC_PDB_2019 0x140eb4060
void PlayerCharacter::RemoveCrimeGoldValue(TESFaction* apFaction, bool abViolent, int aiValue)
{
    if (apFaction)
    {
        CrimeGoldStruct pgoldstruct;
        DAT_145ac7c20.LockForWrite();
        CrimeGoldMap.GetAt(apFaction, pgoldstruct);
        const unsigned int uiOldBounty = pgoldstruct.iNonViolent + pgoldstruct.iViolent;
        if (abViolent)
        {
            const int iViolent = pgoldstruct.iViolent + aiValue;
            pgoldstruct.iViolent = iViolent > 0 ? iViolent : 0;
            const int iTotal = pgoldstruct.iTotalViolentAccumulated + aiValue;
            pgoldstruct.iTotalViolentAccumulated = iTotal > 0 ? iTotal : 0;
        }
        else
        {
            const int iNonViolent = pgoldstruct.iNonViolent + aiValue;
            pgoldstruct.iNonViolent = iNonViolent > 0 ? iNonViolent : 0;
            const int iTotal = aiValue + pgoldstruct.iTotalNonViolentAccumulated;
            pgoldstruct.iTotalNonViolentAccumulated = iTotal > 0 ? iTotal : 0;
        }
        CrimeGoldMap.SetAt(apFaction, pgoldstruct);
        DAT_145ac7c20.UnlockWrite();
        Bounty_QEventSource().Notify(Bounty::Event(apFaction, pgoldstruct.iViolent + pgoldstruct.iNonViolent, uiOldBounty));
    }
}
}   // namespace f4m_140eb4060

// @f4 0x140eb4340
// PlayerCharacter::GetViolentCrimeGoldValue   playercharacter.cpp:12965
namespace f4m_140eb4350 {
class BSReadWriteLock
{
public:
	void BSReadWriteLock_LockForRead() throw();  // lock for reading
	void BSReadWriteLock_UnlockRead() throw();  // unlock read

	uint32_t writerThread;  // 00
	uint32_t lockCount;     // 04
};

struct BSReadLockGuard
{
	explicit BSReadLockGuard(BSReadWriteLock* a_lock) : lock(a_lock) { lock->BSReadWriteLock_LockForRead(); }
	~BSReadLockGuard() { lock->BSReadWriteLock_UnlockRead(); }

	BSReadWriteLock* lock;
};

extern BSReadWriteLock DAT_145ac7c20;

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed) throw();  // CRC32 of the key

struct TrackedValue
{
	TrackedValue() : id(0) {}

	uint32_t id;     // 00
	uint32_t unk04;  // 04
	uint32_t unk08;  // 08
	uint32_t unk0C;  // 0C
};

struct MapEntry
{
	void*        key;    // 00
	TrackedValue value;  // 08
	MapEntry*    next;   // 18
};

struct MapIterator
{
	MapIterator(MapEntry* a_entry) : entry(a_entry) {}
	MapIterator(const MapIterator& a_rhs) : entry(a_rhs.entry) {}

	MapEntry* entry;
};

struct ObjectMap
{
	MapIterator find(void* a_key) const { return MapIterator(Find(a_key)); }

	MapEntry* Find(void* a_key) const
	{
		uint32_t hash;
		BSCRC32_GenerateCRC(&hash, a_key, 0);
		if (!entries)
			return 0;
		MapEntry* probe = &entries[hash & (capacity - 1)];
		if (!probe || !probe->next)
			return 0;
		do {
			if (probe->key == a_key)
				return probe;
			probe = probe->next;
		} while (probe && probe != sentinel);
		return 0;
	}

	uint32_t  unk00;     // 00
	uint32_t  capacity;  // 04
	uint32_t  unk08;     // 08
	uint32_t  unk0C;     // 0C
	MapEntry* sentinel;  // 10
	uint64_t  unk18;     // 18
	MapEntry* entries;   // 20
};

// src: RTTI owner (PlayerCharacter, virtual function slot 308) - id tracked for a_key under the map's read lock, or 0.
class PlayerCharacter
{
public:
	uint32_t PlayerCharacter_GetViolentCrimeGoldValue(void* a_key);

	uint8_t   unk000[0x640];
	ObjectMap tracked;  // 640
};

uint32_t PlayerCharacter::PlayerCharacter_GetViolentCrimeGoldValue(void* a_key)
{
	TrackedValue result;
	if (a_key) {
		BSReadLockGuard guard(&DAT_145ac7c20);
		MapIterator it = tracked.find(a_key);
		if (it.entry)
			result = it.entry->value;
	}
	return result.id;
}
}   // namespace f4m_140eb4350

// @f4 0x140eb4400
// PlayerCharacter::GetNonViolentCrimeGoldValue   playercharacter.cpp:12981
namespace f4m_140eb4410 {
struct BSReadWriteLock_140eb4410
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

extern BSReadWriteLock_140eb4410 DAT_145ac7c20;

struct BSAutoWriteLock_140eb4410
{
    explicit BSAutoWriteLock_140eb4410(BSReadWriteLock_140eb4410* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock_140eb4410() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock_140eb4410* lock;
};

struct Values_140eb4410
{
    int a;
    int b;
    int c;
    int d;
};

struct Entry_140eb4410
{
    uint64_t key;                 // 0x00
    Values_140eb4410 values;      // 0x08
    Entry_140eb4410* next;        // 0x18
};

struct Owner_140eb4410
{
    char pad00[0x640];
    uint32_t pad640;
    uint32_t capacity;            // 0x644
    char pad648[8];
    Entry_140eb4410* sentinel;    // 0x650
    char pad658[8];
    Entry_140eb4410* entries;     // 0x660

    Entry_140eb4410* Find(Entry_140eb4410* table, uint32_t hash, uint64_t key)
    {
        Entry_140eb4410* result = 0;
        if (table)
        {
            Entry_140eb4410* entry = &table[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    int PlayerCharacter_GetNonViolentCrimeGoldValue(uint64_t key);
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed) throw();

int Owner_140eb4410::PlayerCharacter_GetNonViolentCrimeGoldValue(uint64_t key)
{
    int result = 0;
    if (key)
    {
        BSAutoWriteLock_140eb4410 guard(&DAT_145ac7c20);
        Values_140eb4410 v;
        v.b = 0;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_140eb4410* e = Find(entries, hash, key);
        if (e)
            v = e->values;
        result = v.b;
    }
    return result;
}
}   // namespace f4m_140eb4410

// @f4 0x140eb45d0
// PlayerCharacter::GetViolentAccumulatedCrimeGoldValue   playercharacter.cpp:12911
namespace f4m_140eb45e0 {
struct BSReadWriteLock_140eb45e0
{
    void BSReadWriteLock_LockForRead() throw();     // LockForRead
    void BSReadWriteLock_UnlockRead() throw();     // UnlockRead

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

extern BSReadWriteLock_140eb45e0 DAT_145ac7c20;

struct BSAutoReadLock_140eb45e0
{
    explicit BSAutoReadLock_140eb45e0(BSReadWriteLock_140eb45e0* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock_140eb45e0() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock_140eb45e0* lock;
};

struct Values_140eb45e0
{
    int a;
    int b;
    int c;
    int d;
};

struct Entry_140eb45e0
{
    uint64_t key;                 // 0x00
    Values_140eb45e0 values;      // 0x08
    Entry_140eb45e0* next;        // 0x18
};

struct Owner_140eb45e0
{
    char pad00[0x640];
    uint32_t pad640;
    uint32_t capacity;            // 0x644
    char pad648[8];
    Entry_140eb45e0* sentinel;    // 0x650
    char pad658[8];
    Entry_140eb45e0* entries;     // 0x660

    Entry_140eb45e0* Find(Entry_140eb45e0* table, uint32_t hash, uint64_t key) const
    {
        Entry_140eb45e0* result = 0;
        if (table)
        {
            Entry_140eb45e0* entry = &table[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    uint32_t PlayerCharacter_GetViolentAccumulatedCrimeGoldValue(uint64_t key) const;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed) throw();

uint32_t Owner_140eb45e0::PlayerCharacter_GetViolentAccumulatedCrimeGoldValue(uint64_t key) const
{
    uint32_t result = 0;
    if (key)
    {
        BSAutoReadLock_140eb45e0 guard(&DAT_145ac7c20);
        Values_140eb45e0 v;
        v.d = 0;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_140eb45e0* e = Find(entries, hash, key);
        if (e)
            v = e->values;
        result = v.d;
    }
    return result;
}
}   // namespace f4m_140eb45e0

// @f4 0x140eb46b0
// PlayerCharacter::GetNonViolentAccumulatedCrimeGoldValue   playercharacter.cpp:12928
namespace f4m_140eb46c0 {
extern uint8_t DAT_145ac7c20;

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

struct Value_140eb46c0 {
    uint32_t first;              
    uint32_t second;             
    uint32_t third;              
    uint32_t fourth;             
};

struct Slot_140eb46c0 {
    uint64_t key;                
    Value_140eb46c0 value;       
    Slot_140eb46c0* next;        
};

struct Table_140eb46c0 {
    uint8_t unk000[0x644];       
    uint32_t size;               
    uint8_t unk648[8];           
    Slot_140eb46c0* end;         
    uint8_t unk658[8];           
    Slot_140eb46c0* slots;       
};

static inline Slot_140eb46c0* Find_140eb46c0(Table_140eb46c0* table, uint32_t hash, uint64_t key)
{
    Slot_140eb46c0* found = 0;
    Slot_140eb46c0* slots = table->slots;
    if (slots != 0) {
        Slot_140eb46c0* slot = &slots[hash & (table->size - 1)];
        if (slot != 0 && slot->next != 0) {
            do {
                if (slot->key == key) {
                    found = slot;
                    break;
                }
                slot = slot->next;
                if (slot == 0)
                    break;
            } while (slot != table->end);
        }
    }
    return found;
}

uint32_t PlayerCharacter_GetNonViolentAccumulatedCrimeGoldValue(Table_140eb46c0* table, uint64_t key)
{
    uint32_t result = 0;
    if (key != 0) {
        BSReadWriteLock_LockForRead(&DAT_145ac7c20);

        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);

        Slot_140eb46c0* found = Find_140eb46c0(table, hash, key);
        if (found != 0) {
            Value_140eb46c0 value = found->value;
            result = value.third;
        }

        BSReadWriteLock_UnlockRead(&DAT_145ac7c20);
    }
    return result;
}
}   // namespace f4m_140eb46c0

// @f4 0x140eb4770
// PlayerCharacter::GetStolenItemValueNoCrime   playercharacter.cpp:12998
namespace f4m_140eb4780 {
// PlayerCharacter::GetStolenItemValueNoCrime (0x140eb4780): the value of the items stolen from a faction without a
// crime being reported.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

class TESFaction;

struct StolenItemValueStruct
{
    StolenItemValueStruct() : iStolenItemValueNoCrime(0), iStolenItemValueCrime(0) {}

    int iStolenItemValueNoCrime;    // 00
    int iStolenItemValueCrime;      // 04
};

class PlayerCharacter
{
public:
    unsigned int GetStolenItemValueNoCrime(const TESFaction* apFaction) const;

    char cPad000[0x668];
    BSTHashMap<const TESFaction*, StolenItemValueStruct> StolenItemValueMap;    // 668
};

// src: PC_PDB_2019 0x140eb4780
unsigned int PlayerCharacter::GetStolenItemValueNoCrime(const TESFaction* apFaction) const
{
    unsigned int uiValue = 0;
    if (apFaction)
    {
        StolenItemValueStruct pstolenstruct;
        StolenItemValueMap.GetValue(apFaction, pstolenstruct);
        uiValue = pstolenstruct.iStolenItemValueNoCrime;
    }
    return uiValue;
}
}   // namespace f4m_140eb4780

// @f4 0x140eb4820
// PlayerCharacter::GetStolenItemValueCrime   playercharacter.cpp:13013
namespace f4m_140eb4830 {
void BSCRC32_GenerateCRC(uint32_t& crc, const void* key, uint32_t seed);

struct CountedValue
{
    uint32_t unk00;
    uint32_t count;
};

struct ScatterEntry
{
    const void* key;
    CountedValue value;
    ScatterEntry* next;
};

struct MapIterator
{
    ScatterEntry* entry;
    MapIterator(ScatterEntry* found) : entry(found) {}
};

struct ScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    ScatterEntry* sentinel;
    void* unk18;
    ScatterEntry* entries;
    MapIterator Find(const void* key)
    {
        uint32_t crc;
        BSCRC32_GenerateCRC(crc, key, 0);
        ScatterEntry* found = 0;
        if (entries)
        {
            ScatterEntry* entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return MapIterator(found);
    }
};

struct CountOwner
{
    ScatterTable& GetTable() { return *reinterpret_cast<ScatterTable*>(reinterpret_cast<uint8_t*>(this) + 0x670); }

    uint32_t PlayerCharacter_GetStolenItemValueCrime(const void* key);
};

// Returns the count stored for the key, or 0 when the key is not in the table.
uint32_t CountOwner::PlayerCharacter_GetStolenItemValueCrime(const void* key)
{
    if (key)
    {
        CountedValue value;
        value.count = 0;
        MapIterator it = GetTable().Find(key);
        if (it.entry)
            value = it.entry->value;
        return value.count;
    }
    return 0;
}
}   // namespace f4m_140eb4830

// @f4 0x140eb48e0
// PlayerCharacter::SetStolenItemValueNoCrime   playercharacter.cpp:13027
namespace f4m_140eb48f0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESFaction;

// src: PC_PDB_2019 (layout from the code)
struct StolenItemValueStruct
{
    uint32_t uiNoCrime;         // 00
    uint32_t uiCrime;           // 04
};

typedef BSTScatterTableTraits<const TESFaction*, StolenItemValueStruct, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESFaction*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESFaction*, StolenItemValueStruct,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    StolenItemValueTraits;

// src: PC_PDB_2019 (BSTHashMap<const TESFaction*, StolenItemValueStruct, BSTDefaultScatterTable>; layout from the code)
struct StolenItemValueMapType
{
    uint8_t pad00[0x08];
    BSTScatterTable<StolenItemValueTraits> m_table;     // 08
};

// src: PC_PDB_2019
class PlayerCharacter
{
public:
    void SetStolenItemValueNoCrime(TESFaction* apFaction, uint32_t aiValue);

    uint8_t pad000[0x668];
    StolenItemValueMapType StolenItemValueMap;          // 668
};

// src: PC_PDB_2019 0x140eb48f0
void PlayerCharacter::SetStolenItemValueNoCrime(TESFaction* apFaction, uint32_t aiValue)
{
    if (apFaction) {
        StolenItemValueStruct pstolenstruct;
        pstolenstruct.uiCrime = 0;
        StolenItemValueMap.m_table.GetAt(apFaction, pstolenstruct);
        pstolenstruct.uiNoCrime = aiValue;
        StolenItemValueMap.m_table.SetAt(apFaction, pstolenstruct);
    }
}
}   // namespace f4m_140eb48f0

// @f4 0x140eb4a50
// PlayerCharacter::SetStolenItemValueCrime   playercharacter.cpp:13058
namespace f4m_140eb4a60 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESFaction;

// src: PC_PDB_2019 (layout from the code)
struct StolenItemValueStruct
{
    uint32_t uiNoCrime;         // 00
    uint32_t uiCrime;           // 04
};

typedef BSTScatterTableTraits<const TESFaction*, StolenItemValueStruct, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESFaction*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESFaction*, StolenItemValueStruct,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    StolenItemValueTraits;

// src: PC_PDB_2019 (BSTHashMap<const TESFaction*, StolenItemValueStruct, BSTDefaultScatterTable>; layout from the code)
struct StolenItemValueMapType
{
    uint8_t pad00[0x08];
    BSTScatterTable<StolenItemValueTraits> m_table;     // 08
};

// src: PC_PDB_2019
class PlayerCharacter
{
public:
    void SetStolenItemValueCrime(TESFaction* apFaction, uint32_t aiValue);

    uint8_t pad000[0x668];
    StolenItemValueMapType StolenItemValueMap;          // 668
};

// src: PC_PDB_2019 0x140eb4a60
void PlayerCharacter::SetStolenItemValueCrime(TESFaction* apFaction, uint32_t aiValue)
{
    if (apFaction) {
        StolenItemValueStruct pstolenstruct;
        pstolenstruct.uiNoCrime = 0;
        StolenItemValueMap.m_table.GetAt(apFaction, pstolenstruct);
        pstolenstruct.uiCrime = aiValue;
        StolenItemValueMap.m_table.SetAt(apFaction, pstolenstruct);
    }
}
}   // namespace f4m_140eb4a60

// @f4 0x140eb5430
// PlayerCharacter::ServePrisonTime   playercharacter.cpp:13301
namespace f4m_140eb5440 {
class BGSLocation;
class TESForm;
class AIProcess { public: void SetEndAlarm(bool b); };
class TESObjectREFR;
class TESForm { public: char unk00[0x60]; TESObjectREFR* unk60; };
class TESObjectREFR
{
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v00a(); virtual void v00b(); virtual void v00c(); virtual void v00d(); virtual void v00e(); virtual void v00f();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015(); virtual void v016(); virtual void v017();
    virtual void v018(); virtual void v019(); virtual void v01a(); virtual void v01b(); virtual void v01c(); virtual void v01d(); virtual void v01e(); virtual void v01f();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027();
    virtual void v028(); virtual void v029(); virtual void v02a(); virtual void v02b(); virtual void v02c(); virtual void v02d(); virtual void v02e(); virtual void v02f();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035(); virtual void v036(); virtual void v037();
    virtual void v038(); virtual void v039(); virtual void v03a(); virtual void v03b(); virtual void v03c(); virtual void v03d(); virtual void v03e(); virtual void v03f();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
    virtual void v048(); virtual void v049(); virtual void v04a(); virtual void v04b(); virtual void v04c(); virtual void v04d(); virtual void v04e(); virtual void v04f();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055(); virtual void v056(); virtual void v057();
    virtual void v058(); virtual void v059(); virtual void v05a(); virtual void v05b(); virtual void v05c(); virtual void v05d(); virtual void v05e(); virtual void v05f();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067();
    virtual void v068(); virtual void v069(); virtual void v06a(); virtual void v06b(); virtual void v06c(); virtual void v06d(); virtual void v06e(); virtual void v06f();
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075(); virtual void v076(); virtual void v077();
    virtual void v078(); virtual void v079(); virtual void v07a(); virtual void v07b(); virtual void v07c(); virtual void v07d(); virtual void v07e(); virtual void v07f();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087();
    virtual void v088(); virtual void v089(); virtual void v08a(); virtual void v08b(); virtual void v08c(); virtual void v08d(); virtual void v08e(); virtual void v08f();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095(); virtual void v096(); virtual void v097();
    virtual void v098(); virtual void v099(); virtual void v09a(); virtual void v09b(); virtual void v09c(); virtual void v09d(); virtual void v09e(); virtual void v09f();
    virtual void v0a0(); virtual void v0a1(); virtual void v0a2(); virtual void v0a3(); virtual void v0a4(); virtual void v0a5(); virtual void v0a6(); virtual void v0a7();
    virtual void v0a8(); virtual void v0a9(); virtual void v0aa(); virtual void v0ab(); virtual void v0ac(); virtual void v0ad(); virtual void v0ae(); virtual void v0af();
    virtual void v0b0(); virtual void v0b1(); virtual void v0b2(); virtual void v0b3(); virtual void v0b4(); virtual void v0b5(); virtual void v0b6(); virtual void v0b7();
    virtual void v0b8(); virtual void v0b9(); virtual void v0ba(); virtual void v0bb(); virtual void v0bc(); virtual void v0bd(); virtual void v0be(); virtual void v0bf();
    virtual void v0c0(); virtual void v0c1(); virtual void v0c2(); virtual void v0c3(); virtual void v0c4(); virtual void v0c5(); virtual void v0c6(); virtual void v0c7();
    virtual void v0c8(); virtual void v0c9(); virtual void v0ca(); virtual void v0cb(); virtual void v0cc(); virtual void v0cd(); virtual void v0ce(); virtual void v0cf();
    virtual void v0d0(); virtual void v0d1(); virtual void v0d2(); virtual void v0d3(); virtual void v0d4(); virtual void v0d5(); virtual void v0d6(); virtual void v0d7();
    virtual void v0d8();
    virtual unsigned GetPrisonId(TESForm* a);
    BGSLocation* GetCurrentLocation() const;
};
class TES { public: void ShowLoadingMenu(BGSLocation* loc, bool a, bool b); };
class BGSServedTime { public: char unk00[0x20]; BGSServedTime(unsigned id, TESForm* f, BGSLocation* loc, unsigned days); };
class PlayerCharacter;
class BGSStoryEventManager { friend class PlayerCharacter; protected: unsigned AddEvent(unsigned type, const void* data); };
template <class T> class BSTSingletonImplicit { public: static T& QInstance(); };
struct DaysJailed { struct Event { unsigned days; }; };
template <class T> class BSTEventSource { public: void Notify(const T& e); };
class PlayerCharacter : public TESObjectREFR
{
public:
    char unk08[0x60 - 8];
    char unk68[0xa28 - 0x60];
    TESForm* pPrison;
    unsigned uiDaysJailed;
    void PassTime(int hours, bool b);
    void GoToOutsidePrisonMarker();
    void PlayerCharacter_ServePrisonTime();
};
BSTEventSource<DaysJailed::Event>* DaysJailed_QEventSource();
extern PlayerCharacter* pPlayer_f;
extern TES* tes_f;
extern unsigned BGSServedTime_uiIndex;
// src: PC_PDB_2019 0x140eb5440
void PlayerCharacter::PlayerCharacter_ServePrisonTime()
{
    if (pPrison)
    {
        BGSLocation* loc = 0;
        BGSLocation* show = 0;
        if (pPrison->unk60)
        {
            loc = pPrison->unk60->GetCurrentLocation();
            show = loc;
        }
        if (!show)
            show = pPlayer_f->GetCurrentLocation();
        tes_f->ShowLoadingMenu(show, false, false);
        unsigned id = GetPrisonId(pPrison);
        BGSServedTime served(id, pPrison, loc, uiDaysJailed);
        BSTSingletonImplicit<BGSStoryEventManager>::QInstance().AddEvent(BGSServedTime_uiIndex, &served);
        DaysJailed::Event ev;
        ev.days = uiDaysJailed;
        DaysJailed_QEventSource()->Notify(ev);
        PassTime(uiDaysJailed * 24, true);
        GoToOutsidePrisonMarker();
        ((AIProcess*)*(AIProcess**)((char*)pPlayer_f + 0x300))->SetEndAlarm(false);
    }
}
}   // namespace f4m_140eb5440

// @f4 0x140eb5540
// PlayerCharacter::PayFine   playercharacter.cpp:13384
namespace f4m_140eb5550 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  volatile long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
};

class TESForm;
class TESFaction;
class TESObjectREFR;
class Actor;
class AIProcess;
class HandleManager;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
class HandleManager;
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

class TESForm {
public:
  virtual void Virtual000();
  virtual void Virtual001();
  virtual void Virtual002();
  virtual void Virtual003();
  virtual void Virtual004();
  virtual void Virtual005();
  virtual void Virtual006();
  virtual void Virtual007();
  virtual void Virtual008();
  virtual void Virtual009();
  virtual void Virtual010();
  virtual void Virtual011();
  virtual void Virtual012();
  virtual void Virtual013();
  virtual void Virtual014();
  virtual void Virtual015();
  virtual void Virtual016();
  virtual void Virtual017();
  virtual void Virtual018();
  virtual void Virtual019();
  virtual void Virtual020();
  virtual void Virtual021();
  virtual void Virtual022();
  virtual void Virtual023();
  virtual void Virtual024();
  virtual void Virtual025();
  virtual void Virtual026();
  virtual void Virtual027();
  virtual void Virtual028();
  virtual void Virtual029();
  virtual void Virtual030();
  virtual void Virtual031();
  virtual void Virtual032();
  virtual void Virtual033();
  virtual void Virtual034();
  virtual void Virtual035();
  virtual void Virtual036();
  virtual void Virtual037();
  virtual void Virtual038();
  virtual void Virtual039();
  virtual void Virtual040();
  virtual void Virtual041();
  virtual void Virtual042();
  virtual void Virtual043();
  virtual void Virtual044();
  virtual void Virtual045();
  virtual void Virtual046();
  virtual void Virtual047();
  virtual void Virtual048();
  virtual void Virtual049();
  virtual void Virtual050();
  virtual void Virtual051();
  virtual void Virtual052();
  virtual void Virtual053();
  virtual void Virtual054();
  virtual void Virtual055();
  virtual void Virtual056();
  virtual void Virtual057();
  virtual void Virtual058();
  virtual void Virtual059();
  virtual void Virtual060();
  virtual void Virtual061();
  virtual void Virtual062();
  virtual void Virtual063();
  virtual void Virtual064();
  virtual void Virtual065();
  virtual void Virtual066();
  virtual void Virtual067();
  virtual void Virtual068();
  virtual void Virtual069();
  virtual void Virtual070();
  virtual void Virtual071();
  virtual void Virtual072();
  virtual void Virtual073();
  virtual void Virtual074();
  virtual void Virtual075();
  virtual void Virtual076();
  virtual void Virtual077();
  virtual void Virtual078();
  virtual void Virtual079();
  virtual void Virtual080();
  virtual void Virtual081();
  virtual void Virtual082();
  virtual void Virtual083();
  virtual void Virtual084();
  virtual void Virtual085();
  virtual void Virtual086();
  virtual void Virtual087();
  virtual void Virtual088();
  virtual void Virtual089();
  virtual void Virtual090();
  virtual void Virtual091();
  virtual void Virtual092();
  virtual void Virtual093();
  virtual void Virtual094();
  virtual void Virtual095();
  virtual void Virtual096();
  virtual void Virtual097();
  virtual void Virtual098();
  virtual void Virtual099();
  virtual void Virtual100();
  virtual void Virtual101();
  virtual void Virtual102();
  virtual void Virtual103();
  virtual void Virtual104();
  virtual void Virtual105();
  virtual void Virtual106();
  virtual void Virtual107();
  virtual void Virtual108();
  virtual void Virtual109();
  virtual void Virtual110();
  virtual void Virtual111();
  virtual void Virtual112();
  virtual void Virtual113();
  virtual void Virtual114();
  virtual void Virtual115();
  virtual void Virtual116();
  virtual void Virtual117();
  virtual void Virtual118();
  virtual void Virtual119();
  virtual void Virtual120();
  virtual void Virtual121();
  virtual void Virtual122();
  virtual void Virtual123();
  virtual void Virtual124();
  virtual void Virtual125();
  virtual void Virtual126();
  virtual void Virtual127();
  virtual void Virtual128();
  virtual void Virtual129();
  virtual void Virtual130();
  virtual void Virtual131();
  virtual void Virtual132();
  virtual void Virtual133();
  virtual void Virtual134();
  virtual void Virtual135();
  virtual void Virtual136();
  virtual void Virtual137();
  virtual void Virtual138();
  virtual void Virtual139();
  virtual void Virtual140();
  virtual void Virtual141();
  virtual void Virtual142();
  virtual void Virtual143();
  virtual void Virtual144();
  virtual void Virtual145();
  virtual void Virtual146();
  virtual void Virtual147();
  virtual void Virtual148();
  virtual void Virtual149();
  virtual void Virtual150();
  virtual void Virtual151();
  virtual void Virtual152();
  virtual void Virtual153();
  virtual void Virtual154();
  virtual void Virtual155();
  virtual void Virtual156();
  virtual void Virtual157();
  virtual void Virtual158();
  virtual void Virtual159();
  virtual void Virtual160();
  virtual void Virtual161();
  virtual void Virtual162();
  virtual void Virtual163();
  virtual void Virtual164();
  virtual void Virtual165();
  virtual void Virtual166();
  virtual void Virtual167();
  virtual void Virtual168();
  virtual void Virtual169();
  virtual void Virtual170();
  virtual void Virtual171();
  virtual void Virtual172();
  virtual void Virtual173();
  virtual void Virtual174();
  virtual void Virtual175();
  virtual void Virtual176();
  virtual void Virtual177();
  virtual void Virtual178();
  virtual void Virtual179();
  virtual void Virtual180();
  virtual void Virtual181();
  virtual void Virtual182();
  virtual void Virtual183();
  virtual void Virtual184();
  virtual void Virtual185();
  virtual void Virtual186();
  virtual void Virtual187();
  virtual void Virtual188();
  virtual void Virtual189();
  virtual void Virtual190();
  virtual void Virtual191();
  virtual void Virtual192();
  virtual void Virtual193();
  virtual void Virtual194();
  virtual void Virtual195();
  virtual void Virtual196();
  virtual void Virtual197();
  virtual void Virtual198();
  virtual void Virtual199();
  virtual void Virtual200();
  virtual void Virtual201();
  virtual void Virtual202();
  virtual void Virtual203();
  virtual void Virtual204();
  virtual void Virtual205();
  virtual void Virtual206();
  virtual void Virtual207();
  virtual void Virtual208();
  virtual void Virtual209();
  virtual void Virtual210();
  virtual void Virtual211();
  virtual void Virtual212();
  virtual void Virtual213();
  virtual void Virtual214();
  virtual void Virtual215();
  virtual void Virtual216();
  virtual int GetCrimeGoldValue(const TESFaction *apFaction);
  virtual void Virtual218();
  virtual void Virtual219();
  virtual void Virtual220();
  virtual void Virtual221();
  virtual void Virtual222();
  virtual void Virtual223();
  virtual void Virtual224();
  virtual void Virtual225();
  virtual void Virtual226();
  virtual void Virtual227();
  virtual void Virtual228();
  virtual void Virtual229();
  virtual void Virtual230();
  virtual void Virtual231();
  virtual void Virtual232();
  virtual void Virtual233();
  virtual void Virtual234();
  virtual void Virtual235();
  virtual void Virtual236();
  virtual void Virtual237();
  virtual void Virtual238();
  virtual void Virtual239();
  virtual void Virtual240();
  virtual void Virtual241();
  virtual void Virtual242();
  virtual void Virtual243();
  virtual void Virtual244();
  virtual void Virtual245();
  virtual void Virtual246();
  virtual void Virtual247();
  virtual void Virtual248();
  virtual void Virtual249();
  virtual void Virtual250();
  virtual void Virtual251();
  virtual void Virtual252();
  virtual void Virtual253();
  virtual void Virtual254();
  virtual void Virtual255();
  virtual void Virtual256();
  virtual void Virtual257();
  virtual void Virtual258();
  virtual void Virtual259();
  virtual void Virtual260();
  virtual void Virtual261();
  virtual void Virtual262();
  virtual void Virtual263();
  virtual void Virtual264();
  virtual void Virtual265();
  virtual void Virtual266();
  virtual void Virtual267();
  virtual void Virtual268();
  virtual void Virtual269();
  virtual void Virtual270();
  virtual void Virtual271();
  virtual void Virtual272();
  virtual void Virtual273();
  virtual void Virtual274();
  virtual void Virtual275();
  virtual void Virtual276();
  virtual void Virtual277();
  virtual void Virtual278();
  virtual void Virtual279();
  virtual void Virtual280();
  virtual void Virtual281();
  virtual void Virtual282();
  virtual void Virtual283();
  virtual void Virtual284();
  virtual void Virtual285();
  virtual void Virtual286();
  virtual void Virtual287();
  virtual void Virtual288();
  virtual void Virtual289();
  virtual void Virtual290();
  virtual void Virtual291();
  virtual void Virtual292();
  virtual void Virtual293();
  virtual void Virtual294();
  virtual void Virtual295();
  virtual void Virtual296();
  virtual void Virtual297();
  virtual void Virtual298();
  virtual void Virtual299();
  virtual void Virtual300();
  virtual void Virtual301();
  virtual void Virtual302();
  virtual void Virtual303();
  virtual void Virtual304();
  virtual void Virtual305();
  virtual void Virtual306();
  virtual void Virtual307();
  virtual void Virtual308();
  virtual void Virtual309();
  virtual void SetPrisonFaction(TESFaction *apFaction);
  char pad08[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xe0 - 0x30];
  void PayGoldToContainer(TESObjectREFR *apRef, int aiAmount) throw();
};

template <class Interface>
class BSPointerHandleSmartPointer
    : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(const typename Interface::HandleType aHandle) throw() {
    Interface::GetSmartPointer(aHandle, *this);
  }
};

class AIProcess {
public:
  void SetArrested(bool abFlag) throw();
};

enum INTERACTION_EXIT { INTERACTION_EXIT_2 = 2 };
class Actor : public TESObjectREFR {
public:
  char padE0[0x300 - 0xe0];
  AIProcess *currentProcess;
  void SetCommandState(bool abFlag, bool abWorkShopCommandMode) throw();
  void StopSneaking() throw();
  void StopInteractingQuick(bool abInstant, bool abMoveActor,
                            bool abUpdate3d) throw();
  bool IsOnMount() const throw();
  bool Dismount(INTERACTION_EXIT aeExitType) throw();
};

class BGSPayFine {
public:
  BGSPayFine(TESObjectREFR *apActor, TESObjectREFR *apTarget,
             TESForm *apFaction, unsigned auiAmount) throw();
  unsigned data[6];
};
class BGSStoryEventManager;
extern BGSStoryEventManager &BSTSingletonImplicit_QInstance_2() throw();
extern unsigned BGSStoryEventManager_AddEvent(BGSStoryEventManager *self, unsigned auiIndex,
                              void const *apEvent) throw();
extern unsigned BGSPayFine_uiIndex;

namespace FinePaid {
struct Event {
  unsigned uiAmount;
};
}
template <class T> class BSTEventSource;
extern BSTEventSource<FinePaid::Event> &FinePaid_QEventSource() throw();
extern void BSTEventSource_Notify_8(BSTEventSource<FinePaid::Event> *self,
                          FinePaid::Event const &arEvent) throw();

class ProcessLists {
public:
  void StopCombatandAlarmonActor(Actor *apActor, bool bNotAlarm) throw();
};
extern ProcessLists *DAT_1458cee98;

struct PrisonGuardOwner {
  char pad00[0x14];
  RefHandle hRef;
};
extern PrisonGuardOwner *DAT_1458ceb30;

class PlayerCharacter : public Actor {
public:
  char pad308[0xa28 - 0x308];
  TESFaction *pCurrentPrisonFaction;
  char padA30[0xb1c - 0xa30];
  ActorHandle hActorDoingPlayerCommand;
  char padB20[0xcf8 - 0xb20];
  void *pArrestTarget;
  char padD00[0xdff - 0xd00];
  unsigned char ucFlagsDFF;
  unsigned char ucFlagsE00;
  void ClearPrison() throw();
  Actor *GetActorDoingPlayerCommand() {
    NiPointer<Actor> spactor;
    ActorManager::GetSmartPointer(hActorDoingPlayerCommand, spactor);
    return spactor;
  }
  virtual void PayFine(TESFaction *apFaction, bool abMovetoMarker,
                       bool abRemoveStolenItems);
};

// src: PC_PDB_2019 0x140eb5550
void PlayerCharacter::PayFine(TESFaction *apFaction, bool abMovetoMarker,
                              bool abRemoveStolenItems) {
  if (!apFaction)
    return;
  if (Actor *pactor = GetActorDoingPlayerCommand())
    pactor->SetCommandState(false, false);
  ucFlagsDFF &= ~4;
  pArrestTarget = 0;
  currentProcess->SetArrested(false);
  unsigned uiFine = GetCrimeGoldValue(apFaction);
  BGSPayFine payfineevent(this, BSPointerHandleSmartPointer<RefManager>(DAT_1458ceb30->hRef), (TESForm *)apFaction, uiFine);
  BGSStoryEventManager_AddEvent(&BSTSingletonImplicit_QInstance_2(), BGSPayFine_uiIndex, &payfineevent);
  FinePaid::Event event = {uiFine};
  BSTEventSource_Notify_8(&FinePaid_QEventSource(), event);
  PayGoldToContainer(0, GetCrimeGoldValue(apFaction));
  pCurrentPrisonFaction = apFaction;
  StopSneaking();
  SetPrisonFaction(pCurrentPrisonFaction);
  if (abMovetoMarker) {
    StopInteractingQuick(true, true, true);
    if (IsOnMount())
      Dismount(INTERACTION_EXIT_2);
    ucFlagsE00 |= 2;
  } else {
    ClearPrison();
  }
  DAT_1458cee98->StopCombatandAlarmonActor(this, false);
}
}   // namespace f4m_140eb5550

// @f4 0x140eb5730
// PlayerCharacter::SetEscaping   playercharacter.cpp:14508
namespace f4m_140eb5740 {
typedef uint64_t vfunc_t(...);

class AIProcess;
class Actor;
class BGSStoryEventManager;
class PlayerCharacter;
class ProcessLists;
class TESFaction;
class TESObjectREFR;
int BSsprintf(char *, unsigned __int64, char const *, ...);
namespace SendHUDMessage { void ShowHUDMessage(char const *, char const *, bool, bool); }
class AIProcess {
public:
    void SetEndAlarm(bool);
};
class Actor {
public:
    Actor * IsInCombatWithGuard();
};
class BGSStoryEventManager {
    friend class PlayerCharacter;
protected:
    unsigned int AddEvent(unsigned int, void const *);
};
class PlayerCharacter {
public:
    void SetEscaping(bool abFlag, bool abEscaped);
};
class ProcessLists {
public:
    void MoveActorsToJailMarker(TESObjectREFR *, TESObjectREFR *, bool);
};
class TESFaction {
public:
    void SetPCAnEnemy(bool, bool);
    void SetUpResistArrestTimeStamp();
};

extern uint8_t * DAT_1437321e8;
extern uint32_t BGSEscapeJailEvent_uiIndex;
extern uint8_t * DAT_1458cee98;
extern uint8_t * pPlayer_f;

uint8_t * BSTSingletonImplicit_QInstance_2();

uint8_t BGSEscapeJailEvent_ctor(uint8_t *, uint8_t *, uint8_t *);

uint64_t JailEscape_QEventSource();
void BSTEventSource_Notify_16(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x140eb5740
void PlayerCharacter::SetEscaping(bool abFlag, bool abEscaped)
{
    uint8_t *self = (uint8_t *)this;
    uint16_t v1;
    int64_t v2;
    uint8_t *v3;
    uint8_t *v4;
    uint64_t v5;
    uint8_t *this_00;
    uint8_t *v6;
    uint8_t *this_01;
    uint8_t home_8[8];
    uint8_t s138[16];
    char s128 [272];

    v2 = *(int64_t *)(self + 0xa28);
    if ((v2 != 0) && (*(uint16_t *)(v2 + 0xa0) > 0)) {
        if (abEscaped) {
            v3 = *(uint8_t **)(v2 + 0x60);
            ((AIProcess *)(*(uint8_t **)(pPlayer_f + 0x300)))->SetEndAlarm(false);
            (**(vfunc_t **)(*(int64_t *)self + 0x6b8)) (self,*(int64_t *)(self + 0xa28),0, *(uint16_t *)(*(int64_t *)(self + 0xa28) + 0xa0));
            v4 = DAT_1437321e8;
            v2 = *(int64_t *)(self + 0xa28);
            v1 = *(uint16_t *)(v2 + 0xa0);
            v5 = (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)(v2 + 0x20) + 0x40)))(v2 + 0x20);
            BSsprintf(s128, 0x104, (char const *)("%u %s %s"), (uint64_t)v1, v4, v5);
            BGSEscapeJailEvent_ctor(s138,*(uint8_t **)(self + 0xcc8),*(uint8_t **)(self + 0xa28));
            this_00 = BSTSingletonImplicit_QInstance_2();
            ((BGSStoryEventManager *)(this_00))->AddEvent(BGSEscapeJailEvent_uiIndex, (void const *)(s138));
            v6 = ((uint8_t *)(((Actor *)(pPlayer_f))->IsInCombatWithGuard()));
            if ((v6 != (uint8_t *)0x0) && (*(uint8_t **)(self + 0xa28) != (uint8_t *)0x0)) {
                ((TESFaction *)(*(uint8_t **)(self + 0xa28)))->SetUpResistArrestTimeStamp();
                ((TESFaction *)(*(uint8_t **)(self + 0xa28)))->SetPCAnEnemy(true, true);
            }
            SendHUDMessage::ShowHUDMessage((char const *)(s128), (char const *)((char *)0x0), true, true);
            *(uint64_t *)(self + 0xa28) = 0;
            *(uint32_t *)(self + 0xa30) = 0;
            this_01 = (uint8_t *)JailEscape_QEventSource();
            BSTEventSource_Notify_16(this_01,home_8);
            ((ProcessLists *)(DAT_1458cee98))->MoveActorsToJailMarker((TESObjectREFR *)((uint8_t *)0x0), (TESObjectREFR *)(v3), false);
        }
        self[0xdfc] = (uint8_t)((uint8_t)self[0xdfc] & 0x7f);
        self[0xdfc] = (uint8_t)((uint8_t)self[0xdfc] | abFlag << 7);
        return;
    }
    self[0xdfc] = (uint8_t)((uint8_t)self[0xdfc] & 0x7f);
    return;
}
}   // namespace f4m_140eb5740

// @f4 0x140eb58f0
// PlayerCharacter::GoToOutsidePrisonMarker   playercharacter.cpp:13343
namespace f4m_140eb5900 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  volatile long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
};

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class Interface>
class BSPointerHandleSmartPointer
    : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) throw() {
    Interface::GetSmartPointer(aHandle, *this);
  }
};

class TESObjectCELL;
class TESFaction;
class Actor;
class TESWorldSpace;
class ProcessLists;
class TES;
class TESForm {
public:
  virtual ~TESForm();
  virtual void Virtual001();
  virtual void Virtual002();
  virtual void Virtual003();
  virtual void Virtual004();
  virtual void Virtual005();
  virtual void Virtual006();
  virtual void Virtual007();
  virtual void Virtual008();
  virtual void Virtual009();
  virtual void Virtual010();
  virtual void Virtual011();
  virtual void Virtual012();
  virtual void Virtual013();
  virtual void Virtual014();
  virtual void Virtual015();
  virtual void Virtual016();
  virtual void Virtual017();
  virtual void Virtual018();
  virtual void Virtual019();
  virtual void Virtual020();
  virtual void Virtual021();
  virtual void Virtual022();
  virtual void Virtual023();
  virtual void Virtual024();
  virtual void Virtual025();
  virtual void Virtual026();
  virtual void Virtual027();
  virtual void Virtual028();
  virtual void Virtual029();
  virtual void Virtual030();
  virtual void Virtual031();
  virtual void Virtual032();
  virtual void Virtual033();
  virtual void Virtual034();
  virtual void Virtual035();
  virtual void Virtual036();
  virtual void Virtual037();
  virtual void Virtual038();
  virtual void Virtual039();
  virtual void Virtual040();
  virtual void Virtual041();
  virtual void Virtual042();
  virtual void Virtual043();
  virtual void Virtual044();
  virtual void Virtual045();
  virtual void Virtual046();
  virtual void Virtual047();
  virtual void Virtual048();
  virtual void Virtual049();
  virtual void Virtual050();
  virtual void Virtual051();
  virtual void Virtual052();
  virtual void Virtual053();
  virtual void Virtual054();
  virtual void Virtual055();
  virtual void Virtual056();
  virtual void Virtual057();
  virtual void Virtual058();
  virtual void Virtual059();
  virtual void Virtual060();
  virtual void Virtual061();
  virtual void Virtual062();
  virtual void Virtual063();
  virtual void Virtual064();
  virtual void Virtual065();
  virtual void Virtual066();
  virtual void Virtual067();
  virtual void Virtual068();
  virtual void Virtual069();
  virtual void Virtual070();
  virtual void Virtual071();
  virtual void Virtual072();
  virtual void Virtual073();
  virtual void Virtual074();
  virtual void Virtual075();
  virtual void Virtual076();
  virtual void Virtual077();
  virtual void Virtual078();
  virtual void Virtual079();
  virtual void Virtual080();
  virtual void Virtual081();
  virtual void Virtual082();
  virtual void Virtual083();
  virtual void Virtual084();
  virtual void Virtual085();
  virtual void Virtual086();
  virtual void Virtual087();
  virtual void Virtual088();
  virtual void Virtual089();
  virtual void Virtual090();
  virtual void Virtual091();
  virtual void Virtual092();
  virtual void Virtual093();
  virtual void Virtual094();
  virtual void Virtual095();
  virtual void Virtual096();
  virtual void Virtual097();
  virtual void Virtual098();
  virtual void Virtual099();
  virtual void Virtual100();
  virtual void Virtual101();
  virtual void Virtual102();
  virtual void Virtual103();
  virtual void Virtual104();
  virtual void Virtual105();
  virtual void Virtual106();
  virtual void Virtual107();
  virtual void Virtual108();
  virtual void Virtual109();
  virtual void Virtual110();
  virtual void Virtual111();
  virtual void Virtual112();
  virtual void Virtual113();
  virtual void Virtual114();
  virtual void Virtual115();
  virtual void Virtual116();
  virtual void Virtual117();
  virtual void Virtual118();
  virtual void Virtual119();
  virtual void Virtual120();
  virtual void Virtual121();
  virtual void Virtual122();
  virtual void Virtual123();
  virtual void Virtual124();
  virtual void Virtual125();
  virtual void Virtual126();
  virtual void Virtual127();
  virtual void Virtual128();
  virtual void Virtual129();
  virtual void Virtual130();
  virtual void Virtual131();
  virtual void Virtual132();
  virtual void Virtual133();
  virtual void Virtual134();
  virtual void Virtual135();
  virtual void Virtual136();
  virtual void Virtual137();
  virtual void Virtual138();
  virtual void Virtual139();
  virtual void Virtual140();
  virtual void Virtual141();
  virtual void Virtual142();
  virtual void Virtual143();
  virtual void Virtual144();
  virtual void Virtual145();
  virtual void Virtual146();
  virtual void Virtual147();
  virtual void Virtual148();
  virtual void Virtual149();
  virtual void Virtual150();
  virtual void Virtual151();
  virtual void Virtual152();
  virtual void Virtual153();
  virtual void Virtual154();
  virtual void Virtual155();
  virtual void Virtual156();
  virtual void Virtual157();
  virtual void Virtual158();
  virtual void Virtual159();
  virtual void Virtual160();
  virtual void Virtual161();
  virtual void Virtual162();
  virtual void Virtual163();
  virtual void Virtual164();
  virtual void Virtual165();
  virtual void Virtual166();
  virtual void Virtual167();
  virtual void Virtual168();
  virtual void Virtual169();
  virtual void Virtual170();
  virtual void Virtual171();
  virtual void Virtual172();
  virtual void Virtual173();
  virtual void Virtual174();
  virtual void Virtual175();
  virtual void Virtual176();
  virtual void Virtual177();
  virtual void Virtual178();
  virtual void Virtual179();
  virtual void Virtual180();
  virtual void Virtual181();
  virtual void Virtual182();
  virtual void Virtual183();
  virtual void Virtual184();
  virtual void Virtual185();
  virtual void Virtual186();
  virtual void Virtual187();
  virtual void Virtual188();
  virtual void Virtual189();
  virtual void Virtual190();
  virtual void Virtual191();
  virtual void Virtual192();
  virtual void Virtual193();
  virtual void Virtual194();
  virtual void Virtual195();
  virtual void Virtual196();
  virtual void Virtual197();
  virtual void Virtual198();
  virtual void Virtual199();
  virtual void Virtual200();
  virtual void Virtual201();
  virtual void Virtual202();
  virtual void Virtual203();
  virtual void Virtual204();
  virtual void Virtual205();
  virtual void Virtual206();
  virtual void Virtual207();
  virtual void Virtual208();
  virtual void Virtual209();
  virtual void Virtual210();
  virtual void Virtual211();
  virtual void Virtual212();
  virtual void Virtual213();
  virtual void Virtual214();
  virtual void Virtual215();
  virtual void Virtual216();
  virtual void Virtual217();
  virtual void Virtual218();
  virtual void Virtual219();
  virtual void Virtual220();
  virtual void Virtual221();
  virtual void Virtual222();
  virtual void Virtual223();
  virtual void Virtual224();
  virtual void Virtual225();
  virtual void Virtual226();
  virtual void Virtual227();
  virtual void Virtual228();
  virtual void Virtual229();
  virtual void Virtual230();
  virtual void Virtual231();
  virtual void Virtual232();
  virtual void Virtual233();
  virtual void Virtual234();
  virtual void Virtual235();
  virtual void Virtual236();
  virtual void Virtual237();
  virtual void Virtual238();
  virtual void Virtual239();
  virtual void Virtual240();
  virtual void Virtual241();
  virtual void Virtual242();
  virtual void Virtual243();
  virtual void Virtual244();
  virtual void Virtual245();
  virtual void Virtual246();
  virtual void Virtual247();
  virtual void Virtual248();
  virtual void Virtual249();
  virtual void Virtual250();
  virtual void Virtual251();
  virtual void Virtual252();
  virtual void Virtual253();
  virtual void Virtual254();
  virtual void Virtual255();
  virtual void Virtual256();
  virtual void Virtual257();
  virtual void Virtual258();
  virtual void Virtual259();
  virtual void Virtual260();
  virtual void Virtual261();
  virtual void Virtual262();
  virtual void Virtual263();
  virtual void Virtual264();
  virtual void Virtual265();
  virtual void Virtual266();
  virtual void Virtual267();
  virtual void Virtual268();
  virtual void Virtual269();
  virtual void Virtual270();
  virtual void Virtual271();
  virtual void Virtual272();
  virtual void Virtual273();
  virtual void Virtual274();
  virtual void Virtual275();
  virtual void Virtual276();
  virtual void Virtual277();
  virtual void Virtual278();
  virtual void Virtual279();
  virtual void Virtual280();
  virtual void Virtual281();
  virtual void Virtual282();
  virtual void Virtual283();
  virtual void Virtual284();
  virtual void Virtual285();
  virtual void Virtual286();
  virtual void Virtual287();
  virtual void Virtual288();
  virtual void Virtual289();
  virtual void Virtual290();
  virtual void Virtual291();
  virtual void Virtual292();
  virtual void Virtual293();
  virtual void Virtual294();
  virtual void Virtual295();
  virtual void Virtual296();
  virtual void Virtual297();
  virtual void Virtual298();
  virtual void Virtual299();
  virtual void Virtual300();
  virtual void Virtual301();
  virtual void Virtual302();
  virtual void Virtual303();
  virtual void Virtual304();
  virtual void Virtual305();
  virtual void Virtual306();
  virtual void Virtual307();
  virtual void Virtual308();
  virtual void Virtual309();
  virtual void Virtual310(TESFaction *apFaction);
  char pad08[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xe0 - 0x30];
};
class DoorTeleportData {
public:
  const NiPoint3 &GetTeleportPosition() throw();
  const NiPoint3 &GetTeleportRotation() throw();
  TESWorldSpace *GetTeleportWorldSpace() throw();
  TESObjectCELL *GetTeleportCell() throw();
  char pad00[8];
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > linkedDoor;
};
extern DoorTeleportData *TESObjectREFR_GetTeleport(const TESObjectREFR *self) throw();  // TESObjectREFR::GetTeleport

class TESFaction {
public:
  char pad00[0x60];
  TESObjectREFR *pInteriorJailMarker;
  void SetPCAnEnemy(bool abVal, bool abClearCrime) throw();
};

class TESObjectCELL {
public:
  char pad00[0x40];
  unsigned short usCellFlags;
  char pad42[2];
  char cCellState;
  bool IsInterior() const { return (usCellFlags & 1) != 0; }
  void SetDetachTime(unsigned aiTime, bool abForce) throw();
  void HandleExpiredReferences() throw();
};
extern unsigned TESObjectCELL_GetDetachTime(TESObjectCELL *self) throw();  // TESObjectCELL::GetDetachTime

class ProcessLists {
public:
  void StopCombatandAlarmonActor(Actor *apActor, bool bNotAlarm) throw();
  void MoveActorsToJailMarker(TESObjectREFR *apDoor, TESObjectREFR *apMarkercheck, bool abSetWaiting) throw();
};
extern ProcessLists *DAT_1458cee98;
class TES {
public:
  bool IsCellLoaded(TESObjectCELL *apCell, bool abIgnorebuffered) throw();
};
extern Actor *pPlayer_f;
class AIProcess {
public:
  void SetEndAlarm(bool abFlag) throw();
};

enum INTERACTION_EXIT { INTERACTION_EXIT_2 = 2 };
class Actor : public TESObjectREFR {
public:
  bool IsOnMount() const throw();
  bool Dismount(INTERACTION_EXIT aeExitType) throw();
  bool PlaceMountAtClosestMountMarker(Actor *apMount) throw();
};

class PLAYER_TARGET_LOC {
public:
  TESWorldSpace *world;
  TESObjectCELL *interior;
  DoorTeleportData *transitionTel;
  NiPoint3 location;
  NiPoint3 angle;
  char pad30[0x54 - 0x30];
  bool resetWeather;
  bool allowAutoSave;
  bool preventLoadMenu;
  bool skyTransition;
  bool isValid;
private:
  friend class PlayerCharacter;
  void Reset() throw();
};

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

class PlayerCharacter : public Actor {
public:
  char padE0[0x300 - 0xe0];
  AIProcess *currentProcess;
  char pad308[0x8e8 - 0x308];
  PLAYER_TARGET_LOC kQueuedTargetLoc;
  char pad948[0xa28 - 0x948];
  TESFaction *pCurrentPrisonFaction;
  unsigned uiPrisonDays;
  char padA34[0xdfc - 0xa34];
  unsigned char ucFlagsDFC;
  char padDFD[3];
  unsigned char ucFlagsE00;
  void GoToOutsidePrisonMarker();
};

// src: PC_PDB_2019 0x140eb5900
void PlayerCharacter::GoToOutsidePrisonMarker() {
  TESFaction *pfaction = pCurrentPrisonFaction;
  if (pfaction) {
    TESObjectREFR *pjailMarker = pfaction->pInteriorJailMarker;
    if (pjailMarker) {
      DAT_1458cee98->StopCombatandAlarmonActor(pPlayer_f, false);
      DAT_1458cee98->MoveActorsToJailMarker(pjailMarker, pjailMarker, false);
      DoorTeleportData *pteleport = TESObjectREFR_GetTeleport(pjailMarker);
      BSPointerHandleSmartPointer<RefManager> spinsideprison(pteleport->linkedDoor);
      pteleport = TESObjectREFR_GetTeleport(spinsideprison);
      if (pteleport) {
        kQueuedTargetLoc.Reset();
        kQueuedTargetLoc.location = pteleport->GetTeleportPosition();
        kQueuedTargetLoc.angle.z = pteleport->GetTeleportRotation().z;
        kQueuedTargetLoc.angle.x = pteleport->GetTeleportRotation().x;
        kQueuedTargetLoc.resetWeather = true;
        kQueuedTargetLoc.world = pteleport->GetTeleportWorldSpace();
        TESObjectCELL *pcell = pteleport->GetTeleportCell();
        if (pcell && pcell->IsInterior())
          kQueuedTargetLoc.interior = pcell;
        kQueuedTargetLoc.isValid = true;
      }
    }
  }
  if (pCurrentPrisonFaction) {
    pCurrentPrisonFaction->SetPCAnEnemy(false, false);
    uiPrisonDays = 0;
    Virtual310(pCurrentPrisonFaction);
    pCurrentPrisonFaction = 0;
    currentProcess->SetEndAlarm(false);
  }
  ucFlagsE00 &= ~2;
}
}   // namespace f4m_140eb5900

// @f4 0x140eb5b00
// PlayerCharacter::WeaponSwingCallBack   playercharacter.cpp:14106
namespace f4m_140eb5b10 {
class Actor;
class TESObjectREFR;
class TESObjectWEAP;

class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

struct BSIntrusiveRefCounted
{
    virtual void DeleteThis(int flags);
    long refCount;
};

template <class T>
class BGSObjectInstanceT
{
public:
    T* object;
    BSIntrusiveRefCounted* extra;

    ~BGSObjectInstanceT()
    {
        BSIntrusiveRefCounted* p = extra;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
        {
            p->DeleteThis(1);
        }
    }
};

enum PLAYER_ACTION
{
    kPlayerAction_Swing = 1
};

namespace WeaponAttack
{
    struct Event
    {
        TESObjectWEAP* weapon;
    };
}

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& aEvent);
};

class CombatDialogueManager
{
public:
    bool StartDialogue(Actor* aSpeaker, TESObjectREFR* aTarget, int aArg3, int aArg4, bool aArg5, float aArg6) const;
};

extern CombatDialogueManager* DAT_145a5c978;
extern const float DAT_142c4b1f0;

BSTEventSource<WeaponAttack::Event>* WeaponAttack_QEventSource();

template <int N>
struct VSlotTag_140eb5b10 {};

template <int N>
struct ActorVTablePad_140eb5b10 : ActorVTablePad_140eb5b10<N - 1>
{
    virtual void pad_vfunc(VSlotTag_140eb5b10<N>) = 0;
};

template <>
struct ActorVTablePad_140eb5b10<0>
{
    virtual void pad_vfunc(VSlotTag_140eb5b10<0>) = 0;
};

class Actor : public ActorVTablePad_140eb5b10<253>
{
public:
    virtual bool unk7f0();
    virtual void pad_255();
    virtual void pad_256();
    virtual void pad_257();
    virtual void pad_258();
    virtual void WeaponSwingCallBack(BGSEquipIndex aEquipIndex);

    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
    bool IsPowerAttacking() const;
};

class PlayerCharacter : public Actor
{
public:
    virtual void WeaponSwingCallBack(BGSEquipIndex aEquipIndex);
    void AddPlayerAction(PLAYER_ACTION aAction, TESObjectREFR* aRef);
};

// src: PC_PDB_2019 0x140eb5b10
void PlayerCharacter::WeaponSwingCallBack(BGSEquipIndex aEquipIndex)
{
    Actor::WeaponSwingCallBack(aEquipIndex);
    TESObjectWEAP* weap = GetCurrentWeapon(aEquipIndex).object;
    if (weap)
    {
        if (!unk7f0())
        {
            AddPlayerAction(kPlayerAction_Swing, 0);
        }
        CombatDialogueManager* mgr = DAT_145a5c978;
        int arg4 = IsPowerAttacking() ? 26 : 25;
        mgr->StartDialogue(this, 0, 3, arg4, false, DAT_142c4b1f0);
        WeaponAttack::Event ev;
        ev.weapon = weap;
        WeaponAttack_QEventSource()->Notify(ev);
    }
}
}   // namespace f4m_140eb5b10

// @f4 0x140eb5d90
// PlayerCharacter::SetActorDoingPlayerCommand   playercharacter.cpp:13946
namespace f4m_140eb5da0 {
// Replaces the reference the player is focused on: the previous one (looked up through its handle) is
// told it lost focus, the new one is told it gained focus and its handle stored, and listeners are
// notified of the change.

struct HandleRefObject
{
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    long packedRefCount;

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct ObjectReference;
struct ActorProcess;
struct LinkedHandle
{
    uint32_t value;
    LinkedHandle();
};

struct ObjectReferenceVtbl
{
    void* slots000[0xfe];
    bool (*IsFocusable)(ObjectReference* self);     // 7f0
    void* slot7f8;
    void (*OnFocusGained)(ObjectReference* self);   // 800
};

struct ObjectReference
{
    ObjectReferenceVtbl* vtbl;
    uint8_t unk08[0x18];
    HandleRefObject handleRef;   // 20
    uint8_t unk30[0x2d0];
    ActorProcess* process;       // 300

    LinkedHandle TESObjectREFR_GetHandle();
};

struct ActorProcess
{
    uint8_t unk00[0x20];
    void* processData;           // 20

    void AIProcess_CalculateIgnoreCombatState(ObjectReference* reference, void* data);
};

struct LinkedObject;
bool BSPointerHandleManagerInterface_GetSmartPointer_4(const LinkedHandle& handle, LinkedObject** object);

struct LinkedObject
{
    uint8_t unk00[0x20];
    HandleRefObject handleRef;   // 20
};

// Owning pointer to the object a reference is linked to, looked up from the link handle.
struct LinkedPointer
{
    LinkedObject* object;

    explicit LinkedPointer(const LinkedHandle& handle) : object(0) { BSPointerHandleManagerInterface_GetSmartPointer_4(handle, &object); }
    void Release()
    {
        if (object)
            object->handleRef.Release();
    }
};

struct FocusEvent
{
    bool focusChanged;
    bool notify;
};

struct EventSourceHolder
{
    uint8_t unk00[0x10];
    uint8_t source[0x10];        // 10
};

struct EventManager
{
    uint8_t unk00[0x10];
    uint8_t registry[0x10];      // 10
};

extern uint32_t BSUntypedPointerHandle_hNull;          // the invalid reference handle
extern EventSourceHolder* DAT_1458d42c0;
extern uint8_t DAT_1458d42d0;
extern EventManager* DAT_1458cec18;

bool BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t* handle, ObjectReference** reference);
void BSPointerHandleManagerInterface_CreateHandle(uint32_t* handle, ObjectReference* reference);
void TESObjectREFR_Events_SendCommandModeExit(LinkedObject** object);
void TESObjectREFR_Events_SendCommandModeEnter(LinkedObject** object);
void Actor_EvaluatePackage(ObjectReference* reference, bool update, int32_t mode);
void Actor_DropDogItems(ObjectReference* reference);
EventSourceHolder* BSTGlobalEvent_EventSource_ctor_2(uint8_t* storage, uint8_t* registry);
void BSTEventSource_Notify_38(uint8_t* source, FocusEvent* event);

struct PlayerFocus
{
    uint8_t unk000[0xb1c];
    uint32_t focusHandle;              // b1c
    uint8_t unkb20[0x208];
    ObjectReference* focusReference;   // d28

    void PlayerCharacter_ClearCommandType();
    void PlayerCharacter_SetActorDoingPlayerCommand(ObjectReference* reference);
};

void PlayerFocus::PlayerCharacter_SetActorDoingPlayerCommand(ObjectReference* reference)
{
    ObjectReference* lookedUp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&focusHandle, &lookedUp);
    if (lookedUp)
        lookedUp->handleRef.Release();
    ObjectReference* previous = lookedUp;

    if (reference != previous)
    {
        if (previous)
        {
            LinkedPointer linked(previous->TESObjectREFR_GetHandle());
            TESObjectREFR_Events_SendCommandModeExit(&linked.object);
            if (previous->process && previous->vtbl->IsFocusable(previous))
            {
                Actor_EvaluatePackage(previous, true, 0);
                previous->process->AIProcess_CalculateIgnoreCombatState(previous, previous->process->processData);
            }
            linked.Release();
        }
        if (reference)
        {
            reference->vtbl->OnFocusGained(reference);
            Actor_DropDogItems(reference);
            reference->process->AIProcess_CalculateIgnoreCombatState(reference, reference->process->processData);
            uint32_t handle;
            if (!(reference->handleRef.packedRefCount & 0x3ff))
                handle = BSUntypedPointerHandle_hNull;
            else
                BSPointerHandleManagerInterface_CreateHandle(&handle, reference);
            focusHandle = handle;
            LinkedPointer linked(reference->TESObjectREFR_GetHandle());
            TESObjectREFR_Events_SendCommandModeEnter(&linked.object);
            linked.Release();
        }
        else
        {
            focusReference = 0;
            focusHandle = BSUntypedPointerHandle_hNull;
            PlayerCharacter_ClearCommandType();
        }
    }

    FocusEvent event = { true, true };
    if (!DAT_1458d42c0)
        DAT_1458d42c0 = BSTGlobalEvent_EventSource_ctor_2(&DAT_1458d42d0, DAT_1458cec18->registry);
    BSTEventSource_Notify_38(DAT_1458d42c0->source, &event);
}
}   // namespace f4m_140eb5da0

// @f4 0x140eb7130
// PlayerCharacter::ObjectCloseEnoughToPickUp   playercharacter.cpp:13988
namespace f4m_140eb7140 {
// src: PC_PDB_2019 0x140eb7140

enum
{
    kFormType_ACHR = 0x41
};

// A 16-byte aligned point, the way the engine stores world positions.
struct __declspec(align(16)) NiPoint3A
{
    float x, y, z, w;
};

struct TESObjectREFR
{
    uint8_t pad_formType[0x1a];
    uint8_t formType;                   // 0x1a
    uint8_t pad_position[0xd0 - 0x1b];
    NiPoint3A position;                 // 0xd0
};

// The value of an empty actor handle.
extern uint32_t BSUntypedPointerHandle_hNull;
// The smallest reach used when picking an object up.
extern float DAT_143758d90;

struct PlayerCharacter
{
    uint8_t pad_position[0xd0];
    NiPoint3A position;                 // 0xd0
    uint8_t pad_command[0xb1c - 0xe0];
    uint32_t hActorDoingPlayerCommand;  // 0xb1c
    uint8_t pad_type[0xb28 - 0xb20];
    uint32_t eCommandType;              // 0xb28
    uint8_t pad_pickup[0xcd4 - 0xb2c];
    float fPickupDistance;              // 0xcd4

    bool ObjectCloseEnoughToPickUp(TESObjectREFR const* apRef) const;
};

bool PlayerCharacter::ObjectCloseEnoughToPickUp(TESObjectREFR const* apRef) const
{
    bool bCloseEnough = false;

    // Reachable when the actor is carrying out a pick-up command, or when the
    // target is a character reference.
    if (apRef && ((this->hActorDoingPlayerCommand != BSUntypedPointerHandle_hNull && this->eCommandType == 6)
                  || (apRef->formType == kFormType_ACHR ? apRef : (TESObjectREFR const*)0)))
    {
        // Offset of the target from the player, as a whole 16-byte vector.
        __m128 vDelta = _mm_sub_ps(_mm_load_ps(&apRef->position.x), _mm_load_ps(&this->position.x));
        NiPoint3A delta;
        _mm_store_ps(&delta.x, vDelta);

        // Reach is the larger of the player's pick-up distance and the base reach.
        float fMax = DAT_143758d90 > this->fPickupDistance ? DAT_143758d90 : this->fPickupDistance;

        float fSqrDist = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        if (fSqrDist <= fMax * fMax)
            bCloseEnough = true;
    }

    return bCloseEnough;
}
}   // namespace f4m_140eb7140

// @f4 0x140eb72c0
// PlayerCharacter::AddOwnerFactionFriendship   playercharacter.cpp:15052
namespace f4m_140eb72d0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

// src: PC_PDB_2019
class BGSRelationship
{
public:
    enum RELATIONSHIP_LEVEL
    {
    };
};

// src: PC_PDB_2019
class TESFaction
{
public:
    // FACTION_DATA flag 0x8000.  src: reasoned name
    bool IsOwnerFriendshipTracked() const { return (iFactionFlags >> 15) & 1; }

    uint8_t pad00[0x58];
    uint32_t iFactionFlags;     // 58 (FACTION_DATA)
};

// src: PC_PDB_2019 (layout from the code)
struct FriendshipFactionsStruct
{
    FriendshipFactionsStruct() { for (int i = 0; i < 4; ++i) usFriendCounts[i] = 0; }
    uint16_t usFriendCounts[4];     // 00 (by relationship level)
};

typedef BSTScatterTableTraits<const TESFaction*, FriendshipFactionsStruct, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESFaction*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESFaction*, FriendshipFactionsStruct,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    FriendshipFactionsTraits;

// src: PC_PDB_2019 (BSTHashMap<const TESFaction*, FriendshipFactionsStruct, BSTDefaultScatterTable>; layout from the code)
struct FriendshipFactionsMapType
{
    uint8_t pad00[0x08];
    BSTScatterTable<FriendshipFactionsTraits> m_table;  // 08
};

// src: PC_PDB_2019
class PlayerCharacter
{
public:
    void AddOwnerFactionFriendship(TESFaction* apFaction, BGSRelationship::RELATIONSHIP_LEVEL aeRelationshipLevel);

    uint8_t pad000[0x6c8];
    FriendshipFactionsMapType FactionOwnerFriendsMap;   // 6c8
};

// src: PC_PDB_2019 0x140eb72d0
void PlayerCharacter::AddOwnerFactionFriendship(TESFaction* apFaction, BGSRelationship::RELATIONSHIP_LEVEL aeRelationshipLevel)
{
    if (apFaction && apFaction->IsOwnerFriendshipTracked()) {
        FriendshipFactionsStruct pfriendfact;
        FactionOwnerFriendsMap.m_table.GetAt(apFaction, pfriendfact);
        ++pfriendfact.usFriendCounts[aeRelationshipLevel];
        FactionOwnerFriendsMap.m_table.SetAt(apFaction, pfriendfact);
    }
}
}   // namespace f4m_140eb72d0

// @f4 0x140eb73f0
// PlayerCharacter::RemoveOwnerFactionFriendship   playercharacter.cpp:15065
namespace f4m_140eb7400 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

// src: PC_PDB_2019
class BGSRelationship
{
public:
    enum RELATIONSHIP_LEVEL
    {
    };
};

// src: PC_PDB_2019
class TESFaction
{
public:
    // FACTION_DATA flag 0x8000.  src: reasoned name
    bool IsOwnerFriendshipTracked() const { return (iFactionFlags >> 15) & 1; }

    uint8_t pad00[0x58];
    uint32_t iFactionFlags;     // 58 (FACTION_DATA)
};

// src: PC_PDB_2019 (layout from the code)
struct FriendshipFactionsStruct
{
    FriendshipFactionsStruct() { for (int i = 0; i < 4; ++i) usFriendCounts[i] = 0; }
    uint16_t usFriendCounts[4];     // 00 (by relationship level)
};

typedef BSTScatterTableTraits<const TESFaction*, FriendshipFactionsStruct, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESFaction*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESFaction*, FriendshipFactionsStruct,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    FriendshipFactionsTraits;

// src: PC_PDB_2019 (BSTHashMap<const TESFaction*, FriendshipFactionsStruct, BSTDefaultScatterTable>; layout from the code)
struct FriendshipFactionsMapType
{
    uint8_t pad00[0x08];
    BSTScatterTable<FriendshipFactionsTraits> m_table;  // 08
};

// src: PC_PDB_2019
class PlayerCharacter
{
public:
    void RemoveOwnerFactionFriendship(TESFaction* apFaction, BGSRelationship::RELATIONSHIP_LEVEL aeRelationshipLevel);

    uint8_t pad000[0x6c8];
    FriendshipFactionsMapType FactionOwnerFriendsMap;   // 6c8
};

// src: PC_PDB_2019 0x140eb7400
void PlayerCharacter::RemoveOwnerFactionFriendship(TESFaction* apFaction, BGSRelationship::RELATIONSHIP_LEVEL aeRelationshipLevel)
{
    if (apFaction && apFaction->IsOwnerFriendshipTracked()) {
        FriendshipFactionsStruct pfriendfact;
        FactionOwnerFriendsMap.m_table.GetAt(apFaction, pfriendfact);
        if (pfriendfact.usFriendCounts[aeRelationshipLevel]) {
            --pfriendfact.usFriendCounts[aeRelationshipLevel];
            FactionOwnerFriendsMap.m_table.SetAt(apFaction, pfriendfact);
        }
    }
}
}   // namespace f4m_140eb7400

// @f4 0x140eb7530
// PlayerCharacter::GetOwnerFactionFriendshipValue   playercharacter.cpp:15082
namespace f4m_140eb7540 {
struct Form_140eb7540
{
    bool HasFlag15() const { return (flags >> 15) & 1; }

    char pad00[0x58];
    uint32_t flags;                     // 0x58
};

struct Counts_140eb7540
{
    uint16_t count[4];
};

struct HashEntry_140eb7540
{
    Form_140eb7540* key;                // 0x00
    Counts_140eb7540 value;             // 0x08
    HashEntry_140eb7540* next;          // 0x10: null when the slot is empty
};

struct HashTable_140eb7540
{
    uint32_t pad00;
    uint32_t capacity;                  // 0x04: power of two
    uint32_t free;                      // 0x08
    uint32_t pad0c;
    HashEntry_140eb7540* sentinel;      // 0x10: end of a chain
    uint64_t pad18;
    HashEntry_140eb7540* entries;       // 0x20
};

void BSCRC32_GenerateCRC(uint32_t* hash, Form_140eb7540* key, uint32_t seed);
int BGSRelationship_GetFavorPointsValue(uint32_t index);

inline HashEntry_140eb7540* Find_140eb7540(HashTable_140eb7540* table, HashEntry_140eb7540* entries, uint32_t hash, Form_140eb7540* key)
{
    HashEntry_140eb7540* result = 0;
    if (entries)
    {
        HashEntry_140eb7540* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

struct Owner_140eb7540
{
    char pad000[0x6d0];
    HashTable_140eb7540 table;          // 0x6d0

    int PlayerCharacter_GetOwnerFactionFriendshipValue(Form_140eb7540* form);
};

int Owner_140eb7540::PlayerCharacter_GetOwnerFactionFriendshipValue(Form_140eb7540* form)
{
    int result = 0;
    if (form && form->HasFlag15())
    {
        Counts_140eb7540 counts = {};
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, form, 0);
        HashEntry_140eb7540* found = Find_140eb7540(&table, table.entries, hash, form);
        if (found)
            counts = found->value;
        for (uint32_t i = 0; i < 4; ++i)
        {
            if (counts.count[i] > 0)
                result = BGSRelationship_GetFavorPointsValue(i);
        }
    }
    return result;
}
}   // namespace f4m_140eb7540

// @f4 0x140eb7910
// PlayerCharacter::TrackRune   playercharacter.cpp:14334
namespace f4m_140eb7920 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Projectile : public TESObjectREFR {
public:
  void Kill();
};
class GrenadeProjectile : public Projectile {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}

};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};
typedef BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5> > ProjectileHandle;
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static ProjectileHandle CreateHandle(T *apObject);
  static bool GetSmartPointer(ProjectileHandle &arHandle, NiPointer<T> &arspPointer);
};
typedef BSPointerHandleManagerInterface<Projectile, HandleManager> ProjectileManager;
extern unsigned BSUntypedPointerHandle_hNull;

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  unsigned Add(const T &arItem) {
    unsigned uiCapacity = this->capacity;
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    unsigned uiIndex = AddUninitialized(functor, uiCapacity, sizeof(T));
    if (uiIndex != unsigned(-1))
      new (&static_cast<T *>(this->data)[uiIndex]) T(arItem);
    return uiIndex;
  }
  T &operator[](unsigned auiIndex) { return static_cast<T *>(this->data)[auiIndex]; }
  unsigned QSize() const { return this->size; }
};

extern float DAT_142c4b1f0;
class FindReplacementSlotFunctor {
public:
  FindReplacementSlotFunctor() : uiSlot(0xffffffff), fValue(DAT_142c4b1f0) {}
  unsigned uiSlot;
  float fValue;
};
static __forceinline ProjectileHandle GetHandle(Projectile *apRune) {
  if (!(apRune->refCount & 0x3ff))
    return ProjectileHandle(BSUntypedPointerHandle_hNull);
  return ProjectileManager::CreateHandle(apRune);
}
class PlayerCharacter {
public:
  void TrackRune(GrenadeProjectile *apRune);
  template <class F> void ForEachRune(F &aFunctor) const;
  char pad[0x768];
  BSTArray<ProjectileHandle, BSTArrayHeapAllocator> RunesCast;
};
class MagicFormulas {
public:
  static unsigned CalcMaxPlayerRunes();
};

// src: PC_PDB_2019 0x140eb7920
void PlayerCharacter::TrackRune(GrenadeProjectile *apRune) {
  if (apRune) {
    ProjectileHandle hnewRune;
    hnewRune = GetHandle(apRune);
    if (RunesCast.QSize() < MagicFormulas::CalcMaxPlayerRunes()) {
      RunesCast.Add(hnewRune);
    } else if (RunesCast.QSize()) {
      FindReplacementSlotFunctor findReplacementSlot;
      ForEachRune(findReplacementSlot);
      unsigned uiSlot = findReplacementSlot.uiSlot;
      ProjectileHandle &old = RunesCast[uiSlot];
      if (hnewRune.value != old.value) {
        NiPointer<Projectile> spoldRune;
        ProjectileManager::GetSmartPointer(old, spoldRune);
        Projectile *pOldRune = spoldRune.ptr;
        if (pOldRune)
          pOldRune->Kill();
        RunesCast[uiSlot] = hnewRune;
        if (pOldRune)
          pOldRune->Release();
      }
    }
  }
}
}   // namespace f4m_140eb7920

// @f4 0x140eb7b30
// PlayerCharacter::ClearAssumedIdentity   playercharacter.cpp:14466
namespace f4m_140eb7b40 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;   // the invalid actor handle

// src: PC_PDB_2019 (Actor: a handle-reachable reference, its BSHandleRefObject at 0x20)
class Actor
{
public:
    void ClearCachedFactionFightReaction(bool abAll) throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: PC_PDB_2019 (PlayerCharacter, 3600 bytes: hAssumedIdentity at 0xcec)
class PlayerCharacter : public Actor
{
public:
    bool ClearAssumedIdentity(Actor* apActorMatch);

    Actor* GetAssumedIdentity() const
    {
        NiPointer<Actor> spIdentity;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hAssumedIdentity, spIdentity);
        return spIdentity;
    }

    char cPlayerData[0xcec - 0x30];
    BSPointerHandle<Actor> hAssumedIdentity;   // 0xcec
};

// Drops the identity the player assumed (only when it is the given actor, unless none is given).
// src: PC_PDB_2019 0x140eb7b40
bool PlayerCharacter::ClearAssumedIdentity(Actor* apActorMatch)
{
    bool bCleared = false;
    Actor* pIdentity = GetAssumedIdentity();
    if (pIdentity && (!apActorMatch || apActorMatch == pIdentity))
    {
        hAssumedIdentity = BSUntypedPointerHandle_hNull;
        ClearCachedFactionFightReaction(true);
        bCleared = true;
    }
    return bCleared;
}
}   // namespace f4m_140eb7b40

// @f4 0x140eb7cd0
// PlayerCharacter::CheckClampDamageModifier   playercharacter.cpp:14555
namespace f4m_140eb7ce0 {
struct Actor;
struct ActorValues;

struct ActorValueDispatch
{
    void* destroy;
    float (*read)(ActorValues*, Actor*);
};

struct ActorValues
{
    const ActorValueDispatch* dispatch;
};

struct Actor
{
    unsigned char actorState[0x16c];
    uint32_t actorFlags;

    bool HasProtectedFlag() const
    {
        return (actorFlags >> 27) & 1;
    }
};

struct PlayerState
{
    unsigned char state[0xd8];
    Actor* player;
};

struct DifficultyContext;

struct ActorValueSystem
{
    unsigned char systemState[0x58];
    ActorValues values;

    void PlayerCharacter_CheckClampDamageModifier(Actor* actor, float change);
};

extern bool bImmortalMode;
extern bool bGodMode;
extern DifficultyContext* pPlayer_f;
extern int32_t DAT_143795c60;
extern bool DAT_143795de0;

PlayerState* BSTSingletonImplicit_QInstance_3();
void Actor_CheckClampDamageModifier(ActorValueSystem* system, Actor* actor, float change);

inline int32_t EffectiveDifficulty(int32_t difficulty)
{
    if (!pPlayer_f)
        return 0;

    int32_t result = 0;
    if (difficulty > 6)
        result = 6;
    else if (difficulty >= 0)
        result = difficulty;

    if (result >= 5)
        result = 5 + (DAT_143795de0 != false);

    return result;
}

void ActorValueSystem::PlayerCharacter_CheckClampDamageModifier(Actor* actor, float change)
{
    const float noChange = 0.0f;
    if (bImmortalMode && EffectiveDifficulty(DAT_143795c60) != 6 &&
        actor == BSTSingletonImplicit_QInstance_3()->player && !(change >= noChange) &&
        !(values.dispatch->read(&values, actor) + change > noChange))
    {
        change = noChange;
    }
    const int32_t difficulty = DAT_143795c60;
    if (bGodMode && EffectiveDifficulty(difficulty) != 6 && actor->HasProtectedFlag() && !(change >= noChange))
        change = noChange;

    return Actor_CheckClampDamageModifier(this, actor, change);
}
}   // namespace f4m_140eb7ce0

// @f4 0x140eb7dd0
// PlayerCharacter::HandleAttributeDamaged   playercharacter.cpp:15414
namespace f4m_140eb7de0 {
// src: PC_PDB_2019 0x140eb7de0 (declaration types; members are read and written at byte offsets)

extern float DAT_14372c4c8;
extern float DAT_14372c4f8;
extern uint64_t pSaveLoadGame;
bool HandleShowTutorialMenu(uint8_t*, float, float, int32_t);
uint8_t* BSTSingletonImplicit_QInstance_3();

void PlayerCharacter_HandleAttributeDamaged(uint8_t* self, uint8_t* a1, float a2)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* r0;
    bool r1;
    uint8_t* r2;
    bool r3;
    uint8_t* r4;
    bool r5;
    if (((uint8_t)((uint8_t)(*(uint32_t*)((uint8_t*)(uint8_t*)pSaveLoadGame + 0x360) >> (uint8_t)0x1) & (uint8_t)0x1) == (uint8_t)0x0)) {
        r0 = BSTSingletonImplicit_QInstance_3();
        if (((uint64_t)a1 == *(uint64_t*)(r0 + 0xd8))) {
            if (((uint8_t)(*(uint8_t*)(self + 0xdff) & (uint8_t)0x40) == (uint8_t)0x0)) {
                r1 = HandleShowTutorialMenu(a1, a2, DAT_14372c4c8, 0x127);
                *(uint8_t*)(self + 0xdff) = (uint8_t)(*(uint8_t*)(self + 0xdff) & (uint8_t)0xbf);
                *(uint8_t*)(self + 0xdff) = (uint8_t)(*(uint8_t*)(self + 0xdff) | (uint8_t)((uint8_t)((uint8_t)r1 & (uint8_t)0x1) << (uint8_t)0x6));
                return;
            } else {
                r2 = BSTSingletonImplicit_QInstance_3();
                if (((uint64_t)a1 == *(uint64_t*)(r2 + 0x240))) {
                    if (((uint8_t)(*(uint8_t*)(self + 0xe00) & (uint8_t)0x1) == (uint8_t)0x0)) {
                        r3 = HandleShowTutorialMenu(a1, a2, DAT_14372c4f8, 0x129);
                        *(uint8_t*)(self + 0xe00) = (uint8_t)(*(uint8_t*)(self + 0xe00) & (uint8_t)0xfe);
                        *(uint8_t*)(self + 0xe00) = (uint8_t)(*(uint8_t*)(self + 0xe00) | (uint8_t)((uint8_t)r3 & (uint8_t)0x1));
                        v0 = (uint8_t*)(uint8_t)((uint8_t)r3 & (uint8_t)0x1);
                    } else {
                        v0 = r2;
                    }
                    v1 = v0;
                } else {
                    v1 = r2;
                }
                return;
            }
        } else {
            r4 = BSTSingletonImplicit_QInstance_3();
            if (((uint64_t)a1 == *(uint64_t*)(r4 + 0x240))) {
                if (((uint8_t)(*(uint8_t*)(self + 0xe00) & (uint8_t)0x1) == (uint8_t)0x0)) {
                    r5 = HandleShowTutorialMenu(a1, a2, DAT_14372c4f8, 0x129);
                    *(uint8_t*)(self + 0xe00) = (uint8_t)(*(uint8_t*)(self + 0xe00) & (uint8_t)0xfe);
                    *(uint8_t*)(self + 0xe00) = (uint8_t)(*(uint8_t*)(self + 0xe00) | (uint8_t)((uint8_t)r5 & (uint8_t)0x1));
                    v2 = (uint8_t*)(uint8_t)((uint8_t)r5 & (uint8_t)0x1);
                } else {
                    v2 = r4;
                }
                v3 = v2;
            } else {
                v3 = r4;
            }
            return;
        }
    } else {
        return;
    }
}
}   // namespace f4m_140eb7de0

// @f4 0x140eb7eb0
// PlayerCharacter::DrinkPotion   playercharacter.cpp:14589
namespace f4m_140eb7ec0 {
// src: PC_PDB_2019 0x140eb7ec0

enum REMOVE_TYPE {
    REMOVE_TYPE_NONE = 0,
    REMOVE_TYPE_CONSUME = 2
};

class MagicItem {
public:
    virtual ~MagicItem();
};

class TESObject {
public:
    virtual ~TESObject();
};

class TESObjectREFR;

class AlchemyItem : public MagicItem {
public:
    operator TESObject*() { return reinterpret_cast<TESObject*>(this); }
};

class MagicTarget {
public:
    void StartSpell(MagicItem* apSpell);
};

class Actor {
public:
    uint8_t pad_00[0x108];
    MagicTarget magicTarget;

    virtual bool DrinkPotion(AlchemyItem* apPotion, unsigned int auiStackID);
};

class UI {
public:
    uint8_t pad_00[0x1e0];
    uint32_t uiMenuMode;
};

extern UI* DAT_1458d0898;
extern TESObjectREFR* pPlayer_f;
extern __declspec(thread) int32_t PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter;

class PlayerCharacter : public Actor {
public:
    void AddPlayerRemoveItemEvent(TESObject* apItem, TESObjectREFR* apDestContainer, TESObjectREFR* apSourceContainer, REMOVE_TYPE aeType);
    virtual bool DrinkPotion(AlchemyItem* apPotion, unsigned int auiStackID);
};

bool PlayerCharacter::DrinkPotion(AlchemyItem* apPotion, unsigned int auiStackID) {
    ++PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter;
    bool result = Actor::DrinkPotion(apPotion, auiStackID);
    if (result) {
        if (DAT_1458d0898->uiMenuMode > 0) {
            magicTarget.StartSpell(apPotion);
        }
        AddPlayerRemoveItemEvent(*apPotion, 0, pPlayer_f, REMOVE_TYPE_CONSUME);
    }
    --PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter;
    return result;
}
}   // namespace f4m_140eb7ec0

// @f4 0x140eb7f70
// PlayerCharacter::AddSayOnceTopicInfo   playercharacter.cpp:14672
namespace f4m_140eb7f80 {
struct Object;
struct PlayerCharacter;
struct Object3;

struct Object
{
    uint8_t pad0[0x14];
    int m14;
};

struct PlayerCharacter
{
    uint8_t pad0[0x828];
    unsigned char m828;
};

struct Object3
{
    uint8_t pad0[0x20];
    void* __restrict m20;
};

struct StackObj30
{
    unsigned int m0;
    float m4;
};

extern float AIProcess_fCurrentGameHour;
extern int CurrentSayOnceInfosMapLock_f;
extern int DAT_145ac7c34;
int AIProcess_GetPackedDate();
unsigned char BSTScatterTableKernel_SetAt(Object3*, void*, int, void*, void*, void*);
void* BSTScatterTableBase_Rehash(Object3*);
void* BSCRC32_GenerateCRC_2(void*, int, int) throw();
void PlayerCharacter_AddSayOnceTopicInfo(PlayerCharacter* apThis, Object* apTopicInfo)
{
    int tmp2;
    StackObj30 timestamp;
    int tmp3;
    char tmp4;
    if (apTopicInfo != 0)
    {
        BSSpinLock* __restrict lock = (BSSpinLock*)&CurrentSayOnceInfosMapLock_f;
        lock->Lock();
        int result2 = AIProcess_GetPackedDate();
        int value3 = apTopicInfo->m14;
        tmp3 = value3;
        timestamp.m4 = AIProcess_fCurrentGameHour;
        timestamp.m0 = result2;
        Object3* sub = (Object3*)&apThis->m828;
        BSCRC32_GenerateCRC_2(&tmp2, value3, 0);
        int value6 = tmp2;
        auto t2 = sub->m20;
        unsigned char result4 = BSTScatterTableKernel_SetAt(sub, t2, tmp2, &tmp3, &timestamp, &tmp4);
        if (result4 == 0)
        {
            unsigned char result6;
            do
            {
                BSTScatterTableBase_Rehash(sub);
                auto t1 = sub->m20;
                result6 = BSTScatterTableKernel_SetAt(sub, t1, value6, &tmp3, &timestamp, &tmp4);
            } while (result6 == 0);
        }
        lock->Unlock();
    }
}
}   // namespace f4m_140eb7f80

// @f4 0x140eb8080
// PlayerCharacter::RemoveSayOnceTopicInfo   playercharacter.cpp:14796
namespace f4m_140eb8090 {
// src: PC_PDB_2019 0x140eb8090

// Private stand-ins (Q5 debt): the say-once topic map is a chained scatter table of
// 24-byte entries under the shared spin lock. Field names/offsets from the layout of
// PlayerCharacter::CurrentSayOnceInfosMap (uiSize +0x82c, uiFree +0x830,
// pTerminator +0x838, pTable +0x848).
struct ScatterEntry {
    unsigned int key;
    unsigned int uiDate;
    float fHour;
    unsigned int pad000C;
    ScatterEntry* next;
};

struct ScatterTable {
    char pad0000[0x82c];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry* pTerminator;
    unsigned int unk0840;
    unsigned int unk0844;
    ScatterEntry* pTable;
};

class TopicInfo {
public:
    char pad0000[0x14];
    unsigned int iFormID;
};

// the shared spin lock: defined in this unit, not just declared
extern "C" extern "C" BSSpinLock CurrentSayOnceInfosMapLock_f;

// src: PC_PDB_2019 0x141b107a0 (BSCRC32::GenerateCRC)
extern "C" void BSCRC32_GenerateCRC_2(unsigned int* pOut, unsigned int uiData, unsigned int uiOld);

// Drops the topic info's form id from the say-once map while the shared lock is held.
void PlayerCharacter_RemoveSayOnceTopicInfo(ScatterTable* pMap, const TopicInfo* pTopicInfo)
{
    if (pTopicInfo == NULL) {
        return;
    }

    CurrentSayOnceInfosMapLock_f.Lock();

    const unsigned int key = pTopicInfo->iFormID;
    unsigned int hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);

    ScatterEntry* pTable = pMap->pTable;
    if (pTable != NULL) {
        const unsigned long long slot = (unsigned long long)(pMap->uiSize - 1) & hash;
        ScatterEntry* entry = &pTable[slot];
        if (entry->next != NULL) {
            ScatterEntry* previous = NULL;
            do {
                if (entry->key == key) {
                    goto found;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != pMap->pTerminator);
            goto released;

        found:
            ScatterEntry* successor = entry->next;
            ScatterEntry* terminator = pMap->pTerminator;
            if (successor == terminator) {
                if (previous != NULL) {
                    previous->next = terminator;
                }
                entry->next = NULL;
            } else {
                entry->next = NULL;
                memcpy_s(entry, sizeof(ScatterEntry), successor, sizeof(ScatterEntry));
                successor->next = NULL;
            }
            ++pMap->uiFree;
        }
    }

released:
    CurrentSayOnceInfosMapLock_f.Unlock();
}
}   // namespace f4m_140eb8090

// @f4 0x140eb81a0
// PlayerCharacter::HasSaidTopicInfo   playercharacter.cpp:14807
namespace f4m_140eb81b0 {
struct TESForm
{
    void* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
};

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_key, uint32_t a_seed);

struct FormIDEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    FormIDEntry* next;
};

struct FormIDMap
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    FormIDEntry* sentinel;
    uint64_t unk20;
    FormIDEntry* entries;
};

extern BSSpinLock CurrentSayOnceInfosMapLock_f;

struct FormOwner
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    FormIDMap forms;
};

bool PlayerCharacter_HasSaidTopicInfo(FormOwner* a_this, const TESForm* a_form)
{
    CurrentSayOnceInfosMapLock_f.Lock();
    bool result;
    if (a_form) {
        const uint32_t key = a_form->formID;
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        FormIDEntry* found = 0;
        FormIDEntry* entries = a_this->forms.entries;
        if (entries) {
            FormIDEntry* entry = &entries[hash & (a_this->forms.capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != a_this->forms.sentinel);
            }
        }
        result = found != 0;
    } else {
        result = false;
    }
    CurrentSayOnceInfosMapLock_f.Unlock();
    return result;
}
}   // namespace f4m_140eb81b0

// @f4 0x140eb8290
// PlayerCharacter::UpdateTopicInfoSayOnce   playercharacter.cpp:14814
namespace f4m_140eb82a0 {
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
    char pad00[0x1a];
    unsigned char cFormType;
};

struct TopicInfoData_140eb82a0
{
    char pad00[0x30];
    float fResetHours;
};

class TESTopicInfo : public TESForm
{
public:
    char pad1b[0x28 - 0x1b];
    TopicInfoData_140eb82a0* pData;
    char pad30[0x46 - 0x30];
    unsigned short usResetHours;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

struct SayOnceTimeStampStruct
{
    unsigned int uiDate;
    float fHour;
    SayOnceTimeStampStruct() : uiDate(0), fHour(0.0f) {}
};

struct SayOnceEntry_140eb82a0
{
    unsigned int uiKey;
    SayOnceTimeStampStruct kValue;
    SayOnceEntry_140eb82a0* pNext;
};

class BSTHashMap_SayOnce
{
public:
    typedef SayOnceEntry_140eb82a0 Entry;
    struct iterator
    {
        Entry* pEntry;
        Entry* pEnd;
        static bool IsEmptySlot(const Entry* e, const Entry* end) { return e < end && !e->pNext; }
        iterator() : pEntry(0), pEnd(0) {}
        iterator(Entry* e, Entry* end) : pEntry(e), pEnd(end) {}
        iterator& operator++()
        {
            do
                ++pEntry;
            while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        iterator& operator=(const iterator& o)
        {
            if (this != &o)
            {
                pEntry = o.pEntry;
                pEnd = o.pEnd;
            }
            return *this;
        }
        bool operator!=(const iterator& o) const { return pEntry != o.pEntry; }
    };

    iterator begin()
    {
        Entry* pFirst = 0;
        Entry* pLast = 0;
        if (pEntries)
        {
            pFirst = pEntries;
            pLast = pEntries + uiCapacity;
            while (iterator::IsEmptySlot(pFirst, pLast))
                ++pFirst;
        }
        return iterator(pFirst, pLast);
    }
    iterator end()
    {
        iterator kEnd;
        kEnd.pEntry = kEnd.pEnd = pEntries ? pEntries + uiCapacity : 0;
        return kEnd;
    }

    iterator erase(const iterator& it)
    {
        Entry* pEntry = it.pEntry;
        Entry* pPos = pEntry;
        if (pEntry)
        {
            Entry* pNext = pEntry->pNext;
            if (pNext)
            {
                Entry* pRemoved;
                if (pNext == pSentinel)
                {
                    unsigned int uiCRC;
                    BSCRC32::GenerateCRC(uiCRC, pEntry->uiKey, 0);
                    Entry* pBucket = pEntries + (uiCRC & (uiCapacity - 1));
                    if (pBucket != pEntry)
                    {
                        while (pBucket->pNext != pEntry)
                            pBucket = pBucket->pNext;
                        pBucket->pNext = pSentinel;
                    }
                    pRemoved = pEntry;
                    ++pPos;
                }
                else
                {
                    pEntry->uiKey = pNext->uiKey;
                    pEntry->kValue = pNext->kValue;
                    pEntry->pNext = pNext->pNext;
                    pRemoved = pNext;
                    if (pNext < pEntry)
                        ++pPos;
                }
                pRemoved->pNext = 0;
                ++uiFree;
            }
            while (iterator::IsEmptySlot(pPos, it.pEnd))
                ++pPos;
        }
        iterator result;
        result.pEntry = pPos;
        result.pEnd = it.pEnd;
        return result;
    }

    char pad00[0xc];
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    Entry* pSentinel;
    char pad20[8];
    Entry* pEntries;
};

extern BSSpinLock CurrentSayOnceInfosMapLock_f;
extern char AIProcess_cCurrentGameDay;
extern float AIProcess_fCurrentGameHour;
extern int AIProcess_eCurrentGameMonth;
extern int AIProcess_iCurrentGameYear;
extern float DAT_142cb8f90;
extern float DAT_142c92198;
extern float DAT_142d411d8;

class PlayerCharacter
{
public:
    void UpdateTopicInfoSayOnce();
    char pad00[0x820];
    BSTHashMap_SayOnce CurrentSayOnceInfosMap;
};

// src: PC_PDB_2019 0x140eb82a0
void PlayerCharacter::UpdateTopicInfoSayOnce()
{
    CurrentSayOnceInfosMapLock_f.Lock();
    BSTHashMap_SayOnce::iterator it = CurrentSayOnceInfosMap.begin();
    int iCurMonth = AIProcess_eCurrentGameMonth;
    int iCurDay = AIProcess_cCurrentGameDay;
    int iCurYear = AIProcess_iCurrentGameYear;
    float fCurHour = AIProcess_fCurrentGameHour;
    while (it != CurrentSayOnceInfosMap.end())
    {
        SayOnceTimeStampStruct timestamp;
        unsigned int uiFormID = 0;
        if (it.pEntry)
        {
            uiFormID = it.pEntry->uiKey;
            timestamp = it.pEntry->kValue;
        }
        TESForm* pForm = TESForm::GetFormByNumericID(uiFormID);
        bool bRemove = true;
        if (pForm && pForm->cFormType == 0x4f)
        {
            TESTopicInfo* pInfo = static_cast<TESTopicInfo*>(pForm);
            float fHours = pInfo->pData ? pInfo->pData->fResetHours * 24.0f : (float)pInfo->usResetHours * (1.0f / 65535.0f) * 24.0f;
            timestamp.fHour += fHours;
            int iDay = timestamp.uiDate & 0x1ff;
            int iMonth = (timestamp.uiDate >> 9) & 0xf;
            int iYear = (timestamp.uiDate >> 13) & 0x3fff;
            if (timestamp.fHour > 23.0f || (iCurDay > iDay || iCurMonth > iMonth || iCurYear > iYear))
            {
                if (timestamp.fHour > 23.0f)
                {
                    timestamp.fHour -= 23.0f;
                    if (!(fCurHour >= timestamp.fHour && (iCurDay > iDay || iCurMonth > iMonth || iCurYear > iYear)))
                        bRemove = false;
                }
                else if (fCurHour > timestamp.fHour)
                    bRemove = false;
            }
            else if (!(fCurHour >= timestamp.fHour))
                bRemove = false;
        }
        if (bRemove)
            it = CurrentSayOnceInfosMap.erase(it);
        else
            ++it;
    }
    CurrentSayOnceInfosMapLock_f.Unlock();
}
}   // namespace f4m_140eb82a0

// @f4 0x140eb85f0
// PlayerCharacter::AddRepeatableSpeechChallengeTopicInfo   playercharacter.cpp:14686
namespace f4m_140eb8600 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object2
{
    uint8_t pad0[0x858];
    unsigned char m858; // +0x858
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct StackObj30
{
    int m0; // +0x0
    float m4; // +0x4
};

extern float AIProcess_fCurrentGameHour;
int AIProcess_GetPackedDate(void*, void*);
unsigned char BSTScatterTableKernel_SetAt(Object3*, void*, int, void*, void*, void*);
void* BSTScatterTableBase_Rehash(Object3*);
void* BSCRC32_GenerateCRC_2(void*, int, int);

void PlayerCharacter_AddRepeatableSpeechChallengeTopicInfo(Object2* apArg1, Object* apArg2)
{
    int tmp;
    StackObj30 tmp2;
    int tmp3;
    char tmp4;
    if (apArg2 != 0)
    {
        int result;
        result = AIProcess_GetPackedDate(apArg1, apArg2);
        int value2 = (&apArg2->m14)[0];
        (&tmp2.m4)[0] = AIProcess_fCurrentGameHour;
        tmp2.m0 = result;
        tmp3 = value2;
        Object3* sub = (Object3*)&apArg1->m858;
        BSCRC32_GenerateCRC_2(&tmp, value2, 0);
        int value5 = tmp;
        unsigned char result3 = BSTScatterTableKernel_SetAt(sub, sub->m20, tmp, &tmp3, &tmp2, &tmp4);
        if (result3 == 0)
        {
            unsigned char result5;
            do
            {
                BSTScatterTableBase_Rehash(sub);
                result5 = BSTScatterTableKernel_SetAt(sub, sub->m20, value5, &tmp3, &tmp2, &tmp4);
            } while (result5 == 0);
        }
    }
}
}   // namespace f4m_140eb8600

// @f4 0x140eb86c0
// PlayerCharacter::UpdateRepeatableSpeechChallengeTopicInfo   playercharacter.cpp:14698
namespace f4m_140eb86d0 {
// Walks a table of timed form records (form ID -> date and hour stamp) and removes every record whose form is gone,
// is not of the expected type, has no active state, or whose stamp is more than a day old; expired forms are reset
// before their record is erased.

struct TESForm
{
    void* vtable;          // 0x00
    uint8_t unknown08[0x12];
    uint8_t formType;      // 0x1a

    int32_t TESTopicInfo_GetSuccessLevel();             // current state, -1 when none
    void TESTopicInfo_SetSuccessLevel(int32_t state);   // sets the state
    void TESTopicInfo_SetHasPlayerHeardAlready(bool enable);
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct GameDate
{
    uint8_t unknown00;     // 0x00
    int8_t day;            // 0x01
    float hour;            // 0x04
    int32_t month;         // 0x08
    int32_t year;          // 0x0c
};

extern GameDate DAT_145ac73e0;

struct DateStamp
{
    uint32_t date;         // day in bits 0-8, month in bits 9-12, year in bits 13-26
    float hour;
};

struct StampEntry
{
    uint32_t formID;       // 0x00
    DateStamp stamp;       // 0x04
    StampEntry* next;      // 0x10
};

struct StampTable
{
    uint64_t unknown00;    // 0x00
    uint32_t unknown08;    // 0x08
    uint32_t capacity;     // 0x0c
    uint32_t freeCount;    // 0x10
    uint32_t freeOffset;   // 0x14
    StampEntry* sentinel;  // 0x18
    void* allocator;       // 0x20
    StampEntry* entries;   // 0x28

    StampEntry* End() { return entries ? entries + capacity : 0; }

};

struct TimedFormOwner
{
    uint8_t unknown000[0x850];
    StampTable timedForms;  // 0x850

    void PlayerCharacter_UpdateRepeatableSpeechChallengeTopicInfo();
};

// Advances to the first occupied entry at or after entry.
static inline StampEntry* SkipEmpty(StampEntry* entry, StampEntry* last)
{
    bool occupied = false;
    while (!occupied && entry < last)
    {
        if (entry->next)
            occupied = true;
        else
            ++entry;
    }
    return entry;
}

void TimedFormOwner::PlayerCharacter_UpdateRepeatableSpeechChallengeTopicInfo()
{
    StampEntry* entry = 0;
    StampEntry* last = 0;
    if (timedForms.entries)
    {
        last = timedForms.entries + timedForms.capacity;
        entry = SkipEmpty(timedForms.entries, last);
    }
    const int32_t currentMonth = DAT_145ac73e0.month;
    const int32_t currentDay = DAT_145ac73e0.day;
    const int32_t currentYear = DAT_145ac73e0.year;
    const float currentHour = DAT_145ac73e0.hour;

    while (entry != timedForms.End())
    {
        DateStamp stamp = { 0, 0.0f };
        uint32_t formID = 0;
        if (entry)
        {
            stamp = entry->stamp;
            formID = entry->formID;
        }

        TESForm* form = TESForm_GetFormByNumericID(formID);
        if (form && form->formType == 0x4f)
        {
            if (form->TESTopicInfo_GetSuccessLevel() != -1)
            {
                // The record stays until its stamp, pushed one day ahead, is reached by the current date and hour.
                bool expired = false;
                float expireHour = stamp.hour + 24.0f;
                int32_t day = stamp.date & 0x1ff;
                int32_t month = (stamp.date >> 9) & 0xf;
                int32_t year = (stamp.date >> 13) & 0x3fff;
                if (expireHour > 23.0f || currentDay > day || currentMonth > month || currentYear > year)
                {
                    if (!(expireHour > 23.0f))
                    {
                        if (!(currentHour > expireHour))
                            expired = true;
                    }
                    else
                    {
                        expireHour -= 23.0f;
                        if (currentHour >= expireHour && (currentDay > day || currentMonth > month || currentYear > year))
                            expired = true;
                    }
                }
                else if (currentHour >= expireHour)
                {
                    expired = true;
                }
                if (!expired)
                {
                    do
                        ++entry;
                    while (entry < last && !entry->next);
                    continue;
                }
            }
            form->TESTopicInfo_SetSuccessLevel(-1);
            form->TESTopicInfo_SetHasPlayerHeardAlready(false);
        }
        if (entry)
        {
            if (entry->next)
            {
                StampEntry* freed;
                if (entry->next == timedForms.sentinel)
                {
                    uint32_t hash;
                    BSCRC32_GenerateCRC_2(&hash, entry->formID, 0);
                    StampEntry* link = &timedForms.entries[hash & (timedForms.capacity - 1)];
                    if (link != entry)
                    {
                        while (link->next != entry)
                            link = link->next;
                        link->next = timedForms.sentinel;
                    }
                    freed = entry;
                    ++entry;
                }
                else
                {
                    freed = entry->next;
                    entry->formID = freed->formID;
                    entry->stamp = freed->stamp;
                    entry->next = freed->next;
                    if (freed < entry)
                        ++entry;
                }
                freed->next = 0;
                ++timedForms.freeCount;
            }
            entry = SkipEmpty(entry, last);
        }
    }
}
}   // namespace f4m_140eb86d0

// @f4 0x140eb8e70
// PlayerCharacter::AddWornItem   playercharacter.cpp:15355
namespace f4m_140eb8e80 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: modding community (BSIntrusiveRefCounted: the reference count first)
struct PlayerSharedData {
    volatile long refCount;  // 00
};
void ExtraDataList_dtor(PlayerSharedData* data) throw();  // the data's destructor

// src: modding community (BSTSmartPointer: copying takes a reference, the last release destroys and frees it)
struct PlayerSharedPointer {
    PlayerSharedData* object;

    PlayerSharedPointer(const PlayerSharedPointer& other) throw() : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }
    ~PlayerSharedPointer() throw()
    {
        PlayerSharedData* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            ExtraDataList_dtor(released);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(released, false);
        }
    }
};

// src: reasoned layout from this function: the form (type byte at +0x1A, a kind byte at +0x2CF)
struct PlayerItemForm {
    uint8_t unk000[0x1a];
    uint8_t formType;    // 1A
    uint8_t unk01B[0x2b4];
    uint8_t kind;        // 2CF
};

// src: RTTI (.?AVPlayerCharacter@@); fields from this function
struct PlayerCharacterItemView {
    uint8_t unk000[0xda0];
    void* unkDA0;   // DA0 (cleared for kinds 10 and 11 of type 0x2B)
};

bool Actor_AddWornItem(PlayerCharacterItemView* player, PlayerItemForm* form, PlayerSharedPointer data, void* extra,
                   bool flag, uint32_t count) throw();  // the base class's handler

// src: RTTI (slot 111 of PlayerCharacter's vtable); the function's name is not known. Clears +0xDA0 for a type-0x2B
// form of kind 10 or 11, then hands everything to the base class's handler.
bool PlayerCharacter_AddWornItem(PlayerCharacterItemView* player, PlayerItemForm* form, PlayerSharedPointer data, void* extra,
                   bool flag, uint32_t count)
{
    if (player->unkDA0 && form->formType == 0x2b && static_cast<uint8_t>(form->kind - 10) <= 1) {
        player->unkDA0 = 0;
    }
    return Actor_AddWornItem(player, form, data, extra, flag, count);
}
}   // namespace f4m_140eb8e80

// @f4 0x140eb9020
// PlayerCharacter::UpdateHighSpeedLoadingFlag   playercharacter.cpp:15446
namespace f4m_140eb9030 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  void DeleteThisNT() throw() { DeleteThis(); }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
      DeleteThisNT();
  }
  volatile long m_uiRefCount;
};
class TESForm {
public:
  virtual ~TESForm() throw();
  char formData[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class TESObjectCELL {
public:
  char pad0[0x44];
  unsigned char cCellState;
  bool IsAttached() const { return cCellState == 8; }
};
struct GridCell {
  TESObjectCELL *pCell;
};
class GridCellArray {
public:
  char pad0[0x10];
  unsigned int uiDimension;
};
class TES {
public:
  char pad0[0x18];
  GridCellArray *pGridCellArray;
  char pad20[0x38];
  TESObjectCELL *pInteriorCell;
};
class Sky;
class TESWeather;
class Actor;

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

class Actor : public TESObjectREFR {
public:
  char pad30[0x100];
  unsigned int uiActorStateFlags;
  unsigned int GetFlyState() const { return (uiActorStateFlags >> 14) & 7; }
};

struct InterfaceState {
  char pad0[0x360];
  unsigned int uiFlags;
  bool GetFlag1() const { return static_cast<unsigned char>(uiFlags >> 1) & 1; }
};

extern bool TESObjectREFR_GetInterior(const TESObjectREFR *self) throw();
extern bool Actor_GetMount(const Actor *self, NiPointer<Actor> &arspMount) throw();
extern Sky *Sky_GetInstance() throw();
extern void Sky_SetWeatherExternal(Sky *self, TESWeather *apWeather, bool abOverride,
                          bool abAccelerate) throw();
extern void Sky_ReleaseWeatherOverride(Sky *self) throw();
extern GridCell *GridCellArray_Get(const GridCellArray *self, unsigned int aiX,
                               unsigned int aiY) throw();
extern void TESObjectCELL_QueueReferences(TESObjectCELL *self, bool abHighPriorityOnly) throw();
extern void TESObjectCELL_QueueGrassData(TESObjectCELL *self) throw();
extern TESObjectCELL *TES_GetSkyCell(const TES *self) throw();

extern TESWeather *DAT_1459db9d0;
extern InterfaceState *pSaveLoadGame;
extern TES *tes_f;

class PlayerCharacter : public Actor {
public:
  char pad134[0xe00 - 0x138];
  unsigned char bit0 : 1;
  unsigned char bit1 : 1;
  unsigned char bit2 : 1;
  unsigned char bit3 : 1;
  unsigned char bHighSpeedLoading : 1;
  void UpdateHighSpeedLoadingFlag();
};

static inline void QueueCell(TESObjectCELL *cell) {
  TESObjectCELL_QueueReferences(cell, false);
  TESObjectCELL_QueueGrassData(cell);
}

// src: PC_PDB_2019 0x140eb9030
void PlayerCharacter::UpdateHighSpeedLoadingFlag() {
  bool bHighSpeed = false;
  bool bRequeue = false;
  if (!TESObjectREFR_GetInterior(this)) {
    NiPointer<Actor> spmount;
    if (Actor_GetMount(this, spmount) && spmount->GetFlyState() == 2) {
      bHighSpeed = true;
      if (!bHighSpeedLoading) {
        TESWeather *weather = DAT_1459db9d0;
        if (weather)
          Sky_SetWeatherExternal(Sky_GetInstance(), weather, bHighSpeed, false);
      }
    } else if (bHighSpeedLoading && !pSaveLoadGame->GetFlag1()) {
      bRequeue = true;
      Sky_ReleaseWeatherOverride(Sky_GetInstance());
    }
  }
  bHighSpeedLoading = bHighSpeed;
  if (bRequeue) {
    TES *tes = tes_f;
    TESObjectCELL *interior = tes->pInteriorCell;
    if (interior) {
      QueueCell(interior);
    } else {
      GridCellArray *grid = tes->pGridCellArray;
      for (unsigned int x = 0; x < grid->uiDimension; ++x) {
        for (unsigned int y = 0; y < grid->uiDimension; ++y) {
          TESObjectCELL *cell = GridCellArray_Get(grid, x, y)->pCell;
          if (cell && cell->IsAttached())
            QueueCell(cell);
        }
      }
      TESObjectCELL *sky = TES_GetSkyCell(tes);
      if (sky && sky->IsAttached())
        QueueCell(sky);
    }
  }
}
}   // namespace f4m_140eb9030

// @f4 0x140eb98a0
// PlayerCharacter::UpdatePipboyRadNeedle   playercharacter.cpp:16185
namespace f4m_140eb98b0 {
struct Container_140eb98b0;

struct Element_140eb98b0 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    void* unk40;    
    uint64_t unk48; 
    uint64_t unk50; 
};

struct Block_140eb98b0 {
    uint64_t unk00; 
    uint64_t unk08; 
    Element_140eb98b0 element[1]; 
};

struct Container_140eb98b0 {
    Block_140eb98b0* data; 
};

struct GameObject_140eb98b0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;
    virtual void unk1d8() = 0;
    virtual void unk1e0() = 0;
    virtual void unk1e8() = 0;
    virtual void unk1f0() = 0;
    virtual void unk1f8() = 0;
    virtual void unk200() = 0;
    virtual void unk208() = 0;
    virtual void unk210() = 0;
    virtual void unk218() = 0;
    virtual void unk220() = 0;
    virtual void unk228() = 0;
    virtual void unk230() = 0;
    virtual void unk238() = 0;
    virtual void unk240() = 0;
    virtual void unk248() = 0;
    virtual void unk250() = 0;
    virtual void unk258() = 0;
    virtual void unk260() = 0;
    virtual void unk268() = 0;
    virtual void unk270() = 0;
    virtual void unk278() = 0;
    virtual void unk280() = 0;
    virtual void unk288() = 0;
    virtual void unk290() = 0;
    virtual void unk298() = 0;
    virtual void unk2a0() = 0;
    virtual void unk2a8() = 0;
    virtual void unk2b0() = 0;
    virtual void unk2b8() = 0;
    virtual void unk2c0() = 0;
    virtual void unk2c8() = 0;
    virtual void unk2d0() = 0;
    virtual void unk2d8() = 0;
    virtual void unk2e0() = 0;
    virtual void unk2e8() = 0;
    virtual void unk2f0() = 0;
    virtual void unk2f8() = 0;
    virtual void unk300() = 0;
    virtual void unk308() = 0;
    virtual void unk310() = 0;
    virtual void unk318() = 0;
    virtual void unk320() = 0;
    virtual void unk328() = 0;
    virtual void unk330() = 0;
    virtual void unk338() = 0;
    virtual void unk340() = 0;
    virtual void unk348() = 0;
    virtual void unk350() = 0;
    virtual void unk358() = 0;
    virtual void unk360() = 0;
    virtual void unk368() = 0;
    virtual void unk370() = 0;
    virtual void unk378() = 0;
    virtual void unk380() = 0;
    virtual void unk388() = 0;
    virtual void unk390() = 0;
    virtual void unk398() = 0;
    virtual void unk3a0() = 0;
    virtual void unk3a8() = 0;
    virtual void unk3b0() = 0;
    virtual void unk3b8() = 0;
    virtual void unk3c0() = 0;
    virtual void unk3c8() = 0;
    virtual void unk3d0() = 0;
    virtual void unk3d8() = 0;
    virtual void unk3e0() = 0;
    virtual void unk3e8() = 0;
    virtual void unk3f0() = 0;
    virtual void unk3f8() = 0;
    virtual void unk400() = 0;
    virtual void unk408() = 0;
    virtual void unk410() = 0;
    virtual void unk418() = 0;
    virtual void unk420() = 0;
    virtual void unk428() = 0;
    virtual void unk430() = 0;
    virtual void unk438() = 0;
    virtual void unk440() = 0;
    virtual void unk448() = 0;
    virtual void unk450() = 0;
    virtual void unk458() = 0;
    virtual void unk460() = 0;
    virtual void unk468() = 0;
    virtual void unk470() = 0;
    virtual void unk478() = 0;
    virtual void unk480() = 0;
    virtual void unk488() = 0;
    virtual void unk490() = 0;
    virtual void unk498() = 0;
    virtual void unk4a0() = 0;
    virtual void unk4a8() = 0;
    virtual void unk4b0() = 0;
    virtual void unk4b8() = 0;
    virtual void unk4c0() = 0;
    virtual void unk4c8() = 0;
    virtual void unk4d0() = 0;
    virtual void unk4d8() = 0;
    virtual void unk4e0() = 0;
    virtual void unk4e8() = 0;
    virtual void unk4f0() = 0;
    virtual void unk4f8() = 0;
    virtual void unk500() = 0;
    virtual Container_140eb98b0* unk508(bool flag) = 0;
};

struct Object_140eb98b0 {
    void* unk00; 
};

extern "C" {
extern uint32_t DAT_145ac8b38;
extern Object_140eb98b0 strRadLevelVar_f;
extern uint8_t UpdatePipboyRadNeedle_2_destroy_strRadLevelVar;
extern char DAT_142d45840;
int TESObjectREFR_GetPipboyObject(GameObject_140eb98b0* object);
void BSFixedString_ctor_2(Object_140eb98b0* str, const char* text);
void atexit_f(void* registry);
float nsStatsMenuUtils_CalculateRadiationDamagePercentOfLethal();
void IAnimationGraphManagerHolder_SetGraphVariable(void* target, void* name, float value);
}

void PlayerCharacter_UpdatePipboyRadNeedle(GameObject_140eb98b0* object)
{
    int index = TESObjectREFR_GetPipboyObject(object);
    uint32_t flags = DAT_145ac8b38;
    if ((flags & 1) == 0) {
        flags |= 1;
        DAT_145ac8b38 = flags;
        BSFixedString_ctor_2(&strRadLevelVar_f, &DAT_142d45840);
        atexit_f(&UpdatePipboyRadNeedle_2_destroy_strRadLevelVar);
    }
    float radLevel = nsStatsMenuUtils_CalculateRadiationDamagePercentOfLethal();
    Container_140eb98b0* first = object->unk508(true);
    if (first->data != 0) {
        Container_140eb98b0* second = object->unk508(true);
        Element_140eb98b0* element = second->data->element + index;
        if (element != 0 && element->unk40 != 0) {
            IAnimationGraphManagerHolder_SetGraphVariable(element->unk40, &strRadLevelVar_f, radLevel);
        }
    }
    Container_140eb98b0* third = object->unk508(false);
    if (third->data != 0) {
        Element_140eb98b0* element = third->data->element + index;
        if (element != 0 && element->unk40 != 0) {
            IAnimationGraphManagerHolder_SetGraphVariable(element->unk40, &strRadLevelVar_f, radLevel);
        }
    }
}
}   // namespace f4m_140eb98b0

// @f4 0x140eb9a20
// PlayerCharacter::PlayHolotape   playercharacter.cpp:16255
namespace f4m_140eb9a30 {
// src: PC_PDB_2019 0x140eb9a30

class BGSNote;
class BSAudioManager;

class BGSScene {
public:
    char pad0[0x28];
    unsigned int flags;
    char pad1[0x8c];
    unsigned int flags2;

    void SetSceneActive(bool aActive);
};

class BGSNote {
public:
    BGSScene* GetNoteScene() const;
};

class BSSoundHandle {
public:
    bool Play();
};

class BSISoundDescriptor {
public:
    struct ExtraResolutionData;
};

namespace HolotapeStateChanged {
struct Event {};
}

template <class T>
class BSTEventSource {
public:
    void Notify(const T& aEvent);
};

struct BSISoundDescriptor::ExtraResolutionData {};

class SoundDescriptorHolder {
public:
    char pad0[0x20];
    BSISoundDescriptor descriptor;
};

class BSAudioManager {
public:
    bool GetSoundHandle(BSSoundHandle& aHandle, const BSISoundDescriptor& aDescriptor,
                        float aVolume, unsigned int aType,
                        BSISoundDescriptor::ExtraResolutionData* aExtra);
};

namespace RadioManager {
void EnablePlayerRadio(bool aEnable, bool aToggle);
bool QPlayerRadioEnabled();
}

extern "C" {
extern BSSoundHandle hholotapesound;
extern SoundDescriptorHolder* DAT_1459dd908;
bool BSSoundHandle_IsValid(BSSoundHandle* aHandle);
BSAudioManager* BSAudioManager_QInstance();
BSTEventSource<HolotapeStateChanged::Event>* HolotapeStateChanged_QEventSource();
}

class PlayerCharacter {
public:
    void PlayHolotape(BGSNote* apHolotape);

private:
    char pad0[0xa40];
    BGSNote* pCurrHolotape;
    char pad1[0x3b8];
    unsigned char flags;
    char pad2[0xf];
};

void PlayerCharacter::PlayHolotape(BGSNote* apHolotape)
{
    if (!apHolotape) {
        apHolotape = pCurrHolotape;
        if (!apHolotape)
            goto notify;
    }

    if (!apHolotape->GetNoteScene())
        goto notify;

    if (!(apHolotape->GetNoteScene()->flags & 1)) {
        apHolotape->GetNoteScene()->SetSceneActive(true);
    } else {
        bool bPaused = (apHolotape->GetNoteScene()->flags >> 2) & 1;
        if (bPaused)
            apHolotape->GetNoteScene()->flags &= ~4u;
    }
    apHolotape->GetNoteScene()->flags2 |= 0x100u;

    if (RadioManager::QPlayerRadioEnabled()) {
        RadioManager::EnablePlayerRadio(false, true);
        flags |= 0x80;
    }

    SoundDescriptorHolder* pSound = DAT_1459dd908;
    if (pSound) {
        if (!BSSoundHandle_IsValid(&hholotapesound)) {
            BSAudioManager_QInstance()->GetSoundHandle(hholotapesound, pSound->descriptor, 0.0f, 0x10u, nullptr);
            hholotapesound.Play();
        }
    }

notify:
    HolotapeStateChanged::Event event;
    HolotapeStateChanged_QEventSource()->Notify(event);
}
}   // namespace f4m_140eb9a30

// @f4 0x140eb9b40
// PlayerCharacter::PauseHolotape   playercharacter.cpp:16289
namespace f4m_140eb9b50 {
class BGSScene {
public:
    enum { kPausedBit = 2, kPausedMask = 1u << kPausedBit, kResume = 0x100 };
    void RestartAllCurrentPhaseActions();
    unsigned char formData[0x28];
    uint32_t sceneFlags;
    unsigned char sceneData[0xb8 - 0x2c];
    uint32_t runtimeFlags;
};
class BGSNote {
public:
    BGSScene* GetNoteScene() const;
};
class TESObjectREFR {
public:
    virtual void StopCurrentDialogue(bool force);
};
extern TESObjectREFR* pPlayer_f;

namespace RadioManager {
    bool QPlayerRadioEnabled();
    void EnablePlayerRadio(bool enable, bool update);
}
class BSSoundHandle {
public:
    bool BSSoundHandle_Stop(); // Stops the current sound.
    bool BSSoundHandle_IsValid() const; // Tests whether the handle still identifies a sound.
    bool Play();
private:
    uint32_t soundID;
    uint8_t state[4];
};
class BSISoundDescriptor {
public:
    struct ExtraResolutionData;
};
class BGSSoundDescriptorForm {
public:
    unsigned char formData[0x20];
    BSISoundDescriptor descriptor;
};
class BSAudioManager {
public:
    bool GetSoundHandle(BSSoundHandle& handle, const BSISoundDescriptor& descriptor, float distance,
                        unsigned flags, BSISoundDescriptor::ExtraResolutionData* resolution);
};
extern BSAudioManager* BSAudioManager_QInstance();
extern BSSoundHandle hholotapesound;
extern BGSSoundDescriptorForm* DAT_1459dd908;

namespace HolotapeStateChanged {
    struct Event {};
}
template <class T> class BSTEventSource {
public:
    void Notify(const T& event);
};
extern BSTEventSource<HolotapeStateChanged::Event>* HolotapeStateChanged_QEventSource();

class PlayerCharacter {
public:
    bool PauseHolotape(BGSNote* note);
private:
    unsigned char playerData[0xa40];
    BGSNote* playingHolotape;
    BSSoundHandle holotapeSound;
    unsigned char radioData[0xe00 - 0xa50];
    unsigned char : 7;
    unsigned char restoreRadio : 1;
};

// src: PC_PDB_2019 0x140eb9b50
bool PlayerCharacter::PauseHolotape(BGSNote* note) {
    if (!note)
        note = playingHolotape;
    if (note && note->GetNoteScene()) {
        if (!(static_cast<unsigned char>(note->GetNoteScene()->sceneFlags >> BGSScene::kPausedBit) & 1)) {
            pPlayer_f->TESObjectREFR::StopCurrentDialogue(false);
            note->GetNoteScene()->sceneFlags |= BGSScene::kPausedMask;
            if (restoreRadio)
                RadioManager::EnablePlayerRadio(true, true);
            restoreRadio = false;
            hholotapesound.BSSoundHandle_Stop();
            holotapeSound.BSSoundHandle_Stop();
        } else {
            note->GetNoteScene()->runtimeFlags |= BGSScene::kResume;
            note->GetNoteScene()->sceneFlags &= ~static_cast<uint32_t>(BGSScene::kPausedMask);
            note->GetNoteScene()->RestartAllCurrentPhaseActions();
            if (RadioManager::QPlayerRadioEnabled()) {
                RadioManager::EnablePlayerRadio(false, true);
                restoreRadio = true;
            }
            BGSSoundDescriptorForm* backgroundSound = DAT_1459dd908;
            if (backgroundSound && !hholotapesound.BSSoundHandle_IsValid()) {
                BSAudioManager_QInstance()->GetSoundHandle(hholotapesound, backgroundSound->descriptor, 0.0f, 0x10, nullptr);
                hholotapesound.Play();
            }
        }
    }
    HolotapeStateChanged::Event event;
    HolotapeStateChanged_QEventSource()->Notify(event);
    return note && !(static_cast<unsigned char>(note->GetNoteScene()->sceneFlags >> BGSScene::kPausedBit) & 1);
}
}   // namespace f4m_140eb9b50

// @f4 0x140eb9cc0
// PlayerCharacter::StopHolotape   playercharacter.cpp:16321
namespace f4m_140eb9cd0 {
struct BSSoundHandle
{
    uint32_t id;
    uint8_t state;
};
void BSSoundHandle_Stop(BSSoundHandle* handle);

namespace HolotapeStateChanged
{
    struct Event
    {
    };
}

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent);
};

class BGSScene
{
public:
    char pad[0x28];
    uint32_t m_uFlags;      // 0x28
};

class BGSNote
{
public:
    BGSScene* GetNoteScene() const;
};

class TESObjectREFR
{
public:
    virtual void StopCurrentDialogue(bool abForce);
};

namespace RadioManager
{
    void EnablePlayerRadio(bool, bool);
}

extern TESObjectREFR* pPlayer_f;
extern BSSoundHandle hholotapesound;
BSTEventSource<HolotapeStateChanged::Event>* HolotapeStateChanged_QEventSource();

class PlayerCharacter
{
public:
    char pad0[0xa40];
    BGSNote* pCurrHolotape;     // 0xa40
    BSSoundHandle soundHand;    // 0xa48
    char pad1[0xe00 - 0xa50];
    uint8_t flagsE00;           // 0xe00

    void StopHolotape(BGSNote* apHolotape);
};

// src: PC_PDB_2019 0x140eb9cd0
void PlayerCharacter::StopHolotape(BGSNote* apHolotape)
{
    if (!apHolotape)
        apHolotape = pCurrHolotape;
    if (apHolotape && apHolotape->GetNoteScene())
    {
        if (apHolotape->GetNoteScene()->m_uFlags & 1)
        {
            pPlayer_f->TESObjectREFR::StopCurrentDialogue(false);
            if (flagsE00 & 0x80)
                RadioManager::EnablePlayerRadio(true, true);
            flagsE00 &= 0x7f;
        }
        apHolotape->GetNoteScene()->m_uFlags &= ~4u;
        apHolotape->GetNoteScene()->m_uFlags |= 0x100000;
    }
    BSSoundHandle_Stop(&hholotapesound);
    BSSoundHandle_Stop(&soundHand);
    HolotapeStateChanged::Event ev;
    HolotapeStateChanged_QEventSource()->Notify(ev);
}
}   // namespace f4m_140eb9cd0

// @f4 0x140eb9d80
// PlayerCharacter::PlayHoloTapeSound   playercharacter.cpp:16237
namespace f4m_140eb9d90 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    uint8_t m20; // +0x20
};

extern Object* DAT_1459dd908;
extern unsigned char hholotapesound[];
void BSSoundHandle_Play(void*);
void BSSoundHandle_Stop(void*);
unsigned char BSSoundHandle_IsValid(void*, unsigned char);
void* BSAudioManager_QInstance();
void* BSAudioManager_GetSoundHandle(void*, void*, void*, float, int, __int64);

void PlayerCharacter_PlayHoloTapeSound(void* apArg1, unsigned char apArg2)
{
    if (0 != apArg2)
    {
        void* value5 = DAT_1459dd908;
        if (0 != DAT_1459dd908)
        {
            Object* value = DAT_1459dd908;
            unsigned char result = BSSoundHandle_IsValid(hholotapesound, apArg2);
            if (result == 0)
            {
                BSAudioManager_GetSoundHandle((BSAudioManager_QInstance()), hholotapesound, &value->m20, 0.0f, 0x10, 0);
                BSSoundHandle_Play(hholotapesound);
                return;
            }
            value5 = value;
        }
        return;
    }
    BSSoundHandle_Stop(hholotapesound);
}
}   // namespace f4m_140eb9d90

// @f4 0x140eb9e70
// PlayerCharacter::NotifyOnLoadItemsInInventory   playercharacter.cpp:16359
namespace f4m_140eb9e80 {
struct Lock_140eb9e80;

void BSReadWriteLock_LockForRead(Lock_140eb9e80* lock) throw();       // lock
void BSReadWriteLock_UnlockRead(Lock_140eb9e80* lock) throw();       // unlock

struct Lock_140eb9e80
{
	char data[8];
};

struct AutoLock_140eb9e80
{
	explicit AutoLock_140eb9e80(Lock_140eb9e80* l) throw() : lock(l) { BSReadWriteLock_LockForRead(l); }
	~AutoLock_140eb9e80() throw() { if (lock) BSReadWriteLock_UnlockRead(lock); }

	Lock_140eb9e80* lock;
};

struct Param_140eb9e80
{
	uint64_t value;
};

struct Queue_140eb9e80
{
	char pad0[0x58];
	char list[0x20];
	Lock_140eb9e80 lock;
};

struct Pending_140eb9e80
{
	void* object;
	Param_140eb9e80* param;
};

struct Owner_140eb9e80
{
	char pad[0xf8];
	Queue_140eb9e80* queue;
};

void BSTArray_ForEach(void* list, Param_140eb9e80* p) throw();
void* TESObjectREFR_HasContainer() throw();
void* BGSInventoryItem_GetScratchItem() throw();
void TESContainer_ForEachContainerObject(void* target, Pending_140eb9e80* p) throw();

void PlayerCharacter_NotifyOnLoadItemsInInventory(Owner_140eb9e80* self)
{
	Param_140eb9e80 param;
	Queue_140eb9e80* q = self->queue;
	if (q) {
		AutoLock_140eb9e80 guard(&q->lock);
		BSTArray_ForEach(q->list, &param);
	} else {
		void* target = TESObjectREFR_HasContainer();
		if (target) {
			Pending_140eb9e80 pending;
			pending.object = BGSInventoryItem_GetScratchItem();
			pending.param = &param;
			TESContainer_ForEachContainerObject(target, &pending);
		}
	}
}
}   // namespace f4m_140eb9e80

// @f4 0x140eba160
// PlayerCharacter::FinishCommandHealTarget   playercharacter.cpp:16409
namespace f4m_140eba170 {
class BGSEquipSlot;

class TESForm {
protected:
    virtual ~TESForm();

private:
    unsigned char formData[0x18];
};

class TESBoundObject : public TESForm {};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

enum COMMAND_TYPE { kNoCommand = 0 };

class AIProcess {
public:
    void SetCommandType(COMMAND_TYPE command);
};

extern "C" void AIProcess_SetEssentialDownTimer(AIProcess* process, float duration);
extern SettingT<GameSettingCollection> fEssentialStimpakTime;

class Actor : public TESObjectREFR {
public:
    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }

private:
    unsigned char beforeProcess[0x300 - sizeof(TESObjectREFR)];
    AIProcess* pCurrentProcess;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {};

template <class T>
class NiPointer {
public:
    NiPointer() : pointer(0) {}
    T* get() const { return pointer; }

private:
    T* pointer;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& result);
};

namespace ActorUtils {
bool HasHealObject(const TESObjectREFR& target);
TESBoundObject* GetHealObjectForTarget(const TESObjectREFR& target, bool requireAvailableItem);
}

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long DecRef() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* object, TBO_InstanceData* data);
    TBO_InstanceData* GetInstanceData() const { return instanceData; }

private:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

class ActorEquipManager {
public:
    bool EquipObject(Actor* actor, const BGSObjectInstance& object, unsigned int stackID, unsigned int count,
                     const BGSEquipSlot* slot, bool queueEquip, bool forceEquip, bool playSounds, bool applyNow,
                     bool lockEquip);
};

extern ActorEquipManager* DAT_1459d75c8;

class PlayerCharacter : public Actor {
public:
    bool FinishCommandHealTarget();
    void SetActorDoingPlayerCommand(Actor* actor);

private:
    void ResolveActorDoingPlayerCommand(NiPointer<Actor>& actor)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActorDoingPlayerCommand, actor);
    }
    unsigned char beforePlayerCommand[0xb1c - sizeof(Actor)];
    BSPointerHandle<Actor> hActorDoingPlayerCommand;
};

// src: PC_PDB_2019 0x140eba170
bool PlayerCharacter::FinishCommandHealTarget()
{
    bool healed = false;
    NiPointer<Actor> target;
    ResolveActorDoingPlayerCommand(target);
    if (Actor* resolved = target.get())
        resolved->DecRefCount();
    Actor* actor = target.get();
    if (ActorUtils::HasHealObject(*actor)) {
        BGSObjectInstance healItem(ActorUtils::GetHealObjectForTarget(*actor, true), 0);
        DAT_1459d75c8->EquipObject(actor, healItem, 0, 1, 0, false, true, true, false, false);
        if (TBO_InstanceData* data = healItem.GetInstanceData()) {
            if (data->DecRef() == 0)
                delete data;
            actor = target.get();
        }
        if (AIProcess* process = actor->GetCurrentProcess())
            AIProcess_SetEssentialDownTimer(process, fEssentialStimpakTime.uValue.f);
        healed = true;
    }
    GetCurrentProcess()->SetCommandType(kNoCommand);
    SetActorDoingPlayerCommand(0);
    return healed;
}
}   // namespace f4m_140eba170

// @f4 0x140eba4d0
// PlayerCharacter::IsLockedOutOfTerminal   playercharacter.cpp:16596
namespace f4m_140eba4e0 {
class TESObjectREFR;
extern "C" const uint32_t BSUntypedPointerHandle_hNull;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(BSUntypedPointerHandle_hNull) {}
    bool operator==(const BSUntypedPointerHandle& other) const { return value == other.value; }

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }

    void Remove(uint32_t index)
    {
        if (this->size == 1) {
            if (this->data)
                this->size = 0;
        } else {
            this->MoveItems(this->data, index, index + 1, this->size - index - 1, sizeof(T));
            --this->size;
        }
    }
};

class Calendar {
public:
    float GetHoursPassedExact() const;
};

extern "C" Calendar* DAT_1458d0ac0;

class PlayerCharacter {
public:
    bool IsLockedOutOfTerminal(ObjectRefHandle terminal);

private:
    struct TerminalLockout {
        ObjectRefHandle terminal;
        float expiryHour;
    };

    uint8_t playerData[0xdb0];
    BSTArray<TerminalLockout> terminalLockouts;
};

// src: offline symbol metadata
bool PlayerCharacter::IsLockedOutOfTerminal(ObjectRefHandle terminal)
{
    bool lockedOut = true;
    const float now = DAT_1458d0ac0->GetHoursPassedExact();
    while (terminalLockouts.size && now > terminalLockouts[0].expiryHour) {
        if (terminalLockouts[0].terminal == terminal)
            lockedOut = false;
        terminalLockouts.Remove(0);
    }

    const uint32_t notFound = static_cast<uint32_t>(-1);
    uint32_t found = notFound;
    for (uint32_t index = 0; index < terminalLockouts.size && found == notFound; ++index) {
        if (terminalLockouts[index].terminal == terminal)
            found = index;
    }
    return static_cast<bool>((found != notFound) & lockedOut);
}
}   // namespace f4m_140eba4e0

// @f4 0x140eba8b0
// PlayerCharacter::UpdateLoadedAmmoRefCount   playercharacter.cpp:14409
namespace f4m_140eba8c0 {
class BSReadWriteLock {
public:
  void LockForRead() throw();
  void UnlockRead() throw();
};

class BSAutoReadLock {
public:
  BSAutoReadLock(BSReadWriteLock *lock) : lock(lock) { lock->LockForRead(); }
  ~BSAutoReadLock() {
    if (lock)
      lock->UnlockRead();
  }
  BSReadWriteLock *lock;
};

class TESForm {
public:
  void *methods;
  char data[0x1a - 8];
  unsigned char formType;
};
class TESBoundObject : public TESForm {};
class TESAmmo : public TESBoundObject {
public:
  static bool GetReloadsWithAmmoRef(const TESAmmo *apAmmo) throw();
};

class BGSInventoryItem {
public:
  TESBoundObject *object;
  void *stack;
  unsigned SumStackCounts() const throw();
  static BGSInventoryItem &GetScratchItem() throw();
};
class BGSInventoryList {
public:
  char pad00[0x58];
  BSTArrayHeapAllocator items;
  BSTArrayBase itemsBase;
  char pad6c[0x78 - 0x6c];
  BSReadWriteLock lock;
  struct Iterator {
    BGSInventoryItem *p;
    Iterator(BGSInventoryItem *item) : p(item) {}
    BGSInventoryItem &operator*() const { return *p; }
    Iterator &operator++() {
      ++p;
      return *this;
    }
    bool operator!=(const Iterator &o) const { return p != o.p; }
  };
  Iterator begin() const {
    return !itemsBase.size ? 0 : static_cast<BGSInventoryItem *>(items.data);
  }
  Iterator end() const {
    return !itemsBase.size
               ? 0
               : static_cast<BGSInventoryItem *>(items.data) + itemsBase.size;
  }
};

class TESContainer;
struct ContainerItemVisitor {
  BGSInventoryItem *pScratch;
  void *pFunctor;
};
extern void TESContainer_ForEachContainerObject_2(TESContainer *self,
                          ContainerItemVisitor &arVisitor) throw();

class TESObjectREFR {
public:
  void *methods;
  char referenceData[0xf8 - 8];
  BGSInventoryList *pInventoryList;
  TESContainer *TESObjectREFR_HasContainer() const throw();
  template <class F> __forceinline void ForEachInventoryItem(F &aFunctor) const {
    if (BGSInventoryList *list = pInventoryList) {
      BSAutoReadLock guard(&list->lock);
      for (BGSInventoryItem &item : *list)
        aFunctor(item);
    } else if (TESContainer *container = TESObjectREFR_HasContainer()) {
      ContainerItemVisitor visitor = {&BGSInventoryItem::GetScratchItem(),
                                      &aFunctor};
      TESContainer_ForEachContainerObject_2(container, visitor);
    }
  }
};

class TESObjectWEAP : public TESBoundObject {
public:
  char weaponData[0x200 - 0x20];
  TESAmmo *pAmmo;
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class TESObjectWEAP_InstanceData : public TBO_InstanceData {
public:
  char instanceData[0x68 - 0x10];
  TESAmmo *pAmmo;
};

template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  TBO_InstanceData *pInstanceData;
  ~BGSObjectInstanceT() {
    TBO_InstanceData *p = pInstanceData;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
  TESAmmo *GetAmmo() const {
    return pInstanceData
               ? static_cast<TESObjectWEAP_InstanceData *>(pInstanceData)->pAmmo
               : pObject->pAmmo;
  }
};

class BGSEquipIndex {
public:
  unsigned uiIndex;
};
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern TESAmmo *DAT_1458e3258;

class Actor : public TESObjectREFR {
public:
  BGSObjectInstanceT<TESObjectWEAP>
  GetCurrentWeapon(BGSEquipIndex aEquipIndex) const throw();
  void SetCurrentAmmoCount(BGSEquipIndex aEquipIndex,
                           unsigned auiCount) throw();
};

class PlayerCharacter : public Actor {
public:
  char playerData[0xd80 - 0x100];
  TESObjectREFR *pAmmoContainer;
  void UpdateLoadedAmmoRefCount();
};

struct LoadedAmmoCounter {
  const unsigned &evalidFormType;
  unsigned &uiammoCount;
  void operator()(const BGSInventoryItem &arItem) const {
    if (arItem.object && arItem.object->formType == evalidFormType)
      uiammoCount += arItem.SumStackCounts();
  }
};

// src: PC_PDB_2019 0x140eba8c0
void PlayerCharacter::UpdateLoadedAmmoRefCount() {
  BGSObjectInstanceT<TESObjectWEAP> weapon = GetCurrentWeapon(BGSEquipIndex_DEFAULT);
  if (weapon.pObject) {
    TESAmmo *pAmmo = weapon.GetAmmo();
    if (TESAmmo::GetReloadsWithAmmoRef(pAmmo) && pAmmoContainer) {
      unsigned evalidFormType = pAmmo == DAT_1458e3258 ? 0x23 : 0x30;
      unsigned uiammoCount = 0;
      LoadedAmmoCounter counter = {evalidFormType, uiammoCount};
      pAmmoContainer->ForEachInventoryItem(counter);
      SetCurrentAmmoCount(BGSEquipIndex_DEFAULT, uiammoCount);
    }
  }
}
}   // namespace f4m_140eba8c0

// @f4 0x140ebac90
// PlayerCharacter::RemovePlayerLight   playercharacter.cpp:16697
namespace f4m_140ebaca0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

class NiLight : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& o) : m_pObject(o.m_pObject) { if (m_pObject) _InterlockedIncrement(&m_pObject->m_uiRefCount); }
    ~NiPointer() { if (m_pObject && _InterlockedDecrement(&m_pObject->m_uiRefCount) == 0) m_pObject->DeleteThis(); }
    bool operator==(const NiPointer& o) const { return m_pObject == o.m_pObject; }
    T* m_pObject;
};

template <class A, class B>
struct BSTTuple {
    BSTTuple(const A& a, const B& b) : first(a), second(b) {}
    bool operator==(const BSTTuple& o) const { return first == o.first && second == o.second; }
    A first;
    B second;
};

template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    void BSTArray_Remove(uint32_t index, uint32_t count);
    uint32_t Find(const T& item) const {
        uint32_t idx = 0xffffffff;
        for (uint32_t i = 0; i < size && idx == 0xffffffff; ++i) {
            if (((T*)data)[i] == item)
                idx = i;
        }
        return idx;
    }
};

class PlayerCharacter {
public:
    void RemovePlayerLight(const NiPointer<NiLight>& aspLight, bool abFirstPerson);
    char pad000[0x7b0];
    BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator> PlayerLights;
};

// src: PC_PDB_2019 0x140ebaca0
void PlayerCharacter::RemovePlayerLight(const NiPointer<NiLight>& aspLight, bool abFirstPerson)
{
    NiLight* light = aspLight.m_pObject;
    if (light)
        _InterlockedIncrement(&light->m_uiRefCount);
    BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>* arr = &PlayerLights;
    uint32_t idx = 0xffffffff;
    for (uint32_t i = 0; i < arr->size && idx == 0xffffffff; ++i) {
        BSTTuple<NiPointer<NiLight>, bool>* e = (BSTTuple<NiPointer<NiLight>, bool>*)arr->data + i;
        if (e->first.m_pObject == light && e->second == abFirstPerson)
            idx = i;
    }
    if (idx != 0xffffffff)
        arr->BSTArray_Remove(idx, 1);
    if (light && _InterlockedDecrement(&light->m_uiRefCount) == 0)
        light->DeleteThis();
}
}   // namespace f4m_140ebaca0

// @f4 0x140ebaed0
// PlayerCharacter::KillImpl   playercharacter.cpp:6663
#pragma push_macro("V1")
#pragma push_macro("V10")
namespace f4m_140ebaee0 {
extern unsigned int BSUntypedPointerHandle_hNull;
extern unsigned char bImmortalMode;
extern int DAT_143795c60;
extern unsigned char DAT_143795de0;

template <int Bits, int Age> class BSUntypedPointerHandle {
public:
    unsigned int value;
    BSUntypedPointerHandle() : value(BSUntypedPointerHandle_hNull) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};

class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T *apPtr);
};

struct BGSActorEvent {
    BSPointerHandle<class Actor> hActor;
};
struct BGSActorDeathEvent : public BGSActorEvent {
    BSPointerHandle<class Actor> hAttacker;
    float fDamage;
};

template <class Event> class BSTEventSource {
public:
    void Notify(const Event &arEvent);
};

#define V1(n) virtual void v##n();
#define V10(n) V1(n##0) V1(n##1) V1(n##2) V1(n##3) V1(n##4) V1(n##5) V1(n##6) V1(n##7) V1(n##8) V1(n##9)

class Actor {
public:
    V10(0) V10(1) V10(2) V10(3) V10(4) V10(5) V10(6) V10(7) V10(8) V10(9)
    V10(10) V10(11) V10(12) V10(13) V10(14) V10(15) V10(16) V10(17) V10(18)
    V1(190) V1(191)
    virtual bool v192(bool abValue);
    char pad008[0x20];
    unsigned int uiRefCount;
    char pad02c[0x410];
    unsigned int uiFlags;
    char pad440[0x80];
    void SetKillQueued(bool abValue);
    bool IsDeferredKill();
    bool QKillFlag() const { return ((uiFlags >> 18) & 1) != 0; }
protected:
    virtual void KillImpl(Actor *apAttacker, float afDamage, bool abSendEvent, bool abRagdollInstant);
};

class VATS {
public:
    void QuitVATSPlayback(bool abForceQuit, bool abFinishCommandPlayback, bool abForceQuitNow);
};
extern VATS *DAT_1458e2a30;
extern class PlayerCharacter *pPlayer_f;

namespace Workshop {
bool QEnabled();
}
class WorkshopMenu {
public:
    static void CloseWorkshop(bool aAllowReentry);
};

class PlayerCharacter : public Actor {
public:
    char pad4c0[0x520 - 0x4c0];
    BSTEventSource<BGSActorDeathEvent> DeathEventSource;
protected:
    virtual void KillImpl(Actor *apAttacker, float afDamage, bool abSendEvent, bool abRagdollInstant);
};

static __forceinline BSPointerHandle<Actor> GetHandle(Actor *apRef)
{
    if (apRef && (apRef->uiRefCount & 0x3ff) == 0)
        return BSPointerHandle<Actor>();
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apRef);
}

static __forceinline int GetLevel()
{
    int iLevel = DAT_143795c60;
    if (iLevel > 6)
        iLevel = 6;
    if (iLevel < 0)
        iLevel = 0;
    if (iLevel >= 5)
        iLevel = 5 + (DAT_143795de0 != 0);
    return iLevel;
}

// src: PC_PDB_2019 0x140ebaee0
void PlayerCharacter::KillImpl(Actor *apAttacker, float afDamage, bool abSendEvent, bool abRagdollInstant)
{
    SetKillQueued(false);
    if (!v192(false)) {
        if (!bImmortalMode || (pPlayer_f && GetLevel() == 6)) {
            if (!QKillFlag() && !IsDeferredKill()) {
                unsigned int uiAttacker = GetHandle(apAttacker).value;
                unsigned int uiActor = GetHandle(this).value;
                BGSActorDeathEvent event;
                event.hActor.value = uiActor;
                event.hAttacker.value = uiAttacker;
                event.fDamage = afDamage;
                DeathEventSource.Notify(event);
            }
            DAT_1458e2a30->QuitVATSPlayback(false, false, false);
            if (Workshop::QEnabled())
                WorkshopMenu::CloseWorkshop(false);
            Actor::KillImpl(apAttacker, afDamage, abSendEvent, abRagdollInstant);
        }
    }
}
}   // namespace f4m_140ebaee0
#pragma pop_macro("V1")
#pragma pop_macro("V10")

// @f4 0x140ebb790
// PlayerCharacter::CreateMovementController   playercharacter.cpp:10815
namespace f4m_140ebb7a0 {
extern "C" void Actor_CreateMovementController(void* self);
extern "C" void* Actor_QMovementControllerNPC(void* self);
extern "C" void MovementControllerNPC_OnMoveToHigh(void* state);
extern "C" void MovementControllerNPC_SetControlsDriven(void* state);
extern "C" void* IMovementPlayerControlsFilter_TypeString;

extern "C" void PlayerCharacter_CreateMovementController(void* self)
{
    Actor_CreateMovementController(self);
    if (*reinterpret_cast<void**>(Actor_QMovementControllerNPC(self)) != nullptr) {
        MovementControllerNPC_OnMoveToHigh(*reinterpret_cast<void**>(Actor_QMovementControllerNPC(self)));
        void* state = *reinterpret_cast<void**>(Actor_QMovementControllerNPC(self));
        MovementControllerNPC_SetControlsDriven(state);
        void* rdi;
        if (self != nullptr) {
            rdi = reinterpret_cast<uint8_t*>(self) + 0x4c0;
        } else {
            rdi = nullptr;
        }
        void* obj = *reinterpret_cast<void**>(Actor_QMovementControllerNPC(self));
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*, void*)>(vtbl[1])(obj, &IMovementPlayerControlsFilter_TypeString, rdi);
    }
}
}   // namespace f4m_140ebb7a0

// @f4 0x140ebc070
// PlayerCharacter::ProcessEvent   playercharacter.cpp:12514
namespace f4m_140ebc080 {
// A form reference: the form pointer and whether the reference is transient.
struct FormRef {
    void* form;
    bool transient;
};

// The player character.  Only the field used by this function is modelled.
struct PlayerCharacter {
    char padding[0x190];
};

// Two flags carried in the lookup request.
struct QueryFlags {
    bool includeInactive;
    bool includeDisabled;
};

extern "C" {
void* InterfaceStrings_QLoadingMenu();
void AIProcess_SetAllowForceReadyWeapon(void* target, bool value);
void* InterfaceStrings_QTweenMenu();
void* InterfaceStrings_QContainerMenu(void* form);
void* BSTGlobalEvent_EventSource_ctor_2(void* storage, void* source);
void BSTEventSource_Notify_38(void* target, const void* message);
}

extern void* DAT_1458d42c0;
extern void* DAT_1458cec18;
extern char DAT_1458d42d0;

// PlayerCharacter, virtual function slot 1.  src: RTTI
int PlayerCharacter_ProcessEvent(PlayerCharacter* self, FormRef* ref)
{
    void* found = InterfaceStrings_QLoadingMenu();
    if (ref->form == *(void**)found) {
        AIProcess_SetAllowForceReadyWeapon(*(void**)((char*)self - 0x190), !ref->transient);
        return 0;
    }

    void* candidate = InterfaceStrings_QTweenMenu();
    if (ref->form != *(void**)candidate) {
        if (ref->form != *(void**)InterfaceStrings_QContainerMenu(*(void**)candidate))
            return 0;
    }
    if (ref->transient)
        return 0;

    void* service = DAT_1458d42c0;
    QueryFlags flags = { true, true };
    if (!service) {
        service = BSTGlobalEvent_EventSource_ctor_2(&DAT_1458d42d0, (char*)DAT_1458cec18 + 0x10);
        DAT_1458d42c0 = service;
    }
    BSTEventSource_Notify_38((char*)service + 0x10, &flags);
    return 0;
}
}   // namespace f4m_140ebc080

// @f4 0x140ebc5c0
// PlayerCharacter::ProcessEvent   playercharacter.cpp:15298
namespace f4m_140ebc5d0 {
// src: modding community (BSIntrusiveRefCounted: the reference count at +8; the last release deletes it)
class PlayerResultRefCounted {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0: the scalar deleting destructor (1 frees the memory)

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: the value BGSObjectInstance_ctor builds (a reference held at +8)
struct PlayerTargetValue {
    void* unk00;                        // 00
    PlayerResultRefCounted* owner;      // 08 (holds a reference)

    ~PlayerTargetValue() throw()
    {
        PlayerResultRefCounted* released = owner;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeletingDestructor(1);
        }
    }
};

// src: reasoned layout from this function: the event (a 16-bit kind first, the object at +8)
struct PlayerTargetEvent {
    uint16_t kind;      // 00
    uint8_t unk02[6];
    void* object;       // 08
};

// src: RTTI (PlayerCharacter's event-sink base at +0x40); fields from this function
struct PlayerCharacterTargetView {
    uint8_t unk000[0xd60];
    void* target;   // D60 (the object waited for)
};

class PlayerTargetManager;
class PlayerCharacterActorView;
extern PlayerTargetManager* DAT_1459d75c8;  // the manager told about the target
void BGSObjectInstance_ctor(PlayerTargetValue* value, void* object, uint32_t flags) throw();  // builds the value for the object
void ActorEquipManager_EquipObject(PlayerTargetManager* manager, PlayerCharacterActorView* player, PlayerTargetValue* value, void* a,
                   uint32_t b, void* c, bool d, bool e, bool f, bool g, bool h) throw();  // hands it to the manager
int32_t Actor_ProcessEvent(PlayerCharacterTargetView* sink, PlayerTargetEvent* event, void* source);  // the base class's handler

// src: RTTI (slot 1 of PlayerCharacter's vtable for its event-sink base at +0x40); the function's name is not known.
// When a kind-2 event names the object at +0xD60, hands that object to DAT_1459d75c8 and clears +0xD60; then
// passes the event to the base handler.
int32_t PlayerCharacter_ProcessEvent_5(PlayerCharacterTargetView* sink, PlayerTargetEvent* event, void* source)
{
    if (sink->target && event->kind == 2 && event->object == sink->target) {
        {
            PlayerTargetValue value;
            BGSObjectInstance_ctor(&value, sink->target, 0);
            ActorEquipManager_EquipObject(DAT_1459d75c8, reinterpret_cast<PlayerCharacterActorView*>(reinterpret_cast<char*>(sink) - 0x40),
                          &value, 0, 1, 0, false, false, true, false, false);
        }
        sink->target = 0;
    }
    return Actor_ProcessEvent(sink, event, source);
}
}   // namespace f4m_140ebc5d0

// @f4 0x140ebd130
// PlayerCharacter::PositionPlayerExterior   playercharacter.cpp:2316
namespace f4m_140ebd140 {
class BGSLocation {
public:
    void LoadLocation();
    void UnloadLocation();

    unsigned char locationData[0x108];
    volatile int loadCount;
};

class TESObjectCELL {
public:
    BGSLocation* GetLocation();
};

class TESWorldSpace {
public:
    TESObjectCELL* GetCellFromKey(unsigned int key) const;
    BGSLocation* GetLocationForWorldCoord(const NiPoint3& position) const;
    TESObjectCELL* LoadCell(int x, int y);
};

class TESDataHandler {
public:
    TESObjectCELL* NewCell(const char* editorID, int x, int y, TESWorldSpace* worldSpace);
};

class TES {
public:
    void CancelMasterFileLoads();
    void ResumeMasterFileLoads();
};

class PlayerCharacter {
public:
    void ClearCellsIfTargetNotLoaded(TESObjectCELL* cell, TESWorldSpace* worldSpace);

protected:
    void PositionPlayer(const NiPoint3& position, const NiPoint3& rotation, TESObjectCELL* cell, bool resetWeather);
    void PositionPlayerExterior(const NiPoint3& position, const NiPoint3& rotation, TESWorldSpace* worldSpace,
                                bool resetWeather);
};

class BGSEncounterZone;
void* ResolveCachedOrCreatedData(void* owner);
extern "C" void SetZoneAttachDetachTimes_f(BGSEncounterZone* zone);
extern "C" TES* tes_f;
extern "C" TESDataHandler* DAT_1458cf080;
extern "C" PlayerCharacter* pPlayer_f;
inline float FloorCoordinate(float coordinate)
{
    const float integral = static_cast<float>(static_cast<int>(coordinate));
    return coordinate - integral >= 0.0f ? integral : integral - 1.0f;
}

// src: PC_PDB_2019 0x140ebd140
void PlayerCharacter::PositionPlayerExterior(const NiPoint3& position, const NiPoint3& rotation,
                                             TESWorldSpace* worldSpace, bool resetWeather)
{
    if (!worldSpace)
        return;

    tes_f->CancelMasterFileLoads();
    const int x = static_cast<int>(FloorCoordinate(position.x)) >> 12;
    const int y = static_cast<int>(FloorCoordinate(position.y)) >> 12;
    const unsigned int key = (static_cast<unsigned int>(static_cast<short>(x)) << 16) | static_cast<unsigned short>(y);
    TESObjectCELL* cell = worldSpace->GetCellFromKey(key);
    BGSLocation* location = cell ? cell->GetLocation() : worldSpace->GetLocationForWorldCoord(position);
    if (location && location->loadCount > 0)
        location->LoadLocation();
    else
        location = 0;

    SetZoneAttachDetachTimes_f(static_cast<BGSEncounterZone*>(ResolveCachedOrCreatedData(worldSpace)));
    ClearCellsIfTargetNotLoaded(cell, worldSpace);
    if (!cell) {
        cell = worldSpace->LoadCell(x, y);
        if (!cell)
            cell = DAT_1458cf080->NewCell(0, x, y, worldSpace);
    }

    if (location)
        location->UnloadLocation();
    tes_f->ResumeMasterFileLoads();
    if (cell)
        pPlayer_f->PositionPlayer(position, rotation, cell, resetWeather);
}
}   // namespace f4m_140ebd140

// @f4 0x140ebf3e0
// PlayerCharacter::SetWeaponMagicDrawn   playercharacter.cpp:5450
namespace f4m_140ebf3f0 {
// src: modding community (ObjectRefHandle: a 32-bit handle, returned through the caller's buffer)
struct PlayerSlotHandle {
    uint32_t value;

    PlayerSlotHandle(const PlayerSlotHandle& other) : value(other.value) {}
};

// src: reasoned layout from this function: a global holding a handle at +0x64 and a byte at +0x1A6
struct PlayerSlotTracker {
    uint8_t unk000[0x64];
    uint32_t handle;   // 64
    uint8_t unk068[0x1a6 - 0x68];
    bool flag1A6;      // 1A6
};

extern PlayerSlotTracker* DAT_1458ceb28;

// src: RTTI (.?AVPlayerCharacter@@); the two handle getters used here
class PlayerSlotCharacter {
public:
    PlayerSlotHandle Actor_GetActorHandle();
    PlayerSlotHandle Actor_GetMountHandle();
};

// src: RTTI (PlayerCharacter, its base at +0x128); fields from this function
struct PlayerSlotBaseView {
    uint8_t unk000[0xb98];
    float unkB98;  // B98 (reset to -FLT_MAX)
};

void Actor_SetWeaponMagicDrawn(PlayerSlotBaseView* base, bool flag);  // the base class's version of this slot

// src: RTTI (slot 33 of PlayerCharacter's vtable for its base at +0x128); the function's name is not known. When one
// of the player's two handles is the tracker's, sets the tracker's byte (the first handle stores the inverse of the
// flag, the second stores true); then resets +0xB98 and runs the base slot.
void PlayerCharacter_SetWeaponMagicDrawn(PlayerSlotBaseView* base, bool flag)
{
    PlayerSlotCharacter* player = reinterpret_cast<PlayerSlotCharacter*>(reinterpret_cast<char*>(base) - 0x128);
    PlayerSlotTracker* tracker = DAT_1458ceb28;
    if (player->Actor_GetActorHandle().value == tracker->handle) {
        DAT_1458ceb28->flag1A6 = !flag;
    } else {
        tracker = DAT_1458ceb28;
        if (player->Actor_GetMountHandle().value == tracker->handle) {
            DAT_1458ceb28->flag1A6 = true;
        }
    }
    base->unkB98 = -FLT_MAX;
    Actor_SetWeaponMagicDrawn(base, flag);
}
}   // namespace f4m_140ebf3f0

// @f4 0x140ebf750
// PlayerCharacter::ConstructAnimationGraph   playercharacter.cpp:5511
namespace f4m_140ebf760 {
class MemoryManager;
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: modding community (NiRefObject: the reference count at +8; slot 0 the scalar deleting destructor)
class PlayerCreatedObject {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0 (1 frees the memory)

    volatile long refCount;  // 08
};

// src: modding community (NiPointer: holds one reference)
struct PlayerCreatedPointer {
    PlayerCreatedObject* object;

    PlayerCreatedPointer& operator=(PlayerCreatedObject* other) throw()
    {
        PlayerCreatedObject* old = object;
        if (other != old) {
            if (other) {
                _InterlockedIncrement(&other->refCount);
            }
            object = other;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeletingDestructor(1);
            }
        }
        return *this;
    }
};

class PlayerCharacterCreateView;
PlayerCreatedObject* BShkbAnimationGraph_ctor(void* memory, PlayerCharacterCreateView* player, uint32_t flags);  // the object's constructor; returns it

// src: RTTI (slot 7 of PlayerCharacter's vtable for its base at +0x48); the function's name is not known. Makes a new
// 0x3D0-byte object for the player on the engine heap (16-byte aligned), stores it in the pointer and says whether it
// is set.
bool PlayerCharacter_ConstructAnimationGraph(void* base, PlayerCreatedPointer* result)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x3d0, 0x10, true);
    PlayerCreatedObject* object = memory ? BShkbAnimationGraph_ctor(memory, reinterpret_cast<PlayerCharacterCreateView*>(reinterpret_cast<char*>(base) - 0x48), 0) : 0;
    *result = object;
    return result->object != 0;
}
}   // namespace f4m_140ebf760

// @f4 0x140ebfe60
// PlayerCharacter::PostCreateAnimationGraphManager   playercharacter.cpp:5558
namespace f4m_140ebfe70 {
struct BSAnimationGraphEvent;
struct BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
template <class Event> class BSTEventSource;
enum BSEventNotifyControl : int;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) = 0;
};

template <class Event>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<Event>* sink);
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

namespace {
struct DisableFootIKFunctor {
    bool disabled;
};
}

namespace AnimationSystemUtils {
template <class Visitor>
struct VisithkbGraphFunctor {
    Visitor& visitor;
};
}

struct BSIntrusiveRefCounted {
    mutable long refCount;
};
class BShkbAnimationGraph;

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    bool SetActiveGraph(unsigned int graphIndex);
    // ForEachAnimationGraph specialization for the foot IK visitor.
    void BSAnimationGraphManager_ForEachAnimationGraph(AnimationSystemUtils::VisithkbGraphFunctor<DisableFootIKFunctor>& visitor);

    unsigned char channelArrays[0x30];
    struct {
        unsigned int capacityAndStorage;
        union {
            BShkbAnimationGraph** heap;
            BShkbAnimationGraph* inlineGraph[1];
        };
        BSTArrayBase elements;
    } spGraphA;
    struct SubManagerArray : BSTArrayHeapAllocator, BSTArrayBase {} spSubManagersA;
    unsigned char eventQueueAndVariableCache[0x58];
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    unsigned int uiActiveGraph;
};

typedef BSTSmartPointer<BSAnimationGraphManager> ManagerPtr;

namespace AnimationSystemUtils {
template <class Event>
bool GetEventSourcePointerFromGraph(const ManagerPtr& manager, unsigned int graphIndex, BSTEventSource<Event>*& source);
}

class ActorMediator : public BSTEventSink<BSAnimationGraphEvent> {};
extern ActorMediator* DAT_145aa4710;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class TESFileArray;
class TESForm : public BaseFormComponent {
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};
class BSHandleRefObject : public NiRefObject {};
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
struct Event;
}
class IAnimationGraphManagerHolder {
protected:
    virtual ~IAnimationGraphManagerHolder();
    virtual void PostCreateAnimationGraphManager(ManagerPtr& manager);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder {
    unsigned char referenceData[0x110 - 0x50];
};
class MagicTarget {
public:
    virtual ~MagicTarget();

private:
    unsigned char targetState[0x10];
};
struct IMovementInterface { virtual ~IMovementInterface(); };
struct IMovementState : IMovementInterface {};
class ActorState : public IMovementState {
    uint32_t stateFlags[2];
};
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent> {
protected:
    virtual void PostCreateAnimationGraphManager(ManagerPtr& manager);

private:
    unsigned char actorData[0x490 - 0x148];
};
class PlayerCharacter : public Actor {
protected:
    virtual void PostCreateAnimationGraphManager(ManagerPtr& manager);

private:
    enum { kKeepThirdPersonGraph = 0x10 };
    unsigned char playerData[0xdfe - sizeof(Actor)];
    uint8_t movementFlags;
};

// src: PC_PDB_2019 0x140ebfe70
void PlayerCharacter::PostCreateAnimationGraphManager(ManagerPtr& manager)
{
    Actor::PostCreateAnimationGraphManager(manager);
    if (manager.get() && manager->spGraphA.elements.size == 2) {
        if (manager->uiActiveGraph == 0 && !(movementFlags & kKeepThirdPersonGraph))
            manager->SetActiveGraph(1);

        const unsigned int inactiveGraph = (manager->uiActiveGraph - 1) & 1;
        DisableFootIKFunctor disableFootIKFunctor;
        {
            BSTEventSource<BSAnimationGraphEvent>* animationEvents = nullptr;
            if (AnimationSystemUtils::GetEventSourcePointerFromGraph(manager, inactiveGraph, animationEvents))
                animationEvents->UnregisterSink(DAT_145aa4710);
        }

        {
            BSTEventSource<BSMovementDataChangedEvent>* movementEvents = nullptr;
            if (AnimationSystemUtils::GetEventSourcePointerFromGraph(manager, inactiveGraph, movementEvents))
                movementEvents->UnregisterSink(this);
        }

        {
            BSTEventSource<BSTransformDeltaEvent>* transformEvents = nullptr;
            if (AnimationSystemUtils::GetEventSourcePointerFromGraph(manager, inactiveGraph, transformEvents))
                transformEvents->UnregisterSink(this);
        }

        {
            disableFootIKFunctor.disabled = manager->uiActiveGraph == 1;
            AnimationSystemUtils::VisithkbGraphFunctor<DisableFootIKFunctor> visitor = { disableFootIKFunctor };
            manager->BSAnimationGraphManager_ForEachAnimationGraph(visitor);
        }
    }
}
}   // namespace f4m_140ebfe70

// @f4 0x140ebff90
// PlayerCharacter::PopulateGraphNodesToTarget   playercharacter.cpp:5734
namespace f4m_140ebffa0 {
struct RefCounted_140ebffa0 {
    void* unk00;
    long refCount;
};

struct Owner_140ebffa0 {
    uint8_t unk00[0xb30];
    RefCounted_140ebffa0* target;
};

struct ScrapArray_140ebffa0 {
    uint8_t unk00[0x10];
    uint32_t count;
    uint32_t unk14;
    void* unk18;
};

struct Functor_140ebffa0 {
    void* unk00;
    ScrapArray_140ebffa0* allocator;
};

extern char DAT_142c49db8;

void BSTArrayBase_SetAllocSize(void* array, Functor_140ebffa0* functor, uint32_t count, uint32_t mode, uint32_t itemSize);
bool TESObjectREFR_PopulateGraphNodesToTarget(Owner_140ebffa0* owner, ScrapArray_140ebffa0* array);
void BSTArray_Add_2(ScrapArray_140ebffa0* array, RefCounted_140ebffa0** target);

bool PlayerCharacter_PopulateGraphNodesToTarget(Owner_140ebffa0* owner, ScrapArray_140ebffa0* array)
{
    uint32_t count = array->count;
    Functor_140ebffa0 functor = { &DAT_142c49db8, array };
    BSTArrayBase_SetAllocSize(&array->unk18, &functor, count, 2, 8);
    bool ok = TESObjectREFR_PopulateGraphNodesToTarget(owner, array);
    RefCounted_140ebffa0* target = owner->target;
    if (!target)
        return ok;
    _InterlockedIncrement(&target->refCount);
    RefCounted_140ebffa0* savedTarget = target;
    BSTArray_Add_2(array, &savedTarget);
    return true;
}
}   // namespace f4m_140ebffa0

// @f4 0x140ec02d0
// PlayerCharacter::PreLoadAnimationGraphManager   playercharacter.cpp:5802
namespace f4m_140ec02e0 {
// src: RTTI (.?AVPlayerCharacter@@); slot 139 takes a bool and returns an object (non-null tested)
class PlayerCharacterEventView {
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void* v139(bool flag);
};

// src: reasoned layout from this function: the event (its kind at +0x50, a 0/1 value at +0xD8)
struct PlayerEventData {
    uint8_t unk00[0x50];
    uint32_t kind;     // 50
    uint8_t unk54[0x84];
    uint32_t value;    // D8
};

// src: RTTI (PlayerCharacter's event-sink base at +0x48); fields from this function
struct PlayerCharacterSinkView {
    uint8_t unk000[0xdb6];
    uint8_t flagsDB6;   // DB6 (bit 4)
};

class PlayerCamera;
extern PlayerCamera* DAT_1458ceb28;                              // the player camera (modding community: PlayerCamera singleton)
bool PlayerCamera_QCameraEquals(PlayerCamera* camera, bool flag);             // a camera state query
void PlayerCharacter_DoShow1stPerson(PlayerCharacterEventView* player, bool value);  // applies it to the player
void PlayerCharacter_SwitchBehaviorGraph(PlayerCharacterEventView* player);             // the update when the event's value differs
int32_t Actor_PreLoadAnimationGraphManager(PlayerCharacterSinkView* sink, PlayerEventData** event);  // the base class's handler

// src: RTTI (slot 24 of PlayerCharacter's vtable for its base at +0x48); the function's name is not known. Updates the
// player from the camera when slot 139 gives an object, updates it again when a kind-2 event's value differs from
// the inverse of bit 4 at +0xDB6, then passes the event to the base handler.
int32_t PlayerCharacter_PreLoadAnimationGraphManager(PlayerCharacterSinkView* sink, PlayerEventData** event)
{
    PlayerCharacterEventView* player = reinterpret_cast<PlayerCharacterEventView*>(reinterpret_cast<char*>(sink) - 0x48);
    if (player->v139(true)) {
        PlayerCharacter_DoShow1stPerson(player, PlayerCamera_QCameraEquals(DAT_1458ceb28, false));
    }
    PlayerEventData* data = *event;
    if (data && data->kind == 2 && (~(sink->flagsDB6 >> 4) & 1) != data->value) {
        PlayerCharacter_SwitchBehaviorGraph(player);
    }
    return Actor_PreLoadAnimationGraphManager(sink, event);
}
}   // namespace f4m_140ec02e0

// @f4 0x140ec0580
// PlayerCharacter::GetBehaviorRootNameReplacement   playercharacter.cpp:5840
namespace f4m_140ec0590 {
struct StringBuffer {
    char inlineBuffer[0x100];
    uint64_t field_100;
    char* heapData;
    uint32_t length;
    uint32_t capacity;
    char field_118[8];
};

struct PathOwner;

struct PlayerCharacter {
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual bool HasOverridePath();
};

extern bool Actor_GetBehaviorRootNameReplacement(PlayerCharacter* player, BSFixedString* result);
extern PathOwner* BGSAnimationSystemUtils_GetProjectForActor(PlayerCharacter* player);
extern void BSFixedString_ctor(BSFixedString* string);
extern bool AnimationSystemUtils_GetPotentialFirstPersonProject(PathOwner* owner, BSFixedString* path);
extern const char* BSFixedString_QString(BSFixedString* string);
extern void FilePathUtilities_SplitPath(const char* source, StringBuffer* first, StringBuffer* second);
extern bool AnimationSystemUtils_GetRootBehaviorFilenameFromProject(const char* first, const char* second, StringBuffer* output);
extern void BSFixedString_op_shift_left(BSFixedString* string, const char* text);
extern void BSFixedString_dtor(BSFixedString* string);

bool PlayerCharacter_GetBehaviorRootNameReplacement(PlayerCharacter* player, BSFixedString* result) {
    bool resolved = false;
    if (player->HasOverridePath())
        return Actor_GetBehaviorRootNameReplacement(player, result);
    PathOwner* owner = BGSAnimationSystemUtils_GetProjectForActor(player);
    BSFixedString path;
    BSFixedString_ctor(&path);
    if (AnimationSystemUtils_GetPotentialFirstPersonProject(owner, &path)) {
        StringBuffer directory;
        directory.heapData = 0;
        directory.length = 0;
        StringBuffer name;
        name.heapData = 0;
        name.length = 0;
        StringBuffer output;
        output.heapData = 0;
        output.length = 0;
        FilePathUtilities_SplitPath(BSFixedString_QString(&path), &directory, &name);
        if (AnimationSystemUtils_GetRootBehaviorFilenameFromProject(directory.heapData ? directory.heapData : "", name.heapData ? name.heapData : "", &output)) {
            BSFixedString_op_shift_left(result, output.heapData ? output.heapData : "");
            resolved = true;
        }
    }
    BSFixedString_dtor(&path);
    return resolved;
}
}   // namespace f4m_140ec0590

// @f4 0x140ec06c0
// PlayerCharacter::GetBehaviorRootData   playercharacter.cpp:5865
namespace f4m_140ec06d0 {
// addr: 0x140ec06d0
// src: reasoned, PC_PDB_2019 0x140ec06d0
// PlayerCharacter::GetBehaviorRootData
//
// Collects the actor's behavior roots, then (for active roots only) drops
// those that do not belong to the current first or third person view.

// One behavior graph root, 0x20 bytes.
struct BGSBehaviorRootData_140ec06d0
{
    void* pGraph;               // 00
    void* pRoot;                // 08
    void* pGraphManager;        // 10
    bool bFirstPerson;          // 18
};

// Scrap array of behavior roots: allocator block followed by the element count.
class BehaviorRootArray_140ec06d0
{
public:
    class iterator_140ec06d0
    {
    public:
        iterator_140ec06d0(BehaviorRootArray_140ec06d0& arArray, uint32_t auiIndex) : pItem(arArray.uiSize == 0 ? 0 : arArray.pData + auiIndex) {}
        ~iterator_140ec06d0() {}

        bool operator!=(const iterator_140ec06d0& arRHS) const { return pItem != arRHS.pItem; }
        iterator_140ec06d0& operator++() { ++pItem; return *this; }
        BGSBehaviorRootData_140ec06d0* operator->() const { return pItem; }

        BGSBehaviorRootData_140ec06d0* pItem;
    };

    // BSTArray::Remove
    void BSTArray_Remove_2(uint32_t auiIndex, uint32_t auiCount);

    void* pScrapHeap;                       // 00
    BGSBehaviorRootData_140ec06d0* pData;   // 08
    uint32_t uiCapacity;                    // 10
    uint32_t uiPad14;                       // 14
    uint32_t uiSize;                        // 18
};

class Actor_140ec06d0
{
public:
    virtual ~Actor_140ec06d0();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual bool IsInThirdPerson() const;   // 142
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();

    // Actor::GetBehaviorRootData
    bool Actor_GetBehaviorRootData(bool abOnlyCollectActiveRoots, BehaviorRootArray_140ec06d0& arBehaviorRootA) const;
};

class PlayerCharacter_140ec06d0 : public Actor_140ec06d0
{
public:
    bool PlayerCharacter_GetBehaviorRootData(bool abOnlyCollectActiveRoots, BehaviorRootArray_140ec06d0& arBehaviorRootA) const;
};

bool PlayerCharacter_140ec06d0::PlayerCharacter_GetBehaviorRootData(bool abOnlyCollectActiveRoots, BehaviorRootArray_140ec06d0& arBehaviorRootA) const
{
    bool bResult = Actor_140ec06d0::Actor_GetBehaviorRootData(abOnlyCollectActiveRoots, arBehaviorRootA);
    if (bResult && abOnlyCollectActiveRoots)
    {
        BehaviorRootArray_140ec06d0::iterator_140ec06d0 iter(arBehaviorRootA, 0);
        while (abOnlyCollectActiveRoots && iter != BehaviorRootArray_140ec06d0::iterator_140ec06d0(arBehaviorRootA, arBehaviorRootA.uiSize))
        {
            if (iter->bFirstPerson != !IsInThirdPerson())
            {
                uint32_t uiIndex = (uint32_t)(iter.pItem - arBehaviorRootA.pData);
                arBehaviorRootA.BSTArray_Remove_2(uiIndex, 1);
                iter = BehaviorRootArray_140ec06d0::iterator_140ec06d0(arBehaviorRootA, uiIndex);
            }
            else
            {
                ++iter;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_140ec06d0

// @f4 0x140ec0ab0
// PlayerCharacter::EffectAdded   playercharacter.cpp:15497
namespace f4m_140ec0ac0 {
extern "C" void SendHUDMessage_ShowHUDMessage(void* self, uint32_t a, uint8_t b, uint8_t c);
extern "C" void Actor_EffectAdded(void* self, void* obj);
extern "C" void* PlayerActiveEffectChanged_QEventSource();
extern "C" void BSTEventSource_Notify_35(void* self, void* holder);

extern "C" uint32_t DAT_145ac8b28;
extern "C" uint32_t hlastPoisoner;
extern "C" uint32_t BSUntypedPointerHandle_hNull;
extern "C" void* DAT_1437320f8;

struct Cls_140ec0ac0 {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct RefCounted_140ec0ac0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Holder_140ec0ac0 {
    void* ptr;
    uint32_t flag;
};

extern "C" void PlayerCharacter_EffectAdded(void* self, Cls_140ec0ac0* obj)
{
    if (obj != nullptr) {
        void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x48);
        if (p != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(p);
            bool r = reinterpret_cast<bool(*)(void*)>(vtbl[0x75])(p);
            if (r) {
                uint32_t eax;
                if ((DAT_145ac8b28 & 1U) == 0) {
                    DAT_145ac8b28 |= 1U;
                    hlastPoisoner = BSUntypedPointerHandle_hNull;
                    eax = BSUntypedPointerHandle_hNull;
                } else {
                    eax = hlastPoisoner;
                }
                if (eax != obj->unk38) {
                    SendHUDMessage_ShowHUDMessage(DAT_1437320f8, 0, 1, 1);
                    hlastPoisoner = obj->unk38;
                }
            }
        }
    }

    Actor_EffectAdded(self, obj);

    Holder_140ec0ac0 holder;
    holder.ptr = obj;
    if (obj != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<RefCounted_140ec0ac0*>(obj)->refCount);
    }
    holder.flag = 0;
    void* q = PlayerActiveEffectChanged_QEventSource();
    BSTEventSource_Notify_35(q, &holder);

    void* rc = holder.ptr;
    if (rc != nullptr) {
        if (_InterlockedDecrement(&reinterpret_cast<RefCounted_140ec0ac0*>(rc)->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0])(rc, 1);
        }
    }
}
}   // namespace f4m_140ec0ac0

// @f4 0x140ec1100
// PlayerCharacter::SetInIronSightsImpl   playercharacter.cpp:15625
namespace f4m_140ec1110 {
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  long refCount;
};
class TESObjectWEAP {
public:
  class InstanceData : public TBO_InstanceData {
  public:
    char instanceData[0x110 - 0x10];
    unsigned uiFlags;
    char combatData[0x137 - 0x114];
    char eType;
    bool IsFlagSet(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
  };
  char formData[0x198];
  InstanceData WeaponData;
};
template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  TESObjectWEAP::InstanceData *pInstanceData;
  bool TestFlag(unsigned bit) const {
    return pInstanceData ? pInstanceData->IsFlagSet(bit)
                         : pObject->WeaponData.IsFlagSet(bit);
  }
  ~BGSObjectInstanceT() {
    TBO_InstanceData *p = pInstanceData;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
class BGSEquipIndex {
public:
  unsigned uiIndex;
};
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
class HUDModeType;
namespace InterfaceStrings {
BSFixedString const &QVATSMenu() throw();
}
class UI {
public:
  bool IsVATSMenuOpen() { return GetMenuOpen(InterfaceStrings::QVATSMenu()); }
  bool GetMenuOpen(BSFixedString const &) throw();
};
class PlayerCamera;
class PlayerControls;
class TESObjectREFR {
public:
  virtual ~TESObjectREFR() throw();
  char referenceData[0x128 - 8];
};
class ActorState {
public:
  virtual bool SetInIronSightsImpl(bool abSighted) throw();
  unsigned movementState;
  unsigned : 14;
  unsigned nGunState : 4;
  bool IsInIronSights() const { return (nGunState == 6 || nGunState == 8); }
};
class Actor : public TESObjectREFR, public ActorState {
protected:
  virtual bool SetInIronSightsImpl(bool) throw();

public:
  void StopSprinting() throw();
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const
      throw();
  bool PerformAction(unsigned, TESObjectREFR *) throw();
};
class PlayerCharacter : public Actor {
public:
  char actorAndPlayerData[0xcd8 - 16];
  unsigned char otherFlags : 3;
  unsigned char sprinting : 1;
  void ToggleSprint() { sprinting = ~sprinting; }

protected:
  virtual bool SetInIronSightsImpl(bool abSighted) throw();

public:
  void EnterIronSights() throw();
  void ExitIronSights() throw();
  void StopIronSightsImageSpace() throw();
};
class VATS {
public:
  char state[0x40];
  unsigned eMode;
};
extern VATS *DAT_1458e2a30;
extern UI *DAT_1458d0898;
extern PlayerCamera *DAT_1458ceb28;
extern PlayerControls *DAT_1459da218;
namespace InterfaceStrings {
BSFixedString const &QScopeMenu() throw();
}
class PlayerCamera {
  friend class PlayerCharacter;
  bool QCameraEquals(unsigned) const throw();
};
enum UI_MESSAGE_TYPE { kUpdate, kShow };
class BSUIMessageData {
public:
  static void SendUIMessage(BSFixedString const &, UI_MESSAGE_TYPE,
                            unsigned) throw();
};
extern bool PlayerControls_GetRightAttackHeld(PlayerControls const *) throw();
namespace ActorUtils {
int GetAttackAction(BGSObjectInstanceT<TESObjectWEAP> const &) throw();
}
class ScopeMenu {
public:
  enum ScopeReason { kEnter, kExit };
  static void PlayIronSightsSound(TESObjectWEAP const &, ScopeReason) throw();
};
namespace HUDMode {
HUDModeType const &QIronSights() throw();
}
extern void SendHUDMessage_PushHudMode(HUDModeType const &) throw();
extern void SendHUDMessage_PopHudMode(HUDModeType const &) throw();

// src: PC_PDB_2019 0x140ec1110
bool PlayerCharacter::SetInIronSightsImpl(bool abSighted) throw() {
  bool changed;
  if (abSighted != IsInIronSights()) {
    if (abSighted && sprinting) {
      StopSprinting();
      ToggleSprint();
    }
    changed = Actor::SetInIronSightsImpl(abSighted);
    if (changed) {
      BGSObjectInstanceT<TESObjectWEAP> weapon =
          GetCurrentWeapon(BGSEquipIndex_DEFAULT);
      bool scoped = weapon.pObject && weapon.TestFlag(21) &&
                    !DAT_1458d0898->IsVATSMenuOpen() &&
                    !DAT_1458ceb28->QCameraEquals(12);
      ScopeMenu::ScopeReason reason =
          abSighted ? ScopeMenu::kEnter : ScopeMenu::kExit;
      if (abSighted && scoped)
        BSUIMessageData::SendUIMessage(InterfaceStrings::QScopeMenu(), kShow,
                                       reason);
      BSUIMessageData::SendUIMessage(InterfaceStrings::QScopeMenu(), kUpdate,
                                     reason);
      if (abSighted && PlayerControls_GetRightAttackHeld(DAT_1459da218) && weapon.pObject &&
          weapon.pObject->WeaponData.eType == 9 && weapon.TestFlag(15))
        PerformAction(ActorUtils::GetAttackAction(weapon), 0);
      if (weapon.pObject)
        ScopeMenu::PlayIronSightsSound(*weapon.pObject, reason);
      if (abSighted) {
        EnterIronSights();
        if (!DAT_1458e2a30->eMode && !DAT_1458ceb28->QCameraEquals(12))
          SendHUDMessage_PushHudMode(HUDMode::QIronSights());
      } else {
        ExitIronSights();
        StopIronSightsImageSpace();
        if (!DAT_1458e2a30->eMode && !DAT_1458ceb28->QCameraEquals(12))
          SendHUDMessage_PopHudMode(HUDMode::QIronSights());
      }
    }
  } else {
    changed = false;
  }
  return changed;
}
}   // namespace f4m_140ec1110

// @f4 0x140ec1390
// PlayerCharacter::SetReloadingImpl   playercharacter.cpp:15678
namespace f4m_140ec13a0 {
// src: modding community (BSIntrusiveRefCounted: the reference count at +8; the last release deletes it)
class PlayerQueryRefCounted {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0: the scalar deleting destructor (1 frees the memory)

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: the item the query finds (a type byte at +0x2CF; 9 is the type this needs)
struct PlayerQueryItem {
    uint8_t unk000[0x2cf];
    uint8_t type;   // 2CF
};

// src: reasoned layout from this function: the query result, the item and a reference held on its owner
struct PlayerQueryResult {
    PlayerQueryItem* item;            // 00
    PlayerQueryRefCounted* owner;     // 08 (holds a reference)

    ~PlayerQueryResult() throw()
    {
        PlayerQueryRefCounted* released = owner;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeletingDestructor(1);
        }
    }
};

class PlayerCharacterQueryView;
class PlayerTutorialManager;
extern uint32_t BGSEquipIndex_DEFAULT;                     // the key the query uses
extern PlayerTutorialManager* DAT_1459da218;       // the manager notified
void Actor_GetCurrentWeapon(PlayerCharacterQueryView* player, PlayerQueryResult* result, uint32_t key) throw();  // runs the query
bool PlayerControls_GetLeftAttackHeld(PlayerTutorialManager* manager) throw();                                         // first state test
bool PlayerControls_GetRightAttackHeld(PlayerTutorialManager* manager) throw();                                         // second state test
uint32_t ActorUtils_GetAttackAction(PlayerQueryResult* result) throw();                                          // the result's message
void PlayerControls_DoAction(PlayerTutorialManager* manager, uint32_t message, uint32_t kind) throw();        // posts a message

// src: RTTI (slot 38 of PlayerCharacter's vtable for its base at +0x128); the function's name is not known. Unless
// the flag is set, runs the query and, for a type-9 item, posts message 0x6E (first state) or the result's message
// (second state) to DAT_1459da218.
void PlayerCharacter_SetReloadingImpl(void* base, bool flag)
{
    PlayerQueryResult result;
    Actor_GetCurrentWeapon(reinterpret_cast<PlayerCharacterQueryView*>(reinterpret_cast<char*>(base) - 0x128), &result, BGSEquipIndex_DEFAULT);
    if (!flag && result.item && result.item->type == 9) {
        if (PlayerControls_GetLeftAttackHeld(DAT_1459da218)) {
            PlayerControls_DoAction(DAT_1459da218, 0x6e, 2);
        } else if (PlayerControls_GetRightAttackHeld(DAT_1459da218)) {
            PlayerTutorialManager* manager = DAT_1459da218;
            PlayerControls_DoAction(manager, ActorUtils_GetAttackAction(&result), 2);
        }
    }
}
}   // namespace f4m_140ec13a0

// @f4 0x140ec1440
// PlayerCharacter::ShowHidePipboyFX   playercharacter.cpp:16020
namespace f4m_140ec1450 {
class NiNode;
class NiAVObject;
template <class T> class NiPointer {
public:
  T *object;
  NiPointer() : object(0) {}
  static T *Acquire(T *ptr) {
    if (ptr)
      ptr->IncRefCount();
    return ptr;
  }
  NiPointer(T *const &ptr) : object(Acquire(ptr)) {}
  ~NiPointer() {
    if (object)
      object->DecRefCount();
  }
  T *get() const { return object; }
};

class NiAVObject : public NiRefObject {
public:
  virtual const class NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
};

class BipedAnim;
struct BIPOBJECT {
  char head[0x30];
  NiAVObject *partClone;
  char tail[0x58 - 0x38];
};

class BipedAnim {
public:
  long refCount;
  char header[0x0c];
  BIPOBJECT object[1];
  void BipedAnim_dtor() throw();
  ~BipedAnim() { BipedAnim_dtor(); }
  static void operator delete(void *storage) {
    MemoryManager::Instance().Deallocate(storage, false);
  }
};

class BipedPtr {
public:
  BipedAnim *pPtr;
  BipedPtr(const BipedPtr &other) : pPtr(other.pPtr) {
    BipedAnim *p = other.pPtr;
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  BipedPtr &operator=(const BipedPtr &other) {
    BipedAnim *const &newPtr = other.pPtr;
    if (newPtr != pPtr) {
      BipedAnim *oldPtr = pPtr;
      pPtr = newPtr;
      if (pPtr)
        _InterlockedIncrement(&pPtr->refCount);
      if (oldPtr && _InterlockedDecrement(&oldPtr->refCount) == 0)
        delete oldPtr;
    }
    return *this;
  }
  BipedAnim *get() const { return pPtr; }
  ~BipedPtr() {
    BipedAnim *entry = pPtr;
    if (entry && _InterlockedDecrement(&entry->refCount) == 0)
      delete entry;
  }
};

struct NodeVisibility {
  const bool &recurse;
  const bool &show;
};
extern void NiNode_ForEachChild(NiNode *, const NodeVisibility &);
extern int TESObjectREFR_GetPipboyObject(TESObjectREFR *);
struct ActorMethods {
  void *beforeGetBiped[161];
  const BipedPtr *(*GetBiped)(Actor *, bool);
  static const ActorMethods &Get(Actor *actor) {
    return **reinterpret_cast<const ActorMethods *const *>(actor);
  }
};
class PlayerCharacter : public Actor {
protected:
  void ShowHidePipboyFX(bool abShow) throw();
};

static inline void ShowNode(NiAVObject *root, bool recurse, bool show) {
  if (NiNode *node = root->IsNode()) {
    NodeVisibility visit = {recurse, show};
    NiNode_ForEachChild(node, visit);
  }
}
// src: PC_PDB_2019 0x140ec1450
void PlayerCharacter::ShowHidePipboyFX(bool abShow) throw() {
  int slot = TESObjectREFR_GetPipboyObject(this);
  if (slot != -1) {
    BipedPtr spBiped = *ActorMethods::Get(this).GetBiped(this, false);
    NiAVObject *root =
        (spBiped.pPtr
             ? NiPointer<NiAVObject>(spBiped.pPtr->object[slot].partClone)
             : NiPointer<NiAVObject>(0))
            .get();
    if (root)
      ShowNode(root, true, abShow);
    spBiped = *ActorMethods::Get(this).GetBiped(this, true);
    root = (spBiped.pPtr
                ? NiPointer<NiAVObject>(spBiped.pPtr->object[slot].partClone)
                : NiPointer<NiAVObject>(0))
               .get();
    if (root)
      ShowNode(root, true, abShow);
  }
}
}   // namespace f4m_140ec1450

// @f4 0x140ec1e60
// PlayerCharacter::ValidateNewPath   playercharacter.cpp:15901
namespace f4m_140ec1e70 {
extern uint32_t BSUntypedPointerHandle_hNull;
extern float DAT_143795f20;

struct BSPathingSolution;
struct TESObjectREFR;

struct BSHandleRefObject {
    virtual void VFunc00();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TESObjectREFR {
    uint8_t baseData[0x20];
    BSHandleRefObject handleRef;
};

struct ObjectRefHandle;
extern bool BSPointerHandleManagerInterface_GetSmartPointer_4(const ObjectRefHandle* handle, TESObjectREFR*& outRef);
extern bool TESFurniture_ShouldPlayerPathTo(TESObjectREFR* furniture);
extern float BSPathingSolution_ComputeDetailedPathLength(const BSPathingSolution* solution);
extern void Actor_ClearPath(void* actor);

struct ObjectRefHandle {
    uint32_t value;
    ObjectRefHandle() : value(BSUntypedPointerHandle_hNull) {}
    ObjectRefHandle(const ObjectRefHandle& rhs) : value(rhs.value) {}

    TESObjectREFR* Get() const {
        TESObjectREFR* ref = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_4(this, ref);
        return ref;
    }
};

struct AIProcess {
    ObjectRefHandle AIProcess_GetCurrentFurniture();
};

struct MovementMessageNewPath {
    uint8_t header[0x18];
    BSPathingSolution* pathingSolution;
};

class PlayerCharacter {
public:
    uint8_t actorData[0x2F8];
    AIProcess* currentProcess;

    ObjectRefHandle GetOccupiedFurniture() const {
        if (currentProcess) {
            return currentProcess->AIProcess_GetCurrentFurniture();
        }
        return ObjectRefHandle();
    }

    virtual void ValidateNewPath(const MovementMessageNewPath& arNewPathMessage);
};

// src: PC_PDB_2019 0x140ec1e70
void PlayerCharacter::ValidateNewPath(const MovementMessageNewPath& arNewPathMessage)
{
    ObjectRefHandle handle = currentProcess ? ObjectRefHandle(currentProcess->AIProcess_GetCurrentFurniture()) : ObjectRefHandle();
    TESObjectREFR* furniture = handle.Get();
    if (furniture) {
        if (TESFurniture_ShouldPlayerPathTo(furniture)) {
            BSPathingSolution* solution = arNewPathMessage.pathingSolution;
            if (solution) {
                float maxDist = DAT_143795f20;
                if (BSPathingSolution_ComputeDetailedPathLength(solution) > maxDist) {
                    Actor_ClearPath(this);
                }
            }
        }
        furniture->handleRef.DecRefCount();
    }
}
}   // namespace f4m_140ec1e70

// @f4 0x140ec1f30
// PlayerCharacter::OnExperienceModified   playercharacter.cpp:6364
namespace f4m_140ec1f40 {
class ActorValueInfo;

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo &arInfo) const;
    float GetValue(const ActorValueInfo &arInfo) const throw() { return GetActorValue(arInfo); }
};

class ActorValue {
public:
    char pad000[0xd0];
    ActorValueInfo *pExperience;
};
extern ActorValue &BSTSingletonImplicit_QInstance_3() throw();

struct XPChangeData {
    XPChangeData(unsigned int auiLevel, float afOriginal, float afDelta, bool abSyncing) throw();
    unsigned int uiLevel;
    float fOriginal;
    float fDelta;
    unsigned int uiExtra;
};

template <class T>
struct BSTOptional {
    T value;
    bool bEngaged;
    BSTOptional(const T &arValue) : value(arValue), bEngaged(true) {}
    BSTOptional &operator=(const T &arValue) {
        if (bEngaged) {
            value = arValue;
        } else {
            new (&value) T(arValue);
            bEngaged = true;
        }
        return *this;
    }
};

class HUDExperienceUpdateEvent {
public:
    HUDExperienceUpdateEvent(const XPChangeData &arData) : XPChange(arData) {}
    BSTOptional<XPChangeData> XPChange;
};

struct PerkPointIncreaseEvent {
    unsigned char ucPerkCount;
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T &arEvent) throw();
};

extern char *DAT_1458cec18;
extern char *DAT_145a64be8;
extern char DAT_145a64c50[];
extern char *DAT_145a69a68;
extern char DAT_145a69a70[];

namespace BSTGlobalEvent {
    template <class T>
    class EventSource {
    public:
        EventSource(void *apSource) throw();
    };
}

namespace GamePlayFormulas {
    float GetRequiredExperiencePoints(unsigned int auiLevel) throw();
}

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    char pad008[0x50];
};

class Actor : public TESObjectREFR, public ActorValueOwner {
public:
    unsigned short GetLevel() const throw();
};

class PlayerCharacter : public Actor {
public:
    char pad060[0xcf1 - 0x60];
    unsigned char ucPerkCount;
    char padCF2[0xde0 - 0xcf2];
    BSTOptional<XPChangeData> LastXPChange;
    char padDF4[0xdfc - 0xdf4];
    unsigned char ucFlagsDFC;

    bool UpdateLevel() throw();
    void OnExperienceModified(float aOriginalValue, float aDelta);
};

extern PlayerCharacter *pPlayer_f;
extern unsigned int LoadingMenu_uiLoadGameLevel;
extern float LoadingMenu_fLoadGameLevelProgress;
extern float LoadingMenu_fLoadGameLevelThreshold;

template <class T>
static inline BSTEventSource<T> *GetEventSource(char *&arpSource, char *apStorage) {
    if (!arpSource)
        arpSource = reinterpret_cast<char *>(new (apStorage) BSTGlobalEvent::EventSource<T>(DAT_1458cec18 + 16));
    return reinterpret_cast<BSTEventSource<T> *>(arpSource + 16);
}

// src: PC_PDB_2019 0x140ec1f40
void PlayerCharacter::OnExperienceModified(float aOriginalValue, float aDelta) {
    unsigned int uiOldLevel = GetLevel();
    XPChangeData xpChange(uiOldLevel, aOriginalValue, aDelta, ((ucFlagsDFC >> 1) & 1) != 0);
    if (ucFlagsDFC & 2)
        LastXPChange = xpChange;
    GetEventSource<HUDExperienceUpdateEvent>(DAT_145a64be8, DAT_145a64c50)->Notify(HUDExperienceUpdateEvent(xpChange));
    if (UpdateLevel()) {
        unsigned char ucPerks = ucPerkCount;
        unsigned char ucNewCount = static_cast<unsigned char>(ucPerks - uiOldLevel + GetLevel());
        ucPerkCount = ucNewCount;
        PerkPointIncreaseEvent event = { ucNewCount };
        GetEventSource<PerkPointIncreaseEvent>(DAT_145a69a68, DAT_145a69a70)->Notify(event);
    }
    unsigned int uiLevel = pPlayer_f->GetLevel();
    float fRequired = GamePlayFormulas::GetRequiredExperiencePoints(uiLevel + 1) - GamePlayFormulas::GetRequiredExperiencePoints(uiLevel);
    PlayerCharacter *pPlayer = pPlayer_f;
    float fCurrent = pPlayer->GetValue(*BSTSingletonImplicit_QInstance_3().pExperience) - GamePlayFormulas::GetRequiredExperiencePoints(pPlayer->GetLevel());
    LoadingMenu_uiLoadGameLevel = pPlayer_f->GetLevel();
    LoadingMenu_fLoadGameLevelProgress = fCurrent;
    LoadingMenu_fLoadGameLevelThreshold = fRequired;
}
}   // namespace f4m_140ec1f40

// @f4 0x140ec4300
// PerkUtilities::ClearHighlightedObjects   playercharacter.cpp:16986
namespace f4m_140ec4310 {
namespace PerkUtilities {
void ClearHighlightedObjects();
}

struct VatsEffectTarget {
    volatile long refCount;
    ~VatsEffectTarget();
};

struct HighlightEntry {
    uint32_t key;
    uint32_t pad;
    VatsEffectTarget* value;
    void* next;
};

struct VatsEffectControl {
    static void Disable(bool clear);
};

struct MemoryManager {
public:
    void Deallocate(void* memory, bool align);

protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
    friend void PerkUtilities::ClearHighlightedObjects();
};

extern "C" uint32_t DAT_143796274;
extern "C" uint32_t DAT_143796278;
extern "C" uint32_t DAT_14379627c;
extern "C" uint32_t DAT_1438cce00;
extern "C" float DAT_142c48d60;
extern "C" float ImageSpaceEffectVatsTarget_fBurstAmount;
extern "C" float ImageSpaceEffectVatsTarget_fBrightness;
extern "C" HighlightEntry* DAT_143796290;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void BSTScatterTableKernel_NoOpFunctor(const uint32_t* key, VatsEffectTarget* const* value);

namespace PerkUtilities {

// src: PC_PDB_2019 0x140ec4310
void ClearHighlightedObjects()
{
    // Only do work when the table holds targets that have not been processed yet.
    if (DAT_143796274 - DAT_143796278 != 0) {
        ImageSpaceEffectVatsTarget_fBurstAmount = 0.0f;
        ImageSpaceEffectVatsTarget_fBrightness = DAT_142c48d60;
        VatsEffectControl::Disable(true);

        HighlightEntry* entry = DAT_143796290;
        if (entry != 0) {
            uint32_t count = DAT_143796274;
            if (count != 0) {
                do {
                    --count;
                    if (entry->next != 0) {
                        uint32_t key = entry->key;
                        BSTScatterTableKernel_NoOpFunctor(&key, &entry->value);
                        VatsEffectTarget* target = entry->value;
                        entry->next = 0;
                        // Release the target and free it when the last reference goes away.
                        if (target != 0 && _InterlockedDecrement(&target->refCount) == 0) {
                            target->~VatsEffectTarget();
                            if (DAT_1438cce00 != 2)
                                MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
                            DAT_1438cc980.Deallocate(target, false);
                        }
                    }
                    ++entry;
                } while (count != 0);
            }
        } else {
            DAT_143796274 = 0;
        }

        DAT_143796278 = DAT_143796274;
        DAT_14379627c = DAT_143796274;
    }
}

} // namespace PerkUtilities
}   // namespace f4m_140ec4310

// @f4 0x140ec4920
// PerkUtilities::RemoveGrenadeTrajectory   playercharacter.cpp:17201
namespace f4m_140ec4930 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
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
    virtual void* vf136(int, unsigned char);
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


extern Object3* PerkUtilities_spGrenadeTrajectoryEffect;
extern int BGSEquipIndex_INVALID;
extern int BSUntypedPointerHandle_hNull;
extern int PerkUtilities_hGrenadeTrajectory;
extern int PerkUtilities_GrenadeEquipIndex;
extern void* PerkUtilities_pGrenadeProjectile;
void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* TESObjectCELL_RemoveReference(void*, void*);
void* DeferredDeleter_Add(void*);

void PerkUtilities_RemoveGrenadeTrajectory()
{
    Object* tmp;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&PerkUtilities_hGrenadeTrajectory, &tmp);
    void* value7 = tmp;
    if (tmp != 0)
    {
        Object2* value4 = (Object2*)tmp;
        if (tmp->mb8 != 0)
        {
            void* value2 = tmp;
            TESObjectCELL_RemoveReference(tmp->mb8, tmp);
            value4 = (Object2*)value2;
        }
        value4->vf136(0, 1);
        DeferredDeleter_Add(&PerkUtilities_hGrenadeTrajectory);
        value7 = value4;
    }
    PerkUtilities_hGrenadeTrajectory = BSUntypedPointerHandle_hNull;
    PerkUtilities_pGrenadeProjectile = 0;
    PerkUtilities_GrenadeEquipIndex = BGSEquipIndex_INVALID;
    Object4* value10 = (Object4*)value7;
    if (PerkUtilities_spGrenadeTrajectoryEffect != 0)
    {
        Object3* value8 = PerkUtilities_spGrenadeTrajectoryEffect;
        PerkUtilities_spGrenadeTrajectoryEffect = 0;
        long count0 = _InterlockedDecrement((long*)&value8->m8);
        if (count0 == 0)
        {
            value8->vf1();
        }
        value10 = (Object4*)tmp;
    }
    int value14 = -1;
    if (value10 != 0)
    {
        Object5* sub = (Object5*)&value10->m20;
        long result6 = _InterlockedDecrement((long*)&sub->m8);
        if (((result6) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value14 = result6;
    }
}
}   // namespace f4m_140ec4930

// @f4 0x140ec4d40
// `anonymous namespace'::ClearAllWaterEffects   playercharacter.cpp:1431
namespace f4m_140ec4d50 {
// BSTArrayBase constructor, InitialReserve and destructor (not declared by the shared header yet).
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pData(0), uiCapacity(0) {}
    void* GetBuffer() const { return pData; }
    void Deallocate() throw();

    void* pScrapHeap;           // 00
    void* pData;                // 08
    unsigned int uiCapacity;    // 10
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    void Reserve(uint32_t auiCount)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, auiCount, sizeof(T));
    }

    T* begin() { T* p = (T*)this->pData; if (!this->size) p = 0; return p; }
    T* end() { return !this->size ? 0 : (T*)this->pData + this->size; }
};

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

// src: PC_PDB_2019 (Actor, reduced)
class Actor {
public:
    void ClearWaterEffects() throw();
    bool CollectFollowers(BSScrapArray<Actor*>& arFollowers) throw();
};

// The player character singleton.
extern Actor* pPlayer_f;

namespace {

// src: PC_PDB_2019 0x140ec4d50
void ClearAllWaterEffects()
{
    Actor* pPlayer = pPlayer_f;
    if (pPlayer) {
        pPlayer->ClearWaterEffects();
        BSScrapArray<Actor*> followersA;
        followersA.Reserve(5);
        pPlayer_f->CollectFollowers(followersA);
        for (Actor** ppIter = followersA.begin(), **ppEnd = followersA.end(); ppIter != ppEnd; ++ppIter) {
            if (*ppIter)
                (*ppIter)->ClearWaterEffects();
        }
    }
}

}
}   // namespace f4m_140ec4d50

// @f4 0x140ec4f00
// <lambda_247a5d98929380ad2a2ee0164075646f>::operator()   playercharacter.cpp:2382
namespace f4m_140ec4f10 {
// src: PC_PDB_2019 0x140ec4f10 (declaration types; members are read and written at byte offsets)

extern uint64_t pPlayer_f;
uint8_t* ExtraDataList_GetInstanceData(uint8_t*);
uint8_t* ActiveEffect_QEffectSetting(uint8_t*);
void MagicTarget_Dispel(uint8_t*, uint8_t*, uint8_t*);

struct Acc48_uint64_t_140ec4f10 {
    uint8_t pad[0x48];
    uint64_t f;
    uint64_t Get() const { return f; }
};

uint32_t lambda_247a5d98_op_call(uint8_t* a0, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t t0;
    uint64_t t1;
    uint8_t* r2;
    uint64_t t3;
    uint64_t t4;
    uint64_t t5;
    uint64_t r6;
    uint64_t t7;
    uint64_t t8;
    uint8_t* r9;
        v0 = (*(uint64_t*)(a1) != (uint64_t)0) ? ((const Acc48_uint64_t_140ec4f10*)(*(uint64_t*)(a1)))->Get() : (uint64_t)0;
    if ((v0 != (uint64_t)0)) {
        t0 = *(uint64_t*)(a0 + 0x8);
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x100);
        r2 = ExtraDataList_GetInstanceData((uint8_t*)t1);
        t3 = *(uint64_t*)(a0);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)(v0 + (uint64_t)0x80));
        t5 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        r6 = ((uint64_t (*)(uint64_t, uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0x8))((v0 + (uint64_t)0x80), t5, r2);
        if (((uint8_t)r6 != (uint8_t)0x0)) {
            t7 = *(uint64_t*)(a1);
            t8 = pPlayer_f;
            r9 = ActiveEffect_QEffectSetting((uint8_t*)t7);
            MagicTarget_Dispel((uint8_t*)(t8 + (uint64_t)0x110), r9, 0);
            v1 = t8;
        } else {
            v1 = v0;
        }
        v2 = v1;
    } else {
        v2 = (uint64_t)0;
    }
    return 1;
}
}   // namespace f4m_140ec4f10

// @f4 0x140ec5080
// <lambda_22a6eea3648a388f74064fd4a83ae0f5>::operator()   playercharacter.cpp:2590
namespace f4m_140ec5090 {
extern "C" int CombatGroup_ForEachMemberT(void* self, void* out, uint32_t flags);
extern "C" void CombatGroup_RemoveTarget(void* self, void* arg);
extern "C" void* pPlayer_f;

extern "C" int lambda_22a6eea3_op_call(void* self, void* arg)
{
    void* local;
    if (CombatGroup_ForEachMemberT(arg, &local, 0)) {
        CombatGroup_RemoveTarget(arg, pPlayer_f);
    }
    return 1;
}
}   // namespace f4m_140ec5090

// @f4 0x140ec50c0
// <lambda_22a6eea3648a388f74064fd4a83ae0f5>::<helper_func_cdecl>   playercharacter.cpp:2596
namespace f4m_140ec50d0 {
extern "C" int CombatGroup_ForEachMemberT(void* self, void* out, uint32_t flags);
extern "C" void CombatGroup_RemoveTarget(void* self, void* arg);
extern "C" void* pPlayer_f;

extern "C" int lambda_22a6eea3(void* self)
{
    void* local;
    if (CombatGroup_ForEachMemberT(self, &local, 0)) {
        CombatGroup_RemoveTarget(self, pPlayer_f);
    }
    return 1;
}
}   // namespace f4m_140ec50d0

// @f4 0x140ec5110
// <lambda_620b808ca8d3c5cc09086ec6c3d8b724>::operator()   playercharacter.cpp:2591
namespace f4m_140ec5120 {
class NegatedCheckSubject;
bool TESObjectREFR_IsCellAttached(NegatedCheckSubject* subject);   // the check

// src: the function's name is not known. Returns 1 when TESObjectREFR_IsCellAttached fails for the second argument, else 0.
uint32_t lambda_620b808c_op_call(void* owner, NegatedCheckSubject* subject)
{
    return TESObjectREFR_IsCellAttached(subject) ? 0 : 1;
}
}   // namespace f4m_140ec5120

// @f4 0x140ec5130
// <lambda_620b808ca8d3c5cc09086ec6c3d8b724>::<helper_func_cdecl>   playercharacter.cpp:2591
namespace f4m_140ec5140 {
class NegatedCheckSubject;
bool TESObjectREFR_IsCellAttached(NegatedCheckSubject* subject);   // the check

// src: the function's name is not known. Returns 1 when TESObjectREFR_IsCellAttached fails for the argument, else 0.
uint32_t lambda_620b808c(NegatedCheckSubject* subject)
{
    return TESObjectREFR_IsCellAttached(subject) ? 0 : 1;
}
}   // namespace f4m_140ec5140

// @f4 0x140ec51d0
// <lambda_53935fb62eb1d8150f73d7bb4727b851>::operator()   playercharacter.cpp:3501
namespace f4m_140ec51e0 {
extern "C" {
    void MuzzleFlash_Update(void* param_rcx, float param_xmm1, void* param_r8);
}

int32_t lambda_53935fb6_op_call(void* param_rcx, void* param_rdx)
{
    void* param_rax = *(void**)param_rcx;
    void* param_r8 = *(void**)((uint8_t*)param_rcx + 8);
    float param_xmm1 = *(float*)param_rax;

    MuzzleFlash_Update(param_rdx, param_xmm1, param_r8);

    return 1;
}
}   // namespace f4m_140ec51e0

// @f4 0x140ec5690
// <lambda_2a26719a3a9a1578481f7fae8dc7df56>::operator()   playercharacter.cpp:3631
namespace f4m_140ec56a0 {
extern unsigned __int64 pPlayer_f;
float TESObjectREFR_GetDistanceSqFromReference(unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned char);

unsigned int lambda_2a26719a_op_call(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 v0 = pPlayer_f;
	float r0 = TESObjectREFR_GetDistanceSqFromReference(auiArg1, v0, 0, 0, 1);
	float r1 = TESObjectREFR_GetDistanceSqFromReference(auiArg2, v0, 0, 0, 1);
	return (int)(r0 - r1);
}
}   // namespace f4m_140ec56a0

// @f4 0x140ec5700
// <lambda_2a26719a3a9a1578481f7fae8dc7df56>::<helper_func_cdecl>   playercharacter.cpp:3631
namespace f4m_140ec5710 {
extern "C" float TESObjectREFR_GetDistanceSqFromReference(void* self, void* a, int b, int c, uint8_t d);
extern "C" void* pPlayer_f;

extern "C" int lambda_2a26719a(void* self, void* arg)
{
    void* g = pPlayer_f;
    float f1 = TESObjectREFR_GetDistanceSqFromReference(self, g, 0, 0, 1);
    float f2 = TESObjectREFR_GetDistanceSqFromReference(arg, g, 0, 0, 1);
    return static_cast<int>(f1 - f2);
}
}   // namespace f4m_140ec5710

// @f4 0x140ec57a0
// <lambda_00600dc5eea0638f4d510f8cf479f14a>::operator()   playercharacter.cpp:3919
namespace f4m_140ec57b0 {
extern "C" {
    void MuzzleFlash_Update(void* param_rcx, float param_xmm1, void* param_r8);
}

int32_t lambda_00600dc5_op_call(void* param_rcx, void* param_rdx)
{
    void* param_rax = *(void**)param_rcx;
    void* param_r8 = *(void**)((uint8_t*)param_rcx + 8);
    float param_xmm1 = *(float*)param_rax;

    MuzzleFlash_Update(param_rdx, param_xmm1, param_r8);

    return 1;
}
}   // namespace f4m_140ec57b0

// @f4 0x140ec5a90
// `anonymous namespace'::ClearPlayerAudioOverrides   playercharacter.cpp:5156
namespace f4m_140ec5aa0 {
// src: PC_PDB_2019 0x140ec5aa0

class NiAVObject
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiAVObject* GetAudioObject();
};

class BSAudioManager
{
public:
    void UnRegisterObjectOutputOverride(const NiAVObject* apObject);
    void ClearLocationOverride(const NiAVObject* apObject);
};

BSAudioManager* BSAudioManager_QInstance();


namespace {
 NiAVObject* FindAudioObject(NiAVObject* apObject)
{
    NiAVObject* pFound;
    if (apObject == 0)
        return 0;
    pFound = apObject->GetAudioObject();
    if (pFound == 0 || *(unsigned short*)((char*)pFound + 0x132) <= 0)
        return 0;
    return **(NiAVObject***)((char*)pFound + 0x128);
}
} // namespace

void ClearPlayerAudioOverrides_f(NiAVObject* apFirst, NiAVObject* apThird)
{
    NiAVObject* pFirst = FindAudioObject(apFirst);
    BSAudioManager_QInstance()->UnRegisterObjectOutputOverride(pFirst ? pFirst : apFirst);
    NiAVObject* pThird = FindAudioObject(apThird);
    BSAudioManager_QInstance()->UnRegisterObjectOutputOverride(pThird ? pThird : apThird);
    BSAudioManager_QInstance()->UnRegisterObjectOutputOverride(apFirst);
    BSAudioManager_QInstance()->UnRegisterObjectOutputOverride(apThird);
    NiAVObject* pLast = FindAudioObject(apFirst);
    BSAudioManager_QInstance()->ClearLocationOverride(pLast ? pLast : apFirst);
    BSAudioManager_QInstance()->ClearLocationOverride(apFirst);
}
}   // namespace f4m_140ec5aa0

// @f4 0x140ec5bc0
// `anonymous namespace'::SwapPlayerFollowObjects   playercharacter.cpp:5171
namespace f4m_140ec5bd0 {
// The element list a node hands out.
struct ElementList_140ec5bd0
{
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    void** items;          // 0x128
    uint16_t unk130;
    uint16_t count;        // 0x132

    // The element at index, or null when index is out of range.
    void* GetAt(uint32_t index) const { return count > index ? items[index] : 0; }
};

struct Node_140ec5bd0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual ElementList_140ec5bd0* unk20();
};

struct Manager_140ec5bd0;

Manager_140ec5bd0* BSAudioManager_QInstance();
void BSAudioManager_FollowedObjectSwap(Manager_140ec5bd0* manager, Node_140ec5bd0* first, Node_140ec5bd0* second);

// The first element of the node's list, or null.
static inline Node_140ec5bd0* FirstElement_140ec5bd0(Node_140ec5bd0* node)
{
    if (node != 0)
    {
        ElementList_140ec5bd0* list = node->unk20();
        if (list != 0)
            return (Node_140ec5bd0*)list->GetAt(0);
    }
    return 0;
}

// Links the two nodes' first elements (or the nodes themselves when they have none), then the nodes.
void SwapPlayerFollowObjects_f(Node_140ec5bd0* first, Node_140ec5bd0* second)
{
    Node_140ec5bd0* secondInner = FirstElement_140ec5bd0(second);
    Node_140ec5bd0* firstInner = FirstElement_140ec5bd0(first);
    Node_140ec5bd0* a = secondInner ? secondInner : second;
    Node_140ec5bd0* b = firstInner ? firstInner : first;
    BSAudioManager_FollowedObjectSwap(BSAudioManager_QInstance(), b, a);
    BSAudioManager_FollowedObjectSwap(BSAudioManager_QInstance(), first, second);
}
}   // namespace f4m_140ec5bd0

// @f4 0x140ec5c90
// `anonymous namespace'::GetAddonLightHelper   playercharacter.cpp:5219
namespace f4m_140ec5ca0 {
uint64_t BSVisit_TraverseScenegraphNodes(uint64_t, uint64_t);

uint64_t GetAddonLightHelper_f(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    localState2 = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    localState1.value1 = reinterpret_cast<uintptr_t>(&localState2);
    localState1.value2 = arg1;
    BSVisit_TraverseScenegraphNodes(arg2, reinterpret_cast<uintptr_t>(&localState1));
    if (arg3 == 0) {
        return arg1;
    }
    const uint64_t value6 = localState2;
    if (value6 == 0) {
        return arg1;
    }
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value7 == 0) {
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg3) = value6;
    return arg1;
}
}   // namespace f4m_140ec5ca0

// @f4 0x140ec5d20
// <lambda_72a26a413cb70dcf0f29017c9129f7af>::operator()   playercharacter.cpp:5224
namespace f4m_140ec5d30 {
// <lambda_72a26a413cb70dcf0f29017c9129f7af>::operator()
// src: PC_PDB_2019 0x140ec5d30
class NiRTTI
{
public:
    const char* pcName;
    const NiRTTI* pBaseRTTI;
};

extern NiRTTI BSValueNode_ms_RTTI; // BSValueNode::ms_RTTI

namespace BSVisit { enum BSVisitControl { kContinue = 0, kStop = 1 }; }

class NiAVObject_140ec5d30
{
public:
    virtual void Fn00();
    virtual void Fn01();
    virtual const NiRTTI* GetRTTI() const;
    char pad08[0x13c];
    unsigned int uiValue; // +0x144
};

class NiNode;
template <class T> class NiPointer
{
public:
    NiPointer& operator=(T* p); // NiPointer_op_assign
    T* pObject;
};

struct AddonTarget_140ec5d30
{
    char pad[0x154];
    unsigned int uiFlags; // +0x154
    bool IsFlag5() const { return (uiFlags >> 5) & 1; }
};

class BGSAddonNode
{
public:
    char pad[0xb8];
    AddonTarget_140ec5d30* pTarget; // +0xb8
};

class TESDataHandler
{
public:
    BGSAddonNode* GetAddonNode(unsigned int auiIndex);
};
extern TESDataHandler* DAT_1458cf080; // TESDataHandler::pinstanceS

struct Lambda_140ec5d30
{
    AddonTarget_140ec5d30*& rpTarget;
    NiPointer<NiNode>& rspNode;
    BSVisit::BSVisitControl operator()(NiAVObject_140ec5d30* apObject) const;
};

BSVisit::BSVisitControl Lambda_140ec5d30::operator()(NiAVObject_140ec5d30* apObject) const
{
    if (apObject)
    {
        for (const NiRTTI* rtti = apObject->GetRTTI(); rtti; rtti = rtti->pBaseRTTI)
        {
            if (rtti == &BSValueNode_ms_RTTI)
            {
                BGSAddonNode* addon = DAT_1458cf080->GetAddonNode(apObject->uiValue);
                if (addon)
                {
                    rpTarget = addon->pTarget;
                    if (rpTarget && rpTarget->IsFlag5())
                        rspNode = (NiNode*)apObject;
                }
                break;
            }
        }
    }
    return rpTarget ? BSVisit::kStop : BSVisit::kContinue;
}
}   // namespace f4m_140ec5d30

// @f4 0x140ec5e30
// <lambda_f2efa15963737ae65cc0f35fb03f01f0>::operator()   playercharacter.cpp:5869
namespace f4m_140ec5e40 {
struct Vtbl_140ec5e40 {
    uint8_t unk00[0x470];
    bool (__fastcall* fn470)(void* self);
};

struct Obj_140ec5e40 {
    void* vtable;
};

struct Arg_140ec5e40 {
    uint8_t unk00[0x18];
    uint8_t flag18;
};

extern "C" uint32_t lambda_f2efa159_op_call(Obj_140ec5e40* self, Arg_140ec5e40* arg, uint8_t* out)
{
    void* inner = *reinterpret_cast<void**>(self);
    Vtbl_140ec5e40* vtbl = *reinterpret_cast<Vtbl_140ec5e40**>(inner);
    bool r = vtbl->fn470(inner);
    uint32_t expected = r ? 0U : 1U;
    *out = (arg->flag18 != expected) ? 1 : 0;
    return 1;
}
}   // namespace f4m_140ec5e40

// @f4 0x140ec5ea0
// <lambda_3ab28a4172a6d94a8ea935b850d75a7a>::operator()   playercharacter.cpp:6818
namespace f4m_140ec5eb0 {
struct Object;
struct Type1_18;
struct Type2_10;
struct Type3_8;

struct Object
{
	unsigned __int64 u0;
	Type3_8* p8;
	Type2_10* p10;
	Type1_18* p18;
};

struct Type1_18
{
	unsigned __int64 u0;
};

struct Type2_10
{
	unsigned __int64 u0;
};

struct Type3_8
{
	unsigned __int64 u0;
};

void PlayerCharacter_Generate1stTo3rdBoneMap(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int lambda_3ab28a41_op_call(Object* apThis, unsigned __int64 auiArg1)
{
	PlayerCharacter_Generate1stTo3rdBoneMap(apThis->u0, auiArg1, apThis->p8->u0, apThis->p10->u0, apThis->p18->u0);
	return 1;
}
}   // namespace f4m_140ec5eb0

// @f4 0x140ec6030
// `anonymous namespace'::SetMapMarkerHelper   playercharacter.cpp:7537
namespace f4m_140ec6040 {
class MemoryManager;
class TESForm;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
class TeleportPath;
void SetMapMarkerHelper_f(uint32_t *a1,uint8_t *a2, uint8_t *a3, uint64_t *a4);
class MemoryManager {
    friend void SetMapMarkerHelper_f(uint32_t *a1,uint8_t *a2, uint8_t *a3, uint64_t *a4);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class TESForm {
public:
    void SetTemporary();
};
class TESObjectREFR {
public:
    bool BuildPathToTarget(TESObjectREFR *, TeleportPath *, bool, bool);
};
class TESWorldSpace {
public:
    TESObjectCELL * GetPersistentCell() const;
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint64_t pXMarkerHeading;
extern uint8_t * pPlayer_f;
uint8_t * BSPointerHandleManagerInterface_CreateHandle_2(uint8_t *, uint8_t *);
bool BSPointerHandleManagerInterface_GetSmartPointer(uint8_t *, uint8_t *);

uint64_t TESObjectREFR_ctor(uint8_t *);

uint64_t CustomMarkerUpdate_QEventSource();
void BSTEventSource_Notify_5(uint8_t *, uint8_t *);

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

void SetMapMarkerHelper_f(uint32_t *a1,uint8_t *a2, uint8_t *a3, uint64_t *a4)
{
    uint8_t *v2;
    uint8_t *v3;
    uint8_t *v4;
    uint8_t *v5;
    uint8_t *self;
    uint8_t *this_00;
    bool v6;
    uint32_t home_8;
    uint64_t home_10;
    uint8_t *s38 [2];

    s38[0] = (uint8_t *)0x0;
    BSPointerHandleManagerInterface_GetSmartPointer(a3,(uint8_t *)s38);
    this_00 = s38[0];
    v6 = false;
    if (s38[0] == (uint8_t *)0x0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        v2 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x110, 0x10, true)));
        if (v2 != (uint8_t *)0x0) {
            v3 = (uint8_t *)TESObjectREFR_ctor(v2);
            if (v3 != (uint8_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v3 + 0x28));
                this_00 = v3;
                s38[0] = v3;
            }
        }
        v4 = BSPointerHandleManagerInterface_CreateHandle_2((uint8_t *)(&home_10),(uint8_t *)this_00);
        *(uint32_t *)a3 = *(uint32_t *)v4;
        (*(void (**)(uint8_t *, uint64_t))(*(int64_t *)this_00 + 0x550))(this_00,pXMarkerHeading);
        ((TESForm *)(this_00))->SetTemporary();
    }
    *(uint32_t *)(this_00 + 0xd0) = *a1;
    *(uint32_t *)(this_00 + 0xd4) = a1[1];
    *(uint32_t *)(this_00 + 0xd8) = a1[2];
    if (a2 != (uint8_t *)0x0) {
        if (a2[0x1a] == (uint8_t)0x3f) {
            *(uint8_t **)(this_00 + 0xb8) = a2;
            v6 = true;
        }
        else if (a2[0x1a] == (uint8_t)0x4a) {
            v5 = ((uint8_t *)(((TESWorldSpace *)(a2))->GetPersistentCell()));
            if (v5 != (uint8_t *)0x0) {
                *(uint8_t **)(this_00 + 0xb8) = v5;
            }
        }
    }
    ((TESObjectREFR *)(pPlayer_f))->BuildPathToTarget((TESObjectREFR *)((uint8_t *)this_00), (TeleportPath *)((uint8_t *)*a4), false, v6);
    self = (uint8_t *)CustomMarkerUpdate_QEventSource();
    BSTEventSource_Notify_5(self,(uint8_t *)(&home_8));
    if (this_00 > 0) {
        DecRefCount(this_00 + 0x20);
    }
    return;
}
}   // namespace f4m_140ec6040

// @f4 0x140ec61c0
// <lambda_81847629b7d7a3e80acd239482208945>::operator()   playercharacter.cpp:7786
namespace f4m_140ec61d0 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Object
{
	unsigned __int64 u0;
};

extern unsigned __int64 DAT_1459d75c8;
unsigned char TESObjectREFR_CanUnequipObject(unsigned __int64, Arg1*, unsigned __int64);
void ActorEquipManager_UnequipObject(unsigned __int64, unsigned __int64, Arg1*, unsigned int, unsigned __int64, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char, unsigned __int64);

unsigned int lambda_81847629_op_call(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = TESObjectREFR_CanUnequipObject(apThis->u0, apArg1, apArg1->u10);
	if ((unsigned char)r0)
	{
	ActorEquipManager_UnequipObject(DAT_1459d75c8, apThis->u0, apArg1, 1, apArg1->u10, 0xffffffff, 1, 0, 1, 0, 0);
	}
	return 1;
}
}   // namespace f4m_140ec61d0

// @f4 0x140ec6250
// <lambda_6b9492dc7005263e9b5b90d83ef81fbc>::operator()   playercharacter.cpp:8426
namespace f4m_140ec6260 {
void BGSSaveGameBuffer_SaveFormID(uint64_t, uint64_t, uint64_t);
void BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint64_t lambda_6b9492dc_op_call(uint64_t *arg1,uint64_t *arg2,uint32_t *arg3)
{
  uint32_t value1;
  int64_t value2;
  uint32_t value3;
  
  BGSSaveGameBuffer_SaveFormID((uint64_t)(*(uint64_t *)*arg1), (uint64_t)(*arg2), (uint64_t)(0));
  value1 = *arg3;
  value2 = *(int64_t *)*arg1;
  value3 = *(int *)(value2 + 0x14) + 4;
  if (value3 > *(uint32_t *)(value2 + 0x10)) {
    BGSSaveGameBuffer_ExpandBuffer((uint64_t)(value2), (uint32_t)(value3));
  }
  *(uint32_t *)((uint64_t)*(uint32_t *)(value2 + 0x14) + *(int64_t *)(value2 + 8)) = value1;
  *(uint32_t *)(value2 + 0x14) = value3;
  value2 = *(int64_t *)*arg1;
  value1 = arg3[1];
  value3 = *(int *)(value2 + 0x14) + 4;
  if (value3 > *(uint32_t *)(value2 + 0x10)) {
    BGSSaveGameBuffer_ExpandBuffer((uint64_t)(value2), (uint32_t)(value3));
  }
  *(uint32_t *)((uint64_t)*(uint32_t *)(value2 + 0x14) + *(int64_t *)(value2 + 8)) = value1;
  *(uint32_t *)(value2 + 0x14) = value3;
  value2 = *(int64_t *)*arg1;
  value1 = arg3[2];
  value3 = *(int *)(value2 + 0x14) + 4;
  if (value3 > *(uint32_t *)(value2 + 0x10)) {
    BGSSaveGameBuffer_ExpandBuffer((uint64_t)(value2), (uint32_t)(value3));
  }
  *(uint32_t *)((uint64_t)*(uint32_t *)(value2 + 0x14) + *(int64_t *)(value2 + 8)) = value1;
  *(uint32_t *)(value2 + 0x14) = value3;
  value2 = *(int64_t *)*arg1;
  value1 = arg3[3];
  value3 = *(int *)(value2 + 0x14) + 4;
  if (value3 > *(uint32_t *)(value2 + 0x10)) {
    BGSSaveGameBuffer_ExpandBuffer((uint64_t)(value2), (uint32_t)(value3));
  }
  *(uint32_t *)((uint64_t)*(uint32_t *)(value2 + 0x14) + *(int64_t *)(value2 + 8)) = value1;
  *(uint32_t *)(value2 + 0x14) = value3;
  return 1;
}
}   // namespace f4m_140ec6260

// @f4 0x140ec6370
// <lambda_b978f028e042064a18882b616d5e3cc0>::operator()   playercharacter.cpp:8435
namespace f4m_140ec6380 {
extern "C" void BGSSaveGameBuffer_SaveFormID(void* a, void* b, void* c);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Buf_140ec6380 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

struct Holder_140ec6380 {
    Buf_140ec6380* buf;
};

struct Pair_140ec6380 {
    uint32_t first;
    uint32_t second;
};

extern "C" uint32_t lambda_b978f028_op_call(Holder_140ec6380** self, void** arg2, Pair_140ec6380* arg3)
{
    BGSSaveGameBuffer_SaveFormID((*self)->buf, *arg2, nullptr);
    Buf_140ec6380* buf = (*self)->buf;
    uint32_t v0 = arg3->first;
    uint32_t newSize = buf->size + 4;
    if (newSize > buf->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buf, newSize);
    }
    uint32_t off = buf->size;
    *reinterpret_cast<uint32_t*>(buf->data + off) = v0;
    buf->size = newSize;
    Buf_140ec6380* buf2 = (*self)->buf;
    uint32_t v1 = arg3->second;
    uint32_t newSize2 = buf2->size + 4;
    if (newSize2 > buf2->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buf2, newSize2);
    }
    uint32_t off2 = buf2->size;
    *reinterpret_cast<uint32_t*>(buf2->data + off2) = v1;
    buf2->size = newSize2;
    return true;
}
}   // namespace f4m_140ec6380

// @f4 0x140ec6430
// <lambda_5584a889a9e8624faca6fdc923d38fd0>::operator()   playercharacter.cpp:8493
namespace f4m_140ec6440 {
// BGSSaveGameBuffer has vtable at +0x0, then fields at +0x8, +0x10, +0x14
struct BGSSaveGameBuffer {
    void*       _vtable;        // +0x00
    void*       pBuffer;        // +0x08
    uint32_t    iBufferSize;    // +0x10
    uint32_t    iBufferPosition;// +0x14
};

void BGSSaveGameBuffer_SaveFormID(BGSSaveGameBuffer* buffer, const TESForm* form, int32_t a3); // BGSSaveGameBuffer::SaveFormID
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t newSize);                // BGSSaveGameBuffer::ExpandBuffer

int64_t lambda_5584a889_op_call(BGSSaveGameBuffer*** buffer, const TESForm** ownerFactionData, int16_t* a3) {
    BGSSaveGameBuffer_SaveFormID(**buffer, *ownerFactionData, 0);
    for (int64_t i = 4; i != 0; --i) {
        BGSSaveGameBuffer* saveBuffer = **buffer;
        int16_t val = *a3;
        uint32_t newPos = saveBuffer->iBufferPosition + 2;
        if (newPos > saveBuffer->iBufferSize) {
            BGSSaveGameBuffer_ExpandBuffer(saveBuffer, newPos);
        }
        ++a3;
        *(int16_t*)((uint8_t*)saveBuffer->pBuffer + saveBuffer->iBufferPosition) = val;
        saveBuffer->iBufferPosition = newPos;
    }
    return 1;
}
}   // namespace f4m_140ec6440

// @f4 0x140ec64e0
// <lambda_093ec977db1ba9adb2da2755132eb589>::operator()   playercharacter.cpp:8513
namespace f4m_140ec64f0 {
extern "C" void BGSSaveGameBuffer_SaveFormID_2(void* self, uint32_t a, uint32_t b);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Buf_140ec64f0 {
    uint8_t unk00[8];
    void* data;
    uint32_t unk10;
    uint32_t unk14;
};

struct Cls_140ec64f0 {
    Buf_140ec64f0** unk00;
};

extern "C" int lambda_093ec977_op_call(Cls_140ec64f0* self, uint32_t* a, uint32_t* b)
{
    uint32_t edx = *a;
    Buf_140ec64f0* buf = *self->unk00;
    BGSSaveGameBuffer_SaveFormID_2(buf, edx, 0);

    Buf_140ec64f0* buf2 = *self->unk00;
    uint32_t ebp = *b;
    uint32_t edi = buf2->unk14 + 4;
    if (edi > buf2->unk10) {
        BGSSaveGameBuffer_ExpandBuffer(buf2, edi);
    }
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(buf2->data) + buf2->unk14) = ebp;
    buf2->unk14 = edi;

    Buf_140ec64f0* buf3 = *self->unk00;
    float xmm6 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(b) + 4);
    uint32_t edi2 = buf3->unk14 + 4;
    if (edi2 > buf3->unk10) {
        BGSSaveGameBuffer_ExpandBuffer(buf3, edi2);
    }
    *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(buf3->data) + buf3->unk14) = xmm6;
    buf3->unk14 = edi2;

    return 1;
}
}   // namespace f4m_140ec64f0

// @f4 0x140ec65b0
// <lambda_4ea82291a2181d5a203713a4308bb5a7>::operator()   playercharacter.cpp:8574
namespace f4m_140ec65c0 {
class ByteWriter_140ec65c0
{
public:
    char pad00[8];
    uint8_t* data;              // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14
};

struct Saver_140ec65c0
{
    ByteWriter_140ec65c0* writer;
};

struct Entry_140ec65c0
{
    uint32_t id;
    float value;
};

void BGSSaveGameBuffer_SaveFormID_2(ByteWriter_140ec65c0* writer, uint32_t key, uint32_t flag);
void BGSSaveGameBuffer_ExpandBuffer(ByteWriter_140ec65c0* writer, uint32_t newCapacity);

int lambda_4ea82291_op_call(Saver_140ec65c0** self, const uint32_t* key, const Entry_140ec65c0* entry)
{
    BGSSaveGameBuffer_SaveFormID_2((*self)->writer, *key, 0);

    ByteWriter_140ec65c0* writer = (*self)->writer;
    uint32_t id = entry->id;
    uint32_t newSize = writer->size + 4;
    if (newSize > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, newSize);
    *(uint32_t*)&writer->data[writer->size] = id;
    writer->size = newSize;

    writer = (*self)->writer;
    float value = entry->value;
    newSize = writer->size + 4;
    if (newSize > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, newSize);
    *(float*)&writer->data[writer->size] = value;
    writer->size = newSize;
    return 1;
}
}   // namespace f4m_140ec65c0

// @f4 0x140ec6680
// <lambda_9c36b870d9db61b1c0ff55786324e141>::operator()   playercharacter.cpp:8579
namespace f4m_140ec6690 {
struct HandleRefObject_140ec6690
{
    virtual void Unknown00();
    virtual void DeleteThis();          // 0x08
    volatile long refCount;             // 0x08
};

struct Reference_140ec6690
{
    char pad000[0x20];
    HandleRefObject_140ec6690 handleRef;   // 0x20
};

class ByteWriter_140ec6690
{
public:
    char pad00[8];
    uint8_t* data;              // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14
};

struct Saver_140ec6690
{
    ByteWriter_140ec6690* writer;
};

struct Entry_140ec6690
{
    uint32_t handle;
    float value;
};

struct ReferenceHolder_140ec6690
{
    Reference_140ec6690* pointer;
};

void BSPointerHandleManagerInterface_GetSmartPointer(uint32_t* handle, Reference_140ec6690** reference);
void BGSSaveGameBuffer_SaveFormID(ByteWriter_140ec6690* writer, Reference_140ec6690* reference, uint32_t flag);
void BGSSaveGameBuffer_ExpandBuffer(ByteWriter_140ec6690* writer, uint32_t newCapacity);

int lambda_9c36b870_op_call(Saver_140ec6690** self, const Entry_140ec6690* entry)
{
    uint32_t handle = entry->handle;
    ByteWriter_140ec6690* first = (*self)->writer;
    Reference_140ec6690* found = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&handle, &found);
    ReferenceHolder_140ec6690 holder;
    holder.pointer = found;
    BGSSaveGameBuffer_SaveFormID(first, holder.pointer, 0);
    if (holder.pointer)
    {
        HandleRefObject_140ec6690* ref = &holder.pointer->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    ByteWriter_140ec6690* writer = (*self)->writer;
    float value = entry->value;
    uint32_t newSize = writer->size + 4;
    if (newSize > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, newSize);
    *(float*)&writer->data[writer->size] = value;
    writer->size = newSize;
    return 1;
}
}   // namespace f4m_140ec6690

// @f4 0x140ec6740
// <lambda_f7a89a055bb0e3060949f5f00ee879ce>::operator()   playercharacter.cpp:8771
namespace f4m_140ec6750 {
class NegatedResultSource;
bool BGSInstancedQuestObjective_IsValid(NegatedResultSource* source);   // the check

// src: the function's name is not known. Stores the inverse of BGSInstancedQuestObjective_IsValid(second argument) through the third and
// returns 1.
uint32_t lambda_f7a89a05_op_call(void* owner, NegatedResultSource* source, bool* result)
{
    *result = !BGSInstancedQuestObjective_IsValid(source);
    return 1;
}
}   // namespace f4m_140ec6750

// @f4 0x140ec6770
// <lambda_f7a89a055bb0e3060949f5f00ee879ce>::<helper_func_cdecl>   playercharacter.cpp:8774
namespace f4m_140ec6780 {
class NegatedResultSource;
bool BGSInstancedQuestObjective_IsValid(NegatedResultSource* source, bool* result);   // the check

// src: the function's name is not known. Stores the inverse of BGSInstancedQuestObjective_IsValid through the second argument and returns 1.
uint32_t lambda_f7a89a05(NegatedResultSource* source, bool* result)
{
    *result = !BGSInstancedQuestObjective_IsValid(source, result);
    return 1;
}
}   // namespace f4m_140ec6780

// @f4 0x140ec67d0
// <lambda_4d5345662a5b0e5d5dff408d36a7a15d>::operator()   playercharacter.cpp:9591
namespace f4m_140ec67e0 {
class hkVector4f
{
public:
    void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBodyId
{
    uint32_t m_serialAndIndex;
};

struct ReadAccessGuard_140ec67e0
{
    ReadAccessGuard_140ec67e0(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard_140ec67e0() throw() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

class hknpBody
{
public:
    char pad00[0x60];
    hknpBodyId m_id;                // 0x60
    char pad64[0x90 - 0x64];
};

class hknpWorld
{
public:
    const hkVector4f& getBodyLinearVelocity(hknpBodyId bodyId) const;

    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        ReadAccessGuard_140ec67e0 guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return m_bodies[(int)bodyId.m_serialAndIndex];
    }

    char pad00[0x20];
    hknpBody* m_bodies;             // 0x20
    char pad28[0x690 - 0x28];
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

class hknpBSWorld : public hknpWorld
{
public:
    void setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& velocity);
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& arBody);
};

namespace TESHavokUtilities
{
    void SetPlayerGrabThrownObject(bhkNPCollisionObject* apObject);
}

class hknpSpringAction
{
public:
    char pad00[0x18];
    hknpBodyId m_bodyIdA;           // 0x18
};

// Captures of the PlayerCharacter.cpp spring-action lambda (by reference).
struct Lambda_140ec67e0
{
    hknpBSWorld*& pWorld;
    const hkVector4f& velocityChange;

    int lambda_4d534566_op_call(hknpSpringAction* const& arSpringAction) const;
};

// src: PC_PDB_2019 0x140ec67e0 (<lambda_4d5345662a5b0e5d5dff408d36a7a15d>::operator())
int Lambda_140ec67e0::lambda_4d534566_op_call(hknpSpringAction* const& arSpringAction) const
{
    const hknpBody& body = pWorld->getBody(arSpringAction->m_bodyIdA);
    TESHavokUtilities::SetPlayerGrabThrownObject(bhkNPCollisionObject::Getbhk(body));
    hkVector4f newLinVel;
    newLinVel.setAdd(velocityChange, pWorld->getBodyLinearVelocity(body.m_id));
    pWorld->setBodyLinearVelocity(body.m_id, newLinVel);
    return 1;
}
}   // namespace f4m_140ec67e0

// @f4 0x140ec68a0
// <lambda_505fc073ecc3209130127ebca49ecabb>::operator()   playercharacter.cpp:9651
namespace f4m_140ec68b0 {
extern "C" float bhkNPCollisionObject_GetMass(void* self);

struct Obj_140ec68b0 {
    void** unk00;
    float* unk08;
};

extern "C" int lambda_505fc073_op_call(Obj_140ec68b0* self, void* arg)
{
    if (arg != nullptr) {
        float f = bhkNPCollisionObject_GetMass(arg);
        float* p = self->unk08;
        if (f > *p) {
            *p = f;
            *self->unk00 = arg;
        }
    }
    return 0;
}
}   // namespace f4m_140ec68b0

// @f4 0x140ec6910
// <lambda_916163932b8cf750b9315ea0d4dfdb4e>::operator()   playercharacter.cpp:10455
namespace f4m_140ec6920 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};

int BSPointerHandleManagerInterface_GetSmartPointer_3(__int64, __int64);
int Actor_IsFollowing(__int64, __int64);

int lambda_91616393_op_call(__int64 obj, __int64 value, __int64 obj2)
{
    __int64 value2;
    __int64 value3;
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value4;
    __int64 value5;
    __int64 ptr4;
    unsigned int value6;
    unsigned int result;
    __int64 ptr5;
    unsigned int value7;
    value2 = (__int64)&ptr;
    value3 = value;
    ptr = 0;
    ptr2 = BSPointerHandleManagerInterface_GetSmartPointer_3(value3, value2);
    ptr3 = ptr;
    if (ptr3 != 0) {
        value4 = *(__int64*)obj;
        value5 = ptr3;
        ptr2 = Actor_IsFollowing(value5, value4);
        if ((unsigned char)ptr2 != 0) {
            ptr2 = *(__int64*)((char*)obj + 8);
            *(int*)ptr2 += 1;
            goto done;
        }
    }
    *(unsigned char*)obj2 = 1;
    done:
    if (ptr3 != 0) {
        ptr4 = ptr3 + 32;
        ptr5 = (__int64)(int*)((char*)ptr4 + 8);
        value6 = (int)_InterlockedDecrement((long*)ptr5);
        value7 = value6 & 1023;
        if (value7 == 0) {
            *(__int64*)ptr4;
            ((VObject*)ptr4)->Unk_01();
        }
    }
    result = 1;
    return result;
}
}   // namespace f4m_140ec6920

// @f4 0x140ec6af0
// <lambda_e76a39da795c9d1a5070a72d22b0970b>::operator()   playercharacter.cpp:13557
namespace f4m_140ec6b00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
    uint8_t padc[0x94];
    float ma0; // +0xa0
    float ma4; // +0xa4
    float ma8; // +0xa8
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};

int lambda_e76a39da_op_call(Object3* apArg1, Object* apArg2)
{
    Object2* value = apArg2->m20;
    if (value)
    {
        _InterlockedIncrement((long*)&value->m8);
        float f0 = value->ma0;
        float f1 = value->ma4;
        float f2 = value->ma8;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        Object4* p = apArg1->m0;
        float d0 = f0 - p->m0;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        float d1 = f1 - p->m4;
        float d2 = f2 - p->m8;
        value->ma0 = d0;
        value->ma4 = d1;
        value->ma8 = d2;
        if (_InterlockedDecrement((long*)&value->m8) == 0)
        {
            value->vf1();
        }
    }
    return 1;
}
}   // namespace f4m_140ec6b00

// @f4 0x140ec6fe0
// <lambda_50357a2865518c88df3216c8e7829bec>::operator()   playercharacter.cpp:13790
namespace f4m_140ec6ff0 {
// The shared state pointer.  src: reasoned name
extern "C" void* DAT_1458d0aa8;

// Reports whether the argument carries a live reference.  src: traced callee
extern "C" bool TESObjectCELL_HasAttachedCombinedObjects(void* argument);
// Reports whether the shared state owns the given id.  src: traced callee
extern "C" bool BSPrecomputedVisibility_MultiCellVisibilityData_IsCellVisibilityActive(void* state, uint32_t id);

// The state object; the flag byte sits at +0xe00.  src: reasoned name
struct State {
    uint8_t m_pad00[0xe00];
    uint8_t m_bit0 : 1;
    uint8_t m_bit1 : 1;
    uint8_t m_bit2 : 1;
    uint8_t m_bit3 : 1;
    uint8_t m_bit4 : 1;
    uint8_t m_bit5 : 1;
    uint8_t m_bit6 : 1;
    uint8_t m_bit7 : 1;
};

// The owner: a pointer to the state.  src: reasoned name
struct Owner {
    State* m_state00;  // +0x00
};

// The argument passed by the caller.  src: reasoned name
struct Argument {
    uint8_t m_pad00[0x14];
    uint32_t m_field14;        // +0x14
    uint8_t m_pad18[0xee - 0x18];
    uint16_t m_wordEE;         // +0xee
};

// src: reasoned name — updates and returns the state's third flag.
bool lambda_50357a28_op_call(Owner* owner, Argument* argument)
{
    owner->m_state00->m_bit3 = (argument->m_wordEE == 0)
        || (TESObjectCELL_HasAttachedCombinedObjects(argument)
            && BSPrecomputedVisibility_MultiCellVisibilityData_IsCellVisibilityActive(DAT_1458d0aa8, argument->m_field14));

    return owner->m_state00->m_bit3 != 0;
}
}   // namespace f4m_140ec6ff0

// @f4 0x140ec7080
// <lambda_6dd04e6c54e6037bdfb0b6c57e06148c>::operator()   playercharacter.cpp:14418
namespace f4m_140ec7090 {
extern "C" uint32_t BGSInventoryItem_SumStackCounts(void* self);

struct FUN_140ec7090_Inner {
    uint32_t unk00;
};

struct FUN_140ec7090_Arg1 {
    FUN_140ec7090_Inner* unk00;
    uint32_t* unk08;
};

struct FUN_140ec7090_Arg2 {
    uint8_t* unk00;
};

extern "C" int lambda_6dd04e6c_op_call(FUN_140ec7090_Arg1* self, FUN_140ec7090_Arg2* arg)
{
    uint8_t* p = arg->unk00;
    if (p != nullptr) {
        uint32_t value = p[0x1A];
        if (value == self->unk00->unk00) {
            uint32_t* counter = self->unk08;
            uint32_t result = BGSInventoryItem_SumStackCounts(arg);
            *counter += result;
        }
    }
    return 1;
}
}   // namespace f4m_140ec7090

// @f4 0x140ec7160
// <lambda_b3adb1ecc759a1d84a93aefd5e1463dc>::operator()   playercharacter.cpp:15484
namespace f4m_140ec7170 {
void TESObjectCELL_QueueReferences(void*, int);
void TESObjectCELL_QueueGrassData(void*);

int lambda_b3adb1ec_op_call(void* apArg1, void* apArg2)
{
    TESObjectCELL_QueueReferences(apArg2, 0);
    TESObjectCELL_QueueGrassData(apArg2);
    return 1;
}
}   // namespace f4m_140ec7170

// @f4 0x140ec7190
// <lambda_b3adb1ecc759a1d84a93aefd5e1463dc>::<helper_func_cdecl>   playercharacter.cpp:15489
namespace f4m_140ec71a0 {
// lambda_b3adb1ec: resets the object's state (with option 0), refreshes it and reports success.

struct ResettableObject
{
    unsigned int lambda_b3adb1ec();
    void TESObjectCELL_QueueReferences(int a_option);
    void TESObjectCELL_QueueGrassData();
};

unsigned int ResettableObject::lambda_b3adb1ec()
{
    TESObjectCELL_QueueReferences(0);
    TESObjectCELL_QueueGrassData();
    return 1;
}
}   // namespace f4m_140ec71a0

// @f4 0x140ec7270
// `anonymous namespace'::EnableLightEffects   playercharacter.cpp:15960
namespace f4m_140ec7280 {
// Processes the two byte arguments through a context.  src: traced callee
extern "C" void NiNode_ForEachChild(void* self, void* pContext);

// The context holding the two argument addresses.  src: reasoned name
struct ByteContext {
    uint8_t* m_pArg3;   // +0x00
    uint8_t* m_pArg2;   // +0x08
};

// Forwards the two byte arguments to the processor.  src: reasoned name
void EnableLightEffects_f(void* self, uint8_t arg2, uint8_t arg3)
{
    if (!self)
        return;

    ByteContext context;
    context.m_pArg3 = &arg3;
    context.m_pArg2 = &arg2;

    NiNode_ForEachChild(self, &context);
}
}   // namespace f4m_140ec7280

// @f4 0x140ec7520
// <lambda_06eeb9975051e152a759c27baf3cb34a>::operator()   playercharacter.cpp:16143
namespace f4m_140ec7530 {
class FUN_140ec7530_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();    virtual void SetEnabled(bool enabled); // 0x168
};

// Reasoned: functor; enables the target when the setting is clear; continues.
struct FUN_140ec7530_Functor
{
    int32_t lambda_06eeb997_op_call(FUN_140ec7530_Target* target);
    const bool* disabled; // 0x00
};

int32_t FUN_140ec7530_Functor::lambda_06eeb997_op_call(FUN_140ec7530_Target* target)
{
    target->SetEnabled(*disabled == 0);
    return 0;
}
}   // namespace f4m_140ec7530

// @f4 0x140ec7690
// PerkUtilities::GatherHighlightObjects   playercharacter.cpp:16879
namespace f4m_140ec76a0 {
// addr: 0x140ec76a0
// src: public symbol PC_PDB_2019 0x140ec76a0
// PerkUtilities::GatherHighlightObjects(arHighlightObjectArena)

struct Actor_140ec76a0;
struct TESObjectREFR_140ec76a0;
struct BSTObjectArenaScrapAlloc_140ec76a0;

template <class T, class Alloc, uint32_t N>
struct BSTObjectArena_140ec76a0
{
};

typedef BSTObjectArena_140ec76a0<TESObjectREFR_140ec76a0*, BSTObjectArenaScrapAlloc_140ec76a0, 32> HighlightArena_140ec76a0;

// BGSEntryPoint::HandleEntryPoint
void BGSEntryPoint_HandleEntryPoint(uint32_t entryPoint, Actor_140ec76a0* actor, float* outValue) throw();

struct BSReadWriteLock_140ec76a0
{
    void BSReadWriteLock_LockForRead() throw();   // LockForRead
    void BSReadWriteLock_UnlockRead() throw();   // UnlockRead
    uint32_t data[4];
};

struct BSAutoReadLock_140ec76a0
{
    explicit BSAutoReadLock_140ec76a0(BSReadWriteLock_140ec76a0* l) throw() : lock(l) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock_140ec76a0() throw() { if (lock) lock->BSReadWriteLock_UnlockRead(); }
    BSReadWriteLock_140ec76a0* lock;
};

struct GatherFunctor_140ec76a0
{
    float* pDistance;
    HighlightArena_140ec76a0* pArena;
};

struct GatherFunctorRef_140ec76a0
{
    GatherFunctor_140ec76a0* pFunctor;
};

struct HighlightMapA_140ec76a0
{
    char pad[0x98];
};

struct HighlightMapB_140ec76a0
{
    char pad[0x98];
};

void BSTScatterTableBase_ForEachImpl(HighlightMapA_140ec76a0* map, GatherFunctorRef_140ec76a0* functor) throw();
void BSTScatterTableBase_ForEachImpl_2(HighlightMapB_140ec76a0* map, GatherFunctorRef_140ec76a0* functor) throw();

struct LockedMapA_140ec76a0
{
    BSReadWriteLock_140ec76a0 lock;
    HighlightMapA_140ec76a0 map;

    void ForEach(GatherFunctor_140ec76a0& f)
    {
        BSAutoReadLock_140ec76a0 guard(&lock);
        GatherFunctorRef_140ec76a0 ref = { &f };
        BSTScatterTableBase_ForEachImpl(&map, &ref);
    }
};

struct LockedMapB_140ec76a0
{
    BSReadWriteLock_140ec76a0 lock;
    HighlightMapB_140ec76a0 map;

    void ForEach(GatherFunctor_140ec76a0& f)
    {
        BSAutoReadLock_140ec76a0 guard(&lock);
        GatherFunctorRef_140ec76a0 ref = { &f };
        BSTScatterTableBase_ForEachImpl_2(&map, &ref);
    }
};

struct HighlightManager_140ec76a0
{
    LockedMapA_140ec76a0 mapA;
    LockedMapB_140ec76a0 mapB;
};

struct BSTHashMapBase_140ec76a0
{
    uint32_t pad00;
    uint32_t pad04;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad14;
    void* sentinel;
    void* pad20;
    void* entries;
    uint32_t size() const { return capacity - freeCount; }
};

struct PlayerCharacterGlobals_140ec76a0
{
    char pad00[0x180];
    BSTHashMapBase_140ec76a0 map;
};

extern Actor_140ec76a0* pPlayer_f;
extern PlayerCharacterGlobals_140ec76a0* DAT_145a5fc90;
extern HighlightManager_140ec76a0* pLoadedReferenceCollection;

struct PerkUtilities_140ec76a0
{
    static void PerkUtilities_GatherHighlightObjects(HighlightArena_140ec76a0& arHighlightObjectArena);   // GatherHighlightObjects
};

void PerkUtilities_140ec76a0::PerkUtilities_GatherHighlightObjects(HighlightArena_140ec76a0& arHighlightObjectArena)
{
    float fcomponentRadarDistance = 0.0f;
    BGSEntryPoint_HandleEntryPoint(0x84, pPlayer_f, &fcomponentRadarDistance);
    if (fcomponentRadarDistance > 0.0f && DAT_145a5fc90->map.size() != 0)
    {
        {
            GatherFunctor_140ec76a0 f = { &fcomponentRadarDistance, &arHighlightObjectArena };
            pLoadedReferenceCollection->mapA.ForEach(f);
        }
        {
            GatherFunctor_140ec76a0 f = { &fcomponentRadarDistance, &arHighlightObjectArena };
            pLoadedReferenceCollection->mapB.ForEach(f);
        }
    }
}
}   // namespace f4m_140ec76a0

// @f4 0x140ec77b0
// <lambda_e51f56fd0aa5371ae9a8440db2538bf2>::operator()   playercharacter.cpp:16888
namespace f4m_140ec77c0 {
// The object whose value is looked up.  src: reasoned name
struct LookupSource {
    float* value;  // +0x00
    void* table;   // +0x08
};

// The object the slot receives.  src: reasoned name
struct TargetObject {
    char pad00[0xE0];
    void* fieldE0;  // +0xE0
};

// The global registration context.  src: reasoned name
extern "C" void* DAT_145a5fc90;

// Whether the reference passes the value test.  src: reasoned name
extern "C" bool PerkUtilities_CheckComponentRadarDistance(TargetObject* target, float value);

// Whether the object is registered in the context.  src: reasoned name
extern "C" bool FavoritesManager_DoesItemProvideComponentForFavoritedItem(void* context, void* object);

// Returns the slot owned by the table entry.  src: reasoned name
extern "C" void** BSTObjectArena_Reserve(void* table);

// Stores the reference in the slot its value selects.  src: reasoned name
int32_t lambda_e51f56fd_op_call(LookupSource* self, TargetObject* target)
{
    float value = *self->value;

    if (PerkUtilities_CheckComponentRadarDistance(target, value))
    {
        if (FavoritesManager_DoesItemProvideComponentForFavoritedItem(DAT_145a5fc90, target->fieldE0))
        {
            void** slot = BSTObjectArena_Reserve(self->table);
            if (slot != NULL)
                *slot = target;
        }
    }

    return true;
}
}   // namespace f4m_140ec77c0

// @f4 0x140ec7840
// <lambda_b9221fcdf212a58df40b4956c896b6f1>::operator()   playercharacter.cpp:16892
namespace f4m_140ec7850 {
struct Source_140ec7850
{
    float* values;              
    void* unk08;                 
};

struct Node_140ec7850
{
    uint8_t unk00[0x58];
    void* unk58;                 
    uint8_t unk60[0x18];
    void* unk78;                 
    uint8_t unk80[0x78];
    void* unkF8;                 
};

struct Object_140ec7850
{
    void* first;                 
    void* second;                
};

extern "C" bool PerkUtilities_CheckComponentRadarDistance(void* object, float value);
extern "C" void BSReadWriteLock_LockForRead(void* array);
extern "C" void BSTArray_ForEach_2(void* target, Object_140ec7850* pair);
extern "C" void BSReadWriteLock_UnlockRead(void* array);
extern "C" void* TESObjectREFR_HasContainer(void* object);
extern "C" void* BGSInventoryItem_GetScratchItem();
extern "C" void TESContainer_ForEachContainerObject_3(void* object, void** args);

int lambda_b9221fcd_op_call(Source_140ec7850* source, Node_140ec7850* node)
{
    if (PerkUtilities_CheckComponentRadarDistance(node, source->values[0]))
    {
        Object_140ec7850 pair;
        pair.first = source->unk08;
        pair.second = node;

        void* existing = node->unkF8;
        if (existing != 0)
        {
            void* array = (char*)existing + 0x78;
            BSReadWriteLock_LockForRead(array);
            BSTArray_ForEach_2((char*)existing + 0x58, &pair);
            if (array != 0)
                BSReadWriteLock_UnlockRead(array);
            return 1;
        }

        void* created = TESObjectREFR_HasContainer(node);
        if (created != 0)
        {
            void* value = BGSInventoryItem_GetScratchItem();
            void* args[2];
            args[0] = value;
            args[1] = &pair;
            TESContainer_ForEachContainerObject_3(created, args);
        }
    }
    return 1;
}
}   // namespace f4m_140ec7850

// @f4 0x140ec7920
// <lambda_f1ce30c410461108cc0020300d8e06b0>::operator()   playercharacter.cpp:16898
namespace f4m_140ec7930 {
extern "C" {
bool FavoritesManager_DoesItemProvideComponentForFavoritedItem(void* a1, void* a2);
void* BSTObjectArena_Reserve(void* a1);
}

extern void* DAT_145a5fc90;

struct Holder {
    void* field0;
    void* field8;
};

int lambda_f1ce30c4_op_call(Holder* a1, void** a2) {
    if (FavoritesManager_DoesItemProvideComponentForFavoritedItem(DAT_145a5fc90, *a2)) {
        void* value = a1->field8;
        void* p = BSTObjectArena_Reserve(a1->field0);
        if (p)
            *(void**)p = value;
        return 0;
    }
    return 1;
}
}   // namespace f4m_140ec7930

// @f4 0x140ec7a80
// <lambda_be787e3e644a29d243c70f1eead7e3ae>::operator()   playercharacter.cpp:16952
namespace f4m_140ec7a90 {
void VatsEffectControl_AddTarget(void*, void*, void*);

int lambda_be787e3e_op_call(void* apArg1, void* apArg2, void* apArg3)
{
    VatsEffectControl_AddTarget(apArg3, apArg2, apArg3);
    return 1;
}
}   // namespace f4m_140ec7a90

// @f4 0x140ec7aa0
// <lambda_be787e3e644a29d243c70f1eead7e3ae>::<helper_func_cdecl>   playercharacter.cpp:16952
namespace f4m_140ec7ab0 {
void VatsEffectControl_AddTarget(void*, void*);

int lambda_be787e3e(void* apArg1, void* apArg2)
{
    VatsEffectControl_AddTarget(apArg2, apArg2);
    return 1;
}
}   // namespace f4m_140ec7ab0

// @f4 0x140ec7ad0
// <lambda_2dc2248e1cb1cefcc4387a87234a0ed7>::operator()   playercharacter.cpp:16974
namespace f4m_140ec7ae0 {
extern uint8_t DAT_143796270[];
extern uint64_t DAT_143796290;
void BSCRC32_GenerateCRC_2(uint64_t, uint32_t, uint64_t);
void BSTScatterTableKernel_ConditionalRemoveAt(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);
void VatsEffectControl_RemoveTarget(uint64_t);

uint64_t lambda_2dc2248e_op_call(uint64_t argument1,uint32_t *argument2,uint64_t argument3)

{
  uint8_t auStackX_20 [8];
  uint32_t value1 [4];
  
  BSCRC32_GenerateCRC_2((uint64_t)(value1),(uint32_t)(*argument2),(uint64_t)(0));
  BSTScatterTableKernel_ConditionalRemoveAt((uint64_t)(reinterpret_cast<uintptr_t>(DAT_143796270)),(uint64_t)(DAT_143796290),(uint32_t)(value1[0]),(uint64_t)(argument2),(uint64_t)(auStackX_20));
  VatsEffectControl_RemoveTarget((uint64_t)(argument3));
  return 1;
}
}   // namespace f4m_140ec7ae0

// @f4 0x140ec7b40
// <lambda_2dc2248e1cb1cefcc4387a87234a0ed7>::<helper_func_cdecl>   playercharacter.cpp:16974
namespace f4m_140ec7b50 {
// lambda_2dc2248e (Game/AI/PlayerCharacter.cpp): drops a VATS effect target: takes its reference handle out of the
// handle -> target map at DAT_143796270, then removes the target from VatsEffectControl. Returns true so a
// for-each over targets carries on.
// src: PC_PDB_2019 0x140ec7b50

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR>, reduced)
class ObjectRefHandle
{
public:
    unsigned int uiHandle;
};

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned int data, unsigned int seed);
}

class VatsEffectTarget;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount, the default reference policy)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>, reduced)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

// src: PC_PDB_2019 (VatsEffectControl::RemoveTarget)
class VatsEffectControl
{
public:
    static void RemoveTarget(const BSTSmartPointer<VatsEffectTarget>& aspTarget);
};

// src: PC_PDB_2019 (BSTHashMap<ObjectRefHandle, BSTSmartPointer<VatsEffectTarget>>, reduced to its erase)
struct VatsTargetMap
{
    struct AlwaysMatchFunctor
    {
    };

    // src: PC_PDB_2019 (BSTScatterTableKernel<...>::ConditionalRemoveAt<AlwaysMatchFunctor>)
    bool ConditionalRemoveAt_FUN_140ecae00(void* apEntries, unsigned int auiHash, const ObjectRefHandle& akKey,
                                           const AlwaysMatchFunctor& akFunctor);

    bool erase(ObjectRefHandle akKey)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, akKey.uiHandle, 0);
        AlwaysMatchFunctor functor;
        return ConditionalRemoveAt_FUN_140ecae00(pEntries, hash, akKey, functor);
    }

    char unk00[0x20];
    void* pEntries;   // 20
};

extern VatsTargetMap DAT_143796270;

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// a lambda of PlayerCharacter.cpp (<helper_func_cdecl>), written as a free function
BSContainer::ForEachResult lambda_2dc2248e(const ObjectRefHandle& ahRef, const BSTSmartPointer<VatsEffectTarget>& aspTarget)
{
    DAT_143796270.erase(ahRef);
    VatsEffectControl::RemoveTarget(aspTarget);
    return BSContainer::Continue;
}
}   // namespace f4m_140ec7b50

// @f4 0x140ec7d00
// PerkUtilities::CanShowTrajectory   playercharacter.cpp:17029
namespace f4m_140ec7d10 {
class BSFixedString;

namespace InterfaceStrings
{
    // src: PC_PDB_2019 0x14204ab90
    const BSFixedString& QContainerMenu();
    // src: PC_PDB_2019 0x14204abf0
    const BSFixedString& QCookingMenu();
    // src: PC_PDB_2019 0x14204ac50
    const BSFixedString& QCraftingMenu();
    // src: PC_PDB_2019 0x14204beb0
    const BSFixedString& QPowerArmorModMenu();
    // src: PC_PDB_2019 0x14204c870
    const BSFixedString& QVATSMenu();
}

class UI // src: RTTI
{
public:
    // src: PC_PDB_2019 0x142042160
    bool GetMenuOpen(const BSFixedString& menuName);
};

namespace Workshop
{
    // src: PC_PDB_2019 0x1401ef270
    bool QEnabled();
}

struct MenuModeState // src: reasoned from the menu mode checks
{
    // Only the menu mode flag is known here.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    bool inMenuMode;
};

class ActorState // src: RTTI
{
public:
    // Other virtual functions precede and separate these movement queries.
    virtual void UnidentifiedSlot0();
    virtual void UnidentifiedSlot1();
    virtual void UnidentifiedSlot2();
    virtual void UnidentifiedSlot3();
    virtual void UnidentifiedSlot4();
    virtual void UnidentifiedSlot5();
    virtual void UnidentifiedSlot6();
    virtual void UnidentifiedSlot7();
    virtual void UnidentifiedSlot8();
    virtual void UnidentifiedSlot9();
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
    virtual bool IsSprinting() const; // src: reasoned from the movement checks
    virtual void UnidentifiedSlot32();
    virtual void UnidentifiedSlot33();
    virtual void UnidentifiedSlot34();
    virtual void UnidentifiedSlot35();
    virtual int GetFlyState() const; // src: reasoned from the movement checks

    bool IsSwimming() const // src: reasoned from the move mode bit
    {
        const unsigned short swimming = 0x400;
        return DoGetMoveModeBits(swimming);
    }

protected:
    // src: PC_PDB_2019 0x140e23070
    bool DoGetMoveModeBits(unsigned short moveModeBits) const;
};

class Actor // src: RTTI
{
public:
    // src: PC_PDB_2019 0x140e00c10
    bool IsMeleeAttacking() const;
    // src: PC_PDB_2019 0x140d72930
    bool IsJumping();

    // Only the ActorState subobject is modeled here.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    ActorState actorState;
};

extern MenuModeState* appMain;
extern UI* DAT_1458d0898; // src: PC_PDB_2019 pinstanceS
extern Actor* pPlayer_f;
extern bool bwasInMenuModeS_f; // src: PC_PDB_2019 bwasInMenuModeS

namespace
{
    // src: reasoned from the repeated menu queries
    bool IsMenuOpen(const BSFixedString& (*getMenuName)())
    {
        UI* const ui = DAT_1458d0898;
        const BSFixedString& menuName = getMenuName();
        return ui->GetMenuOpen(menuName);
    }
}

namespace PerkUtilities
{
    // src: PC_PDB_2019 0x140ec7d10
    bool CanShowTrajectory()
    {
        const bool inMenuMode = appMain->inMenuMode
            || IsMenuOpen(InterfaceStrings::QContainerMenu)
            || IsMenuOpen(InterfaceStrings::QCookingMenu)
            || IsMenuOpen(InterfaceStrings::QCraftingMenu)
            || IsMenuOpen(InterfaceStrings::QPowerArmorModMenu)
            || IsMenuOpen(InterfaceStrings::QVATSMenu);

        const bool canShow = !pPlayer_f->actorState.IsSprinting()
            && !pPlayer_f->IsMeleeAttacking()
            && !pPlayer_f->IsJumping()
            && !pPlayer_f->actorState.IsSwimming()
            && pPlayer_f->actorState.GetFlyState() == 0
            && !inMenuMode
            && bwasInMenuModeS_f == inMenuMode
            && !Workshop::QEnabled();

        bwasInMenuModeS_f = inMenuMode;
        return canShow;
    }
}
}   // namespace f4m_140ec7d10

// @f4 0x140ec8f50
// <lambda_12f48140264077f02ff866c37512314f>::operator()   aiprocess.h:1458
namespace f4m_140ec8f60 {
// src: reasoned layout from this function: the functor's arguments (a float by address, then a pointer)
struct FloatTargetArguments {
    const float* value;   // 00
    void* other;          // 08
};

// src: reasoned layout from this function: the functor (its arguments first)
struct FloatTargetFunctor {
    FloatTargetArguments* arguments;   // 00
};

// src: reasoned layout from this function: the holder (the target at +0x28)
struct FloatTargetHolder {
    uint8_t unk00[0x28];
    void* target;   // 28
};

// src: reasoned layout from this function: the second argument (the holder at +0x20)
struct FloatTargetEvent {
    uint8_t unk00[0x20];
    FloatTargetHolder* holder;   // 20
};

void MuzzleFlash_Update(void* target, float value, void* other);   // the handling

// src: the function's name is not known. Passes the functor's float and pointer to MuzzleFlash_Update for the event's target
// when there is one; returns 1.
uint32_t lambda_12f48140_op_call(FloatTargetFunctor* functor, FloatTargetEvent* event)
{
    void* target = event->holder->target;
    if (target) {
        FloatTargetArguments* arguments = functor->arguments;
        MuzzleFlash_Update(target, *arguments->value, arguments->other);
    }
    return 1;
}
}   // namespace f4m_140ec8f60

// @f4 0x140ec8fa0
// <lambda_2e48f3f68bdb1c13a7d1add340179f8c>::operator()   aiprocess.h:1458
namespace f4m_140ec8fb0 {
// src: reasoned layout from this function: the functor's arguments (a float by address, then a pointer)
struct FloatTargetArguments {
    const float* value;   // 00
    void* other;          // 08
};

// src: reasoned layout from this function: the functor (its arguments first)
struct FloatTargetFunctor {
    FloatTargetArguments* arguments;   // 00
};

// src: reasoned layout from this function: the holder (the target at +0x28)
struct FloatTargetHolder {
    uint8_t unk00[0x28];
    void* target;   // 28
};

// src: reasoned layout from this function: the second argument (the holder at +0x20)
struct FloatTargetEvent {
    uint8_t unk00[0x20];
    FloatTargetHolder* holder;   // 20
};

void MuzzleFlash_Update(void* target, float value, void* other);   // the handling

// src: the function's name is not known. Passes the functor's float and pointer to MuzzleFlash_Update for the event's target
// when there is one; returns 1.
uint32_t lambda_2e48f3f6_op_call(FloatTargetFunctor* functor, FloatTargetEvent* event)
{
    void* target = event->holder->target;
    if (target) {
        FloatTargetArguments* arguments = functor->arguments;
        MuzzleFlash_Update(target, *arguments->value, arguments->other);
    }
    return 1;
}
}   // namespace f4m_140ec8fb0

// @f4 0x140ec9200
// <lambda_1a84d0e780e785b5ccc9f8a87f627f01>::operator()   tesobjectrefr.h:1042
namespace f4m_140ec9210 {
uint64_t BGSInventoryItem_SumStackCounts(uint64_t);

uint32_t lambda_1a84d0e7_op_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value111 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value141 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        const uint32_t value181 = *reinterpret_cast<const uint32_t*>(arg2);
        *reinterpret_cast<uint64_t*>(value111) = value141;
        const uint64_t value241 = *reinterpret_cast<const uint64_t*>(value111 + 0x8);
        if (!(value241 == 0)) {
            *reinterpret_cast<uint32_t*>(value241 + 0x20) = (value181 < 1) ? 1 : value181;
        }
        const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value571 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value611 = *reinterpret_cast<const uint64_t*>(value541);
        if (!(value611 == 0)) {
            const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value571);
            const uint8_t value721 = *reinterpret_cast<const uint8_t*>(value611 + 0x1a);
            const uint32_t value771 = *reinterpret_cast<const uint32_t*>(value691);
            if (!(static_cast<uint32_t>(value721) != value771)) {
                const uint64_t value821 = *reinterpret_cast<const uint64_t*>(value571 + 0x8);
                const uint64_t callResult891 = BGSInventoryItem_SumStackCounts(value541);
                *reinterpret_cast<uint32_t*>(value821) = (*reinterpret_cast<const uint32_t*>(value821) + static_cast<uint32_t>(callResult891));
            }
        }
    }
    return 1;
}
}   // namespace f4m_140ec9210

// @f4 0x140ec9300
// <lambda_e15454ee7c98f4f52d50859e6b3f00c4>::operator()   bgsloadedreferencecollection.h:59
namespace f4m_140ec9310 {
struct HandleRefObject_140ec9310
{
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Reference_140ec9310
{
    char pad000[0x20];
    HandleRefObject_140ec9310 handleRef;   // 0x20
    char pad030[0xe0 - 0x30];
    void* field_e0;
};

struct Target_140ec9310
{
    void* slot;     // 0
    void* sink;     // 8
};

struct Ctx_140ec9310
{
    float* value;
    void* sink;
};

struct Visitor_140ec9310
{
    Ctx_140ec9310* ctx;

    int lambda_e15454ee_op_call(void* unused, const uint32_t* handle);
};

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, Reference_140ec9310** reference);
bool PerkUtilities_CheckComponentRadarDistance(Reference_140ec9310* ref, float value);
bool FavoritesManager_DoesItemProvideComponentForFavoritedItem(void* a, void* b);
Reference_140ec9310** BSTObjectArena_Reserve(void* sink);
extern void* DAT_145a5fc90;

int Visitor_140ec9310::lambda_e15454ee_op_call(void* unused, const uint32_t* handle)
{
    Reference_140ec9310* found = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, &found);
    Reference_140ec9310* reference = found;
    if (reference)
    {
        Ctx_140ec9310* c = ctx;
        if (PerkUtilities_CheckComponentRadarDistance(reference, *c->value) && FavoritesManager_DoesItemProvideComponentForFavoritedItem(DAT_145a5fc90, reference->field_e0))
        {
            Reference_140ec9310** slot = BSTObjectArena_Reserve(c->sink);
            if (slot)
                *slot = reference;
        }
        HandleRefObject_140ec9310* ref = &reference->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return 1;
}
}   // namespace f4m_140ec9310

// @f4 0x140ec9450
// <lambda_1027b6579103eac4e2677c2a37f8e8ab>::operator()   tesobjectrefr.h:1042
namespace f4m_140ec9460 {
struct Object_140ec9460;
struct Object2_140ec9460;
struct Object3_140ec9460;
struct Object4_140ec9460;
struct Object5_140ec9460;
struct Object6_140ec9460;

struct Object_140ec9460
{
    Object3_140ec9460* m0; 
    Object5_140ec9460* m8; 
};

struct Object2_140ec9460
{
    int m0; 
    uint8_t pad4[0x4];
    void* m8; 
};

struct Object3_140ec9460
{
    void* m0; 
    Object4_140ec9460* m8; 
};

struct Object4_140ec9460
{
    uint8_t pad0[0x20];
    int m20; 
};

struct Object5_140ec9460
{
    void* m0; 
    void* m8; 
};

struct Object6_140ec9460
{
    void* m0; 
};

extern void* DAT_145a5fc90;
Object6_140ec9460* BSTObjectArena_Reserve(void*);
extern "C" unsigned char FavoritesManager_DoesItemProvideComponentForFavoritedItem(void*, void*, void*);

int lambda_1027b657_op_call(Object_140ec9460* apArg1, Object2_140ec9460* apArg2)
{
    int value9 = 1;
    if (apArg2 != 0)
    {
        Object3_140ec9460* value = apArg1->m0;
        int value2 = apArg2->m0;
        apArg1->m0->m0 = apArg2->m8;
        if (value->m8 != 0)
        {
            value->m8->m20 = ((unsigned int)value2 < 1 ? 1 : value2);
        }
        Object5_140ec9460* value4 = apArg1->m8;
        Object3_140ec9460* value5 = apArg1->m0;
        void* arg2 = value5->m0;
        unsigned char result = FavoritesManager_DoesItemProvideComponentForFavoritedItem(DAT_145a5fc90, arg2, value);
        int value8 = 1;
        if (result != 0)
        {
            void* value6 = value4->m8;
            Object6_140ec9460* result2 = (Object6_140ec9460*)BSTObjectArena_Reserve(value4->m0);
            if (result2 != 0)
            {
                result2->m0 = value6;
            }
            value8 = 0;
        }
        value9 = value8;
    }
    return value9;
}
}   // namespace f4m_140ec9460

// @f4 0x140ec9580
// <lambda_65b6c220d309e753342ba8b46d6d2240>::operator()   aiprocess.h:1453
namespace f4m_140ec9590 {
// src: reasoned layout from this function: the functor's arguments (a float by address, then a pointer)
struct FloatTargetArguments {
    const float* value;   // 00
    void* other;          // 08
};

// src: reasoned layout from this function: the functor's capture (the arguments first)
struct FloatTargetCapture {
    FloatTargetArguments* arguments;   // 00
};

// src: reasoned layout from this function: the functor (its capture first)
struct FloatTargetFunctor2 {
    FloatTargetCapture* capture;   // 00
};

// src: reasoned layout from this function: the holder (the target at +0x28)
struct FloatTargetHolder {
    uint8_t unk00[0x28];
    void* target;   // 28
};

// src: reasoned layout from this function: the second argument (the holder at +0x20)
struct FloatTargetEvent {
    uint8_t unk00[0x20];
    FloatTargetHolder* holder;   // 20
};

void MuzzleFlash_Update(void* target, float value, void* other);   // the handling

// src: the function's name is not known. Passes the captured float and pointer to MuzzleFlash_Update for the event's target
// when there is one; returns 1.
uint32_t lambda_65b6c220_op_call(FloatTargetFunctor2* functor, FloatTargetEvent* event)
{
    void* target = event->holder->target;
    if (target) {
        FloatTargetArguments* arguments = functor->capture->arguments;
        MuzzleFlash_Update(target, *arguments->value, arguments->other);
    }
    return 1;
}
}   // namespace f4m_140ec9590

// @f4 0x140ec95d0
// <lambda_bb364c9985001d67dac9a77b7a4b47c4>::operator()   aiprocess.h:1453
namespace f4m_140ec95e0 {
// src: reasoned layout from this function: the functor's arguments (a float by address, then a pointer)
struct FloatTargetArguments {
    const float* value;   // 00
    void* other;          // 08
};

// src: reasoned layout from this function: the functor's capture (the arguments first)
struct FloatTargetCapture {
    FloatTargetArguments* arguments;   // 00
};

// src: reasoned layout from this function: the functor (its capture first)
struct FloatTargetFunctor2 {
    FloatTargetCapture* capture;   // 00
};

// src: reasoned layout from this function: the holder (the target at +0x28)
struct FloatTargetHolder {
    uint8_t unk00[0x28];
    void* target;   // 28
};

// src: reasoned layout from this function: the second argument (the holder at +0x20)
struct FloatTargetEvent {
    uint8_t unk00[0x20];
    FloatTargetHolder* holder;   // 20
};

void MuzzleFlash_Update(void* target, float value, void* other);   // the handling

// src: the function's name is not known. Passes the captured float and pointer to MuzzleFlash_Update for the event's target
// when there is one; returns 1.
uint32_t lambda_bb364c99_op_call(FloatTargetFunctor2* functor, FloatTargetEvent* event)
{
    void* target = event->holder->target;
    if (target) {
        FloatTargetArguments* arguments = functor->capture->arguments;
        MuzzleFlash_Update(target, *arguments->value, arguments->other);
    }
    return 1;
}
}   // namespace f4m_140ec95e0

// @f4 0x140ec9710
// <lambda_649e322959046049159018fd8a7b1a28>::operator()   aiprocess.h:1441
namespace f4m_140ec9720 {
struct CodeValue
{
    uint8_t value;
};

struct SourceCode
{
    uint8_t unknown000[0x1a];
    uint8_t value;
};

struct TargetHolder
{
    uint8_t unknown000[0x28];
    void* target;
};

struct FloatValue
{
    float value;
};

struct ValueNode
{
    FloatValue* floatValue;
    void* unknown008;
};

struct ChainHead
{
    ValueNode* unknown000;
};

struct NodeLink
{
    ChainHead* unknown000;
};

struct ObjectData
{
    CodeValue* code;
    NodeLink* unknown008;
};

struct SourceData
{
    SourceCode* code;
    uint8_t unknown008[0x18];
    TargetHolder* unknown020;
};

extern "C" void MuzzleFlash_Update(void* first, float value, void* third);

int lambda_649e3229_op_call(ObjectData* object, SourceData* source)
{
    if (source->code->value == object->code->value)
    {
        void* target = source->unknown020->target;
        if (target != NULL)
        {
            ValueNode* node = object->unknown008->unknown000->unknown000;
            FloatValue* floatValue = node->floatValue;
            MuzzleFlash_Update(target, floatValue->value, node->unknown008);
        }
    }
    return 1;
}
}   // namespace f4m_140ec9720

// @f4 0x140ec9780
// <lambda_8f0ff6774958dfe0e1657b23c578b6c7>::operator()   aiprocess.h:1441
namespace f4m_140ec9790 {
struct CodeValue
{
    uint8_t value;
};

struct SourceCode
{
    uint8_t unknown000[0x1a];
    uint8_t value;
};

struct TargetHolder
{
    uint8_t unknown000[0x28];
    void* target;
};

struct FloatValue
{
    float value;
};

struct ValueNode
{
    FloatValue* floatValue;
    void* unknown008;
};

struct ChainHead
{
    ValueNode* unknown000;
};

struct NodeLink
{
    ChainHead* unknown000;
};

struct ObjectData
{
    CodeValue* code;
    NodeLink* unknown008;
};

struct SourceData
{
    SourceCode* code;
    uint8_t unknown008[0x18];
    TargetHolder* unknown020;
};

extern "C" void MuzzleFlash_Update(void* first, float value, void* third);

int lambda_8f0ff677_op_call(ObjectData* object, SourceData* source)
{
    if (source->code->value == object->code->value)
    {
        void* target = source->unknown020->target;
        if (target != NULL)
        {
            ValueNode* node = object->unknown008->unknown000->unknown000;
            FloatValue* floatValue = node->floatValue;
            MuzzleFlash_Update(target, floatValue->value, node->unknown008);
        }
    }
    return 1;
}
}   // namespace f4m_140ec9790

// @f4 0x140ecab00
// BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_f7a89a055bb0e3060949f5f00ee879ce> >   bstarray.h:614
namespace f4m_140ecab10 {
struct Elem_140ecab10 {
    uint64_t words[2];
};

extern "C" bool BGSInstancedQuestObjective_IsValid(Elem_140ecab10* item);

struct Array_140ecab10 : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem_140ecab10* Data() const { return static_cast<Elem_140ecab10*>(data); }

    Elem_140ecab10* RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(Elem_140ecab10));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    Elem_140ecab10* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem_140ecab10));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct EndIter_140ecab10 {
    Elem_140ecab10* ptr;
    EndIter_140ecab10(const Array_140ecab10* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~EndIter_140ecab10() {}
};

// Iterates array elements and removes entries flagged by the predicate.
// src: PC_PDB_2019 0x140ecab10
void Array_140ecab10::ForEachRemovable(void* ctx, bool fastRemove) {
    (void)ctx;
    Elem_140ecab10* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter_140ecab10(this).ptr && result == 1) {
        bool removeItem = !BGSInstancedQuestObjective_IsValid(it);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_140ecab10

// @f4 0x140ecbb30
// BSTArray<unsigned int,BSTSmallArrayHeapAllocator<16> >::CopyTo<unsigned int,BSTSmallArrayHeapAllocator<16> >   bstarray.inl:166
namespace f4m_140ecbb40 {
template <class T, class Allocator>
class BSTArray;

template <>
class BSTArray<uint32_t, BSTSmallArrayHeapAllocator<16> > : public BSTSmallArrayHeapAllocator<16>, public BSTArrayBase
{
    typedef uint32_t T;

public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    uint32_t QAllocFlags() const { return *reinterpret_cast<const uint32_t*>(ExtendedBuffer); }
    uint32_t QCapacity() const { return QAllocFlags() & 0x7FFFFFFF; }
    T* QData() { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<T*>(ExtendedBuffer + 8) : *reinterpret_cast<T**>(ExtendedBuffer + 8); }
    const T* QData() const { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<const T*>(ExtendedBuffer + 8) : *reinterpret_cast<T* const*>(ExtendedBuffer + 8); }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : QData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : QData() + size); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140ecbb40
template <>
bool BSTArray<uint32_t, BSTSmallArrayHeapAllocator<16> >::CopyTo<uint32_t, BSTSmallArrayHeapAllocator<16> >(BSTArray<uint32_t, BSTSmallArrayHeapAllocator<16> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.QCapacity();
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >(&arDestArray), uiCapacity, size, sizeof(T)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140ecbb40

// @f4 0x140ecd7a0
// Find<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,float>,<lambda_7864a3a78b7564ed4b5c1c2048ad3876>,BSTArrayHeapAllocator,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<2   bstarrayalg.h:197
namespace f4m_140ecd7b0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride8FromIndex_140ecd7b0(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 2 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140ecd7b0

// @f4 0x140ecd8b0
// Find<BGSBehaviorRootData,<lambda_066cde1d6fc7ada0b121bed6859a1d51>,BSScrapArrayAllocator,bool>   bstarrayalg.h:197
namespace f4m_140ecd8c0 {
struct SearchEntry
{
    uint8_t unknown000[0x18];
    uint8_t key;
    uint8_t unknown019[0x7];
};

struct SearchObject
{
    uint8_t unknown000[0x8];
    SearchEntry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint8_t key;
};

int Find_82(SearchObject* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].key == target->key)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_140ecd8c0

// @f4 0x140ecd960
// FindFirstGreaterEqualSorted<TESObjectREFR *,<lambda_2a26719a3a9a1578481f7fae8dc7df56>,BSScrapArrayAllocator,TESObjectREFR *>   bstarrayalg.inl:262
namespace f4m_140ecd970 {
void FindFirstGreaterEqualSorted_f(void* apA, void* apB, void* apC, void* apOut);

void FindFirstGreaterEqualSorted_2(void* apA, void* apB, void* apC)
{
	char acBuffer[8];
	FindFirstGreaterEqualSorted_f(apA, apB, apC, acBuffer);
}
}   // namespace f4m_140ecd970

// @f4 0x140ecd980
// FindFirstGreaterEqualSorted<TESObjectREFR *,<lambda_2a26719a3a9a1578481f7fae8dc7df56>,BSScrapArrayAllocator,TESObjectREFR *>   bstarrayalg.inl:210
namespace f4m_140ecd990 {
// src: PC_PDB_2019 0x140ecd990
// Donor: 0x1400cdf30 (FindFirstGreaterEqualSorted)

extern "C" TESObjectREFR* pPlayer_f;
extern "C" float TESObjectREFR_GetDistanceSqFromReference(const TESObjectREFR* apThis, const TESObjectREFR* apTarget, bool abA, bool abB, bool abC);

struct Lambda_2a26719a3a9a1578481f7fae8dc7df56
{
    int operator()(const TESObjectREFR* apA, const TESObjectREFR* apB) const
    {
        TESObjectREFR* pPlayer = pPlayer_f;
        float fDistA = TESObjectREFR_GetDistanceSqFromReference(apA, pPlayer, false, false, true);
        float fDistB = TESObjectREFR_GetDistanceSqFromReference(apB, pPlayer, false, false, true);
        return static_cast<int>(fDistA - fDistB);
    }
};

unsigned int FindFirstGreaterEqualSorted_f(
    const BSTArray<TESObjectREFR*, BSScrapArrayAllocator>& arArray,
    TESObjectREFR* const& arValue,
    const Lambda_2a26719a3a9a1578481f7fae8dc7df56& arFunctor,
    bool& arbFoundExact)
{
    int iFound = -1;
    arbFoundExact = false;

    if (arArray.size == 0) {
        iFound = 0;
    } else {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size) - 1;

        while (iLow <= iHigh && iFound == -1) {
            int iMid = ((iHigh - iLow) >> 1) + iLow;
            TESObjectREFR* const* pData = static_cast<TESObjectREFR* const*>(arArray.data);
            int iComp = arFunctor(arValue, pData[static_cast<unsigned int>(iMid)]);
            if (iComp > 0) {
                iLow = iMid + 1;
            } else if (iComp < 0) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        }

        if (iFound == -1) {
            iFound = iLow;
        }
    }

    return static_cast<unsigned int>(iFound);
}
}   // namespace f4m_140ecd990

// @f4 0x140ecdb90
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_247a5d98929380ad2a2ee0164075646f> >   bstarray.h:700
namespace f4m_140ecdba0 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class BGSKeyword;class TBO_InstanceData;class EffectSetting;class Actor;
class IKeywordFormBase {public:virtual ~IKeywordFormBase();virtual bool HasKeyword(const BGSKeyword*,const TBO_InstanceData*)const=0;};
class MagicItem {public:const IKeywordFormBase& Keywords()const{return *reinterpret_cast<const IKeywordFormBase*>(reinterpret_cast<const char*>(this)+128);}};
class ActiveEffect {public:
 MagicItem* Spell()const{return *reinterpret_cast<MagicItem*const*>(reinterpret_cast<const char*>(this)+72);}
 EffectSetting* QEffectSetting()const;
};
class ExtraDataList {public:TBO_InstanceData* GetInstanceData()const;};
class TESObjectREFR {public:ExtraDataList* ExtraData()const{return *reinterpret_cast<ExtraDataList*const*>(reinterpret_cast<const char*>(this)+256);}};
class MagicTarget {public:void Dispel(const EffectSetting*,Actor*);};
class PlayerCharacter {public:MagicTarget& Target(){return *reinterpret_cast<MagicTarget*>(reinterpret_cast<char*>(this)+272);}};
extern PlayerCharacter* pPlayer_f;struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {T* pPtr;public:T* get()const{return pPtr;}};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
 template<class F>BSContainer::ForEachResult ForEach(const F&);
};
struct KeywordEffectDispelVisitor {
 BGSKeyword* const& keyword;TESObjectREFR* owner;
 BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& entry)const {
  MagicItem* item=entry.get()?entry.get()->Spell():0;
  if(item){
   TBO_InstanceData* instance=owner->ExtraData()->GetInstanceData();
   if(item->Keywords().HasKeyword(keyword,instance)){
    ActiveEffect* effect=entry.get();PlayerCharacter* player=pPlayer_f;
    EffectSetting* setting=effect->QEffectSetting();player->Target().Dispel(setting,0);
   }
  }
  return BSContainer::Continue;
 }
};
// src: PC_PDB_2019 0x140ecdba0
// src: reasoned name for the keyword effect callback captures
template<>
template<>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<KeywordEffectDispelVisitor>(const KeywordEffectDispelVisitor& functor) {
 BSTArrayConstIterator<BSTSmartPointer<ActiveEffect> > current=begin();const BSTSmartPointer<ActiveEffect>* finish=end();
 BSContainer::ForEachResult result=BSContainer::Continue;
 for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}
 return result;
}
}   // namespace f4m_140ecdba0

// @f4 0x140ecdc60
// ActiveEffectList::ForEach<<lambda_247a5d98929380ad2a2ee0164075646f> >   magictarget.h:69
namespace f4m_140ecdc70 {
class TESObjectREFR;

void BSTArray_ForEach_3(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach()
{
    unk18++;
    BSTArray_ForEach_3(this);
    unk18--;
}
}   // namespace f4m_140ecdc70

// @f4 0x140ecdc90
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_30fee536c4cde5c693ff46ead180ef5d> >   bstarray.h:712
namespace f4m_140ecdca0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// The base object of an equipped item; only the form type byte is read here.
struct EquippedObject
{
    uint8_t pad00[0x1a];
    uint8_t formType;
};

// One entry of the equipped item list (40 bytes).
struct EquippedItem
{
    EquippedObject* pObject;
    uint8_t pad08[0x20];
};

struct EquipVisitContext;

// Visits one equipped item that passed the form type filter.
BSContainer::ForEachResult lambda_f601dcb3_op_call(EquipVisitContext* pContext, const EquippedItem* pItem);

// The closure that forwards every equipped item of the requested form type.
struct EquippedItemTypeFilter
{
    const uint8_t* pFormType;
    EquipVisitContext* pContext;

    BSContainer::ForEachResult operator()(const EquippedItem& item) const
    {
        if (item.pObject->formType == *pFormType)
            return lambda_f601dcb3_op_call(pContext, &item);
        return BSContainer::kContinue;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const T* pEntry;
    };

    const_iterator begin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const_iterator end() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 0x140ecdca0
template <>
template <>
BSContainer::ForEachResult BSTArray<EquippedItem, BSTArrayHeapAllocator>::ForEach<EquippedItemTypeFilter>(const EquippedItemTypeFilter& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const EquippedItem& item : *this)
    {
        eResult = functor(item);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_140ecdca0

// @f4 0x140ecdd30
// BSTArray<hkRefPtr<hknpBSMouseSpringAction>,BSTArrayHeapAllocator>::ForEach<<lambda_4d5345662a5b0e5d5dff408d36a7a15d> >   bstarray.h:712
namespace f4m_140ecdd40 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_4d534566_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_4(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_4d534566_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140ecdd40

// @f4 0x140ecdec0
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_649e322959046049159018fd8a7b1a28> >   bstarray.h:712
namespace f4m_140ecded0 {
struct TypedFormEntry { void* form; void* owner; void* extra; void* metadata; void* state; };
struct TypedFormArray { BSTArrayHeapAllocator allocator; BSTArrayBase base; };
struct FormVisitorValue { const float* amount; void* context; };
struct TypedFormVisitor { const unsigned char* type; FormVisitorValue*** value; };
extern void MuzzleFlash_Update(void* target, float amount, void* context);
// src: reasoned name; applies a supplied value to targets on matching form-type entries.
int ApplyValueToMatchingForms(TypedFormArray* array, TypedFormVisitor* visitor)
{
    TypedFormEntry* entry = !array->base.size ? 0 : static_cast<TypedFormEntry*>(array->allocator.data);
    TypedFormEntry* end = !array->base.size ? 0 : static_cast<TypedFormEntry*>(array->allocator.data) + array->base.size;
    for (; entry != end; ++entry) {
        if (*(static_cast<unsigned char*>(entry->form) + 0x1a) == *visitor->type) {
            void* target = *reinterpret_cast<void**>(static_cast<char*>(entry->state) + 0x28);
            if (target) {
                FormVisitorValue* value = **visitor->value;
                MuzzleFlash_Update(target, *value->amount, value->context);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140ecded0

// @f4 0x140ecdf70
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_6dd04e6c54e6037bdfb0b6c57e06148c> >   bstarray.h:712
namespace f4m_140ecdf80 {
struct Item_140ecdf80
{
    char pad00[0x1a];
    uint8_t kind;               // 0x1a
};

struct Element_140ecdf80
{
    Item_140ecdf80* item;       // 0x00
    void* extra;                // 0x08
};

struct Context_140ecdf80
{
    const uint32_t* kind;       // 0x00
    int* total;                 // 0x08
};

int BGSInventoryItem_SumStackCounts(Element_140ecdf80* e);

class Array_140ecdf80
{
public:
    Element_140ecdf80* data;    // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Element_140ecdf80* begin() { return size == 0 ? 0 : data; }
    Element_140ecdf80* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_5(Context_140ecdf80* ctx);
};

int Array_140ecdf80::BSTArray_ForEach_5(Context_140ecdf80* ctx)
{
    Element_140ecdf80* it = begin();
    Element_140ecdf80* last = end();
    for (; it != last; ++it)
    {
        if (it->item && it->item->kind == *ctx->kind)
            *ctx->total += BGSInventoryItem_SumStackCounts(it);
    }
    return 1;
}
}   // namespace f4m_140ecdf80

// @f4 0x140ecdff0
// BGSInventoryList::ForEach<<lambda_6dd04e6c54e6037bdfb0b6c57e06148c> >   bgsinventorylist.h:151
namespace f4m_140ece000 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140ece000 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140ece000* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140ece000* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140ece000 {
    explicit ReadLockGuard140ece000(ReadWriteLock140ece000* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140ece000() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140ece000* lock;
};

struct Collection140ece000 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140ece000 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_5(void* items, void* argument) throw();

// Run BSTArray_ForEach_5 on the items under the read lock.
void Collection140ece000::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard140ece000 guard(&lock);
    BSTArray_ForEach_5(items, argument);
}
}   // namespace f4m_140ece000

// @f4 0x140ece0a0
// BSTArray<EquippedItem,BSScrapArrayAllocator>::ForEach<<lambda_81847629b7d7a3e80acd239482208945> >   bstarray.h:700
namespace f4m_140ece0b0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSScrapArrayAllocator
{
public:
    void* pHeap;
    uint8_t* pBuffer;
    uint32_t uiCapacity;
};

class BGSEquipSlot;

// Object and instance data of one equipped item.
class BGSObjectInstance
{
public:
    void* pObject;
    void* pInstanceData;
};

// One entry of the equipped item list (40 bytes).
struct EquippedItem
{
    BGSObjectInstance Item;
    const BGSEquipSlot* pSlot;
    uint8_t pad18[0x10];
};

class TESObjectREFR
{
public:
    bool CanUnequipObject(const BGSObjectInstance& arItem, const BGSEquipSlot* apSlot) const;
};

class Actor : public TESObjectREFR
{
};

class ActorEquipManager
{
public:
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arItem, uint32_t auiNumber, const BGSEquipSlot* apSlot,
                       uint32_t auiStackID, bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow,
                       const BGSEquipSlot* apSlotBeingReplaced);
};

extern ActorEquipManager* DAT_1459d75c8;

// Unequips every item of the actor that the game allows to be taken off.
struct UnequipAllFunctor
{
    Actor* pActor;

    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (pActor->CanUnequipObject(arItem.Item, arItem.pSlot))
            DAT_1459d75c8->UnequipObject(pActor, arItem.Item, 1, arItem.pSlot, 0xFFFFFFFF, true, false, true, false, 0);
        return BSContainer::kContinue;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const T* pEntry;
    };

    const T* GetData() const { return reinterpret_cast<const T*>(this->pBuffer); }
    const_iterator begin() const { return size == 0 ? 0 : GetData(); }
    const_iterator end() const { return size == 0 ? 0 : GetData() + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 0x140ece0b0
template <>
template <>
BSContainer::ForEachResult BSTArray<EquippedItem, BSScrapArrayAllocator>::ForEach<UnequipAllFunctor>(const UnequipAllFunctor& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const EquippedItem& item : *this)
    {
        eResult = functor(item);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_140ece0b0

// @f4 0x140ece180
// LoadedReferenceMap::ForEach<<lambda_81a98a738f32f20ff29dd7e4e69ded0b> >   bgsloadedreferencecollection.h:58
namespace f4m_140ece190 {
void BSReadWriteLock_LockForRead(void*);
void BSTScatterTableBase_ForEachImpl_4(void*, void*);
void BSReadWriteLock_UnlockRead(void*);

void LoadedReferenceMap_ForEach(void* apArg1, void* apArg2)
{
    BSReadWriteLock_LockForRead(apArg1);
    BSTScatterTableBase_ForEachImpl_4((uint8_t*)apArg1 + 0x10, apArg2);
    if (apArg1 != 0)
    {
        BSReadWriteLock_UnlockRead(apArg1);
    }
}
}   // namespace f4m_140ece190

// @f4 0x140ece1d0
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_8f0ff6774958dfe0e1657b23c578b6c7> >   bstarray.h:712
namespace f4m_140ece1e0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
struct TypedFormEntry { void* form; void* owner; void* extra; void* metadata; void* state; };
struct TypedFormArray { BSTArrayHeapAllocator allocator; BSTArrayBase base; };
struct FormVisitorValue { const float* amount; void* context; };
struct TypedFormVisitor { const unsigned char* type; FormVisitorValue*** value; };
extern void MuzzleFlash_Update(void* target, float amount, void* context);
// src: reasoned name; applies a supplied value to targets on matching form-type entries.
int ApplyValueToMatchingForms_140ece1e0(TypedFormArray* array, TypedFormVisitor* visitor)
{
    TypedFormEntry* entry = !array->base.size ? 0 : static_cast<TypedFormEntry*>(array->allocator.data);
    TypedFormEntry* end = !array->base.size ? 0 : static_cast<TypedFormEntry*>(array->allocator.data) + array->base.size;
    for (; entry != end; ++entry) {
        if (*(static_cast<unsigned char*>(entry->form) + 0x1a) == *visitor->type) {
            void* target = *reinterpret_cast<void**>(static_cast<char*>(entry->state) + 0x28);
            if (target) {
                FormVisitorValue* value = **visitor->value;
                MuzzleFlash_Update(target, *value->amount, value->context);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140ece1e0

// @f4 0x140ece270
// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,float>,BSTArrayHeapAllocator>::ForEach<<lambda_9c36b870d9db61b1c0ff55786324e141> >   bstarray.h:700
namespace f4m_140ece280 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_9c36b870_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_6(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_9c36b870_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140ece280

// @f4 0x140ece360
// BSTArray<EquippedItem,BSScrapArrayAllocator>::ForEach<<lambda_a9a889ce7eb889ac65e5fa8e614b21d9> >   bstarray.h:700
namespace f4m_140ece370 {
// A 40-byte array entry; its fields are not known yet.
struct Entry_140dd2080_140ece370 {
    uint64_t data[5];
};

// The owner: an array of entries after an 8-byte header.
struct Owner_140dd2080_140ece370 {
    void* header;
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
};

int lambda_a9a889ce_op_call(void* context, Entry_140dd2080_140ece370* entry);

int BSTArray_ForEach_8(Owner_140dd2080_140ece370* owner, void* context) {
    Entry_140dd2080_140ece370* last = 0;
    Entry_140dd2080_140ece370* it = 0;
    if (owner->entryCount.size) {
        it = static_cast<Entry_140dd2080_140ece370*>(owner->entries.data);
    }
    if (owner->entryCount.size) {
        last = static_cast<Entry_140dd2080_140ece370*>(owner->entries.data) + owner->entryCount.size;
    }
    int result = 1;
    for (; it != last; ++it) {
        result = lambda_a9a889ce_op_call(context, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140ece370

// @f4 0x140ece3e0
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_af2fce2cbfa7b86a096dbae4aa1aa1b2> >   bstarray.h:712
namespace f4m_140ece3f0 {
struct Record
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

struct Element
{
    Record* record;
    uint8_t unknown008[0x20];
};

struct ElementArray
{
    Element* begin() const { return count == 0 ? 0 : data; }
    Element* end() const { return count == 0 ? 0 : data + count; }

    Element* data;
    uint8_t unknown008[8];
    uint32_t count;
};

struct Context
{
    const uint8_t* key;
    void** receiver;
};

void BSTArray_Add_3(void* receiver, Element& element);

int BSTArray_ForEach_9(ElementArray* array, Context* context)
{
    for (Element& element : *array)
    {
        if (element.record->unknown01a == *context->key)
            BSTArray_Add_3(*context->receiver, element);
    }
    return 1;
}
}   // namespace f4m_140ece3f0

// @f4 0x140ece480
// BSTArray<TESObjectREFR *,BSScrapArrayAllocator>::ForEach<<lambda_c4e693f94b41be016a189691dccfc78b> >   bstarray.h:700
namespace f4m_140ece490 {
class Item;

class ItemVisitor
{
public:
    uint32_t lambda_c4e693f9_op_call(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach_10(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_10(ItemVisitor* visitor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->lambda_c4e693f9_op_call(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140ece490

// @f4 0x140ece4f0
// BSTObjectArena<BGSQuestObjective *,BSTObjectArenaScrapAlloc,32>::ForEach<<lambda_cf5ab2fa0befec9cbce917c1d1dd6994> >   bstobjectarena.h:401
namespace f4m_140ece500 {
// src: PC_PDB_2019 0x140ece500 (BSTObjectArena<BGSQuestObjective*,BSTObjectArenaScrapAlloc,32>::ForEach<lambda>)

// Stand-in declarations for the types this function needs; include/ does not define them yet.

namespace BSContainer
{
enum ForEachResult
{
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

class TESQuest;
class TESQuestTarget;
class ScrapHeap;

// src: PC_PDB_2019 (BGSQuestObjective)
class BGSQuestObjective
{
public:
    const char* pDisplayText;        // 0x00
    TESQuest* pOwnerQuest;           // 0x08
    TESQuestTarget** pTargetsA;      // 0x10
    unsigned int uiNumTargets;       // 0x18
    unsigned short usIndex;          // 0x1c
};

// src: PC_PDB_2019 (BGSInstancedQuestObjective)
class BGSInstancedQuestObjective
{
public:
    BGSQuestObjective* pObjective;   // 0x00
    unsigned int uiInstanceID;       // 0x08
    unsigned int eInstanceState;     // 0x0c
};

// src: PC_PDB_2019 (BSTArray)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int uiIndex) const { return static_cast<const T*>(this->data)[uiIndex]; }
};

class PlayerCharacter
{
public:
    unsigned char pad000[0x7d8];
    BSTArray<BGSInstancedQuestObjective> ObjectiveA;   // 0x7d8 (src: PC_PDB_2019 field offset 2008)
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAlloc)
class BSTObjectArenaScrapAlloc
{
public:
    ScrapHeap* pScrapHeap;
};

// src: PC_PDB_2019 (BSTObjectArena): pages of Count objects, each page followed by the next page's address
template <class T, class Allocator, unsigned int Count>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T Buffer[Count];
        Page* pNext;
    };

    Page* pHead;           // 0x08
    Page** ppTail;         // 0x10
    Page* pCurr;           // 0x18
    Page* pAvail;          // 0x20
    T* pCurrAddPos;        // 0x28
    T* pCurrHeadPos;       // 0x30
    unsigned int uiSize;   // 0x38
};

// The objective-insertion test of the player's quest objective list: stops at the instanced
// objective at the current index and says where a new one goes.
struct FindObjectiveInsertion
{
    BSContainer::ForEachResult operator()(BGSQuestObjective* apObjective) const
    {
        if (rPlayer.ObjectiveA[ruiCurrentIndex].pObjective != apObjective || rPlayer.ObjectiveA[ruiCurrentIndex].uiInstanceID != ruiInstanceID)
            return BSContainer::FOR_EACH_CONTINUE;
        if (rpSelectedObjective->usIndex > apObjective->usIndex)
        {
            ruiInsertionIndex = ruiCurrentIndex + 1;
        }
        else
        {
            ruiInsertionIndex = ruiCurrentIndex;
            rbInsertNew = false;
        }
        return BSContainer::FOR_EACH_STOP;
    }

    const PlayerCharacter& rPlayer;
    const unsigned int& ruiCurrentIndex;
    const unsigned int& ruiInstanceID;
    BGSQuestObjective* const& rpSelectedObjective;
    unsigned int& ruiInsertionIndex;
    bool& rbInsertNew;
};

class QuestObjectiveArena : public BSTObjectArena<BGSQuestObjective*, BSTObjectArenaScrapAlloc, 32>
{
public:
    BSContainer::ForEachResult BSTObjectArena_ForEach(const FindObjectiveInsertion& aFunctor) const;
};

// Calls the functor on each object in order until it says stop.
BSContainer::ForEachResult QuestObjectiveArena::BSTObjectArena_ForEach(const FindObjectiveInsertion& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::FOR_EACH_CONTINUE;
    Page* pPage = pHead;
    BGSQuestObjective** ppEnd = pPage->Buffer + 32;
    BGSQuestObjective** ppIter = pCurrHeadPos;
    unsigned int uiRemaining = uiSize;
    while (uiRemaining)
    {
        --uiRemaining;
        if (eResult != BSContainer::FOR_EACH_CONTINUE)
            break;
        eResult = aFunctor(*ppIter);
        ++ppIter;
        if (ppIter >= ppEnd)
        {
            pPage = pPage->pNext;
            if (pPage)
            {
                ppIter = pPage->Buffer;
                ppEnd = pPage->Buffer + 32;
            }
        }
    }
    return eResult;
}
}   // namespace f4m_140ece500

// @f4 0x140ece630
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_f1ce30c410461108cc0020300d8e06b0> >   bstarray.h:712
namespace f4m_140ece640 {
struct Entry_140ece640 {
    void* key;
    void* value;
};

struct EntryList_140ece640 {
    Entry_140ece640* data;      // 0x00
    uint32_t pad08[2];
    uint32_t size;              // 0x10

    Entry_140ece640* begin() { return size == 0 ? 0 : data; }
    Entry_140ece640* end() { return size == 0 ? 0 : data + size; }
};

struct Sink_140ece640 {
    void* a;
    void* b;
};

extern void* DAT_145a5fc90;
bool FavoritesManager_DoesItemProvideComponentForFavoritedItem(void* a, void* b);
void** BSTObjectArena_Reserve(void* sink);

static int Visit_140ece640(Entry_140ece640* e, Sink_140ece640* sink)
{
    int result = 1;
    if (FavoritesManager_DoesItemProvideComponentForFavoritedItem(DAT_145a5fc90, e->key))
    {
        void* v = sink->b;
        void** slot = BSTObjectArena_Reserve(sink->a);
        if (slot)
            *slot = v;
        result = 0;
    }
    return result;
}

int BSTArray_ForEach_2(EntryList_140ece640* list, Sink_140ece640* sink)
{
    Entry_140ece640* it = list->begin();
    Entry_140ece640* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = Visit_140ece640(it, sink);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140ece640

// @f4 0x140ece6e0
// BGSInventoryList::ForEach<<lambda_f1ce30c410461108cc0020300d8e06b0> >   bgsinventorylist.h:151
namespace f4m_140ece6f0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140ece6f0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140ece6f0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140ece6f0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140ece6f0 {
    explicit ReadLockGuard140ece6f0(ReadWriteLock140ece6f0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140ece6f0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140ece6f0* lock;
};

struct Collection140ece6f0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140ece6f0 lock;  // 78

    void BGSInventoryList_ForEach_2(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_2(void* items, void* argument) throw();

// Run BSTArray_ForEach_2 on the items under the read lock.
void Collection140ece6f0::BGSInventoryList_ForEach_2(void* argument)
{
    ReadLockGuard140ece6f0 guard(&lock);
    BSTArray_ForEach_2(items, argument);
}
}   // namespace f4m_140ece6f0

// @f4 0x140ece8f0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<StatInventoryVisitor>   bstarray.h:688
namespace f4m_140ece900 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<const T> begin() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    BSTArrayIterator<const T> end() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

class TESBoundObject;
class ExtraDataList;

// src: PC_PDB_2019 (class and member names).  Reasoned layout of a stack.
class BGSInventoryItem {
public:
    class Stack {
    public:
        enum {
            kFlag_EquippedMask = 7
        };

        uint8_t unk00[0x10];
        Stack* pNextStack;
        ExtraDataList* pExtra;
        unsigned int uiCount;
        uint8_t cFlags;
    };

    unsigned int SumStackCounts() const;

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    bool operator==(const BSUntypedPointerHandle& arRhs) const { return uiHandle == arRhs.uiHandle; }
    bool operator!=(const BSUntypedPointerHandle& arRhs) const { return uiHandle != arRhs.uiHandle; }

    uint32_t uiHandle;
};

class TESObjectREFR;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// src: PC_PDB_2019 (class and member names).  Reasoned field.
class TESForm {
public:
    uint8_t unk00[0x14];
    unsigned int uiFormID;
};

extern TESForm* pPlayer_f;                 // the player character
extern const ObjectRefHandle hPlayer;    // the player's handle

namespace InventoryInterface {
    // src: PC_PDB_2019 (class and member names).  Reasoned field.
    class Handle {
    public:
        Handle(ObjectRefHandle ahOwner, TESBoundObject* apObject);

        unsigned int uiID;
    };

    // src: PC_PDB_2019 (class name).  Reasoned fields.
    struct CountChangedEvent {
        CountChangedEvent(unsigned int auiOwnerFormID, unsigned int auiItemID, unsigned int auiNewCount, unsigned int auiOldCount) :
            uiOwnerFormID(auiOwnerFormID), uiItemID(auiItemID), uiNewCount(auiNewCount), uiOldCount(auiOldCount)
        {
        }

        unsigned int uiOwnerFormID;
        unsigned int uiItemID;
        unsigned int uiNewCount;
        unsigned int uiOldCount;
    };
}

// InventoryInterface::Handle::~Handle (bound in the shared symbol map under another name)
void InventoryInterface_Handle_dtor(InventoryInterface::Handle* apHandle);

// src: PC_PDB_2019 (class and member names)
template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);
};

// src: PC_PDB_2019 (class name).  Reasoned field.
class BGSInventoryInterface {
public:
    uint8_t unk00[0x08];
    BSTEventSource<InventoryInterface::CountChangedEvent> kCountChangedSource;
};

extern BGSInventoryInterface* DAT_1458d4980;   // BGSInventoryInterface::pinstanceS

// Reports every item the player holds as a count change.  src: PC_PDB_2019 (class name)
class StatInventoryVisitor {
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        InventoryInterface::Handle kHandle(hPlayer, arItem.pObject);
        const unsigned int uiOwnerFormID = pPlayer_f->uiFormID;
        InventoryInterface::CountChangedEvent kEvent(uiOwnerFormID, kHandle.uiID, arItem.SumStackCounts(), 0);
        DAT_1458d4980->kCountChangedSource.Notify(kEvent);
        InventoryInterface_Handle_dtor(&kHandle);
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x140ece900
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    auto current = begin();
    const auto last = end();
    while (current != last) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
        ++current;
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach(StatInventoryVisitor&) const;
}   // namespace f4m_140ece900

// @f4 0x140ecea00
// MagicTarget::ForEachActiveEffect<<lambda_247a5d98929380ad2a2ee0164075646f> >   magictarget.h:260
namespace f4m_140ecea10 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_3(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_3(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140ecea10

// @f4 0x140eced70
// GridCellArray::ForEachAttachedCell<<lambda_09d1b6570448e4977e391e4cdb580d88> >   gridcell.h:118
namespace f4m_140eced80 {
// GridCellArray_ForEachAttachedCell: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to lambda_09d1b657_op_call
// with the visitor, as long as it answers 1. When a start occupant is given, the walk begins at it (the occupants
// before it are passed over). Returns the last answer, 1 when the grid is empty. The grid, its occupants and the
// visitor are private stand-ins in own words.

struct Occupant
{
    uint8_t unknown000[0x44];
    uint8_t kind;
};

struct Grid
{
    uint8_t unknown000[0x10];
    uint32_t dimension;
};

class Visitor;

Occupant** GridCellArray_Get(Grid* grid, uint32_t column, uint32_t row);
uint32_t lambda_09d1b657_op_call(Visitor* visitor, Occupant* occupant);

uint32_t GridCellArray_ForEachAttachedCell(Grid* grid, Visitor* visitor, Occupant* start)
{
    uint32_t result = 1;
    for (uint32_t column = 0; column < grid->dimension && result == 1; ++column)
    {
        for (uint32_t row = 0; row < grid->dimension && result == 1; ++row)
        {
            Occupant* occupant = *GridCellArray_Get(grid, column, row);
            if (occupant && occupant->kind == 8)
            {
                if (start)
                {
                    if (start != occupant)
                        continue;
                    start = 0;
                }
                result = lambda_09d1b657_op_call(visitor, occupant);
            }
        }
    }
    return result;
}
}   // namespace f4m_140eced80

// @f4 0x140ecee20
// GridCellArray::ForEachAttachedCell<<lambda_b3adb1ecc759a1d84a93aefd5e1463dc> >   gridcell.h:118
namespace f4m_140ecee30 {
uint64_t GridCellArray_Get(uint64_t, uint32_t, uint32_t);
void TESObjectCELL_QueueReferences(uint64_t, uint64_t);
void TESObjectCELL_QueueGrassData(uint64_t);

uint64_t GridCellArray_ForEachAttachedCell_2(int64_t argument1,uint64_t argument2,int64_t argument3)

{
  int64_t value1;
  uint32_t value2;
  int64_t *value3;
  uint32_t value4;
  uint32_t value5;
  
  value2 = *(uint32_t *)(argument1 + 0x10);
  value5 = 0;
  if (value2 != 0) {
    do {
      value4 = 0;
      if (value2 != 0) {
        do {
          value3 = (int64_t *)GridCellArray_Get((uint64_t)(argument1),(uint32_t)(value5),(uint32_t)(value4));
          value1 = *value3;
          if ((value1 != 0) && (*(char *)(value1 + 0x44) == '\b')) {
            if (argument3 != 0) {
              if (argument3 != value1) goto finish;
              argument3 = 0;
            }
            TESObjectCELL_QueueReferences((uint64_t)(value1),(uint64_t)(0));
            TESObjectCELL_QueueGrassData((uint64_t)(value1));
          }
finish:
          value4 = value4 + 1;
        } while (value4 < *(uint32_t *)(argument1 + 0x10));
      }
      value2 = *(uint32_t *)(argument1 + 0x10);
      value5 = value5 + 1;
    } while (value5 < value2);
  }
  return 1;
}
}   // namespace f4m_140ecee30

// @f4 0x140ecf350
// CombatManager::ForEachCombatGroupTargetingActor<`anonymous namespace'::CombatingAGuardFunctor>   combatmanager.h:183
namespace f4m_140ecf360 {
struct Item;
struct Arg;
struct Target;

bool CombatGroup_IsTarget(Item* item, Arg* arg);
int CombatingAGuardFunctor_op_call(Target* target, Item* item);

class Holder {
public:
    int Visit(Target* target, Arg* arg);

    uint8_t pad0[0x10];
    Item** items;
    uint16_t pad2;
    uint16_t count;
};

int Holder::Visit(Target* target, Arg* arg)
{
    int result = 1;
    for (uint32_t i = 0; i < count; i++)
    {
        if (result != 1)
        {
            break;
        }
        Item* item = items[i];
        if (item && CombatGroup_IsTarget(item, arg))
        {
            result = CombatingAGuardFunctor_op_call(target, item);
        }
        else
        {
            result = 1;
        }
    }
    return result;
}
}   // namespace f4m_140ecf360

// @f4 0x140ecf3e0
// CombatManager::ForEachCombatGroupTargetingActor<<lambda_22a6eea3648a388f74064fd4a83ae0f5> >   combatmanager.h:201
namespace f4m_140ecf3f0 {
struct Actor;
struct PlayerCharacter;
extern PlayerCharacter* pPlayer_f;

struct QuestTarget;
bool CombatGroup_IsTarget(QuestTarget* target, void* data);
int32_t CombatGroup_ForEachMemberT(QuestTarget* target, void* out, uint32_t flags);
void CombatGroup_RemoveTarget(QuestTarget* target, PlayerCharacter* player);

struct TargetArray {
    QuestTarget* GetAt(uint32_t index) const { return data[index]; }
    uint16_t GetSize() const { return size; }

    void* vtable;
    QuestTarget** data;
    uint16_t capacity;
    uint16_t size;
};

struct TargetOwner {
    uint32_t CombatManager_ForEachCombatGroupTargetingActor(void* data);

    uint64_t unk00;
    TargetArray targets;
};

// Updates every target that accepts the data and has a valid location.
uint32_t TargetOwner::CombatManager_ForEachCombatGroupTargetingActor(void* data) {
    for (uint32_t i = 0; i < targets.GetSize(); ++i) {
        QuestTarget* target = targets.GetAt(i);
        if (target && CombatGroup_IsTarget(target, data)) {
            uint8_t location[8];
            if (CombatGroup_ForEachMemberT(target, location, 0)) {
                CombatGroup_RemoveTarget(target, pPlayer_f);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140ecf3f0

// @f4 0x140ecf470
// TESContainer::ForEachContainerObject<<lambda_1027b6579103eac4e2677c2a37f8e8ab> >   tescontainer.h:183
namespace f4m_140ecf480 {
struct Rec24 { uint32_t count; uint32_t flagsB; void* value; };
struct Sink { void* slot; void* target; };
struct Dest { void* first; Sink* sink; };
struct Pair { Dest* dest; Dest* extra; };
struct RecArray { void* vtbl; Rec24** data; uint32_t size; };

extern void* DAT_145a5fc90;
bool FavoritesManager_DoesItemProvideComponentForFavoritedItem(void* a, void* b);
void** BSTObjectArena_Reserve(void* a);

static uint32_t StepRec(Rec24* e, Pair* pr)
{
    uint32_t r = 1;
    if (e) {
        uint32_t n = e->count;
        Dest* d = pr->dest;
        *(void**)d = e->value;
        if (d->sink) {
            if (n < 1) n = 1;
            *(uint32_t*)((char*)d->sink + 0x20) = n;
        }
        void* key = *(void**)pr->dest;
        Dest* x = pr->extra;
        if (FavoritesManager_DoesItemProvideComponentForFavoritedItem(DAT_145a5fc90, key)) {
            void* t = *(void**)x;
            void* v = *((void**)x + 1);
            void** p = BSTObjectArena_Reserve(t);
            if (p) *p = v;
            r = 0;
        }
    }
    return r;
}

uint32_t TESContainer_ForEachContainerObject_3(RecArray* arr, Pair* pr)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < arr->size; ++i) {
        result = StepRec(arr->data[i], pr);
        if (result != 1) i = arr->size;
    }
    return result;
}
}   // namespace f4m_140ecf480

// @f4 0x140ecf540
// TESContainer::ForEachContainerObject<<lambda_1a84d0e780e785b5ccc9f8a87f627f01> >   tescontainer.h:183
namespace f4m_140ecf550 {
// addr: 0x140ecf550
// src: PC_PDB_2019 0x140ecf550
// src: public symbol name, PC_PDB_2019 0x140ecf550
// TESContainer::ForEachContainerObject for a functor that records each object
// into an inventory entry and sums stack counts of matching form types.

struct ContainerObject_140ecf550 {
    uint32_t iCount;
    void* pObj;
};

struct StackData_140ecf550 {
    uint8_t pad[0x20];
    uint32_t uiCount;
};

struct Form_140ecf550 {
    uint8_t pad[0x1A];
    uint8_t eType;
};

struct InventoryItemData_140ecf550 {
    Form_140ecf550* pObject;
    StackData_140ecf550* pStack;
};

struct BGSInventoryItem : InventoryItemData_140ecf550 {
    uint32_t SumStackCounts() const;
};

struct TypeRef_140ecf550 {
    uint32_t* pType;
    uint32_t* pTotal;
};

struct ContainerFunc_140ecf550 {
    BGSInventoryItem* pItem;
    TypeRef_140ecf550* pRef;
};

struct TESContainer_140ecf550 {
    void* vtbl;
    ContainerObject_140ecf550** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

uint32_t TESContainer_ForEachContainerObject_2(TESContainer_140ecf550* self, ContainerFunc_140ecf550& arFunc) {
    for (uint32_t i = 0; i < self->uiNumContainerObjects; ++i) {
        ContainerObject_140ecf550* pObject = self->pContainerObjectsA[i];
        if (pObject) {
            uint32_t uiCount = pObject->iCount;
            BGSInventoryItem* pItem = arFunc.pItem;
            pItem->pObject = (Form_140ecf550*)pObject->pObj;
            if (pItem->pStack) pItem->pStack->uiCount = uiCount < 1u ? 1u : uiCount;
            BGSInventoryItem* p2 = arFunc.pItem;
            TypeRef_140ecf550* pRef = arFunc.pRef;
            if (p2->pObject && p2->pObject->eType == *pRef->pType)
                *pRef->pTotal += p2->SumStackCounts();
        }
    }
    return 1;
}
}   // namespace f4m_140ecf550

// @f4 0x140ecf5f0
// TESContainer::ForEachContainerObject<<lambda_b3337e21c05a8578c9112c796d25671e> >   tescontainer.h:183
namespace f4m_140ecf600 {
class TESBoundObject;
class TESObjectREFR;

template <int iFreeListBits, int iRefCountBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) { this->iBits = arHandle.iBits; }
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace InventoryInterface
{
    struct CountChangedEvent
    {
        CountChangedEvent(unsigned int auiInventoryOwnerID, unsigned int auiItemID, int aiNewCount, int aiOldCount) :
            uiInventoryOwnerID(auiInventoryOwnerID), uiItemID(auiItemID), iNewCount(aiNewCount), iOldCount(aiOldCount)
        {
        }

        unsigned int uiInventoryOwnerID;
        unsigned int uiItemID;
        int iNewCount;
        int iOldCount;
    };

    class Handle
    {
    public:
        Handle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aOwner, TESBoundObject* apObject) throw();
        ~Handle() throw();

        unsigned int uiID;
    };
}

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent) throw();
};

class BGSInventoryInterface
{
public:
    unsigned char pad0[8];
    BSTEventSource<InventoryInterface::CountChangedEvent> CountChangedEventSource;

};

extern BGSInventoryInterface* DAT_1458d4980;

class BGSInventoryItem
{
public:
    struct Stack
    {
        unsigned char pad0[0x20];
        unsigned int uiCount;
    };

    unsigned int SumStackCounts() const throw();

    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject
{
    int i_count;
    TESBoundObject* pObj;
    void* pItemExtra;
};

class BaseFormComponentStandIn
{
public:
    void* pVTable;
};

extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPlayer;
extern TESForm* pPlayer_f;

struct NotifyPlayerItemCounts
{
    BGSInventoryItem* pItem;

    BSContainer::ForEachResult operator()(ContainerObject* apObject) const
    {
        const unsigned int uiCount = apObject->i_count;
        BGSInventoryItem& item = *pItem;
        item.pObject = apObject->pObj;
        if (item.spStackData)
            item.spStackData->uiCount = uiCount < 1 ? 1 : uiCount;

        const BGSInventoryItem& rItem = *pItem;
        InventoryInterface::Handle handle(hPlayer, rItem.pObject);
        const unsigned int uiOwnerID = pPlayer_f->iFormID;
        InventoryInterface::CountChangedEvent event(uiOwnerID, handle.uiID, rItem.SumStackCounts(), 0);
        DAT_1458d4980->CountChangedEventSource.Notify(event);
        return BSContainer::kContinue;
    }
};

class TESContainer : public BaseFormComponentStandIn
{
public:
    BSContainer::ForEachResult TESContainer_ForEachContainerObject(const NotifyPlayerItemCounts& arFunc);

    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

// Applies the functor to each container object until it asks to stop.
BSContainer::ForEachResult TESContainer::TESContainer_ForEachContainerObject(const NotifyPlayerItemCounts& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; i < uiNumContainerObjects && eResult == BSContainer::kContinue; ++i) {
        ContainerObject* pObject = pContainerObjectsA[i];
        if (pObject)
            eResult = arFunc(pObject);
    }
    return eResult;
}
}   // namespace f4m_140ecf600

// @f4 0x140ecf7c0
// AIProcess::ForEachEquippedItem<<lambda_65b6c220d309e753342ba8b46d6d2240> >   aiprocess.h:1438
namespace f4m_140ecf7d0 {
// src: PC_PDB_2019 0x140ecf7d0
// AIProcess::ForEachEquippedItem<lambda> (Game/AI/PlayerCharacter.cpp): under the equipped-items lock, calls the
// functor for each equipped item of the given form type. This instance is the player's muzzle flash update, which
// advances the muzzle flash of every equipped weapon. Defined under its placeholder name: the lambda's type cannot be
// named in source.

class TESObjectREFR;

// src: PC_PDB_2019
namespace BSContainer
{
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    char unk00[0x1a];
    unsigned char formType;         // 1a
};

// src: PC_PDB_2019 (MuzzleFlash)
class MuzzleFlash
{
public:
    void Update(float afDelta, TESObjectREFR* apRef);
};

// src: PC_PDB_2019 (EquippedItemData, reduced)
class EquippedItemData
{
public:
    char unk00[0x28];
    MuzzleFlash* pMuzzleFlash;      // 28
};

// src: PC_PDB_2019 (EquippedItem, reduced)
struct EquippedItem
{
    TESForm* pItem;                 // 00
    char unk08[0x20 - 0x08];
    EquippedItemData* pData;        // 20
};

// src: PC_PDB_2019 (BSTArray<EquippedItem>, reduced)
struct EquippedItemArray
{
    struct Allocator
    {
        EquippedItem* data;         // 00
        unsigned int capacity;      // 08
    };

    Allocator allocator;            // 00
    unsigned int size;              // 10
};

// The captures of the player's muzzle flash update: the frame time and the player.
struct MuzzleFlashUpdateArgs
{
    const float& fDelta;            // 00
    TESObjectREFR* pRef;            // 08
};

// The lambda's closure: the update arguments, captured by reference through the enclosing lambda.
struct MuzzleFlashUpdateOuter
{
    const MuzzleFlashUpdateArgs& rArgs;
};

struct MuzzleFlashUpdateFunctor
{
    void operator()(const EquippedItem& arItem) const
    {
        MuzzleFlash* pMuzzleFlash = arItem.pData->pMuzzleFlash;
        if (pMuzzleFlash)
            pMuzzleFlash->Update(rOuter.rArgs.fDelta, rOuter.rArgs.pRef);
    }

    const MuzzleFlashUpdateOuter& rOuter;
};

class AIProcess;

// AIProcess::GetEquippedItemArray (the lock overload and the array overload; bound under the same name, so called by address).
BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess* apProcess);
const EquippedItemArray* AIProcess_GetEquippedItemArray(const AIProcess* apProcess);

BSContainer::ForEachResult AIProcess_ForEachEquippedItem_2(const AIProcess* apProcess, unsigned char aeFormType, const MuzzleFlashUpdateFunctor& arFunctor)
{
    BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(apProcess);
    if (pLock)
        pLock->Lock();
    const EquippedItemArray* pArray = AIProcess_GetEquippedItemArray(apProcess);
    if (pArray)
    {
        EquippedItem* pIter = !pArray->size ? 0 : pArray->allocator.data;
        EquippedItem* pEnd = !pArray->size ? 0 : pArray->allocator.data + pArray->size;
        for (; pIter != pEnd; ++pIter)
        {
            if (pIter->pItem->formType == aeFormType)
                arFunctor(*pIter);
        }
    }
    if (pLock)
        pLock->Unlock();
    return BSContainer::kContinue;
}
}   // namespace f4m_140ecf7d0

// @f4 0x140ecf8c0
// AIProcess::ForEachEquippedItem<<lambda_8f10229b2ab74a711b3d5e046cfddc76> >   aiprocess.h:1438
namespace f4m_140ecf8d0 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_ForEach_11(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_3(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_ForEach_11(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140ecf8d0

// @f4 0x140ecf970
// AIProcess::ForEachEquippedItem<<lambda_bb364c9985001d67dac9a77b7a4b47c4> >   aiprocess.h:1438
namespace f4m_140ecf980 {
// src: PC_PDB_2019 0x140ecf980
// AIProcess::ForEachEquippedItem<lambda> (Game/AI/PlayerCharacter.cpp): under the equipped-items lock, calls the
// functor for each equipped item of the given form type. This instance is the player's muzzle flash update, which
// advances the muzzle flash of every equipped weapon. Defined under its placeholder name: the lambda's type cannot be
// named in source.

class TESObjectREFR;

// src: PC_PDB_2019
namespace BSContainer
{
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    char unk00[0x1a];
    unsigned char formType;         // 1a
};

// src: PC_PDB_2019 (MuzzleFlash)
class MuzzleFlash
{
public:
    void Update(float afDelta, TESObjectREFR* apRef);
};

// src: PC_PDB_2019 (EquippedItemData, reduced)
class EquippedItemData
{
public:
    char unk00[0x28];
    MuzzleFlash* pMuzzleFlash;      // 28
};

// src: PC_PDB_2019 (EquippedItem, reduced)
struct EquippedItem
{
    TESForm* pItem;                 // 00
    char unk08[0x20 - 0x08];
    EquippedItemData* pData;        // 20
};

// src: PC_PDB_2019 (BSTArray<EquippedItem>)
struct EquippedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// The captures of the player's muzzle flash update: the frame time and the player.
struct MuzzleFlashUpdateArgs
{
    const float& fDelta;            // 00
    TESObjectREFR* pRef;            // 08
};

// The lambda's closure: the update arguments, captured by reference through the enclosing lambda.
struct MuzzleFlashUpdateOuter
{
    const MuzzleFlashUpdateArgs& rArgs;
};

struct MuzzleFlashUpdateFunctor
{
    void operator()(const EquippedItem& arItem) const
    {
        MuzzleFlash* pMuzzleFlash = arItem.pData->pMuzzleFlash;
        if (pMuzzleFlash)
            pMuzzleFlash->Update(rOuter.rArgs.fDelta, rOuter.rArgs.pRef);
    }

    const MuzzleFlashUpdateOuter& rOuter;
};

class AIProcess;

// AIProcess::GetEquippedItemArray (the lock overload and the array overload; bound under the same name, so called by address).
BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess* apProcess);
const EquippedItemArray* AIProcess_GetEquippedItemArray(const AIProcess* apProcess);

BSContainer::ForEachResult AIProcess_ForEachEquippedItem_4(const AIProcess* apProcess, unsigned char aeFormType, const MuzzleFlashUpdateFunctor& arFunctor)
{
    BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(apProcess);
    if (pLock)
        pLock->Lock();
    const EquippedItemArray* pArray = AIProcess_GetEquippedItemArray(apProcess);
    if (pArray)
    {
        EquippedItem* pIter = !pArray->size ? 0 : static_cast<EquippedItem*>(pArray->data);
        EquippedItem* pEnd = !pArray->size ? 0 : static_cast<EquippedItem*>(pArray->data) + pArray->size;
        for (; pIter != pEnd; ++pIter)
        {
            if (pIter->pItem->formType == aeFormType)
                arFunctor(*pIter);
        }
    }
    if (pLock)
        pLock->Unlock();
    return BSContainer::kContinue;
}
}   // namespace f4m_140ecf980

// @f4 0x140ecfa70
// AIProcess::ForEachEquippedItem<<lambda_d835c3fda7142fcfb55bbca4eac380fd> >   aiprocess.h:1438
namespace f4m_140ecfa80 {
struct EntryTarget {
    char field_00[0x1a];
    uint8_t kind;
};

struct ListEntry {
    EntryTarget* target;
    char field_08[0x20];
};

// A BSTArray<ListEntry> laid out as the engine's arrays are.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ListEntry* begin() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data);
    }
    ListEntry* end() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data) + base.size;
    }
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* container);
EntryArray* AIProcess_GetEquippedItemArray(void* container);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_Add_3(void* target, ListEntry* entry);

int AIProcess_ForEachEquippedItem_5(void* container, uint8_t kind, void* const* context)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(container);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    EntryArray* entries = AIProcess_GetEquippedItemArray(container);
    if (entries) {
        for (ListEntry& entry : *entries) {
            if (entry.target->kind == kind) {
                BSTArray_Add_3(*context, &entry);
            }
        }
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        uint32_t newCount = lockCount - 1;
        if (newCount == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            return newCount + 1;
        }
        _InterlockedDecrement((long*)&lock->lockCount);
    }
    return 1;
}
}   // namespace f4m_140ecfa80

// @f4 0x140ecfc10
// AIProcess::ForEachEquippedItem<<lambda_f601dcb35765f421f90f8e020102dee7> >   aiprocess.h:1438
namespace f4m_140ecfc20 {
// addr: 0x140e676f0
// src: PC_PDB_2019 0x140e676f0
// src: public symbol name, PC_PDB_2019 0x140e676f0
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

struct EquippedItemInfo_140e676f0 {
    uint8_t unknown00[0x1a];
    uint8_t formType;
};

struct EquippedItem_140e676f0 {
    EquippedItemInfo_140e676f0* pInfo;
    uint8_t unknown08[0x20];
};

struct EquippedItemArray_140e676f0 {
    EquippedItem_140e676f0* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;
};

struct Functor_140e676f0;
struct AIProcess_140e676f0;

uint32_t lambda_f601dcb3_op_call(const Functor_140e676f0& arFunctor, EquippedItem_140e676f0* apItem);
BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess_140e676f0* apProcess);
EquippedItemArray_140e676f0* AIProcess_GetEquippedItemArray(const AIProcess_140e676f0* apProcess);

uint32_t AIProcess_ForEachEquippedItem(const AIProcess_140e676f0* apProcess, uint8_t aeFormType, const Functor_140e676f0& arFunctor)
{
    BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(apProcess);
    if (pLock)
        pLock->Lock();
    EquippedItemArray_140e676f0* pArray = AIProcess_GetEquippedItemArray(apProcess);
    uint32_t eResult;
    if (!pArray) {
        eResult = 1;
    } else {
        eResult = 1;
        EquippedItem_140e676f0* pIter = 0;
        if (pArray->uiSize)
            pIter = pArray->pData;
        EquippedItem_140e676f0* pEnd = !pArray->uiSize ? 0 : pArray->pData + pArray->uiSize;
        for (; pIter != pEnd; ++pIter) {
            if (pIter->pInfo->formType == aeFormType) {
                eResult = lambda_f601dcb3_op_call(arFunctor, pIter);
                if (eResult != 1)
                    break;
            } else {
                eResult = 1;
            }
        }
    }
    if (pLock)
        pLock->Unlock();
    return eResult;
}
}   // namespace f4m_140ecfc20

// @f4 0x140ecfd00
// AIProcess::ForEachEquippedWeapon<<lambda_12f48140264077f02ff866c37512314f> >   aiprocess.h:1452
namespace f4m_140ecfd10 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_2(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_2(process, 0x2b, &slot);
}
}   // namespace f4m_140ecfd10

// @f4 0x140ecfd20
// AIProcess::ForEachEquippedWeapon<<lambda_2e48f3f68bdb1c13a7d1add340179f8c> >   aiprocess.h:1452
namespace f4m_140ecfd30 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_4(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_2(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_4(process, 0x2b, &slot);
}
}   // namespace f4m_140ecfd30

// @f4 0x140ecfd40
// AIProcess::ForEachEquippedWeapon<<lambda_382ea6cf558f61d476eab23aeecbe282> >   aiprocess.h:1452
namespace f4m_140ecfd50 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_6(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_3(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_6(process, 0x2b, &slot);
}
}   // namespace f4m_140ecfd50

// @f4 0x140ecfd60
// AIProcess::ForEachEquippedWeapon<<lambda_4c0ecf2a9cd5d2fdac5c6ebc98d94bea> >   aiprocess.h:1452
namespace f4m_140ecfd70 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140ecfd70 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_ForEach_11(void*, void**);

int AIProcess_ForEachEquippedWeapon_4(Rel140ecfd70* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140ecfd70* obj = (Rel140ecfd70*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_ForEach_11(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_140ecfd70

// @f4 0x140ecfe00
// AIProcess::ForEachEquippedWeapon<<lambda_a463d1e9780157188e625c4ba21a015b> >   aiprocess.h:1452
namespace f4m_140ecfe10 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_7(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_5(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_7(process, 0x2b, &slot);
}
}   // namespace f4m_140ecfe10

// @f4 0x140ecfe20
// ProcessLists::ForEachHighActor<<lambda_e5433ec1b1b442715552c98653cc2022> >   processlists.h:436
namespace f4m_140ecfe30 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x40];
    Member member;

    void ProcessLists_ForEachHighActor(Arg* arg);
};

void BSTArray_ForEach_12(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void Owner::ProcessLists_ForEachHighActor(Arg* arg)
{
    Arg* copy = arg;
    BSTArray_ForEach_12(&member, &copy);
}
}   // namespace f4m_140ecfe30

// @f4 0x140ecff80
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,SayOnceTimeStampStruct,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1505
namespace f4m_140ecff90 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// When a say-once topic was last said.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (12 bytes)
struct SayOnceTimeStampStruct {
    uint32_t data[3];
};

// A hash table: topic ids to their last times.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class SayOnceTable {
public:
    struct Entry {
        uint32_t key;
        SayOnceTimeStampStruct value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_093ec977db1ba9adb2da2755132eb589_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_5(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_093ec977db1ba9adb2da2755132eb589_: the work done on each entry (its type has no name in C++).
struct Work093ec977 {
    // _lambda_093ec977db1ba9adb2da2755132eb589_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult lambda_093ec977_op_call(uint32_t& key, SayOnceTimeStampStruct& value);

    BSContainer::ForEachResult operator()(uint32_t& key, SayOnceTimeStampStruct& value) { return lambda_093ec977_op_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void SayOnceTable::BSTScatterTableBase_ForEachImpl_5<Work093ec977>(Work093ec977& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140ecff90

// @f4 0x140ed0020
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorag   bstscattertable.h:1505
namespace f4m_140ed0030 {
struct VatsEffectTarget;

template <class T>
struct BSTSmartPointer
{
    T* pObject;
};

struct AlwaysMatchFunctor
{
};

struct ScatterEntry
{
    uint32_t key;
    uint32_t pad04;
    BSTSmartPointer<VatsEffectTarget> value;
    ScatterEntry* pNext;
};

struct ScatterTable
{
    uint32_t uiCapacity;
    uint32_t uiSize;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ScatterEntry* pTable;

    struct const_iterator
    {
        ScatterEntry* pEntry;
        ScatterEntry* pEnd;

        void operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && pEntry->pNext == 0);
        }

        bool operator!=(const const_iterator& arOther) const
        {
            return pEntry != arOther.pEntry;
        }
    };

    const_iterator begin() const
    {
        const_iterator it;
        it.pEntry = 0;
        it.pEnd = 0;
        if (pTable)
        {
            it.pEntry = pTable;
            it.pEnd = pTable + uiSize;
            bool bSearching = true;
            while (bSearching && it.pEntry < it.pEnd)
            {
                if (it.pEntry->pNext != 0)
                {
                    bSearching = false;
                }
                else
                {
                    ++it.pEntry;
                }
            }
        }
        return it;
    }

    const_iterator end() const
    {
        const_iterator it;
        it.pEntry = pTable ? pTable + uiSize : 0;
        it.pEnd = it.pEntry;
        return it;
    }

    void BSTScatterTableBase_ForEachImpl_6(const void* apFunctor) const;
};

extern ScatterTable DAT_143796270;

void BSCRC32_GenerateCRC_2(uint32_t& aruiOutCRC, uint32_t auiKey, uint32_t auiSeed);
bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterTable* apMap, ScatterEntry* apTable, uint32_t auiHash, const uint32_t& aruiKey, const AlwaysMatchFunctor& arMatch);
void VatsEffectControl_RemoveTarget(const BSTSmartPointer<VatsEffectTarget>& arTarget);

void ScatterTable::BSTScatterTableBase_ForEachImpl_6(const void* apFunctor) const
{
    (void)apFunctor;
    const_iterator it = begin();
    const_iterator itEnd = end();
    while (it != itEnd)
    {
        uint32_t uiKey = it.pEntry->key;
        uint32_t uiHash;
        BSCRC32_GenerateCRC_2(uiHash, uiKey, 0);
        AlwaysMatchFunctor match;
        BSTScatterTableKernel_ConditionalRemoveAt(&DAT_143796270, DAT_143796270.pTable, uiHash, uiKey, match);
        VatsEffectControl_RemoveTarget(it.pEntry->value);
        ++it;
    }
}
}   // namespace f4m_140ed0030

// @f4 0x140ed00d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,SayOnceTimeStampStruct,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1505
namespace f4m_140ed00e0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// When a say-once topic was last said.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (12 bytes)
struct SayOnceTimeStampStruct {
    uint32_t data[3];
};

// A hash table: topic ids to their last times.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class SayOnceTable {
public:
    struct Entry {
        uint32_t key;
        SayOnceTimeStampStruct value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_4ea82291a2181d5a203713a4308bb5a7_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_7(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_4ea82291a2181d5a203713a4308bb5a7_: the work done on each entry (its type has no name in C++).
struct Work4ea82291 {
    // _lambda_4ea82291a2181d5a203713a4308bb5a7_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult lambda_4ea82291_op_call(uint32_t& key, SayOnceTimeStampStruct& value);

    BSContainer::ForEachResult operator()(uint32_t& key, SayOnceTimeStampStruct& value) { return lambda_4ea82291_op_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void SayOnceTable::BSTScatterTableBase_ForEachImpl_7<Work4ea82291>(Work4ea82291& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140ed00e0

// @f4 0x140ed0170
// BSTScatterTableBase<BSTScatterTableTraits<TESFaction const *,FriendshipFactionsStruct,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFaction const *>,BSTScatterTableHeapAllocator<   bstscattertable.h:1505
namespace f4m_140ed0180 {
struct BGSSaveGameBuffer {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void BGSSaveGameBuffer_SaveFormID(BGSSaveGameBuffer* buffer, const void* form, unsigned int flags);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, unsigned int minSize);

struct SaveFunctor_140ed0180 {
    BGSSaveGameBuffer** bufferSlot;
};

struct ScatterEntry_140ed0180 {
    const void* key;
    uint16_t values[4];
    uint64_t occupied;
};

struct ScatterTable_140ed0180 {
    uint32_t unk00;
    uint32_t count;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ScatterEntry_140ed0180* entries;
};

static bool IsEmpty_140ed0180(const ScatterEntry_140ed0180* cur, const ScatterEntry_140ed0180* end) { return cur < end && cur->occupied == 0; }

// src: PC_PDB_2019 0x140ed0180
void BSTScatterTableBase_ForEachImpl_8(const ScatterTable_140ed0180* table, const SaveFunctor_140ed0180* functor)
{
    ScatterEntry_140ed0180* it = 0;
    ScatterEntry_140ed0180* scanEnd = 0;
    ScatterEntry_140ed0180* end = 0;

    ScatterEntry_140ed0180* first = table->entries;
    if (first != 0)
    {
        uint64_t n1 = table->count;
        it = first;
        scanEnd = first + n1;

        while (IsEmpty_140ed0180(it, scanEnd))
            ++it;
    }

    end = 0;
    if (first != 0)
    {
        uint64_t n2 = table->count;
        end = first + n2;
    }

    if (it == end)
        return;

    do
    {
        BGSSaveGameBuffer* buffer = *functor->bufferSlot;
        uint16_t* value = it->values;
        BGSSaveGameBuffer_SaveFormID(buffer, it->key, 0);

        uint64_t count = 4;
        do
        {
            BGSSaveGameBuffer* current = *functor->bufferSlot;
            uint16_t v = *value;
            uint32_t newSize = current->size + 2;
            if (newSize > current->capacity)
                BGSSaveGameBuffer_ExpandBuffer(current, newSize);
            uint32_t offset = current->size;
            uint8_t* data = current->data;
            ++value;
            *(uint16_t*)(data + offset) = v;
            current->size = newSize;
        } while (--count != 0);

        for (;;)
        {
            ++it;
            if (it >= scanEnd)
                break;
            if (it->occupied == 0)
                continue;
            break;
        }
    } while (it != end);
}
}   // namespace f4m_140ed0180

// @f4 0x140ed0290
// BSTScatterTableBase<BSTScatterTableTraits<TESFaction const *,CrimeGoldStruct,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFaction const *>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:1505
namespace f4m_140ed02a0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A faction.  src: RTTI
class TESFaction;

// The crime gold owed to a faction.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct CrimeGoldStruct {
    uint32_t data[4];
};

// A hash table: factions to crime gold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class CrimeGoldTable {
public:
    struct Entry {
        TESFaction* key;
        CrimeGoldStruct value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_6b9492dc7005263e9b5b90d83ef81fbc_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_9(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_6b9492dc7005263e9b5b90d83ef81fbc_: the work done on each faction (its type has no name in C++).
struct Work6b9492dc {
    // _lambda_6b9492dc7005263e9b5b90d83ef81fbc_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult lambda_6b9492dc_op_call(TESFaction*& key, CrimeGoldStruct& value);

    BSContainer::ForEachResult operator()(TESFaction*& key, CrimeGoldStruct& value) { return lambda_6b9492dc_op_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void CrimeGoldTable::BSTScatterTableBase_ForEachImpl_9<Work6b9492dc>(Work6b9492dc& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140ed02a0

// @f4 0x140ed0330
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSc   bstscattertable.h:1505
namespace f4m_140ed0340 {
// BSTScatterTableBase_ForEachImpl_4: hands every entry of a scatter table (a 32-bit key and a reference handle) to the visitor
// (lambda_81a98a73_op_call), stopping early when it answers anything but 1 (go on). The handle goes by value, so the call gets
// a copy. The table, its iterator and the handle are private stand-ins in own words (BSTScatterTable in CommonLibF4
// BSTHashMap.h, the handle after CommonLibF4 BSPointerHandle.h) until include/ has them.

// A reference handle, copied through its copy constructor.
class ReferenceHandle
{
public:
    ReferenceHandle(const ReferenceHandle& other) : _handle(other._handle) {}

    uint32_t _handle;
};

// True while an iterator is inside the entry array on an unused entry.
template <class Entry>
inline bool IsEmptySlot(const Entry* entry, const Entry* end)
{
    return entry < end && entry->next == 0;
}

class EntryVisitor
{
public:
    uint32_t lambda_81a98a73_op_call(uint32_t key, ReferenceHandle value) const;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        ReferenceHandle value;
        Entry* next;
    };

    struct Iterator
    {
        Iterator& operator++()
        {
            do
                ++entry;
            while (entry < last && !entry->next);
            return *this;
        }

        Entry* entry;
        Entry* last;
    };

    Iterator begin() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.entry = entries;
            it.last = entries + capacity;
            while (IsEmptySlot(it.entry, it.last))
                ++it.entry;
        }
        return it;
    }

    Iterator end() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.entry = entries + capacity;
            it.last = entries + capacity;
        }
        return it;
    }

    void BSTScatterTableBase_ForEachImpl_4(const EntryVisitor& visitor) const;

    uint8_t unknown000[0x4];
    uint32_t capacity;
    uint8_t unknown008[0x18];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_ForEachImpl_4(const EntryVisitor& visitor) const
{
    Iterator it = begin();
    Iterator last = end();
    uint32_t result = 1;
    for (; it.entry != last.entry && result == 1; ++it)
        result = visitor.lambda_81a98a73_op_call(it.entry->key, it.entry->value);
}
}   // namespace f4m_140ed0340

// @f4 0x140ed04d0
// BSTScatterTableBase<BSTScatterTableTraits<TESFaction const *,StolenItemValueStruct,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESFaction const *>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:1505
namespace f4m_140ed04e0 {
int lambda_b978f028_op_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_10(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = lambda_b978f028_op_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_140ed04e0

// @f4 0x140ed0570
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorag   bstscattertable.h:1505
namespace f4m_140ed0580 {
// Opaque smart pointer to a Vats effect target; eight bytes of storage.  src: PDB 1.10.155
struct VatsEffectTargetSmartPtr
{
    void* ptr;
};

// One slot in the VatsEffectTarget scatter table.  src: PDB 1.10.155
struct EffectTargetEntry
{
    unsigned __int64 key;                 // 0x00 - BSPointerHandle<TESObjectREFR>
    VatsEffectTargetSmartPtr value;       // 0x08 - BSTSmartPointer<VatsEffectTarget>
    EffectTargetEntry* pNext;             // 0x10
};

// BSTScatterTableBase for VatsEffectTarget values.  src: PDB 1.10.155
struct EffectTargetMap
{
    char pad0[4];
    unsigned int uiSize;                  // 0x04
    char pad8[0x18];
    EffectTargetEntry* pTable;            // 0x20
};

extern "C" void VatsEffectControl_AddTarget(VatsEffectTargetSmartPtr* apTarget); // VatsEffectControl::AddTarget  // src: PDB 1.10.155

void BSTScatterTableBase_ForEachImpl_11(EffectTargetMap* apTable) // src: PC_PDB_2019 0x140ed0580
{
    EffectTargetEntry* end = nullptr;
    EffectTargetEntry* entries = apTable->pTable;
    EffectTargetEntry* current = nullptr;
    EffectTargetEntry* scanEnd = nullptr;

    if (entries != nullptr)
    {
        current = entries;
        scanEnd = &entries[apTable->uiSize];
        while (current < scanEnd ? current->pNext == end : false)
            ++current;
    }
    if (apTable->pTable != nullptr)
    {
        end = &apTable->pTable[apTable->uiSize];
    }

    while (current != end)
    {
        VatsEffectControl_AddTarget(&current->value);
        do
            ++current;
        while (current < scanEnd && current->pNext == nullptr);
    }
}
}   // namespace f4m_140ed0580

// @f4 0x140ed0720
// BSTScatterTableBase<BSTScatterTableTraits<TESQuest *,QuestTargetArray *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<T   bstscattertable.h:1520
namespace f4m_140ed0730 {
class TESQuest : public TESForm {};
class TESObjectREFR;
class TESQuestTarget
{
public:
    void UpdateTargetRef(TESObjectREFR*);
};

struct ConditionCheckParams
{
    TESObjectREFR* pSubject; // inferred from the constructor
    void InitFromForm(const TESForm*);
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* entry) : pEntry(entry) {}
    BSTArrayIterator(const BSTArrayIterator& other) : pEntry(other.pEntry) {}
    bool operator!=(const BSTArrayIterator& other) const { return pEntry != other.pEntry; }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }

private:
    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin()
    {
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(data));
    }
    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(data) + size);
    }
};

class QuestTargetArray : public BSTArray<TESQuestTarget*, BSTArrayHeapAllocator> {};

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

// The member names are inferred from their uses.
namespace
{
struct CheckForQuestTargetsUpdateFunctor
{
    TESObjectREFR* pRef;
    BSContainer::ForEachResult result;
    ConditionCheckParams params;

    BSContainer::ForEachResult operator()(TESQuest* const& quest, QuestTargetArray* targets)
    {
        params.InitFromForm(quest);
        for (TESQuestTarget* target : *targets)
        {
            if (target)
                target->UpdateTargetRef(pRef);
        }
        return result;
    }
};

}

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K,V> { BSTScatterTableEntry* pNext; };
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K,V,S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type Entry;
    Entry* pTable;

    struct Iterator
    {
        const Entry* current;
        const Entry* limit;

        bool IsFree() const
        {
            return current < limit ? current->pNext == 0 : false;
        }

        void operator++()
        {
            do { ++current; } while (IsFree());
        }

        Iterator(const Entry* end) : current(end), limit(end) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }

        Iterator(const BSTScatterTableBase& table) : current(0), limit(0)
        {
            if (table.pTable)
            {
                limit = table.pTable + table.uiSize;
                current = table.pTable;
                while (IsFree())
                    ++current;
            }
        }
    };

    Iterator begin() const { return Iterator(*this); }
    Iterator end() const { return Iterator(pTable ? pTable + this->uiSize : 0); }

protected:
    // src: PC_PDB_2019 0x140ed0730
    template <class F> void ForEachImpl(F& aFunctor) const
    {
        Iterator it = begin();
        Iterator last = end();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (; it != last && result == BSContainer::kContinue; ++it)
            result = aFunctor(it.current->key, it.current->value);
    }

};

typedef BSTScatterTableEntry<TESQuest*, QuestTargetArray*, BSTScatterTableDefaultKVStorage> QuestEntry;
typedef BSTScatterTableTraits<TESQuest*, QuestTargetArray*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<TESQuest*>, BSTScatterTableHeapAllocator<QuestEntry>, 8> QuestTraits;
template void BSTScatterTableBase<QuestTraits>::ForEachImpl(CheckForQuestTargetsUpdateFunctor&) const;
}   // namespace f4m_140ed0730

// @f4 0x140ed0a10
// TES::ForEachLoadedCell<<lambda_50357a2865518c88df3216c8e7829bec> >   tes.h:704
namespace f4m_140ed0a20 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 1
    };
}

struct CellForm
{
    uint8_t pad0[0x44];
    uint8_t formType;
};

struct GridCell
{
    CellForm* pCell;
};

class GridCellArray
{
public:
    uint8_t pad0[0x10];
    unsigned int iDimension;
    GridCell* Get(unsigned int aiX, unsigned int aiY) const;
};

class TES
{
public:
    uint8_t pad0[0x18];
    GridCellArray* pGridCellA;
    uint8_t pad20[0x38];
    void* pInteriorCell;
public:
    BSContainer::ForEachResult TES_ForEachLoadedCell(const void* arFunctor, const NiPoint3& arLocation, float afDistance) const;
};

struct LocationCoord
{
    int x;
    int y;
};

struct Context
{
    LocationCoord* locationCoord;
    const NiPoint3* arLocation;
    const float* afDistance;
    const void* arFunctor;
};

extern "C" float DAT_142c48d60;

BSContainer::ForEachResult lambda_50357a28_op_call(const void*, void*);
BSContainer::ForEachResult lambda_09d1b657_op_call(const Context*, CellForm*);

// src: PC_PDB_2019 0x140ed0a20
BSContainer::ForEachResult TES::TES_ForEachLoadedCell(const void* arFunctor, const NiPoint3& arLocation, float afDistance) const
{
    const TES* a_this = this;
    const void* savedFunctor = arFunctor;
    void* interiorCell = a_this->pInteriorCell;
    if (interiorCell != 0)
        return lambda_50357a28_op_call(savedFunctor, interiorCell);

    float y = arLocation.y;
    float* roundingAddress = &DAT_142c48d60;
    float rounding = *roundingAddress;
    float fy = static_cast<float>(static_cast<int>(y));
    if (0.0f <= y - fy)
    {
    }
    else
    {
        fy -= rounding;
    }

    float x = arLocation.x;
    float fx = static_cast<float>(static_cast<int>(x));
    if (0.0f <= x - fx)
    {
    }
    else
    {
        fx -= DAT_142c48d60;
    }

    GridCellArray* __restrict cells = a_this->pGridCellA;
    int xCoord = static_cast<int>(fx) >> 12;
    int yCoord = static_cast<int>(fy) >> 12;

    LocationCoord locationCoord;
    locationCoord.x = xCoord;
    locationCoord.y = yCoord;

    Context context;
    context.locationCoord = &locationCoord;
    context.arLocation = &arLocation;
    context.afDistance = &afDistance;
    context.arFunctor = savedFunctor;

    BSContainer::ForEachResult result =
        static_cast<BSContainer::ForEachResult>(1);
    int row = 0;
    unsigned int dimension = cells->iDimension;

    if (dimension)
    {
        do
        {
            if (result != static_cast<BSContainer::ForEachResult>(1))
                break;

            unsigned int column = 0;
            if (dimension != 0)
            {
                do
                {
                    if (result != static_cast<BSContainer::ForEachResult>(1))
                        break;

                    CellForm* cell = cells->Get(static_cast<unsigned int>(row), column)->pCell;
                    if (cell != 0)
                        if (cell->formType == 8)
                            result = lambda_09d1b657_op_call(&context, cell);
                    ++column;
                } while (column < cells->iDimension);
            }

            dimension = cells->iDimension;
            ++row;
        } while (static_cast<unsigned int>(row) < dimension);
    }

    return result;
}
}   // namespace f4m_140ed0a20

// @f4 0x140ed0b40
// TES::ForEachLoadedCell<<lambda_b3adb1ecc759a1d84a93aefd5e1463dc> >   tes.h:522
namespace f4m_140ed0b50 {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class LambdaB3adb1ec;
typedef LambdaB3adb1ec LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult GridCellArray_ForEachAttachedCell_2();
};

struct TESFullName {
    virtual ~TESFullName();
    const char* cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    void TESObjectCELL_QueueReferences(bool abArg);
    void TESObjectCELL_QueueGrassData();
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
class PositionPlayerEvent;
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedCell(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_f;

static __forceinline ForEachResult VisitCell(TESObjectCELL* apCell)
{
    apCell->TESObjectCELL_QueueReferences(false);
    apCell->TESObjectCELL_QueueGrassData();
    return BSContainer::kContinue;
}

// src: PC_PDB_2019 0x140ed0b50
template<> ForEachResult TES::ForEachLoadedCell(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    if (TESObjectCELL* interior = tes_f->pInteriorCell) {
        result = VisitCell(interior);
    } else {
        ForEachResult r = pGridCellA->GridCellArray_ForEachAttachedCell_2();
        result = r;
        if (r == BSContainer::kContinue) {
            TESObjectCELL* sky = GetSkyCell();
            if (sky && sky->cCellState == 8) {
                VisitCell(sky);
                result = r;
            }
        }
    }
    return result;
}
}   // namespace f4m_140ed0b50

// @f4 0x140ed0be0
// Actor::ForEachMagicCaster<AdjustFirstPersonLightMagicCasterVisitor>   actor.h:2283
namespace f4m_140ed0bf0 {
extern "C" void ActorMagicCaster_AdjustLight(void* obj, void* arg);

extern "C" void Actor_ForEachMagicCaster(void* self, void* arg)
{
    void** slot = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x3c8);
    for (uint32_t i = 0; i < 4; ++i) {
        void* obj = slot[i];
        if (obj != nullptr) {
            ActorMagicCaster_AdjustLight(obj, arg);
        }
    }
}
}   // namespace f4m_140ed0bf0

// @f4 0x140ed0c30
// Actor::ForEachMagicCaster<Show1stPersonMagicCasterVisitor>   actor.h:2283
namespace f4m_140ed0c40 {
extern "C" void ActorMagicCaster_SwitchCastingNode(void* ptr);

extern "C" void Actor_ForEachMagicCaster_2(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x3C8;
    for (int i = 0; i < 4; ++i) {
        void* ptr = *reinterpret_cast<void**>(p);
        if (ptr != nullptr) {
            ActorMagicCaster_SwitchCastingNode(ptr);
        }
        p += 8;
    }
}
}   // namespace f4m_140ed0c40

// @f4 0x140ed0d60
// AIProcess::ForEachMuzzleFlash<<lambda_00600dc5eea0638f4d510f8cf479f14a> >   aiprocess.h:1458
namespace f4m_140ed0d70 {
// Receives a value together with its one-character kind tag.  src: reasoned name
extern "C" void AIProcess_ForEachEquippedItem_4(void* pReceiver, char cTag, void*** ppValue);

// The object a value is forwarded for.  src: reasoned name
struct ValueReceiver
{
    uint8_t m_uiUnk000[0x10];
};

// Forwards a value to the receiver tagged '+'.  src: reasoned name
void ForwardValue(ValueReceiver* pReceiver, void* pValue)
{
    void* pLocal = pValue;
    void** ppLocal = &pLocal;
    AIProcess_ForEachEquippedItem_4(pReceiver, '+', &ppLocal);
}
}   // namespace f4m_140ed0d70

// @f4 0x140ed0d90
// AIProcess::ForEachMuzzleFlash<<lambda_53935fb62eb1d8150f73d7bb4727b851> >   aiprocess.h:1458
namespace f4m_140ed0da0 {
void AIProcess_ForEachEquippedItem_2(void* owner, uint8_t kind, void* argument);   // the general form

// src: the function's name is not known. AIProcess_ForEachEquippedItem_2 with kind 0x2B and the address of a pointer to the second argument.
void AIProcess_ForEachMuzzleFlash(void* owner, void* value)
{
    void* copy = value;
    void* pointer = &copy;
    AIProcess_ForEachEquippedItem_2(owner, 0x2b, &pointer);
}
}   // namespace f4m_140ed0da0

// @f4 0x140ed0e70
// LoadedReferenceMap::ForEachRef<<lambda_b9221fcdf212a58df40b4956c896b6f1> >   bgsloadedreferencecollection.h:59
namespace f4m_140ed0e80 {
class LockedKeyCollection;
class KeyTable140ed0e80;

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTScatterTableBase_ForEachImpl_2(KeyTable140ed0e80* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable_140ed0e80(LockedKeyCollection* collection, uintptr_t key)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    BSReadWriteLock_LockForRead(lock);

    const uintptr_t requestedKey = key;
    KeyTable140ed0e80* table = reinterpret_cast<KeyTable140ed0e80*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    BSTScatterTableBase_ForEachImpl_2(table, &requestedKey);

    if (lock) {
        BSReadWriteLock_UnlockRead(lock);
    }
}
}   // namespace f4m_140ed0e80

// @f4 0x140ed0eb0
// LoadedReferenceMap::ForEachRef<<lambda_e51f56fd0aa5371ae9a8440db2538bf2> >   bgsloadedreferencecollection.h:59
namespace f4m_140ed0ec0 {
class LockedKeyCollection;
class KeyTable140ed0ec0;

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTScatterTableBase_ForEachImpl(KeyTable140ed0ec0* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable_140ed0ec0(LockedKeyCollection* collection, uintptr_t key)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    BSReadWriteLock_LockForRead(lock);

    const uintptr_t requestedKey = key;
    KeyTable140ed0ec0* table = reinterpret_cast<KeyTable140ed0ec0*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    BSTScatterTableBase_ForEachImpl(table, &requestedKey);

    if (lock) {
        BSReadWriteLock_UnlockRead(lock);
    }
}
}   // namespace f4m_140ed0ec0

// @f4 0x140ed0ef0
// PlayerCharacter::ForEachRune<FindReplacementSlotFunctor>   playercharacter.h:1220
namespace f4m_140ed0f00 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSHandleRefObject_140ed0f00
{
public:
    virtual ~BSHandleRefObject_140ed0f00();
    virtual void DeleteThis();

    volatile long refCount;     // 0x08
};

inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class Projectile
{
public:
    char pad00[0x20];
    BSHandleRefObject_140ed0f00 handleRef;  // 0x20
    char pad30[0x224 - 0x30];
    float fAge;                             // 0x224
};

struct SmartPtr_140359c50
{
    Projectile* p;
};

bool ResolveHandle_140359c50(const uint32_t* handle, SmartPtr_140359c50& out);

class FindReplacementSlotFunctor
{
public:
    BSContainer::ForEachResult operator()(const uint32_t& arhRune, uint32_t auiArrayIndex)
    {
        SmartPtr_140359c50 sprune;
        sprune.p = 0;
        ResolveHandle_140359c50(&arhRune, sprune);
        if (!sprune.p)
        {
            uiReplacementIndex = auiArrayIndex;
            return BSContainer::kStop;
        }
        if (!(fMaxAge >= sprune.p->fAge))
        {
            uiReplacementIndex = auiArrayIndex;
            fMaxAge = sprune.p->fAge;
        }
        BSHandleRefObject_140ed0f00* ref = &sprune.p->handleRef;
        if ((AtomicDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
        return BSContainer::kContinue;
    }

    uint32_t uiReplacementIndex;    // 0
    float fMaxAge;                  // 4
};

class PlayerCharacter
{
public:
    template <class F> void ForEachRune(F& aFunctor) const;

    char pad00[0x768];
    uint32_t* runesData;    // 0x768
    uint32_t runesCap;      // 0x770
    uint32_t padCap;
    uint32_t runesSize;     // 0x778
};

// src: PC_PDB_2019 0x140ed0f00
template <class F>
void PlayerCharacter::ForEachRune(F& aFunctor) const
{
    for (uint32_t i = 0; i < runesSize; ++i)
    {
        if (aFunctor(runesData[i], i) != BSContainer::kContinue)
            return;
    }
}

template void PlayerCharacter::ForEachRune<FindReplacementSlotFunctor>(FindReplacementSlotFunctor&) const;
}   // namespace f4m_140ed0f00

// @f4 0x140ed1220
// AnimationSystemUtils::GetEventSourcePointerFromGraph<BSAnimationGraphEvent>   animationsystemmanagerutils.h:63
namespace f4m_140ed1230 {
struct Inventory;
struct Form;
struct ScrapHeap;

struct ScrapAllocator
{
    ScrapHeap* heap;
    Form** entries;
    uint32_t capacity;

    ScrapAllocator() : heap(0), entries(0), capacity(0) {}
};

struct ReserveFunctor
{
    const void* dispatch;
    ScrapAllocator* allocator;
};

struct InventoryVisitor
{
    ScrapAllocator* allocator;
    bool includeEquipped;
};

extern const char DAT_142c49db8;

void BSTArrayBase_ctor(uint32_t* count);
bool BSTArrayBase_InitialReserve(uint32_t* count, ReserveFunctor* reserve, uint32_t capacity, uint32_t entrySize);
void BSAnimationGraphManager_ForEachAnimationGraph_2(Inventory* inventory, InventoryVisitor* visitor);
void BSScrapArrayAllocator_Deallocate(ScrapAllocator* allocator);
void BSTArrayBase_dtor(uint32_t* count);

struct FormArray
{
    ScrapAllocator allocator;
    uint32_t count;

    FormArray() : allocator()
    {
        BSTArrayBase_ctor(&count);
        ReserveFunctor reserve = {&DAT_142c49db8, &allocator};
        BSTArrayBase_InitialReserve(&count, &reserve, 2, sizeof(Form*));
    }

    bool GetAt(uint32_t index, Form*& result) const
    {
        if (index >= count)
            return false;
        result = allocator.entries[index];
        return true;
    }

    void Release(Form** entries)
    {
        if (entries)
        {
            BSScrapArrayAllocator_Deallocate(&allocator);
            count = 0;
        }
        BSTArrayBase_dtor(&count);
    }
};

bool AnimationSystemUtils_GetEventSourcePointerFromGraph(Inventory* const* inventory, uint32_t index, Form** result)
{
    bool found = false;
    FormArray forms;
    if (*inventory)
    {
        InventoryVisitor visitor = {&forms.allocator, false};
        BSAnimationGraphManager_ForEachAnimationGraph_2(*inventory, &visitor);
    }
    if (forms.GetAt(index, *result))
        found = true;
    forms.Release(forms.allocator.entries);
    return found;
}
}   // namespace f4m_140ed1230

// @f4 0x140ed1390
// AnimationSystemUtils::GetEventSourcePointerFromGraph<BSMovementDataChangedEvent>   animationsystemmanagerutils.h:63
namespace f4m_140ed13a0 {
// The scrap-heap block of a BSTArray.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArray of 8-byte items on the scrap heap.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Collects items into an array; the flag is passed to the walk.
struct ItemCollector {
    ScrapPointerArray* array;
    bool flag;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSAnimationGraphManager_ForEachAnimationGraph_3(void* source, ItemCollector& collector);

struct ItemOwner {
    void* source;
};

bool AnimationSystemUtils_GetEventSourcePointerFromGraph_2(ItemOwner* owner, uint32_t index, void** result)
{
    bool found = false;
    ScrapPointerArray items;
    items.allocator.heap = 0;
    items.allocator.data = 0;
    items.allocator.capacity = 0;
    BSTArrayBase_ctor(&items.base);
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&items.allocator);
        BSTArrayBase_InitialReserve(&items.base, functor, 2, 8);
    }
    if (owner->source) {
        ItemCollector collector;
        collector.array = &items;
        collector.flag = false;
        BSAnimationGraphManager_ForEachAnimationGraph_3(owner->source, collector);
    }
    if (index < items.base.size) {
        *result = static_cast<void**>(items.allocator.data)[index];
        found = true;
    }
    if (items.allocator.data) {
        BSScrapArrayAllocator_Deallocate(&items.allocator);
        items.base.size = 0;
    }
    BSTArrayBase_dtor(&items.base);
    return found;
}
}   // namespace f4m_140ed13a0

// @f4 0x140ed1500
// AnimationSystemUtils::GetEventSourcePointerFromGraph<BSTransformDeltaEvent>   animationsystemmanagerutils.h:63
namespace f4m_140ed1510 {

// The scrap-heap block of a BSTArray.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArray of 8-byte items on the scrap heap.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Collects items into an array; the flag is passed to the walk.
struct ItemCollector {
    ScrapPointerArray* array;
    bool flag;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSAnimationGraphManager_ForEachAnimationGraph_4(void* source, ItemCollector& collector);

struct ItemOwner {
    void* source;
};

bool AnimationSystemUtils_GetEventSourcePointerFromGraph_3(ItemOwner* owner, uint32_t index, void** result)
{
    bool found = false;
    ScrapPointerArray items;
    items.allocator.heap = 0;
    items.allocator.data = 0;
    items.allocator.capacity = 0;
    BSTArrayBase_ctor(&items.base);
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&items.allocator);
        BSTArrayBase_InitialReserve(&items.base, functor, 2, 8);
    }
    if (owner->source) {
        ItemCollector collector;
        collector.array = &items;
        collector.flag = false;
        BSAnimationGraphManager_ForEachAnimationGraph_4(owner->source, collector);
    }
    if (index < items.base.size) {
        *result = static_cast<void**>(items.allocator.data)[index];
        found = true;
    }
    if (items.allocator.data) {
        BSScrapArrayAllocator_Deallocate(&items.allocator);
        items.base.size = 0;
    }
    BSTArrayBase_dtor(&items.base);
    return found;
}
}   // namespace f4m_140ed1510

// @f4 0x140ed15e0
// AnimationSystemUtils::GetEventSourcePointerFromGraph<BSTransformDeltaEvent>   animationsystemmanagerutils.h:81
namespace f4m_140ed15f0 {
class RefObject_140ed15f0
{
public:
    virtual void Destroy(uint32_t flags) throw();
    char pad08[0x08];
    int32_t pad10;
};

struct Target_140ed15f0
{
    virtual void Destroy(uint32_t flags);
    volatile long refCount;     // 0x08
    char pad0c[0xd8 - 0x0c];
    uint32_t id;                // 0xd8
};

struct TargetPtr_140ed15f0
{
    Target_140ed15f0* target;
};

class Provider_140ed15f0
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void GetTarget(TargetPtr_140ed15f0* out);   // 0x20
};

struct Owner_140ed15f0
{
    char pad00[0x48];
    Provider_140ed15f0 provider;    // 0x48

    bool AnimationSystemUtils_GetEventSourcePointerFromGraph_4(void* arg, int id);
};

bool AnimationSystemUtils_GetEventSourcePointerFromGraph_3(TargetPtr_140ed15f0* target, uint32_t id, void* arg) throw();

bool Owner_140ed15f0::AnimationSystemUtils_GetEventSourcePointerFromGraph_4(void* arg, int id)
{
    TargetPtr_140ed15f0 ptr;
    uint32_t targetId = 0;
    ptr.target = 0;
    provider.GetTarget(&ptr);
    if (id == -1)
    {
        if (ptr.target)
            targetId = ptr.target->id;
        id = targetId;
    }
    bool result = AnimationSystemUtils_GetEventSourcePointerFromGraph_3(&ptr, id, arg);
    Target_140ed15f0* t = ptr.target;
    if (t && _InterlockedDecrement(&t->refCount) == 0)
        t->Destroy(1);
    return result;
}
}   // namespace f4m_140ed15f0

// @f4 0x140ed3390
// IsInArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,float>,<lambda_7864a3a78b7564ed4b5c1c2048ad3876>,BSTArrayHeapAllocator,BSPointerHandle<TESObjectREFR,BSUntypedPointerHan   bstarrayalg.h:305
namespace f4m_140ed33a0 {
// src: REASONED reports whether an entry has a matching key.
bool ContainsDwordKeyAt0Stride8_140ed33a0(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 2 + 0] == *key) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace f4m_140ed33a0

// @f4 0x140ed3da0
// MemoryLevelManager::OnMemoryFree<<lambda_7cb548406d7c085c6a02d64bc4b0762c> >   memorylevelmanager.h:35
namespace f4m_140ed3db0 {
// The object reinitialised here.  src: reasoned name
struct Object
{
    uint8_t pad000[8];
};

// The status block shared by the setup and teardown calls.  src: reasoned name
struct Status
{
    uint8_t first;
    uint8_t second;
};

extern "C" void MemoryLevelManager_BeginMemoryFree(Object* self, Status* status, bool a, bool b);
extern "C" void TES_ClearAllCells(void* object, bool a, bool b);
extern "C" void MemoryLevelManager_FreeReleasedObjects(Object* self);
extern "C" void MemoryLevelManager_EndMemoryFree(Object* self, Status* status);

// The global whose subsystem is reinitialised.  src: reasoned name
extern "C" void* tes_f;

// Reinitialises the subsystem and its status block.  src: reasoned name
void MemoryLevelManager_OnMemoryFree(Object* self, void* unused)
{
    Status status;
    MemoryLevelManager_BeginMemoryFree(self, &status, false, true);
    TES_ClearAllCells(tes_f, false, true);
    MemoryLevelManager_FreeReleasedObjects(self);
    MemoryLevelManager_EndMemoryFree(self, &status);
}
}   // namespace f4m_140ed3db0

// @f4 0x140ed4f60
// SortedInsert<TESObjectREFR *,<lambda_2a26719a3a9a1578481f7fae8dc7df56>,BSScrapArrayAllocator>   bstarrayalg.inl:336
namespace f4m_140ed4f70 {
extern "C" int32_t FindFirstGreaterEqualSorted_f(void* self, void* param_rdx, void* param_r8, void** out);
extern "C" void BSTArray_Insert(void* self, uint32_t index, void* value);

extern "C" int32_t SortedInsert_f(void* self, void* param_rdx, void* param_r8)
{
    void* local;
    int32_t index = FindFirstGreaterEqualSorted_f(self, param_rdx, param_r8, &local);
    if (index != -1) {
        BSTArray_Insert(self, (uint32_t)index, param_rdx);
    }
    return index;
}
}   // namespace f4m_140ed4f70

// @f4 0x140ed4fb0
// BSVisit::TraverseScenegraphAVObjects<<lambda_06eeb9975051e152a759c27baf3cb34a> >   bsnodevisitation.h:431
namespace f4m_140ed4fc0 {
struct Node_140ed4fc0;

class Object_140ed4fc0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_140ed4fc0* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168(bool flag);
};

struct Node_140ed4fc0 {
    uint8_t unk00[0x128];
    Object_140ed4fc0** children;
    uint16_t capacity;
    uint16_t count;
};

struct Visitor_140ed4fc0 {
    uint8_t* bytePtr;
};

int BSVisit_TraverseScenegraphAVObjects(Object_140ed4fc0* object, Visitor_140ed4fc0* visitor)
{
    int result = 0;
    if (object) {
        bool flag = (visitor->bytePtr[0] == 0);
        object->unk168(flag);
        Node_140ed4fc0* node = object->unk20();
        if (node) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140ed4fc0* child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140ed4fc0

// @f4 0x140ed5060
// BSVisit::TraverseScenegraphNPCollision<<lambda_505fc073ecc3209130127ebca49ecabb> >   bsnodevisitation.h:241
namespace f4m_140ed5070 {
// addr: 0x140ed5070
// src: public symbol name, PC_PDB_2019 0x140ed5070

struct NPColl_140ed5070
{
    virtual void v00();
};

struct Lambda_140ed5070
{
    NPColl_140ed5070** m_best;
    float* m_mass;
};

struct Node_140ed5070;

struct AVObj_140ed5070
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual Node_140ed5070* IsNode();
};

struct Node_140ed5070 : AVObj_140ed5070
{
};

struct Obj_140ed5070
{
    char pad[0x100];
    NPColl_140ed5070* m_coll;
};

struct Node2_140ed5070
{
    char pad[0x128];
    AVObj_140ed5070** m_data;
    char pad2[0x132 - 0x130];
    unsigned short m_count;
};

extern "C" float bhkNPCollisionObject_GetMass(NPColl_140ed5070* c);

int BSVisit_TraverseScenegraphNPCollision(AVObj_140ed5070* o, const Lambda_140ed5070& v)
{
    unsigned int i = 0;
    int r = i;
    if (o)
    {
        NPColl_140ed5070* c = ((Obj_140ed5070*)o)->m_coll;
        if (c)
        {
            if (((void* (*)(NPColl_140ed5070*))(*(void***)c)[25])(c))
            {
                float m = bhkNPCollisionObject_GetMass(c);
                if (m > *v.m_mass)
                {
                    *v.m_mass = m;
                    *v.m_best = c;
                }
            }
        }
        Node2_140ed5070* n = (Node2_140ed5070*)o->IsNode();
        if (n)
        {
            unsigned int count = n->m_count;
            if (count)
            {
                unsigned long long off = i;
                do
                {
                    if (r == 1)
                        break;
                    AVObj_140ed5070* ch = *(AVObj_140ed5070**)(off + (unsigned long long)n->m_data);
                    r = BSVisit_TraverseScenegraphNPCollision(ch, v);
                    ++i;
                    off += 8;
                } while (i < count);
            }
        }
    }
    return r;
}
}   // namespace f4m_140ed5070

// @f4 0x140ed5130
// BSVisit::TraverseScenegraphNodes<<lambda_72a26a413cb70dcf0f29017c9129f7af> >   bsnodevisitation.h:92
namespace f4m_140ed5140 {
// BSVisit_TraverseScenegraphNodes: walks a scene graph depth first. Each node is handed to lambda_72a26a41_op_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t lambda_72a26a41_op_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = lambda_72a26a41_op_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140ed5140

// @f4 0x140ed8db0
// BSScrapArray<TESQuestTarget *>::~BSScrapArray<TESQuestTarget *>
namespace f4m_140ed8dc0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor_3();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_3()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140ed8dc0

// @f4 0x140ed8e00
// BSTAnimationGraphDataChannel<Actor,float,PlayerControllerXSmoothedChannel>::~BSTAnimationGraphDataChannel<Actor,float,PlayerControllerXSmoothedChannel>
namespace f4m_140ed8e10 {
extern "C" {
    void PlayerControllerXSmoothedChannel_dtor(void* param);
    void BSFixedString_dtor(void* param);
}

extern "C" {
    const void* DAT_142d2d850[];
}

void BSTAnimationGraphDataChannel_dtor(void* param) {
    PlayerControllerXSmoothedChannel_dtor((uint8_t*)param + 0x20);
    *(const void**)param = DAT_142d2d850;
    BSFixedString_dtor((uint8_t*)param + 0x10);
}
}   // namespace f4m_140ed8e10

// @f4 0x140ed8e70
// BSTAnimationGraphDataChannel<Actor,float,PlayerControllerYSmoothedChannel>::~BSTAnimationGraphDataChannel<Actor,float,PlayerControllerYSmoothedChannel>
namespace f4m_140ed8e80 {
extern "C" {
    void PlayerControllerYSmoothedChannel_dtor(void* param);
    void BSFixedString_dtor(void* param);
}

extern "C" {
    const void* DAT_142d2d850[];
}

void BSTAnimationGraphDataChannel_dtor_2(void* param) {
    PlayerControllerYSmoothedChannel_dtor((uint8_t*)param + 0x20);
    *(const void**)param = DAT_142d2d850;
    BSFixedString_dtor((uint8_t*)param + 0x10);
}
}   // namespace f4m_140ed8e80

// @f4 0x140ed8ee0
// BSTAnimationGraphDataChannel<Actor,float,PlayerFirstSpeedSmoothedChannel>::~BSTAnimationGraphDataChannel<Actor,float,PlayerFirstSpeedSmoothedChannel>
namespace f4m_140ed8ef0 {
extern "C" {
    void PlayerFirstSpeedSmoothedChannel_dtor(void* param);
    void BSFixedString_dtor(void* param);
}

extern "C" {
    const void* DAT_142d2d850[];
}

void BSTAnimationGraphDataChannel_dtor_3(void* param) {
    PlayerFirstSpeedSmoothedChannel_dtor((uint8_t*)param + 0x20);
    *(const void**)param = DAT_142d2d850;
    BSFixedString_dtor((uint8_t*)param + 0x10);
}
}   // namespace f4m_140ed8ef0

// @f4 0x140ed8f10
// BSTAnimationGraphDataChannel<Actor,float,PlayerPitchDeltaSmoothedChannel>::~BSTAnimationGraphDataChannel<Actor,float,PlayerPitchDeltaSmoothedChannel>
namespace f4m_140ed8f20 {
extern const unsigned char DAT_142d2d850[];

extern "C" void PlayerPitchDeltaSmoothedChannel_dtor(void* pChannel);
extern "C" void BSFixedString_dtor(void* pString);

struct PlayerPitchDeltaChannel {
	char data[8];
};

struct AnimGraphDataChannel {
	void* vftable;
	char reserved08[8];
	BSFixedString channelName;
	char reserved18[8];
	PlayerPitchDeltaChannel pitchDelta;
};

// BSTAnimationGraphDataChannel<Actor,float,PlayerPitchDeltaSmoothedChannel>::~BSTAnimationGraphDataChannel
// src: PDB 1.10.155
void BSTAnimationGraphDataChannel_dtor_4(AnimGraphDataChannel* thisChannel)
{
	PlayerPitchDeltaSmoothedChannel_dtor(&thisChannel->pitchDelta);
	thisChannel->vftable = (void*)DAT_142d2d850;
	BSFixedString_dtor(&thisChannel->channelName);
}
}   // namespace f4m_140ed8f20

// @f4 0x140edc740
// BSStreamer::BGSFormStreamer::~BGSFormStreamer
namespace f4m_140edc750 {
// BSStreamer_BGSFormStreamer_dtor: runs TESFileCollection_dtor on its part at +0x20, then BSStreamer_ScrapAllocator_Free on itself.
// src: reasoned (name unknown)
struct Inner_140edc750 {
    uint64_t unk00;  // 00

    void TESFileCollection_dtor();
};

struct Object_140edc750 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner_140edc750 part;  // 20

    void BSStreamer_ScrapAllocator_Free();
    void BSStreamer_BGSFormStreamer_dtor();
};

void Object_140edc750::BSStreamer_BGSFormStreamer_dtor()
{
    part.TESFileCollection_dtor();
    BSStreamer_ScrapAllocator_Free();
}
}   // namespace f4m_140edc750

// @f4 0x140edc760
// BSBezierCurve::~BSBezierCurve
namespace f4m_140edc770 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray whose element type needs no destruction.
struct FUN_140edc770_Array_140125010_140edc770 {
    ~FUN_140edc770_Array_140125010_140edc770()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Two BSTArrays side by side.
struct FUN_140edc770_ArrayPair_140125010_140edc770 {
    FUN_140edc770_Array_140125010_140edc770 first;
    FUN_140edc770_Array_140125010_140edc770 second;
};

void BSBezierCurve_dtor(FUN_140edc770_ArrayPair_140125010_140edc770* pair)
{
    pair->second.~FUN_140edc770_Array_140125010_140edc770();
    pair->first.~FUN_140edc770_Array_140125010_140edc770();
}
}   // namespace f4m_140edc770

// @f4 0x140edde60
// AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::ResetGraphJigglerModifiersFunctor>::operator()   animationsystemutils_visitor.h:38
namespace f4m_140edde70 {
extern "C" void* DAT_142d45088;
extern "C" void* BShkbAnimationGraph_GraphTypeName;
extern "C" void* BShkbAnimationGraph_GetGraphTypeImpl(void* obj);
extern "C" void BShkbUtils_GraphInspection(void* a, void* b, void* functor);

struct Cls_140edde70 {
    void* unk00;
};

extern "C" int AnimationSystemUtils_VisithkbGraphFunctor_op_call(Cls_140edde70* self, void** other)
{
    void* p = *other;
    if (p != nullptr) {
        void* r = BShkbAnimationGraph_GetGraphTypeImpl(p);
        if (*static_cast<void**>(r) == BShkbAnimationGraph_GraphTypeName) {
            void* a = *other;
            void* b = self->unk00;
            struct {
                void* vtable;
            } functor;
            functor.vtable = &DAT_142d45088;
            BShkbUtils_GraphInspection(b, static_cast<uint8_t*>(a) + 0x1C8, &functor);
        }
    }
    return 1;
}
}   // namespace f4m_140edde70

// @f4 0x140eddec0
// AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::SetIsFirstPersonActiveVarFunctor>::operator()   animationsystemutils_visitor.h:28
namespace f4m_140edded0 {
class hkBool {
public:
    hkBool(bool value) { m_bool = static_cast<char>(value); }
    char m_bool;
};

class hkbFootIkDriver {
public:
    void setDisabled(hkBool disable);
};

struct BSFixedString {
    const char* data;
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }
};

struct BShkbAnimationGraph {
    char pad0[0x220];
    hkbFootIkDriver* footIkDriver;
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct FootIkDisableFunctor {
    bool* disable;
};

extern BSFixedString BShkbAnimationGraph_GraphTypeName;
const BSFixedString& BShkbAnimationGraph_GetGraphTypeImpl(BShkbAnimationGraph* graph);

BSContainer::ForEachResult AnimationSystemUtils_VisithkbGraphFunctor_op_call_2(FootIkDisableFunctor* functor, BShkbAnimationGraph** graph)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (*graph && BShkbAnimationGraph_GetGraphTypeImpl(*graph) == BShkbAnimationGraph_GraphTypeName) {
        if ((*graph)->footIkDriver)
            (*graph)->footIkDriver->setDisabled(*functor->disable);
        result = BSContainer::kStop;
    }
    return result;
}
}   // namespace f4m_140edded0

// @f4 0x140ede080
// `anonymous namespace'::CombatingAGuardFunctor::operator()   playercharacter.cpp:10362
namespace f4m_140ede090 {
class HandleManager;
class TESObjectCELL;
class CombatTarget;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 30-byte block: a 16-byte rotation, a 16-byte position
    // and the base object)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    TESForm* pObjectReference;              // e0
    uint64_t unke8;                         // e8  the last 8 bytes of the block
    // src: PC_PDB_2019 (TESObjectREFR: the members from f0 on; the three pointers stand for LOADED_REF_DATA*,
    // BGSInventoryList* and BSTSmartPointer<ExtraDataList>)
    void* pLoadedData;                      // f0
    void* pInventoryList;                   // f8
    void* spExtraList;                      // 100
    uint16_t usRefScale;                    // 108
    uint8_t eModelState;                    // 10a
    bool bPredestroyed;                     // 10b
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    uint64_t unk130;                        // 130
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t unk1a8;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t unk298;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>

    // src: reasoned name (bit 30 of the actor's flags, the one this file's guard search tests)
    bool IsGuard() const { return (m_uFlags >> 30) & 1; }
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (CombatMember, the element of CombatGroup::MemberArray)
// src: reasoned layout (0x18 bytes by the stride of the array, the member's actor handle first)
class CombatMember
{
public:
    // src: reasoned name (the handle of the member actor, handed out as a copy)
    BSPointerHandle<Actor> GetActorHandle() const { return hActor; }

    BSPointerHandle<Actor> hActor;          // 00
    uint32_t unk04;                         // 04
    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (CombatGroup; the members before and after MemberArray are not used here)
class CombatGroup
{
public:
    uint32_t uiGroupID;                     // 00
    uint32_t uiGroupNum;                    // 04
    BSTArray<CombatTarget> TargetArray;     // 08
    BSTArray<CombatMember> MemberArray;     // 20
};

namespace
{
    // src: PC_PDB_2019 (a for-each callback over combat groups in Game/AI/PlayerCharacter.cpp)
    struct CombatingAGuardFunctor
    {
        bool bCombatingAGuard;              // 00

        BSContainer::ForEachResult operator()(CombatGroup* apGroup);
    };

    // src: PC_PDB_2019 0x140ede090
    BSContainer::ForEachResult CombatingAGuardFunctor::operator()(CombatGroup* apGroup)
    {
        // Go on with the next group unless a guard is found in this one.
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        // Look at every member of the group; stop at the first one that is a guard.
        for (uint32_t i = 0; i < apGroup->MemberArray.GetSize(); ++i) {
            // Q14: the member is bound to a reference first; looking the handle up straight from the indexed
            // element compiles to different code (the pointer is zeroed after the handle is read, not before).
            const CombatMember& member = apGroup->MemberArray[i];
            // Look up the member's actor; the reference is dropped at the end of the pass.
            // Q14: the handle is handed over as a copy from the getter; passing the member itself compiles to
            // different code (a pointer to the element is passed instead of a copy on the stack).
            BSScopedHandleRef<Actor> spactor(LookupActorByHandle(member.GetActorHandle()));
            if (spactor && spactor->IsGuard()) {
                // Note the guard, end the loop and stop the walk over the groups.
                // Q14: the loop is ended by moving the index to the end; a break, or returning kStop here,
                // compiles to different code (longer, with its own exit).
                bCombatingAGuard = true;
                i = apGroup->MemberArray.GetSize();
                eResult = BSContainer::kStop;
            }
        }
        return eResult;
    }
}
}   // namespace f4m_140ede090

// @f4 0x140ede260
// StatInventoryVisitor::operator()   playercharacter.cpp:16346
namespace f4m_140ede270 {
uint64_t InventoryInterface_Handle_ctor(uint64_t, uint64_t, uint64_t);
uint64_t BGSInventoryItem_SumStackCounts(uint64_t);
uint64_t BSTEventSource_Notify_45(uint64_t, uint64_t);
uint64_t InventoryInterface_Handle_dtor(uint64_t);

extern uint32_t hPlayer;
extern uint64_t pPlayer_f;
extern uint64_t DAT_1458d4980;

uint32_t StatInventoryVisitor_op_call(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint32_t value2;
        uint32_t value3;
        uint32_t value4;
    };
    LocalHelperState1 localState1;
    uint32_t localState2;
    uint32_t localState3;
    const uint32_t value1 = hPlayer;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    localState3 = value1;
    InventoryInterface_Handle_ctor(reinterpret_cast<uintptr_t>(&localState2), reinterpret_cast<uintptr_t>(&localState3), value2);
    const uint64_t value5 = pPlayer_f;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value5 + 0x14);
    const uint64_t callResult2 = BGSInventoryItem_SumStackCounts(arg2);
    const uint32_t value8 = localState2;
    localState1.value2 = value8;
    const uint64_t value10 = DAT_1458d4980;
    localState1.value1 = value6;
    localState1.value3 = static_cast<uint32_t>(callResult2);
    localState1.value4 = 0;
    BSTEventSource_Notify_45((value10 + 8), reinterpret_cast<uintptr_t>(&localState1));
    InventoryInterface_Handle_dtor(reinterpret_cast<uintptr_t>(&localState2));
    return 1;
}
}   // namespace f4m_140ede270

// @f4 0x140ede4a0
// BSTAnimationGraphDataChannel<Actor,float,PlayerControllerXSmoothedChannel>::`scalar deleting destructor'
namespace f4m_140ede4b0 {
extern "C" void PlayerControllerXSmoothedChannel_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142d2d850;
extern "C" int DAT_1438cce00;
extern "C" int DAT_1438cc980;

struct BSAnimationGraphChannel_140de70b0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern "C" void* BSTAnimationGraphDataChannel_scalar_deleting_destructor_2(BSAnimationGraphChannel_140de70b0* self, uint32_t flags)
{
    PlayerControllerXSmoothedChannel_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    self->vtable = &DAT_142d2d850;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140ede4b0

// @f4 0x140ede5f0
// BSTAnimationGraphDataChannel<Actor,float,PlayerControllerYSmoothedChannel>::`scalar deleting destructor'
namespace f4m_140ede600 {
class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The vtable of BSAnimationGraphChannel, the base this object is left as.
extern const void* DAT_142d2d850;

// The member at +0x20 (torn down by its own routine).
struct ChannelMember20
{
	void* m_unk00;
};

void PlayerControllerYSmoothedChannel_dtor(ChannelMember20* a_member);

// An animation graph channel: BSAnimationGraphChannel (vtable, a field at +8, its name at +0x10) and a member at
// +0x20 of the derived channel.
struct AnimationGraphChannelLayout
{
	const void* m_vtable;
	void* m_unk08;
	BSFixedString m_name;
	void* m_unk18;
	ChannelMember20 m_member20;

	AnimationGraphChannelLayout* BSTAnimationGraphDataChannel_scalar_deleting_destructor_5(unsigned int a_flags);
};

// The channel's deleting destructor, written out because the target must carry the FUN_ name: tears down the
// derived member, then the BSAnimationGraphChannel part (its name), and with bit 0 of the flags the object goes back
// to the game's memory manager, set up first if needed.
AnimationGraphChannelLayout* AnimationGraphChannelLayout::BSTAnimationGraphDataChannel_scalar_deleting_destructor_5(unsigned int a_flags)
{
	PlayerControllerYSmoothedChannel_dtor(&m_member20);
	m_vtable = &DAT_142d2d850;
	m_name.~BSFixedString();
	if (a_flags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(this, false);
	}
	return this;
}
}   // namespace f4m_140ede600

// @f4 0x140ede740
// BSTAnimationGraphDataChannel<Actor,float,PlayerFirstSpeedSmoothedChannel>::`scalar deleting destructor'
namespace f4m_140ede750 {
extern "C" void PlayerFirstSpeedSmoothedChannel_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142d2d850;
extern "C" int DAT_1438cce00;
extern "C" int DAT_1438cc980;

struct BSAnimationGraphChannel_140de70b0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern "C" void* BSTAnimationGraphDataChannel_scalar_deleting_destructor_8(BSAnimationGraphChannel_140de70b0* self, uint32_t flags)
{
    PlayerFirstSpeedSmoothedChannel_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    self->vtable = &DAT_142d2d850;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140ede750

// @f4 0x140ede7b0
// BSTAnimationGraphDataChannel<Actor,float,PlayerPitchDeltaSmoothedChannel>::`scalar deleting destructor'
namespace f4m_140ede7c0 {
extern "C" void PlayerPitchDeltaSmoothedChannel_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142d2d850;
extern "C" int DAT_1438cce00;
extern "C" int DAT_1438cc980;

struct BSAnimationGraphChannel_140de70b0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern "C" void* BSTAnimationGraphDataChannel_scalar_deleting_destructor_9(BSAnimationGraphChannel_140de70b0* self, uint32_t flags)
{
    PlayerPitchDeltaSmoothedChannel_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    self->vtable = &DAT_142d2d850;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140ede7c0

// @f4 0x140edee30
// IMovementPlayerControlsFilter::`scalar deleting destructor'
namespace f4m_140edee40 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct IMovementPlayerControlsFilter;

void IMovementInterface_dtor(IMovementPlayerControlsFilter* object);  // IMovementPlayerControlsFilter's destructor

// src: RTTI (slot 0 of IMovementPlayerControlsFilter's vtable, .?AUIMovementPlayerControlsFilter@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IMovementPlayerControlsFilter* object, unsigned int flags)
{
    IMovementInterface_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140edee40

// @f4 0x140edee90
// PlayerCharacter::`scalar deleting destructor'
namespace f4m_140edeea0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class PlayerCharacter;

void PlayerCharacter_dtor(PlayerCharacter* object);  // PlayerCharacter's destructor

// src: RTTI (slot 0 of PlayerCharacter's vtable, .?AVPlayerCharacter@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerCharacter* object, unsigned int flags)
{
    PlayerCharacter_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, true);
    }
    return object;
}
}   // namespace f4m_140edeea0

// @f4 0x140edefc0
// TeleportPath::`scalar deleting destructor'
namespace f4m_140edefd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void TeleportPath_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TeleportPath_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    TeleportPath_dtor(apArg1, apArg2);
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
}   // namespace f4m_140edefd0

// @f4 0x140ee3010
// BSTInterpolator<NiPoint2,EaseOutInterpolator,GetCurrentPositionFunctor>::GetCurrent   bstinterpolator.inl:49
namespace f4m_140ee3020 {
struct NiPoint2
{
    float x;
    float y;
};

struct EaseOutInterpolator
{
    uint8_t pad0[1];
};

struct GetCurrentPositionFunctor
{
    uint8_t pad0[3];
};

struct BSTInterpolatorNiPoint2EaseOutInterpolatorGetCurrentPositionFunctor
{
    EaseOutInterpolator Interpolate;
    GetCurrentPositionFunctor GetCurr;
    NiPoint2 Start;
    NiPoint2 Finish;
    float fDuration;
    float fStartTime;
    bool bFinished;

    void GetCurrent(NiPoint2& aCurrent);
};

extern "C" float BSTInterpolator_GetInterpolationValue(BSTInterpolatorNiPoint2EaseOutInterpolatorGetCurrentPositionFunctor* obj);

// src: PC_PDB_2019 0x140ee3020
void BSTInterpolatorNiPoint2EaseOutInterpolatorGetCurrentPositionFunctor::GetCurrent(NiPoint2& aCurrent)
{
    float value = BSTInterpolator_GetInterpolationValue(this);
    NiPoint2 start = Start;
    NiPoint2 finish = Finish;
    NiPoint2 result = finish;

    result.x = result.x - start.x;
    result.y = result.y - start.y;

    NiPoint2 scaled = result;
    scaled.x = scaled.x * value;
    scaled.y = scaled.y * value;

    result = scaled;
    result.x = result.x + start.x;
    result.y = result.y + start.y;

    aCurrent = result;
}
}   // namespace f4m_140ee3020

// @f4 0x140eeda20
// FixedStrings::QPlayerResponse   globalfunc.h:585
namespace f4m_140eeda30 {
extern char FixedStrings_strPlayerResponse;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QPlayerResponse() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QPlayerResponse() const
{
    return &FixedStrings_strPlayerResponse;
}
}   // namespace f4m_140eeda30

// @f4 0x140eedb70
// FixedStrings::QSnapToDirectAtTarget   globalfunc.h:726
namespace f4m_140eedb80 {
extern char FixedStrings_strSnapToDirectAtTarget;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QSnapToDirectAtTarget() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QSnapToDirectAtTarget() const
{
    return &FixedStrings_strSnapToDirectAtTarget;
}
}   // namespace f4m_140eedb80

// @f4 0x140ef43b0
// BSTAnimationGraphDataChannel<Actor,float,PlayerControllerXSmoothedChannel>::ResetImpl   bsanimationgraphchannel.h:126
namespace f4m_140ef43c0 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x1f];
    Item* item;

    void BSTAnimationGraphDataChannel_ResetImpl_2();
};

void ActorMovementDeltaSmoothedChannel_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_ResetImpl_2()
{
    ActorMovementDeltaSmoothedChannel_Reset(&member, item);
}
}   // namespace f4m_140ef43c0

// @f4 0x140ef43c0
// BSTAnimationGraphDataChannel<Actor,float,PlayerControllerXSumChannel>::ResetImpl   bsanimationgraphchannel.h:126
namespace f4m_140ef43d0 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x7];
    Item* item;

    void BSTAnimationGraphDataChannel_ResetImpl_3();
};

void PlayerControllerXSumChannel_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_ResetImpl_3()
{
    PlayerControllerXSumChannel_Reset(&member, item);
}
}   // namespace f4m_140ef43d0

// @f4 0x140ef43e0
// BSTAnimationGraphDataChannel<Actor,float,PlayerControllerYSmoothedChannel>::ResetImpl   bsanimationgraphchannel.h:126
namespace f4m_140ef43f0 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x1f];
    Item* item;

    void BSTAnimationGraphDataChannel_ResetImpl_5();
};

void ActorMovementDeltaSmoothedChannel_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_ResetImpl_5()
{
    ActorMovementDeltaSmoothedChannel_Reset(&member, item);
}
}   // namespace f4m_140ef43f0

// @f4 0x140ef43f0
// BSTAnimationGraphDataChannel<Actor,float,PlayerControllerYSumChannel>::ResetImpl   bsanimationgraphchannel.h:126
namespace f4m_140ef4400 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x7];
    Item* item;

    void BSTAnimationGraphDataChannel_ResetImpl_6();
};

void PlayerControllerYSumChannel_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_ResetImpl_6()
{
    PlayerControllerYSumChannel_Reset(&member, item);
}
}   // namespace f4m_140ef4400

// @f4 0x140ef4400
// BSTAnimationGraphDataChannel<Actor,float,PlayerDirectionSmoothedChannel>::ResetImpl   bsanimationgraphchannel.h:126
namespace f4m_140ef4410 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x7];
    Item* item;

    void BSTAnimationGraphDataChannel_ResetImpl_7();
};

void PlayerDirectionSmoothedChannel_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_ResetImpl_7()
{
    PlayerDirectionSmoothedChannel_Reset(&member, item);
}
}   // namespace f4m_140ef4410

// @f4 0x140ef4410
// BSTAnimationGraphDataChannel<Actor,float,PlayerFirstSpeedSmoothedChannel>::ResetImpl   bsanimationgraphchannel.h:126
namespace f4m_140ef4420 {
void PlayerFirstSpeedSmoothedChannel_Reset(void *adjusted, void *value);

void BSTAnimationGraphDataChannel_ResetImpl_8(void *object) {
  char *bytes = static_cast<char *>(object);
  void *value = *reinterpret_cast<void **>(bytes + 0x48);
  PlayerFirstSpeedSmoothedChannel_Reset(bytes + 0x20, value);
}
}   // namespace f4m_140ef4420

// @f4 0x140ef4420
// BSTAnimationGraphDataChannel<Actor,float,PlayerPitchDeltaSmoothedChannel>::ResetImpl   bsanimationgraphchannel.h:126
namespace f4m_140ef4430 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x1f];
    Item* item;

    void BSTAnimationGraphDataChannel_ResetImpl_9();
};

void ActorMovementDeltaSmoothedChannel_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_ResetImpl_9()
{
    ActorMovementDeltaSmoothedChannel_Reset(&member, item);
}
}   // namespace f4m_140ef4430

// @f4 0x140ef5580
// TESObjectREFR::SetPlayerRefr   tesobjectrefr.h:1642
namespace f4m_140ef5590 {
// TESObjectREFR_SetPlayerRefr: stores self into a global pointer slot.
// src: reasoned â€” RIP-relative qword store to a DAT_-bound global.
extern "C" void* TESObjectREFR_pPlayerRefr;

void TESObjectREFR_SetPlayerRefr(void* self) {
    TESObjectREFR_pPlayerRefr = self;
}
}   // namespace f4m_140ef5590

// @f4 0x142aa9b70
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstscattertable.h:163
namespace f4m_142aa9b80 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142aa9b80()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142aa9b80

// @f4 0x142aa9c10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142aa9c20 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142aa9c20

// @f4 0x142aa9c20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aa9c30 {
void destroy_MaxKeyValue_7();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_7()
{
    atexit_f(destroy_MaxKeyValue_7);
}
}   // namespace f4m_142aa9c30

// @f4 0x142aa9c30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142aa9c40 {
void destroy_MaxKeyValue_8();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_8()
{
    atexit_f(destroy_MaxKeyValue_8);
}
}   // namespace f4m_142aa9c40

// @f4 0x142aa9c40
// `dynamic initializer for 'PlayerCharacter::hPrisonContainer''   playercharacter.cpp:475
namespace f4m_142aa9c50 {
extern int BSUntypedPointerHandle_hNull;
extern int PlayerCharacter_hPrisonContainer;

void init_hPrisonContainer()
{
	PlayerCharacter_hPrisonContainer = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_142aa9c50

// @f4 0x142aab9d0
// `anonymous namespace'::`dynamic initializer for 'hPipBoyLightGoboTexture''   playercharacter.cpp:671
namespace f4m_142aab9e0 {
void atexit_f(void (*)());
void destroy_hPipBoyLightGoboTexture();

void init_hPipBoyLightGoboTexture()
{
    atexit_f(destroy_hPipBoyLightGoboTexture);
}
}   // namespace f4m_142aab9e0

// @f4 0x142aabc20
// `dynamic initializer for 'spContainerOwner''   playercharacter.cpp:480
namespace f4m_142aabc30 {
extern int BSUntypedPointerHandle_hNull;
extern unsigned char spContainerOwner_f[];
void BSPointerHandleManagerInterface_GetSmartPointer_3(void*, void*);
void atexit_f(void (*)());
void destroy_spContainerOwner();

void init_spContainerOwner()
{
    {
        int tmp;
        tmp = BSUntypedPointerHandle_hNull;
        BSPointerHandleManagerInterface_GetSmartPointer_3(&tmp, spContainerOwner_f);
    }
    atexit_f(destroy_spContainerOwner);
}
}   // namespace f4m_142aabc30

// @f4 0x142be02b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142be02c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142be02c0

// @f4 0x142be02c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be02d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142be02d0

// @f4 0x142be02d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142be02e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142be02e0

// @f4 0x142be03a0
// `PlayerCharacter::SwitchBehaviorGraph'::`22'::`dynamic atexit destructor for 'SnapHeadTrack''
namespace f4m_142be03b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SnapHeadTrack_f;
void BSFixedString_dtor(void *object);

void SwitchBehaviorGraph_22_destroy_SnapHeadTrack() { BSFixedString_dtor(&SnapHeadTrack_f); }
}   // namespace f4m_142be03b0

// @f4 0x142be3790
// `anonymous namespace'::`dynamic atexit destructor for 'hPipBoyLightGoboTexture''
namespace f4m_142be37a0 {
struct EntryQueue_142bfc610 {
    void BSResource_EntryQueue_Push(void* apEntry);
};

struct EntryDB_142bfc610 {
    uint8_t pad0[0x22d00];
    uint32_t uiQueueIndex;
};

extern EntryDB_142bfc610* DAT_1458d0800;
extern void* DAT_145ac7c00;

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* apEntry);

void destroy_hPipBoyLightGoboTexture()
{
    void* pEntry = DAT_145ac7c00;
    if (pEntry) {
        EntryDB_142bfc610* pDB = DAT_1458d0800;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry)) {
            uint32_t uiPrev = pDB->uiQueueIndex + 63;
            uint64_t uiSlot = uiPrev ^ (uiPrev & ~63u);
            ((EntryQueue_142bfc610*)&((void**)pDB)[uiSlot + uiSlot * 2 + 17632])[0].BSResource_EntryQueue_Push(pEntry);
        }
    }
}
}   // namespace f4m_142be37a0

// @f4 0x142be3970
// `dynamic atexit destructor for 'spContainerOwner''
namespace f4m_142be3980 {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> spContainerOwner_f;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void destroy_spContainerOwner()
{
    spContainerOwner_f.~NiPointer<ReferenceObject>();
}
}   // namespace f4m_142be3980

// @f4 0x142be3a20
// `PlayerCharacter::UpdatePipboyRadNeedle'::`2'::`dynamic atexit destructor for 'strRadLevelVar''
namespace f4m_142be3a30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strRadLevelVar_f;
void BSFixedString_dtor(void *object);

void UpdatePipboyRadNeedle_2_destroy_strRadLevelVar_2() { BSFixedString_dtor(&strRadLevelVar_f); }
}   // namespace f4m_142be3a30
