#include "f4_common.h"
#include <stdint.h>
#include "NiPointer.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>

// @f4 0x140df6000
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140df6010 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140df6010

// @f4 0x140df6050
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140df6060 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140df6060 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140df6060 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140df6060* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140df6060* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140df6060** item)
{
    EntryManager140df6060* manager = DAT_1458cd0a0;
    Entry140df6060* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140df6060

// @f4 0x140df60d0
// DragonSoulGained::RegisterSink   actor_actorvalueowner.cpp:76
namespace f4m_140df60e0 {
struct Object;
struct Owner;
Owner* DragonSoulGained_QEventSource(Object* object);
void BSTEventSource_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DragonSoulGained_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink(DragonSoulGained_QEventSource(object), object);
}
}   // namespace f4m_140df60e0

// @f4 0x140df6100
// DragonSoulGained::UnregisterSink   actor_actorvalueowner.cpp:81
namespace f4m_140df6110 {
struct Object;
struct Owner;
Owner* DragonSoulGained_QEventSource(Object* object);
void BSTEventSource_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DragonSoulGained_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink(DragonSoulGained_QEventSource(object), object);
}
}   // namespace f4m_140df6110

// @f4 0x140df6130
// Actor::IsActorValueDamaged   actor_actorvalueowner.cpp:876
namespace f4m_140df6140 {
struct ActorValueInfo;

// Actor values exposed by the actor-value singleton. // src: PDB 1.10.155
struct ActorValue
{
    ActorValueInfo* pABSORB_CHANCE;
    ActorValueInfo* pACTION_POINTS;
    ActorValueInfo* pAGGRESSION;
    ActorValueInfo* pAGILITY;
    ActorValueInfo* pAIM_STABILITY;
    ActorValueInfo* pALCHEMY;
    ActorValueInfo* pANIMATION_MULT;
    ActorValueInfo* pARMOR_PERKS;
    ActorValueInfo* pASSISTANCE;
    ActorValueInfo* pATTACK_DAMAGE_MULT;
    ActorValueInfo* pBLINDNESS;
    ActorValueInfo* pBLOCK;
    ActorValueInfo* pBLOODY_MESS;
    ActorValueInfo* pBOW_SPEED_BONUS;
    ActorValueInfo* pBOW_STAGGER_BONUS;
    ActorValueInfo* pBRAIN_CONDITION;
    ActorValueInfo* pCARRY_WEIGHT;
    ActorValueInfo* pCHARISMA;
    ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
    ActorValueInfo* pCONFIDENCE;
    ActorValueInfo* pCRITICAL_CHANCE;
    ActorValueInfo* pDAMAGE_RESISTANCE;
    ActorValueInfo* pDEAFNESS;
    ActorValueInfo* pENCHANTING;
    ActorValueInfo* pENDURANCE;
    ActorValueInfo* pENDURANCE_CONDITION;
    ActorValueInfo* pEXPERIENCE;
    ActorValueInfo* pHEALTH;
    ActorValueInfo* pHEAL_RATE_MULT;
    ActorValueInfo* pIDLE_CHATTER_TIME_MIN;
    ActorValueInfo* pIDLE_CHATTER_TIME_MAX;
    ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;
    ActorValueInfo* pINTELLIGENCE;
    ActorValueInfo* pINVISIBILITY;
    ActorValueInfo* pKARMA;
    ActorValueInfo* pLEFT_ATTACK_CONDITION;
    ActorValueInfo* pLEFT_ITEM_CHARGE;
    ActorValueInfo* pLEFT_MOBILITY_CONDITION;
    ActorValueInfo* pLEFT_WEAPON_SPEED_MULT;
    ActorValueInfo* pLOCKPICKING;
    ActorValueInfo* pLUCK;
    ActorValueInfo* pMASS;
    ActorValueInfo* pMELEE_DAMAGE;
    ActorValueInfo* pMORALITY;
    ActorValueInfo* pMOVEMENT_NOISE_MULT;
    ActorValueInfo* pNIGHT_EYE_BONUS;
    ActorValueInfo* pPERCEPTION;
    ActorValueInfo* pPERCEPTION_CONDITION;
    ActorValueInfo* pPICKPOCKET;
    ActorValueInfo* pPOISON_RESISTANCE;
    ActorValueInfo* pPOWER_ARMOR_BATTERY;
    ActorValueInfo* pPOWER_ARMOR_HEAD_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_TORSO_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_LEG_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_LEG_CONDITION;
    ActorValueInfo* pRAD_HEALTH_MAX;
    ActorValueInfo* pRADS;
    ActorValueInfo* pFATIGUE_AP_MAX;
    ActorValueInfo* pFATIGUE;
    ActorValueInfo* pREFLECT_DAMAGE;
    ActorValueInfo* pRESTORE_CONDITION_RATE;
    ActorValueInfo* pRIGHT_ATTACK_CONDITION;
    ActorValueInfo* pRIGHT_ITEM_CHARGE;
    ActorValueInfo* pRIGHT_MOBILITY_CONDITION;
    ActorValueInfo* pROTATION_SPEED_CONDITION;
    ActorValueInfo* pSHIELD_PERKS;
    ActorValueInfo* pSHOUT_RECOVERY_MULT;
    ActorValueInfo* pSNEAK;
    ActorValueInfo* pSPEECHCRAFT;
    ActorValueInfo* pSPEED_MULT;
    ActorValueInfo* pSTAMINA;
};

extern "C" ActorValue* BSTSingletonImplicit_QInstance(); // src: PDB 1.10.155 - QInstance

// Damage flags cached by the current AI process. // src: PDB 1.10.155
struct CachedValues
{
    unsigned char pad0[0x2c];
    union
    {
        unsigned int iFlags; // +0x2c
        unsigned char flagBytes[4];
    };
};

// src: PDB 1.10.155
struct AIProcess
{
    unsigned char pad0[0x58];
    CachedValues* pCachedValues; // +0x58
};

// src: PDB 1.10.155
struct ActorValueOwner
{
    virtual void slot0();
    virtual float GetActorValue(const ActorValueInfo* arInfo); // src: PDB 1.10.155
    virtual float GetPermanentActorValue(const ActorValueInfo* arInfo); // src: PDB 1.10.155
};

// src: PDB 1.10.155
struct Actor
{
    unsigned char pad0[0x58];
    ActorValueOwner actorValueOwner; // +0x58
    unsigned char pad1[0x2a0];
    AIProcess* pCurrentProcess; // +0x300
};

// Actor::IsActorValueDamaged // src: PDB 1.10.155
bool Actor_IsActorValueDamaged(Actor* apActor, const ActorValueInfo* arInfo)
{
    bool damaged = false;
    if (apActor->pCurrentProcess != nullptr)
    {
        if (arInfo == BSTSingletonImplicit_QInstance()->pHEALTH)
        {
            CachedValues* cached = apActor->pCurrentProcess->pCachedValues;
            if (cached == nullptr)
                goto noCachedValues;
            return ((cached->iFlags >> 0x15) & 1) ? true : false;
        }
        if (arInfo == BSTSingletonImplicit_QInstance()->pACTION_POINTS)
        {
            CachedValues* cached = apActor->pCurrentProcess->pCachedValues;
            if (cached == nullptr)
                goto noCachedValues;
            return ((cached->iFlags >> 0x16) & 1) ? true : false;
        }
        if (arInfo == BSTSingletonImplicit_QInstance()->pSTAMINA)
        {
            CachedValues* cached = apActor->pCurrentProcess->pCachedValues;
            if (cached == nullptr)
                goto noCachedValues;
            return ((cached->iFlags >> 0x17) & 1) ? true : false;
        }
        if (arInfo == BSTSingletonImplicit_QInstance()->pRADS)
        {
            CachedValues* cached = apActor->pCurrentProcess->pCachedValues;
            if (cached != nullptr)
                return (cached->flagBytes[3] & 1) ? true : false;
        }
        else
        {
            goto floatValues;
        }
    noCachedValues:
        return false;
    floatValues:
        float current = apActor->actorValueOwner.GetActorValue(arInfo);
        float permanent = apActor->actorValueOwner.GetPermanentActorValue(arInfo);
        damaged = (permanent > current) ? true : false;
    }
    return damaged;
}
}   // namespace f4m_140df6140

// @f4 0x140df6440
// Actor::RestoreStamina   actor_actorvalueowner.cpp:1574
namespace f4m_140df6450 {
// src: PC_PDB_2019 0x140df6450 (declaration types; members are read and written at byte offsets)

class ActorValueInfo;

class ActorValue {
public:
    uint8_t unk000[0x240];
    ActorValueInfo* stamina;  // 240
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class Data140df6450 {
public:
    uint8_t unk00[0x2c];
    uint32_t unk2c_0 : 22;      // 2C
    uint32_t regenAP : 1;       // 2C bit 22
    uint32_t regenStamina : 1;  // 2C bit 23
    uint32_t regenRads : 1;     // 2C bit 24
    uint32_t unk2c_25 : 7;
};

class Process140df6450 {
public:
    uint8_t unk00[0x58];
    Data140df6450* data;  // 58

    bool GetRegenStamina() const { return data ? data->regenStamina : false; }
};

class ActorState140df6450 {
public:
    virtual ~ActorState140df6450();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool UnkF8();  // F8
};

class Settings140df6450 {
public:
    uint8_t unk000[0x1a5];
    bool unk1a5;  // 1A5
};

class Actor;
extern Actor* TESObjectREFR_pPlayerRefr;
extern Settings140df6450* DAT_1458ceb28;

class Actor {
public:
    void RestoreStamina(float delta);
    bool UpdateRegenDelay(const ActorValueInfo& info, float delta);
    void HandleRestoreActorValue(const ActorValueInfo& info, float delta);
    bool IsOnMount() const;

    uint8_t unk000[0x128];
    ActorState140df6450 actorState;  // 128
    uint8_t unk130[0x300 - 0x130];
    Process140df6450* currentProcess;  // 300
};

void Actor::RestoreStamina(float delta)
{
    bool delayed = UpdateRegenDelay(*BSTSingletonImplicit<ActorValue>::QInstance().stamina, delta);
    if (currentProcess && currentProcess->GetRegenStamina() && !delayed) {
        if (!actorState.UnkF8() || IsOnMount()) {
            if (this != TESObjectREFR_pPlayerRefr || !DAT_1458ceb28->unk1a5) {
                HandleRestoreActorValue(*BSTSingletonImplicit<ActorValue>::QInstance().stamina, delta);
            }
        }
    }
}
}   // namespace f4m_140df6450

// @f4 0x140df64f0
// Actor::RestoreActionPoints   actor_actorvalueowner.cpp:1587
namespace f4m_140df6500 {
// src: PC_PDB_2019 0x140df6500 (declaration types; members are read and written at byte offsets)

class ActorValueInfo;

class ActorValue {
public:
    uint8_t unk000[0x8];
    ActorValueInfo* actionPoints;  // 08
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class Data140df6500 {
public:
    uint8_t unk00[0x2c];
    uint32_t unk2c_0 : 22;      // 2C
    uint32_t regenAP : 1;       // 2C bit 22
    uint32_t regenStamina : 1;  // 2C bit 23
    uint32_t regenRads : 1;     // 2C bit 24
    uint32_t unk2c_25 : 7;
};

class Process140df6500 {
public:
    uint8_t unk00[0x58];
    Data140df6500* data;  // 58

    bool GetRegenAP() const { return data ? data->regenAP : false; }
};

class ActorValueOwner140df6500 {
public:
    virtual ~ActorValueOwner140df6500();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void RestoreActorValue(const ActorValueInfo& info, float amount);  // 40
};

class Actor {
public:
    void RestoreActionPoints(float delta);
    bool UpdateRegenDelay(const ActorValueInfo& info, float delta);
    float GetRestoreActorValueRate(const ActorValueInfo& info);

    uint8_t unk000[0x58];
    ActorValueOwner140df6500 actorValueOwner;  // 58
    uint8_t unk060[0x300 - 0x60];
    Process140df6500* currentProcess;  // 300
};

void Actor::RestoreActionPoints(float delta)
{
    // Q14: the delay check takes the value through a named reference (keeps the process pointer in rcx)
    const ActorValueInfo& delayInfo = *BSTSingletonImplicit<ActorValue>::QInstance().actionPoints;
    bool delayed = UpdateRegenDelay(delayInfo, delta);
    if (currentProcess && currentProcess->GetRegenAP() && !delayed) {
        const ActorValueInfo& info = *BSTSingletonImplicit<ActorValue>::QInstance().actionPoints;
        float rate = GetRestoreActorValueRate(info);
        if (rate > 0.0f) {
            actorValueOwner.RestoreActorValue(info, rate * delta);
        }
    }
}
}   // namespace f4m_140df6500

// @f4 0x140df6590
// Actor::RestoreRads   actor_actorvalueowner.cpp:1599
namespace f4m_140df65a0 {
// src: PC_PDB_2019 0x140df65a0 (declaration types; members are read and written at byte offsets)

class ActorValueInfo;

class ActorValue {
public:
    uint8_t unk000[0x1d0];
    ActorValueInfo* rads;  // 1D0
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class Data140df65a0 {
public:
    uint8_t unk00[0x2c];
    uint32_t unk2c_0 : 22;      // 2C
    uint32_t regenAP : 1;       // 2C bit 22
    uint32_t regenStamina : 1;  // 2C bit 23
    uint32_t regenRads : 1;     // 2C bit 24
    uint32_t unk2c_25 : 7;
};

class Process140df65a0 {
public:
    uint8_t unk00[0x58];
    Data140df65a0* data;  // 58

    bool GetRegenRads() const { return data ? data->regenRads : false; }
};

class ActorValueOwner140df65a0 {
public:
    virtual ~ActorValueOwner140df65a0();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void RestoreActorValue(const ActorValueInfo& info, float amount);  // 40
};

class Actor {
public:
    void RestoreRads(float delta);
    bool UpdateRegenDelay(const ActorValueInfo& info, float delta);
    float GetRestoreActorValueRate(const ActorValueInfo& info);

    uint8_t unk000[0x58];
    ActorValueOwner140df65a0 actorValueOwner;  // 58
    uint8_t unk060[0x300 - 0x60];
    Process140df65a0* currentProcess;  // 300
};

void Actor::RestoreRads(float delta)
{
    // Q14: the delay check takes the value through a named reference (keeps the process pointer in rcx)
    const ActorValueInfo& delayInfo = *BSTSingletonImplicit<ActorValue>::QInstance().rads;
    bool delayed = UpdateRegenDelay(delayInfo, delta);
    if (currentProcess && currentProcess->GetRegenRads() && !delayed) {
        const ActorValueInfo& info = *BSTSingletonImplicit<ActorValue>::QInstance().rads;
        float rate = GetRestoreActorValueRate(info);
        if (rate > 0.0f) {
            actorValueOwner.RestoreActorValue(info, rate * delta);
        }
    }
}
}   // namespace f4m_140df65a0

// @f4 0x140df6660
// Actor::HandleRestoreActorValue   actor_actorvalueowner.cpp:1755
namespace f4m_140df6670 {
struct Target;

class Effect {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Apply(Target* target, float amount);
};

struct EffectOwner {
    void Actor_HandleRestoreActorValue(Target* target, float scale);
    float Actor_GetRestoreActorValueRate(Target* target, float scale);

    uint8_t unk00[0x58];
    Effect effect;
};

// Applies the scaled strength when positive.
void EffectOwner::Actor_HandleRestoreActorValue(Target* target, float scale) {
    float strength = Actor_GetRestoreActorValueRate(target, scale);
    if (strength > 0.0f) {
        effect.Apply(target, strength * scale);
    }
}
}   // namespace f4m_140df6670

// @f4 0x140df6b10
// Actor::UpdateRegenDelay   actor_actorvalueowner.cpp:1510
namespace f4m_140df6b20 {
class ActorValueInfo;

class AIProcess {
public:
    float GetRegenDelay(const ActorValueInfo& arInfo) const;
    void UpdateRegenDelay(const ActorValueInfo& arInfo, float afDelay);
};

class Actor {
public:
    virtual ~Actor();

    bool UpdateRegenDelay(const ActorValueInfo& arInfo, float afSecondsElapsed);

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
    void* pUnknown1B0;
    void* pUnknown1B8;
    void* pUnknown1C0;
    void* pUnknown1C8;
    void* pUnknown1D0;
    void* pUnknown1D8;
    void* pUnknown1E0;
    void* pUnknown1E8;
    void* pUnknown1F0;
    void* pUnknown1F8;
    void* pUnknown200;
    void* pUnknown208;
    void* pUnknown210;
    void* pUnknown218;
    void* pUnknown220;
    void* pUnknown228;
    void* pUnknown230;
    void* pUnknown238;
    void* pUnknown240;
    void* pUnknown248;
    void* pUnknown250;
    void* pUnknown258;
    void* pUnknown260;
    void* pUnknown268;
    void* pUnknown270;
    void* pUnknown278;
    void* pUnknown280;
    void* pUnknown288;
    void* pUnknown290;
    void* pUnknown298;
    void* pUnknown2A0;
    void* pUnknown2A8;
    void* pUnknown2B0;
    void* pUnknown2B8;
    void* pUnknown2C0;
    void* pUnknown2C8;
    void* pUnknown2D0;
    void* pUnknown2D8;
    void* pUnknown2E0;
    void* pUnknown2E8;
    void* pUnknown2F0;
    void* pUnknown2F8;
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140df6b20
bool Actor::UpdateRegenDelay(const ActorValueInfo& arInfo, float afSecondsElapsed) {
    if (pCurrentProcess) {
        float fDelay = pCurrentProcess->GetRegenDelay(arInfo);
        if (fDelay > 0.0f) {
            fDelay -= afSecondsElapsed;
            if (!(fDelay >= 0.0f)) {
                fDelay = 0.0f;
            }
            pCurrentProcess->UpdateRegenDelay(arInfo, fDelay);
            const bool bStillDelayed = fDelay > 0.0f;
            return bStillDelayed;
        }
        return false;
    }
    return false;
}
}   // namespace f4m_140df6b20

// @f4 0x140df6bb0
// Actor::InventoryWeightModified   actor_actorvalueowner.cpp:725
namespace f4m_140df6bc0 {
class PlayerCharacter
{
public:
    void CheckOverEncumbered(bool abOverEncumbered);
};

class Actor
{
public:
    static void InventoryWeightModified(Actor* apActor, float afOriginalValue, float afNewValue);
    void ForceUpdateCachedMovementType();
    float GetMaxCarryWeight();
};

struct GameSettings_145a73360
{
    char pad00[0x360];
    uint32_t flags;                     // 0x360
    bool IsMovementTypeCached() const { return ((flags >> 1) & 1) == 1; }
};

extern GameSettings_145a73360* pSaveLoadGame;
extern Actor* TESObjectREFR_pPlayerRefr;            // player
extern PlayerCharacter* pPlayer_f;  // player singleton

// src: PC_PDB_2019 0x140df6bc0
void Actor::InventoryWeightModified(Actor* apActor, float afOriginalValue, float afNewValue)
{
    if (!pSaveLoadGame->IsMovementTypeCached())
        apActor->ForceUpdateCachedMovementType();
    if (apActor == TESObjectREFR_pPlayerRefr && afNewValue > afOriginalValue)
    {
        uint32_t carryWeight = (uint32_t)apActor->GetMaxCarryWeight();
        if ((uint32_t)afOriginalValue <= carryWeight && (uint32_t)afNewValue > carryWeight)
            pPlayer_f->CheckOverEncumbered(true);
    }
}
}   // namespace f4m_140df6bc0

// @f4 0x140df6dc0
// Actor::GetPermanentActorValue   actor_actorvalueowner.cpp:549
namespace f4m_140df6dd0 {
class ActorValueInfo {
public:
    bool CanCache() const { return (uFlags >> 5) & 1; }
    bool IsClamped() const { return (uFlags >> 6) & 1; }
    float ClampActorValue(float value) const;

private:
    char valueInfoData[0x16c];
    unsigned int uFlags;
};

struct Modifiers {
    float permanent;
    float temporary;
    float damage;
};

class ActorValueStorage {
public:
    const Modifiers* GetModifiers(const ActorValueInfo& info) const;

private:
    char storageData[0x38];
};

class CachedValues {
public:
    bool GetCachedPermanentActorValue(const ActorValueInfo& info, float& result);
    void SetCachedPermanentActorValue(const ActorValueInfo& info, float value);
};

class AIProcess {
public:
    char processData[0x58];
    CachedValues* pCachedValues;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& info) const;
    virtual float GetBaseActorValue(const ActorValueInfo& info) const;
};

class TESForm {
public:
    virtual ~TESForm();

private:
    char formData[0x18];
};

class TESObjectREFRPrimary : public TESForm {
    char referenceInterfaces[0x38];
};

class TESObjectREFR : public TESObjectREFRPrimary, public ActorValueOwner {
    char referenceData[0xb0];
};

class Actor : public TESObjectREFR {
public:
    virtual float GetPermanentActorValue(const ActorValueInfo& info) const override;

protected:
    float ReadBaseActorValue(const ActorValueInfo& info) const
    {
        return GetBaseActorValue(info);
    }

    Modifiers* GetLocalModifiers(const ActorValueInfo& info) const;
    float GetPermanentModifier(const ActorValueInfo& info, float defaultValue) const
    {
        const Modifiers* modifiers = GetLocalModifiers(info);
        if (modifiers)
            return modifiers->permanent;
        modifiers = AVStorage.GetModifiers(info);
        if (modifiers)
            return modifiers->permanent;
        return defaultValue;
    }

private:
    char actorState[0x1f0];
    AIProcess* pCurrentProcess;
    char processAndCombatData[0x30];
    ActorValueStorage AVStorage;
};

// src: PC_PDB_2019 0x140df6dd0
float Actor::GetPermanentActorValue(const ActorValueInfo& info) const
{
    const bool useCache = info.CanCache() ? pCurrentProcess && pCurrentProcess->pCachedValues : false;
    float value = 0.0f;
    float cachedValue = 0.0f;
    bool foundInCache = false;
    if (useCache) {
        CachedValues* cache = pCurrentProcess->pCachedValues;
        foundInCache = cache->GetCachedPermanentActorValue(info, cachedValue);
    }
    if (!foundInCache) {
        const float baseValue = ReadBaseActorValue(info);
        value = GetPermanentModifier(info, value) + baseValue;
        if (useCache)
            pCurrentProcess->pCachedValues->SetCachedPermanentActorValue(info, value);
    } else {
        value = cachedValue;
    }
    return info.IsClamped() ? info.ClampActorValue(value) : value;
}
}   // namespace f4m_140df6dd0

// @f4 0x140df6ee0
// Actor::GetBaseActorValue   actor_actorvalueowner.cpp:95
namespace f4m_140df6ef0 {
class CallbackQueryContext {};
class CallbackQueryArgument {
public:
    virtual ~CallbackQueryArgument();
};

class ActorValueInfo : public CallbackQueryContext {
public:
    bool HasImplicitBaseValue(float& value) const;
    bool AllowsNPCBaseQuery() const { return (uFlags >> 15) & 1; }
    bool IsClamped() const { return (uFlags >> 6) & 1; }
    float ClampActorValue(float value) const;

private:
    char valueInfoData[0x16c];
    unsigned int uFlags;
};

bool EvaluateOptionalQueryCallback(CallbackQueryContext* context, CallbackQueryArgument* argument, float* result);

class ActorValueStorage {
public:
    bool GetBaseValueAt(const ActorValueInfo& info, float& value) const;
    void SetBaseActorValue(const ActorValueInfo& info, float value);

private:
    char storageData[0x38];
};

class ActorValueOwner : public CallbackQueryArgument {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& info) const;
    virtual float GetBaseActorValue(const ActorValueInfo& info) const;
};

class TESForm {
public:
    virtual ~TESForm();

private:
    char formData[0x18];
};

class TESObjectREFRPrimary : public TESForm {
    char referenceInterfaces[0x38];
};

class TESObjectREFR : public TESObjectREFRPrimary, public ActorValueOwner {
    char referenceData[0xb0];
};

class TESActorBasePrimary : public TESForm {
    char actorBaseComponents[0x130 - 0x20];
};

class TESActorBase : public TESActorBasePrimary, public ActorValueOwner {};

class Actor : public TESObjectREFR {
public:
    virtual float GetBaseActorValue(const ActorValueInfo& info) const override;
    TESActorBase* GetActorBase() const;

private:
    char actorData[0x338 - 0x110];
    mutable ActorValueStorage AVStorage;
};

class BGSSaveLoadGame {
public:
    bool IsLoading() const { return (flags >> 1) & 1; }

private:
    char precedingFlags[0x360];
    unsigned int flags;
};

extern "C" BGSSaveLoadGame* pSaveLoadGame;
extern "C" Actor* TESObjectREFR_pPlayerRefr;

// src: PC_PDB_2019 0x140df6ef0
float Actor::GetBaseActorValue(const ActorValueInfo& info) const
{
    float baseValue = 0.0f;
    float initialValue = 0.0f;
    if (!AVStorage.GetBaseValueAt(info, baseValue)) {
        if (GetActorBase())
            initialValue = GetActorBase()->GetActorValue(info);
        float implicitValue = 0.0f;
        if (!info.HasImplicitBaseValue(implicitValue) && (info.AllowsNPCBaseQuery() || this == TESObjectREFR_pPlayerRefr)) {
            EvaluateOptionalQueryCallback(const_cast<ActorValueInfo*>(&info), const_cast<Actor*>(this), &implicitValue);
        }
        baseValue = implicitValue + initialValue;
        if (!pSaveLoadGame->IsLoading())
            AVStorage.SetBaseActorValue(info, baseValue);
    }
    if (info.IsClamped())
        baseValue = info.ClampActorValue(baseValue);
    return baseValue;
}
}   // namespace f4m_140df6ef0

// @f4 0x140df7010
// Actor::SetBaseActorValue   actor_actorvalueowner.cpp:273
namespace f4m_140df7020 {
uint64_t Actor_AlterActorValue(uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t Actor_SetBaseActorValue(uint64_t arg1, uint64_t arg2, float arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        float value3;
    };
    LocalHelperState1 localState1;
    localState1.value3 = arg3;
    localState1.value2 = arg2;
    localState1.value1 = (arg1 + 0xffffffffffffffa8ULL);
    const uint64_t callResult1 = Actor_AlterActorValue((arg1 + 0xffffffffffffffa8ULL), arg2, reinterpret_cast<uintptr_t>(&localState1), 0);
    return callResult1;
}
}   // namespace f4m_140df7020

// @f4 0x140df7040
// Actor::ModBaseActorValue   actor_actorvalueowner.cpp:313
namespace f4m_140df7050 {
uint64_t Actor_AlterActorValue_2(uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t Actor_ModBaseActorValue(uint64_t arg1, uint64_t arg2, float arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        float value3;
    };
    LocalHelperState1 localState1;
    localState1.value3 = arg3;
    localState1.value2 = arg2;
    localState1.value1 = (arg1 + 0xffffffffffffffa8ULL);
    const uint64_t callResult1 = Actor_AlterActorValue_2((arg1 + 0xffffffffffffffa8ULL), arg2, reinterpret_cast<uintptr_t>(&localState1), 0);
    return callResult1;
}
}   // namespace f4m_140df7050

// @f4 0x140df7100
// Actor::ModActorValue   actor_actorvalueowner.cpp:492
namespace f4m_140df7110 {
void Actor_ModActorValue(char*, void*, void*, void*, uint64_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void Actor_ModActorValue_2(char* p0, void* p1, void* p2, void* p3)
{
    Actor_ModActorValue((p0 - 0x58), p1, p2, p3, 0x0);
}
}   // namespace f4m_140df7110

// @f4 0x140df72c0
// Actor::GetModifier   actor_actorvalueowner.cpp:595
namespace f4m_140df72d0 {
extern "C" void* Actor_GetLocalModifiers(void* self, void* arg);
extern "C" void* ActorValueStorage_GetModifiers(void* self, void* arg);

extern "C" float Actor_GetModifier(void* self, int index, void* arg)
{
    void* base = reinterpret_cast<uint8_t*>(self) - 0x58;
    void* rbx = arg;
    void* rcx = Actor_GetLocalModifiers(base, arg);
    if (rcx == nullptr) {
        rcx = ActorValueStorage_GetModifiers(reinterpret_cast<uint8_t*>(base) + 0x338, rbx);
        if (rcx == nullptr) {
            return 0.0f;
        }
    }
    return *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rcx) + static_cast<int64_t>(index) * 4);
}
}   // namespace f4m_140df72d0

// @f4 0x140df7440
// Actor::GetModifiers   actor_actorvalueowner.cpp:394
namespace f4m_140df7450 {
char* Actor_GetLocalModifiers();
void ActorValueStorage_GetModifiers(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_GetModifiers(char* arg0, char* arg1)
{
    char* result1 = Actor_GetLocalModifiers();
    if (result1 == 0) {
        ActorValueStorage_GetModifiers((arg0 + 0x338), arg1);
    }
}
}   // namespace f4m_140df7450

// @f4 0x140df7480
// Actor::AddModifiers   actor_actorvalueowner.cpp:407
namespace f4m_140df7490 {
char* Actor_GetLocalModifiers();
void ActorValueStorage_AddModifiers(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_AddModifiers(char* arg0, char* arg1)
{
    char* result1 = Actor_GetLocalModifiers();
    if (result1 == 0) {
        ActorValueStorage_AddModifiers((arg0 + 0x338), arg1);
    }
}
}   // namespace f4m_140df7490

// @f4 0x140df74c0
// Actor::DeleteModifiers   actor_actorvalueowner.cpp:419
namespace f4m_140df74d0 {
char* Actor_GetLocalModifiers();
void ActorValueStorage_DeleteModifiers(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_DeleteModifiers(char* arg0, char* arg1)
{
    char* result1 = Actor_GetLocalModifiers();
    if (result1 == 0) {
        ActorValueStorage_DeleteModifiers((arg0 + 0x338), arg1);
    }
}
}   // namespace f4m_140df74d0

// @f4 0x140df7500
// Actor::ClearCachedActorValues   actor_actorvalueowner.cpp:2014
namespace f4m_140df7510 {
void AIProcess_ClearCachedActorValues(char*);
void ActorValueStorage_ClearBaseValues(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_ClearCachedActorValues(char* arg0, uint8_t arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        AIProcess_ClearCachedActorValues(value1);
    }
    if (arg1 != 0) {
        ActorValueStorage_ClearBaseValues((arg0 + 0x338));
    }
}
}   // namespace f4m_140df7510

// @f4 0x140df7550
// Actor::PreDeleteCachedActorValues   actor_actorvalueowner.cpp:1987
namespace f4m_140df7560 {
class BGSKeyword;
class ActorValueInfo;

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
};

class TESForm {
public:
    virtual ~TESForm();

private:
    unsigned char formData[0x18];
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

private:
    uint32_t refCount;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner {
public:
    void RemoveKeyword(const BGSKeyword* keyword);
};

class Actor : public TESObjectREFR {
public:
    void PreDeleteCachedActorValues();
};

class ActorValue {
public:
    unsigned char beforeLeftAttackCondition[0x118];
    ActorValueInfo* leftAttackCondition;
    unsigned char beforeLeftMobilityCondition[8];
    ActorValueInfo* leftMobilityCondition;
    unsigned char beforeRightAttackCondition[0xc8];
    ActorValueInfo* rightAttackCondition;
    unsigned char beforeRightMobilityCondition[8];
    ActorValueInfo* rightMobilityCondition;
    unsigned char beforeAlternateAttackConditions[0x118];
    ActorValueInfo* attackConditionAlt1;
    ActorValueInfo* attackConditionAlt2;
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

extern "C" {
extern BGSKeyword* DAT_1459dbd88;
extern BGSKeyword* DAT_1459dbdc0;
extern BGSKeyword* DAT_1459dbdf8;
extern BGSKeyword* DAT_1459dbe30;
extern BGSKeyword* DAT_1459dbe68;
extern BGSKeyword* DAT_1459dbea0;
}

// src: PC_PDB_2019 0x140df7560
void Actor::PreDeleteCachedActorValues()
{
    const ActorValueInfo& rightAttack = *BSTSingletonImplicit<ActorValue>::QInstance().rightAttackCondition;
    if (!(GetActorValue(rightAttack) > 0.0f))
        RemoveKeyword(DAT_1459dbd88);
    const ActorValueInfo& leftAttack = *BSTSingletonImplicit<ActorValue>::QInstance().leftAttackCondition;
    if (!(GetActorValue(leftAttack) > 0.0f))
        RemoveKeyword(DAT_1459dbdc0);
    const ActorValueInfo& alternateAttack1 = *BSTSingletonImplicit<ActorValue>::QInstance().attackConditionAlt1;
    if (!(GetActorValue(alternateAttack1) > 0.0f))
        RemoveKeyword(DAT_1459dbdf8);
    const ActorValueInfo& alternateAttack2 = *BSTSingletonImplicit<ActorValue>::QInstance().attackConditionAlt2;
    if (!(GetActorValue(alternateAttack2) > 0.0f))
        RemoveKeyword(DAT_1459dbe30);
    const ActorValueInfo& rightMobility = *BSTSingletonImplicit<ActorValue>::QInstance().rightMobilityCondition;
    if (!(GetActorValue(rightMobility) > 0.0f))
        RemoveKeyword(DAT_1459dbe68);
    const ActorValueInfo& leftMobility = *BSTSingletonImplicit<ActorValue>::QInstance().leftMobilityCondition;
    if (!(GetActorValue(leftMobility) > 0.0f))
        RemoveKeyword(DAT_1459dbea0);
}
}   // namespace f4m_140df7560

// @f4 0x140df7690
// Actor::HandleUpdatePlayerLevel   actor_actorvalueowner.cpp:2078
namespace f4m_140df76a0 {
struct FUN_140df76a0_Object;
extern FUN_140df76a0_Object* TESObjectREFR_pPlayerRefr; // the current object

// Reasoned: runs the update unless this is the current object.
struct FUN_140df76a0_Object
{
    void Actor_ClearBaseSkillsAndAttributes();
    void Actor_HandleUpdatePlayerLevel();
};

void FUN_140df76a0_Object::Actor_HandleUpdatePlayerLevel()
{
    if (this != TESObjectREFR_pPlayerRefr)
        Actor_ClearBaseSkillsAndAttributes();
}
}   // namespace f4m_140df76a0

// @f4 0x140df7760
// Actor::GetActionCostActorValue   actor_actorvalueowner.cpp:2110
namespace f4m_140df7770 {
struct Ret {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_QInstance();
void* Actor_GetActionCostActorValue() { return *(void**)((char*)BSTSingletonImplicit_QInstance() + 0x8); }
}   // namespace f4m_140df7770

// @f4 0x140df7780
// Actor::IsCrippled   actor_actorvalueowner.cpp:2119
namespace f4m_140df7790 {
class ActorValueInfo;

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    char precedingValues[0xf8];
    const ActorValueInfo* ignoreCrippledLimbs;  // src: STRING "IgnoreCrippledLimbs"
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
};

class BGSBodyPart {
public:
    char precedingFields[0x100];
    const ActorValueInfo* conditionValue;
};

class CrippledLimbVisitor {
public:
    CrippledLimbVisitor(const ActorValueOwner& owner, bool& result) : values(owner), crippled(result) {}
    bool operator()(const BGSBodyPart& limb) const
    {
        const ActorValueInfo* conditionValue = limb.conditionValue;
        crippled = conditionValue && !(values.GetActorValue(*conditionValue) > 0.0f);
        return !crippled;
    }

private:
    const ActorValueOwner& values;
    bool& crippled;
};

class BGSBodyPartData {
public:
    enum { kLimbCount = 26 };

    template<class Visitor> void ForEachBodyPart(const Visitor& visit) const
    {
        bool keepGoing = true;
        for (unsigned int limb = 0; limb < kLimbCount && keepGoing; ++limb) {
            if (const BGSBodyPart* bodyPart = bodyParts[limb])
                keepGoing = visit(*bodyPart);
        }
    }

    char precedingFields[0x58];
    BGSBodyPart* bodyParts[kLimbCount];
};

class Actor {
public:
    bool IsCrippled() const;
    BGSBodyPartData* GetBodyPartData() const;

private:
    char beforeActorValues[0x58];
    ActorValueOwner actorValues;
};

// src: PC_PDB_2019 0x140df7790
bool Actor::IsCrippled() const
{
    bool crippled = false;
    const BGSBodyPartData* bodyPartData = GetBodyPartData();
    if (bodyPartData) {
        const ActorValueInfo& ignoreConditions = *ActorValue::QInstance().ignoreCrippledLimbs;
        const ActorValueOwner& values = actorValues;
        if (!(values.GetActorValue(ignoreConditions) > 0.0f)) {
            const CrippledLimbVisitor visitor(values, crippled);
            bodyPartData->ForEachBodyPart(visitor);
        }
    }
    return crippled;
}
}   // namespace f4m_140df7790

// @f4 0x140df7990
// Actor::SpeedMultModifiedCallback   actor_actorvalueowner.cpp:775
namespace f4m_140df79a0 {
class Actor
{
public:
    void ForceUpdateCachedMovementType();
};
struct MovementTypeOwner
{
    bool UpdatesDisabled() const { return (flags >> 1) & 1; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358;
    unsigned int flags;         // 0x360
};
extern MovementTypeOwner* pSaveLoadGame;

// Actor value callback: a changed value changes the movement type of the actor, unless a global flag holds it back.
void Actor_SpeedMultModifiedCallback(Actor* actor)
{
    if (!pSaveLoadGame->UpdatesDisabled())
        actor->ForceUpdateCachedMovementType();
}
}   // namespace f4m_140df79a0

// @f4 0x140df7ab0
// Actor::HealthModifiedCallback   actor_actorvalueowner.cpp:909
namespace f4m_140df7ac0 {
class ActorValueInfo;
class AIProcess;

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
};

class TESObjectREFRPrimary {
public:
    virtual ~TESObjectREFRPrimary();

private:
    char referenceInterfaces[0x50];
};

class TESObjectREFR : public TESObjectREFRPrimary, public ActorValueOwner {
protected:
    char referenceFields[0xd0];
};

class TESRace {
public:
    char beforeInjuredHealthThreshold[0x1bc];
    float injuredHealthThreshold;
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    char beforeHealth[0xd8];
    const ActorValueInfo* health;
};

class Actor : public TESObjectREFR {
public:
    static void HealthModifiedCallback(Actor*, const ActorValueInfo&, float, float, Actor*);
    void SetInjured(bool);
    void NotifyOfActorValueChanged(const ActorValueInfo&);

protected:
    static void CheckActorValueDamaged(Actor*, const ActorValueInfo&, float, float);
    void HandleBleedoutHealthModification(float, float);

private:
    enum LIFE_STATE { kEssentialDown = 7, kBleedout = 8 };
    struct State {
        unsigned preceding : 17;
        unsigned life : 4;
        unsigned remaining : 11;
    } state;
    char beforeActorFlags[0x2d0 - 0x134];
    uint32_t flags;
    bool IsEssential() const { return (flags >> 26) & 1; }
    char beforeCurrentProcess[0x300 - 0x2d4];
    AIProcess* currentProcess;
    char beforeRace[0x418 - 0x308];
    TESRace* race;
};

class PlayerCharacter : public Actor {
public:
    void UpdateLowHealthIMod(float);
};

namespace TESAudio {
void UpdatePlayerHeartbeatSound(float);
}

extern "C" Actor* TESObjectREFR_pPlayerRefr;
extern "C" PlayerCharacter* pPlayer_f;
extern "C" const float DAT_142c48d60;
extern "C" const float DAT_14372bac0;
extern "C" float AIProcess_GetEssentialDownTimer(const AIProcess*);
extern "C" void AIProcess_SetEssentialDownTimer(AIProcess*, float);

// src: PC_PDB_2019 0x140df7ac0
void Actor::HealthModifiedCallback(Actor* actor, const ActorValueInfo& info, float oldHealth, float delta, Actor*)
{
    CheckActorValueDamaged(actor, info, oldHealth, delta);
    if (actor->state.life == kBleedout) {
        actor->HandleBleedoutHealthModification(oldHealth, delta);
    } else if (actor->state.life == kEssentialDown && delta > 0.0f && oldHealth + delta >= DAT_142c48d60 &&
               actor->IsEssential() && !(AIProcess_GetEssentialDownTimer(actor->currentProcess) > 0.0f)) {
        AIProcess_SetEssentialDownTimer(actor->currentProcess, DAT_14372bac0);
    }

    const float thresholdRatio = actor->race->injuredHealthThreshold;
    const ActorValueInfo& health = *ActorValue::QInstance().health;
    const float maxHealth = actor->GetPermanentActorValue(health);
    if (thresholdRatio > 0.0f) {
        const float threshold = maxHealth * thresholdRatio;
        if (threshold >= oldHealth && !(threshold >= oldHealth + delta))
            actor->SetInjured(false);
        else if (!(oldHealth <= threshold) && threshold >= oldHealth + delta)
            actor->SetInjured(true);
    }
    if (actor == TESObjectREFR_pPlayerRefr && maxHealth > 0.0f) {
        const float healthRatio = (oldHealth + delta) / maxHealth;
        TESAudio::UpdatePlayerHeartbeatSound(healthRatio);
        pPlayer_f->UpdateLowHealthIMod(healthRatio);
    }
    actor->NotifyOfActorValueChanged(info);
}
}   // namespace f4m_140df7ac0

// @f4 0x140df7c30
// Actor::APModifiedCallback   actor_actorvalueowner.cpp:1354
namespace f4m_140df7c40 {
void Actor_CheckActorValueDamaged();
unsigned __int64 Actor_NotifyOfActorValueChanged(unsigned __int64, unsigned __int64);
unsigned char PowerArmor_QActorInPowerArmor(unsigned __int64);
void PowerArmor_HandleActionPointsModified(unsigned __int64, float, float);

void Actor_APModifiedCallback(unsigned __int64 auiArg0, unsigned __int64 auiArg1, float afArg2, float afArg3)
{
	Actor_CheckActorValueDamaged();
	unsigned __int64 r1 = Actor_NotifyOfActorValueChanged(auiArg0, auiArg1);
	unsigned __int64 v0 = r1;
	unsigned char r2 = PowerArmor_QActorInPowerArmor(auiArg0);
	if ((unsigned char)r2)
	{
	unsigned __int64 v1 = r2;
	PowerArmor_HandleActionPointsModified(auiArg0, afArg2, afArg3);
	}
}
}   // namespace f4m_140df7c40

// @f4 0x140df7ca0
// Actor::ItemChargeModifiedCallback   actor_actorvalueowner.cpp:1372
namespace f4m_140df7cb0 {
// src: PC_PDB_2019 0x140df7cb0 (Game/AI/Actor_ActorValueOwner.cpp)

class ActorValueInfo;

class ActorValue
{
public:
    char pad000[0x120];
    ActorValueInfo* pRightItemCharge;       // 120
    char pad128[0x200 - 0x128];
    ActorValueInfo* pLeftItemCharge;        // 200
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class MagicItem
{
public:
    virtual void Unk000(); virtual void Unk001(); virtual void Unk002(); virtual void Unk003(); virtual void Unk004();
    virtual void Unk005(); virtual void Unk006(); virtual void Unk007(); virtual void Unk008(); virtual void Unk009();
    virtual void Unk010(); virtual void Unk011(); virtual void Unk012(); virtual void Unk013(); virtual void Unk014();
    virtual void Unk015(); virtual void Unk016(); virtual void Unk017(); virtual void Unk018(); virtual void Unk019();
    virtual void Unk020(); virtual void Unk021(); virtual void Unk022(); virtual void Unk023(); virtual void Unk024();
    virtual void Unk025(); virtual void Unk026(); virtual void Unk027(); virtual void Unk028(); virtual void Unk029();
    virtual void Unk030(); virtual void Unk031(); virtual void Unk032(); virtual void Unk033(); virtual void Unk034();
    virtual void Unk035(); virtual void Unk036(); virtual void Unk037(); virtual void Unk038(); virtual void Unk039();
    virtual void Unk040(); virtual void Unk041(); virtual void Unk042(); virtual void Unk043(); virtual void Unk044();
    virtual void Unk045(); virtual void Unk046(); virtual void Unk047(); virtual void Unk048(); virtual void Unk049();
    virtual void Unk050(); virtual void Unk051(); virtual void Unk052(); virtual void Unk053(); virtual void Unk054();
    virtual void Unk055(); virtual void Unk056(); virtual void Unk057(); virtual void Unk058(); virtual void Unk059();
    virtual void Unk060(); virtual void Unk061(); virtual void Unk062(); virtual void Unk063(); virtual void Unk064();
    virtual void Unk065(); virtual void Unk066(); virtual void Unk067(); virtual void Unk068(); virtual void Unk069();
    virtual void Unk070(); virtual void Unk071(); virtual void Unk072(); virtual void Unk073(); virtual void Unk074();
    virtual void Unk075(); virtual void Unk076(); virtual void Unk077(); virtual void Unk078(); virtual void Unk079();
    virtual void Unk080(); virtual void Unk081(); virtual void Unk082(); virtual void Unk083(); virtual void Unk084();
    virtual void Unk085(); virtual void Unk086(); virtual void Unk087(); virtual void Unk088(); virtual void Unk089();
    virtual void Unk090(); virtual void Unk091(); virtual void Unk092(); virtual void Unk093(); virtual void Unk094();
    virtual void Unk095(); virtual void Unk096(); virtual void Unk097(); virtual void Unk098(); virtual void Unk099();
    virtual void Unk100(); virtual void Unk101(); virtual void Unk102(); virtual void Unk103(); virtual void Unk104();
    virtual int GetCastingType() const;     // slot 105 (+0x348)
};

class MagicCaster
{
public:
    virtual ~MagicCaster();

    char pad008[0x28 - 0x8];
    MagicItem* pCurrentSpell;               // 28

    void InterruptCast(bool abRefund);
};

class Actor
{
public:
    virtual void Unk000(); virtual void Unk001(); virtual void Unk002(); virtual void Unk003(); virtual void Unk004();
    virtual void Unk005(); virtual void Unk006(); virtual void Unk007(); virtual void Unk008(); virtual void Unk009();
    virtual void Unk010(); virtual void Unk011(); virtual void Unk012(); virtual void Unk013(); virtual void Unk014();
    virtual void Unk015(); virtual void Unk016(); virtual void Unk017(); virtual void Unk018(); virtual void Unk019();
    virtual void Unk020(); virtual void Unk021(); virtual void Unk022(); virtual void Unk023(); virtual void Unk024();
    virtual void Unk025(); virtual void Unk026(); virtual void Unk027(); virtual void Unk028(); virtual void Unk029();
    virtual void Unk030(); virtual void Unk031(); virtual void Unk032(); virtual void Unk033(); virtual void Unk034();
    virtual void Unk035(); virtual void Unk036(); virtual void Unk037(); virtual void Unk038(); virtual void Unk039();
    virtual void Unk040(); virtual void Unk041(); virtual void Unk042(); virtual void Unk043(); virtual void Unk044();
    virtual void Unk045(); virtual void Unk046(); virtual void Unk047(); virtual void Unk048(); virtual void Unk049();
    virtual void Unk050(); virtual void Unk051(); virtual void Unk052(); virtual void Unk053(); virtual void Unk054();
    virtual void Unk055(); virtual void Unk056(); virtual void Unk057(); virtual void Unk058(); virtual void Unk059();
    virtual void Unk060(); virtual void Unk061(); virtual void Unk062(); virtual void Unk063(); virtual void Unk064();
    virtual void Unk065(); virtual void Unk066(); virtual void Unk067(); virtual void Unk068(); virtual void Unk069();
    virtual void Unk070(); virtual void Unk071(); virtual void Unk072(); virtual void Unk073(); virtual void Unk074();
    virtual void Unk075(); virtual void Unk076(); virtual void Unk077(); virtual void Unk078(); virtual void Unk079();
    virtual void Unk080(); virtual void Unk081(); virtual void Unk082(); virtual void Unk083(); virtual void Unk084();
    virtual void Unk085(); virtual void Unk086(); virtual void Unk087(); virtual void Unk088(); virtual void Unk089();
    virtual void Unk090(); virtual void Unk091(); virtual void Unk092(); virtual void Unk093(); virtual void Unk094();
    virtual void Unk095(); virtual void Unk096(); virtual void Unk097(); virtual void Unk098(); virtual void Unk099();
    virtual void Unk100(); virtual void Unk101(); virtual void Unk102(); virtual void Unk103(); virtual void Unk104();
    virtual void Unk105(); virtual void Unk106(); virtual void Unk107(); virtual void Unk108(); virtual void Unk109();
    virtual void Unk110(); virtual void Unk111(); virtual void Unk112(); virtual void Unk113(); virtual void Unk114();
    virtual void Unk115(); virtual void Unk116(); virtual void Unk117(); virtual void Unk118(); virtual void Unk119();
    virtual void Unk120(); virtual void Unk121(); virtual void Unk122(); virtual void Unk123();
    virtual MagicCaster* GetMagicCaster(int aeSource);   // slot 124 (+0x3e0)

    static void ItemChargeModifiedCallback(Actor* apActor, ActorValueInfo const& arInfo, float afOriginalValue, float afDelta, Actor*);
};

void Actor::ItemChargeModifiedCallback(Actor* apActor, ActorValueInfo const& arInfo, float afOriginalValue, float afDelta, Actor*)
{
    if (apActor)
    {
        if (afOriginalValue > 0.0f && !(afOriginalValue + afDelta > 0.0f))
        {
            MagicCaster* pCaster = 0;
            if (&arInfo == BSTSingletonImplicit<ActorValue>::QInstance().pRightItemCharge)
                pCaster = apActor->GetMagicCaster(0);
            else if (&arInfo == BSTSingletonImplicit<ActorValue>::QInstance().pLeftItemCharge)
                pCaster = apActor->GetMagicCaster(1);
            if (pCaster && pCaster->pCurrentSpell && pCaster->pCurrentSpell->GetCastingType() == 2)
                pCaster->InterruptCast(false);
        }
    }
}
}   // namespace f4m_140df7cb0

// @f4 0x140df7d40
// Actor::StaminaModifiedCallback   actor_actorvalueowner.cpp:1399
namespace f4m_140df7d50 {
void Actor_NotifyOfActorValueChanged(void*, void*);
void Actor_CheckActorValueDamaged(void*, void*);

void Actor_StaminaModifiedCallback(void* apArg1, void* apArg2)
{
    Actor_CheckActorValueDamaged(apArg1, apArg2);
    Actor_NotifyOfActorValueChanged(apArg1, apArg2);
}
}   // namespace f4m_140df7d50

// @f4 0x140df7fb0
// Actor::ExperienceModifiedCallback   actor_actorvalueowner.cpp:1482
namespace f4m_140df7fc0 {
void PlayerCharacter_OnExperienceModified(char*, float, float);
void Actor_NotifyOfActorValueChanged(char*, char*);
extern char* TESObjectREFR_pPlayerRefr;
extern char* pPlayer_f;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_ExperienceModifiedCallback(char* arg0, char* arg1, float arg2, float arg3)
{
    char* value1 = TESObjectREFR_pPlayerRefr;
    if (arg0 == value1) {
        char* value2 = pPlayer_f;
        PlayerCharacter_OnExperienceModified(value2, arg2, arg3);
    }
    Actor_NotifyOfActorValueChanged(arg0, arg1);
}
}   // namespace f4m_140df7fc0

// @f4 0x140df8000
// Actor::WardPowerModifiedCallback   actor_actorvalueowner.cpp:1835
namespace f4m_140df8010 {
uint8_t * BSTSingletonImplicit_QInstance();
bool MagicItem_HasActorValueEffect(uint8_t *, uint8_t *);
void AccumulatingValueModifierEffect_BeginHold(uint8_t *);
uint8_t * ActiveEffect_QEffectSetting(uint8_t *);
void MagicCaster_InterruptCast(uint8_t *, bool);
void Actor_SetWardState(uint8_t *, uint64_t);

struct EffectList {
    uint8_t **items;
    uint64_t unk08;
    uint32_t count;
    uint32_t pad;
    uint8_t busy;

    uint8_t **begin() const { return count == 0 ? 0 : items; }
    uint8_t **end() const { return count == 0 ? 0 : items + count; }
};

// src: PC_PDB_2019 0x140df8010
void Actor_WardPowerModifiedCallback(uint8_t *a1,uint8_t *a2,float a3,float a4,uint8_t *a5)
{
    if (a3 > 0.0f && !(a3 + a4 > 0.0f)) {
        uint8_t **v9 = (uint8_t **)(a1 + 0x3c8);
        int64_t v8 = 4;
        do {
            uint8_t *self = *v9;
            EffectList *v4;
            uint64_t v2;
            if (((self != (uint8_t *)0x0) && (v4 = *(EffectList **)(self + 0x28), v4 != (EffectList *)0x0)) && (v2 = (*(uint64_t (**)(EffectList *))(*(int64_t *)v4 + 0x348))(v4), (int)v2 == 2)) {
                uint8_t *v3 = BSTSingletonImplicit_QInstance();
                if (MagicItem_HasActorValueEffect(*(uint8_t **)(self + 0x28), *(uint8_t **)(v3 + 0x270))) {
                    MagicCaster_InterruptCast(self, false);
                }
            }
            v9 = v9 + 1;
            v8 = v8 - 1;
        } while (v8 != 0);
        int64_t *vt = *(int64_t **)(a1 + 0x58);
        float v10 = (*(float (**)(uint8_t *, uint32_t, uint8_t *))((uint8_t *)vt + 0x38))(a1 + 0x58, 2, a2);
        (*(void (**)(uint8_t *, uint32_t, uint8_t *, float))((uint8_t *)vt + 0x30))(a1 + 0x58, 2, a2, -v10);
        Actor_SetWardState(a1, 0);
    }
    else {
        if (!(a4 >= 0.0f)) {
            EffectList *v4 = (EffectList *)(*(uint64_t (**)(uint8_t *))(*(int64_t *)(a1 + 0x110) + 0x38))(a1 + 0x110);
            if (v4 != (EffectList *)0x0) {
                v4->busy = v4->busy + 1;
                uint8_t **it = v4->begin();
                uint8_t **end = v4->end();
                if (it != end) {
                    do {
                        if (((uint8_t *)*it != (uint8_t *)0x0)) {
                            uint8_t *v5 = ActiveEffect_QEffectSetting((uint8_t *)*it);
                            if (*(int *)(v5 + 0xd0) == 0x20) {
                                uint8_t *this_00 = (uint8_t *)*it;
                                uint8_t *v3 = BSTSingletonImplicit_QInstance();
                                if (*(int64_t *)(this_00 + 0x98) == *(int64_t *)(v3 + 0x270)) {
                                    AccumulatingValueModifierEffect_BeginHold(this_00);
                                }
                            }
                        }
                        it = it + 1;
                    } while (it != end);
                }
                v4->busy = v4->busy - 1;
            }
        }
    }
}
}   // namespace f4m_140df8010

// @f4 0x140df82a0
// Actor::TelekinesisModifiedCallback   actor_actorvalueowner.cpp:1980
namespace f4m_140df82b0 {
class ActorValueInfo;
class Actor;
class TESObjectREFR
{
private:
    friend void Actor_TelekinesisModifiedCallback(Actor* actor, const ActorValueInfo& info, float oldValue, float change);
    static TESObjectREFR* pPlayerRefr;      // the player reference
};
class Actor : public TESObjectREFR
{
};
class PlayerCharacter : public Actor
{
public:
    void IncRefCount();
    void DecRefCount();
};
extern NiPointer<PlayerCharacter> pPlayer;
void PlayerCharacter_SetTelekinesis(PlayerCharacter* player, float newValue);

// Actor value callback: gives the new value to the player character, for the player only.
void Actor_TelekinesisModifiedCallback(Actor* actor, const ActorValueInfo&, float oldValue, float change)
{
    if (actor && actor == TESObjectREFR::pPlayerRefr)
        PlayerCharacter_SetTelekinesis(pPlayer, oldValue + change);
}
}   // namespace f4m_140df82b0

// @f4 0x140df82d0
// Actor::CombatHealthRegenMultModifiedCallback   actor_actorvalueowner.cpp:1936
namespace f4m_140df82e0 {
struct Object;
struct Result0;

struct Object
{
	char pad00[0x300];
	unsigned __int64 u300;
};

struct Result0
{
	char pad00[0xd8];
	unsigned __int64 ud8;
};

Result0* BSTSingletonImplicit_QInstance();
void AIProcess_SetRegenDelay(unsigned __int64, unsigned __int64, float);

void Actor_CombatHealthRegenMultModifiedCallback(Object* apThis, void*, void*, float afArg3)
{
	if (apThis->u300)
	{
	if (afArg3 > 0.0f)
	{
	Result0* r0 = BSTSingletonImplicit_QInstance();
	AIProcess_SetRegenDelay(apThis->u300, r0->ud8, 0.0f);
	}
	}
}
}   // namespace f4m_140df82e0

// @f4 0x140df8320
// Actor::DragonSoulsModifiedCallback   actor_actorvalueowner.cpp:1949
namespace f4m_140df8330 {
struct WeightEntry;
struct WeightTable;

WeightEntry* DragonSoulGained_QEventSource(WeightTable* table, void* first, void* second, float weight);
void BSTEventSource_Notify(WeightEntry* entry, float* result);

// A table of weights for pairs of objects.
struct WeightTable {
    void Actor_DragonSoulsModifiedCallback(void* first, void* second, float weight);
};

// Adds a positive weight to the entry for the pair.
void WeightTable::Actor_DragonSoulsModifiedCallback(void* first, void* second, float weight)
{
    if (weight > 0.0f) {
        WeightEntry* entry = DragonSoulGained_QEventSource(this, first, second, weight);
        float result;
        BSTEventSource_Notify(entry, &result);
    }
}
}   // namespace f4m_140df8330

// @f4 0x140df88f0
// Actor::SPECIALModifiedCallback   actor_actorvalueowner.cpp:964
namespace f4m_140df8900 {
class ActorValueInfo
{
public:
    uint8_t pad000[0x78];
    ActorValueInfo* dependentActorValues[15];
    uint8_t pad0F0[0x84];
    uint32_t numDependentActorValues;
};

enum class ACTOR_VALUE_MODIFIER : int32_t;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
    virtual void SetBaseActorValue(const ActorValueInfo&, float);
    virtual void ModBaseActorValue(const ActorValueInfo&, float);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER, const ActorValueInfo&, float);
    virtual float GetActorValueModifier(ACTOR_VALUE_MODIFIER, const ActorValueInfo&) const;
    virtual void RestoreActorValue(const ActorValueInfo&, float);
};

class BSHandleRefObject : public NiRefObject
{};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
struct Event;
}

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{};

class Actor : public TESObjectREFR
{
public:
    static void SPECIALModifiedCallback(Actor* actor, const ActorValueInfo& actorValue, float oldValue, float delta, Actor* source);
    void NotifyOfActorValueChanged(const ActorValueInfo& actorValue);
};

class PlayerCharacter : public Actor
{};

extern "C" PlayerCharacter* TESObjectREFR_pPlayerRefr;

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    uint8_t pad000[0xD8];
    ActorValueInfo* health;
};

class BSFixedString;

enum UI_MESSAGE_TYPE
{
    kUpdate
};

namespace InterfaceStrings
{
const BSFixedString& QPipboyMenu();
const BSFixedString& QLevelUpMenu();
const BSFixedString& QRefreshMenu();
}

class BSUIMessageData
{
public:
    static void SendUIStringMessage(const BSFixedString&, UI_MESSAGE_TYPE, const BSFixedString&);
};

// src: PC_PDB_2019 0x140df8900
void Actor::SPECIALModifiedCallback(Actor* actor, const ActorValueInfo& actorValue, float, float delta, Actor*)
{
    if (actor == TESObjectREFR_pPlayerRefr) {
        BSUIMessageData::SendUIStringMessage(InterfaceStrings::QPipboyMenu(), kUpdate, InterfaceStrings::QRefreshMenu());
        BSUIMessageData::SendUIStringMessage(InterfaceStrings::QLevelUpMenu(), kUpdate, InterfaceStrings::QRefreshMenu());
    }

    actor->NotifyOfActorValueChanged(actorValue);
    if (delta >= 0.0f)
        return;

    for (uint32_t index = 0; index < actorValue.numDependentActorValues; ++index) {
        const ActorValueInfo* dependent = index < actorValue.numDependentActorValues ? actorValue.dependentActorValues[index] : nullptr;
        if (dependent == ActorValue::QInstance().health) {
            const ActorValueInfo& healthValue = *ActorValue::QInstance().health;
            delta = actor->GetActorValue(healthValue);
            if (delta > 0.0f)
                continue;
            const ActorValueInfo& healthToRestore = *ActorValue::QInstance().health;
            actor->RestoreActorValue(healthToRestore, 1.0f - delta);
        }
    }
}
}   // namespace f4m_140df8900

// @f4 0x140df8a20
// Actor::NotifyOfActorValueChanged   actor_actorvalueowner.cpp:1494
namespace f4m_140df8a30 {
class Actor;
class ActorValueInfo;

namespace ActorValueEvents {
struct ActorValueChangedEvent {
    const ActorValueInfo* pActorValue;
    Actor* pOwner;
};
}

template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);
};

class ActorValueInfo {
public:
    const ActorValueInfo* GetDependentActorValue(unsigned int auiIndex) const {
        return auiIndex < uiNumDependentActorValues ? pDependentActorValues[auiIndex] : nullptr;
    }

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    const ActorValueInfo* pDependentActorValues[15];
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    int iOldActorValue;
    unsigned int uFlags;
    int eAVType;
    unsigned int uiNumDependentActorValues;
};

class Actor {
public:
    void NotifyOfActorValueChanged(const ActorValueInfo& arValueInfo);

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    BSTEventSource<ActorValueEvents::ActorValueChangedEvent> ActorValueChangedSource;
};

// src: PC_PDB_2019 0x140df8a30
void Actor::NotifyOfActorValueChanged(const ActorValueInfo& arValueInfo) {
    ActorValueEvents::ActorValueChangedEvent kEvent = { &arValueInfo, this };
    ActorValueChangedSource.Notify(kEvent);
    for (unsigned int i = 0; i < arValueInfo.uiNumDependentActorValues; ++i) {
        const ActorValueInfo* pDependent = arValueInfo.GetDependentActorValue(i);
        if (pDependent) {
            kEvent.pActorValue = pDependent;
            kEvent.pOwner = this;
            ActorValueChangedSource.Notify(kEvent);
        }
    }
}
}   // namespace f4m_140df8a30

// @f4 0x140df8ab0
// Actor::ResetDerivedActorValues   actor_actorvalueowner.cpp:2025
namespace f4m_140df8ac0 {
class ActorValueInfo {
public:
    char formData[0x16c];
    uint32_t flags;

    bool HasFixedBase() const { return (flags >> 1) & 1; }
    bool IsDerived() const { return (flags >> 15) & 1; }
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& value) const;
};

class TESObjectREFRPrimary {
public:
    virtual ~TESObjectREFRPrimary();
    char referenceBases[0x50];
};

class TESObjectREFR : public TESObjectREFRPrimary, public ActorValueOwner {};

class ActorValueStorage {
public:
    void RemoveBaseActorValue(const ActorValueInfo& value);
};

class MiddleHighProcessData;
void CachedValues_SetActorValueDirty(MiddleHighProcessData* process, const ActorValueInfo& value);
void CachedValues_SetPermanentActorValueDirty(MiddleHighProcessData* process, const ActorValueInfo& value);

class AIProcess {
public:
    char processData[0x58];
    MiddleHighProcessData* middleHigh;
};

template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* element = nullptr) : element(element) {}
    const T& operator*() const { return *element; }
    BSTArrayConstIterator& operator++()
    {
        ++element;
        return *this;
    }
    bool operator!=(const BSTArrayConstIterator& other) const { return element != other.element; }

private:
    const T* element;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(this->data);
        }
        return BSTArrayConstIterator<T>(first);
    }
    BSTArrayConstIterator<T> end() const
    {
        const T* last = nullptr;
        if (size) {
            last = static_cast<const T*>(this->data) + size;
        }
        return BSTArrayConstIterator<T>(last);
    }
};

class TESDataHandler {
public:
    char formArrays[0x998];
    BSTArray<ActorValueInfo*> actorValues;
};

extern TESDataHandler* DAT_1458cf080;

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    char singletonData[8];
    ActorValueInfo* actionPoints;
    char otherValues[0xc8];
    ActorValueInfo* health;
    char additionalValues[0x160];
    ActorValueInfo* carryWeight;
};

class Actor : public TESObjectREFR {
protected:
    void ResetDerivedActorValues();
    static void CheckActorValueDamaged(Actor* actor, const ActorValueInfo& value, float previous, float delta);

    char actorData[0x2a0];
    AIProcess* currentProcess;
    char combatData[0x30];
    ActorValueStorage actorValues;
};

// src: PC_PDB_2019 0x140df8ac0
void Actor::ResetDerivedActorValues()
{
    const BSTArray<ActorValueInfo*>& values = DAT_1458cf080->actorValues;
    for (auto first = values.begin(), last = values.end(); first != last; ++first) {
        ActorValueInfo* value = *first;
        if (value && !value->HasFixedBase() && value->IsDerived()) {
            if (currentProcess && currentProcess->middleHigh) {
                CachedValues_SetActorValueDirty(currentProcess->middleHigh, *value);
                CachedValues_SetPermanentActorValueDirty(currentProcess->middleHigh, *value);
            }
            actorValues.RemoveBaseActorValue(*value);
        }
    }

    const ActorValueInfo& health = *ActorValue::QInstance().health;
    const float permanentHealth = GetPermanentActorValue(health);
    const float currentHealth = GetActorValue(health);
    CheckActorValueDamaged(this, health, permanentHealth, currentHealth - permanentHealth);

    const ActorValueInfo& actionPoints = *ActorValue::QInstance().actionPoints;
    const float permanentActionPoints = GetPermanentActorValue(actionPoints);
    const float currentActionPoints = GetActorValue(actionPoints);
    CheckActorValueDamaged(this, actionPoints, permanentActionPoints, currentActionPoints - permanentActionPoints);

    const ActorValueInfo& carryWeight = *ActorValue::QInstance().carryWeight;
    const float permanentCarryWeight = GetPermanentActorValue(carryWeight);
    const float currentCarryWeight = GetActorValue(carryWeight);
    CheckActorValueDamaged(this, carryWeight, permanentCarryWeight, currentCarryWeight - permanentCarryWeight);
}
}   // namespace f4m_140df8ac0

// @f4 0x140df8c40
// Actor::ClearBaseSkillsAndAttributes   actor_actorvalueowner.cpp:2050
namespace f4m_140df8c50 {
class ActorValueInfo {
public:
    char formData[0x16c];
    unsigned uFlags;
    unsigned eAVType;
    bool HasFlag(unsigned bit) const { return ((uFlags >> bit) & 1) != 0; }
};

class ActorValue {
public:
    ActorValueInfo* firstValue;
    ActorValueInfo* pACTION_POINTS;
    ActorValueInfo* precedingHealth[25];
    ActorValueInfo* pHEALTH;
    ActorValueInfo* precedingStamina[44];
    ActorValueInfo* pSTAMINA;
};

struct ActorValueArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    ActorValueInfo** begin() const { return empty() ? 0 : static_cast<ActorValueInfo**>(data); }
    ActorValueInfo** end() const { return empty() ? 0 : static_cast<ActorValueInfo**>(data) + size; }
};
struct TESDataHandler {
    char precedingForms[0x998];
    ActorValueArray actorValues;
};

class Actor;
struct ClearBaseSkill { Actor* actor; };
class CachedValues;
struct AIProcess {
    char processState[0x58];
    CachedValues* pCachedValues;
};
class ActorValueStorage;
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
};
extern TESDataHandler* DAT_1458cf080;
extern int lambda_2af2606a_op_call(ClearBaseSkill*, ActorValueInfo*);
extern ActorValue& BSTSingletonImplicit_QInstance();
extern void ActorValueStorage_RemoveBaseActorValue(ActorValueStorage*, const ActorValueInfo&);
extern void CachedValues_SetActorValueDirty(CachedValues*, const ActorValueInfo&);
extern void CachedValues_SetPermanentActorValueDirty(CachedValues*, const ActorValueInfo&);
extern void Actor_CheckActorValueDamaged(Actor*, const ActorValueInfo&, float, float);

class ActorValueStorage {};
class Actor {
    char referenceData[0x58];
    ActorValueOwner valueOwner;
    char referenceAndActorState[0x2a0];
    AIProcess* pCurrentProcess;
    char processState[0x30];
    ActorValueStorage AVStorage;

    void DirtyActorValue(const ActorValueInfo& info) {
        if (pCurrentProcess && pCurrentProcess->pCachedValues) {
            if (info.HasFlag(4)) CachedValues_SetActorValueDirty(pCurrentProcess->pCachedValues, info);
            if (info.HasFlag(5)) CachedValues_SetPermanentActorValueDirty(pCurrentProcess->pCachedValues, info);
        }
    }
    void CheckActorValueChange(const ActorValueInfo& info) {
        float permanent = valueOwner.GetPermanentActorValue(info);
        float current = valueOwner.GetActorValue(info);
        Actor_CheckActorValueDamaged(this, info, permanent, current - permanent);
    }
protected:
    void ClearBaseSkillsAndAttributes();
};

// src: PC_PDB_2019 0x140df8c50
void Actor::ClearBaseSkillsAndAttributes() {
    {
        ClearBaseSkill visitor = { this };
        ActorValueArray& values = DAT_1458cf080->actorValues;
        for (auto it = values.begin(), end = values.end(); it != end; ++it) {
            ActorValueInfo* info = *it;
            if (info && info->eAVType == 2 && !info->HasFlag(1) && !lambda_2af2606a_op_call(&visitor, info))
                break;
        }
    }
    ActorValueStorage_RemoveBaseActorValue(&AVStorage, *BSTSingletonImplicit_QInstance().pHEALTH);
    ActorValueStorage_RemoveBaseActorValue(&AVStorage, *BSTSingletonImplicit_QInstance().pACTION_POINTS);
    ActorValueStorage_RemoveBaseActorValue(&AVStorage, *BSTSingletonImplicit_QInstance().pSTAMINA);
    DirtyActorValue(*BSTSingletonImplicit_QInstance().pHEALTH);
    DirtyActorValue(*BSTSingletonImplicit_QInstance().pACTION_POINTS);
    DirtyActorValue(*BSTSingletonImplicit_QInstance().pSTAMINA);
    CheckActorValueChange(*BSTSingletonImplicit_QInstance().pHEALTH);
    CheckActorValueChange(*BSTSingletonImplicit_QInstance().pACTION_POINTS);
    CheckActorValueChange(*BSTSingletonImplicit_QInstance().pSTAMINA);
}
}   // namespace f4m_140df8c50

// @f4 0x140df8ee0
// Actor::GetLocalModifiers   actor_actorvalueowner.cpp:371
namespace f4m_140df8ef0 {
uint64_t BSTSingletonImplicit_QInstance();

uint64_t Actor_GetLocalModifiers(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTSingletonImplicit_QInstance();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(callResult1 + 0xd8);
    if (!(arg2 != value2)) {
        return arg1 + 0x444;
    }
    const uint64_t callResult2 = BSTSingletonImplicit_QInstance();
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(callResult2 + 0x8);
    if (!(arg2 != value4)) {
        return arg1 + 0x450;
    }
    const uint64_t callResult3 = BSTSingletonImplicit_QInstance();
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(callResult3 + 0x240);
    if (!(arg2 != value6)) {
        return arg1 + 0x45c;
    }
    const uint64_t callResult4 = BSTSingletonImplicit_QInstance();
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(callResult4 + 0x1d0);
    if (!(arg2 != value8)) {
        return arg1 + 0x468;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_140df8ef0

// @f4 0x140df8f80
// Actor::GetActorValueUncached   actor_actorvalueowner.cpp:501
namespace f4m_140df8f90 {
class ActorValueInfo;
class Actor;

// src: PC_PDB_2019 (Modifiers: the temporary, permanent and damage modifiers of an actor value)
struct Modifiers
{
    float GetSum() const;

    float fTemporary;  // 00
    float fPermanent;  // 04
    float fDamage;     // 08
};

// src: PC_PDB_2019 (ActorValueStorage, Actor::AVStorage at 0x338)
class ActorValueStorage
{
public:
    const Modifiers* GetModifiers(const ActorValueInfo& arInfo) const;
};

// src: RTTI (ActorValueOwner interface; slot 3 returns the base value)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
};

// src: PC_PDB_2019 (Actor: ActorValueOwner base at 0x58, AVStorage at 0x338)
class Actor
{
public:
    float GetActorValueUncached(const ActorValueInfo& arInfo) const;

protected:
    Modifiers* GetLocalModifiers(const ActorValueInfo& arInfo) const;

    const ActorValueOwner* AsActorValueOwner() const
    {
        return reinterpret_cast<const ActorValueOwner*>(reinterpret_cast<const char*>(this) + 0x58);
    }
    const ActorValueStorage& GetAVStorage() const
    {
        return *reinterpret_cast<const ActorValueStorage*>(reinterpret_cast<const char*>(this) + 0x338);
    }
};

// src: PC_PDB_2019 0x140df8f90
float Actor::GetActorValueUncached(const ActorValueInfo& arInfo) const
{
    float fBase = AsActorValueOwner()->GetBaseActorValue(arInfo);
    const Modifiers* pModifiers = GetLocalModifiers(arInfo);
    if (!pModifiers)
        pModifiers = GetAVStorage().GetModifiers(arInfo);
    return fBase + (pModifiers ? pModifiers->GetSum() : 0.0f);
}
}   // namespace f4m_140df8f90

// @f4 0x140df8ff0
// Actor::SetCachedActorValueDirty   actor_actorvalueowner.cpp:199
namespace f4m_140df9000 {
uint64_t CachedValues_SetPermanentActorValueDirty(uint64_t, uint64_t);
uint64_t CachedValues_SetActorValueDirty(uint64_t);

void Actor_SetCachedActorValueDirty(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x300);
    if (!(value131 == 0)) {
        const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value131 + 0x58);
        if (!(value281 == 0)) {
            const uint32_t value371 = *reinterpret_cast<const uint32_t*>(arg2 + 0x16c);
            if (!((static_cast<uint8_t>((value371 >> 4)) & 1) == 0)) {
                CachedValues_SetActorValueDirty(value281);
            }
            const uint32_t value551 = *reinterpret_cast<const uint32_t*>(arg2 + 0x16c);
            if (!((static_cast<uint8_t>((value551 >> 5)) & 1) == 0)) {
                const uint64_t value681 = *reinterpret_cast<const uint64_t*>(arg1 + 0x300);
                const uint64_t value781 = *reinterpret_cast<const uint64_t*>(value681 + 0x58);
                CachedValues_SetPermanentActorValueDirty(value781, arg2);
            }
        }
    }
}
}   // namespace f4m_140df9000

// @f4 0x140df9060
// Actor::GetUncachedPermanentActorValue   actor_actorvalueowner.cpp:583
namespace f4m_140df9070 {
// src: PC_PDB_2019 0x140df9070

// Types this unit uses that the shared headers do not declare yet (standards Q5 debt).
struct TESFullName;
struct TESDescription;

// The form-state bits of TESForm::flags, read one at a time.
struct TESFormFlagBits {
    unsigned int bit0 : 5;
    unsigned int bit5 : 1;
    unsigned int bit6 : 1;
    unsigned int bit7 : 25;
};

// TESForm: the base of every plugin form.
class TESForm {
public:
    virtual ~TESForm();
    void* pStatic;
    union {
        unsigned int flags;
        TESFormFlagBits flagBits;
    };
    unsigned char formFlags;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned int formID;
    unsigned int referenceID;
};

// An actor value and its metadata.  src: PC_PDB_2019 0x140df9070
class ActorValueInfo : public TESForm {
public:
    void* fullName_a;
    void* fullName_b;
    void* description_a;
    void* description_b;
    void* pModifiedCallback_a;
    void* pModifiedCallback_b;
    void* cFormEditorID_a;
    void* cFormEditorID_b;
    void* pDependentActorValues_a;
    void* pDependentActorValues_b;
    void* pDerivationFunction_a;
    void* pDerivationFunction_b;
    void* sEnumNames_a;
    void* sEnumNames_b;
    void* strAbbreviation;
    int iOldActorValue;
    unsigned int uFlags;
    int eAVType;
    unsigned int uiNumDependentActorValues;
    unsigned int uiEnumCount;
    int iFullCacheIndex;
    int iPermanentCacheIndex;
    float fDefaultValue;
    unsigned int uiSortIndex;
};

// One accumulated modifier on an actor value; the running total is the first member.
struct Modifiers {
    float fValue;
};

// ActorValueOwner: the interface an object implements so actors can read and write actor values
// through it.  src: PC_PDB_2019 0x140df9070
class ActorValueOwner {
public:
    virtual float GetFloat(const ActorValueInfo& arInfo) const;
    virtual int GetInt(const ActorValueInfo& arInfo) const;
    virtual bool GetBool(const ActorValueInfo& arInfo) const;
    virtual float GetCacheValue(const ActorValueInfo& arInfo) const;
};

// BSPointerHandleOwner: the handle a reference owns in the reference table.
class BSPointerHandleOwner {
public:
    virtual ~BSPointerHandleOwner();
    unsigned int hHandle;
    unsigned int unk0C;
};

// TESObjectREFR: a placed, movable form in the world. Only the bases this unit reaches through
// are modelled; the members past offset 96 are not touched here.
class TESReferenceOwner {
public:
    virtual ~TESReferenceOwner();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

class TESObjectREFR : public TESForm, public BSPointerHandleOwner, public TESReferenceOwner, public ActorValueOwner {
public:
    void* hReference_a;
    void* hReference_b;
    void* pPersistable;
    void* pParentCell;
    void* position_a;
    void* position_b;
    void* position_c;
    void* angle_a;
    void* angle_b;
    void* angle_c;
    void* matrix_a;
    void* matrix_b;
    void* matrix_c;
    void* matrix_d;
    void* matrix_e;
    void* matrix_f;
    void* matrix_g;
    void* matrix_h;
    void* matrix_i;
    void* pWorldSpace;
    void* nodeName_a;
    void* nodeName_b;
};

// MagicTarget: the caster-facing half of an actor's magic.
class MagicTarget {
public:
    void* vtbl;
    void* unk08;
    void* unk10;
};

// ActorState: the shared state an actor and its reference share.
class ActorState {
public:
    void* vtbl;
    void* unk08;
};

// BSTEventSink: one link in a source's sink list.
template <class TEvent>
class BSTEventSink {
public:
    void* vtbl;
};

// BSTEventSource: the sink list an object fires events into.
template <class TEvent>
class BSTEventSource {
public:
    void* vtbl;
    void* pHead;
    void* pTail;
    void* pLock_a;
    void* pLock_b;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
};

// IPostAnimationChannelUpdateFunctor: callback into animation channel updates.
class IPostAnimationChannelUpdateFunctor {
public:
    void* vtbl;
};

// The events Actor subscribes to and fires.
struct BSMovementDataChangedEvent {
    void* unk00;
};
struct BSTransformDeltaEvent {
    void* unk00;
};
struct BSSubGraphActivationUpdate {
    void* unk00;
};
struct bhkCharacterMoveFinishEvent {
    void* unk00;
};
struct bhkNonSupportContactEvent {
    void* unk00;
};
struct bhkCharacterStateChangeEvent {
    void* unk00;
};
struct MovementMessageUpdateRequestImmediate {
    void* unk00;
};
struct ActorCPMEvent {
    void* unk00;
};
namespace PerkValueEvents {
struct PerkValueChangedEvent {
    void* unk00;
};
struct PerkEntryUpdatedEvent {
    void* unk00;
};
}  // namespace PerkValueEvents

// ActorValueStorage: the per-actor cache of actor values and their modifiers.
class ActorValueStorage {
public:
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

    const Modifiers* GetModifiers(const ActorValueInfo& arInfo) const;
};

// Actor: a living form that fights, talks and casts.  src: PC_PDB_2019 0x140df9070
class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent> {
public:
    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    float EditorLocCoord_x;
    float EditorLocCoord_y;
    float EditorLocCoord_z;
    float EditorLocRot_x;
    float EditorLocRot_y;
    float EditorLocRot_z;
    TESForm* pEditorLocForm;
    void* pEditorLocation;
    void* pCurrentProcess;
    void* pActorMover;
    void* pSpeakingAnimArchType;
    void* spMovementController;
    void* pInitialPackage;
    void* pCombatController;
    void* pVendorFaction;
    ActorValueStorage AVStorage;

private:
    float GetUncachedPermanentActorValue(const ActorValueInfo& arInfo) const;
};

// Actor::GetLocalModifiers is bound in the symbol map at 0x140df8ef0 under a decorated name
// (private, old mangling form) that this toolchain does not emit, so it is called through its
// placeholder name; the call passes 'this' in the first argument as a member call would.
extern Modifiers* Actor_GetLocalModifiers(const Actor* pActor, const ActorValueInfo& arInfo);

float Actor::GetUncachedPermanentActorValue(const ActorValueInfo& arInfo) const {
    float fCacheValue = GetCacheValue(arInfo);
    const Modifiers* pModifiers = Actor_GetLocalModifiers(this, arInfo);
    if (pModifiers == NULL) {
        pModifiers = AVStorage.GetModifiers(arInfo);
    }
    float fModifier = (pModifiers != NULL) ? pModifiers->fValue : 0.0f;
    return fModifier + fCacheValue;
}
}   // namespace f4m_140df9070

// @f4 0x140df9480
// Actor::CheckActorValueDamaged   actor_actorvalueowner.cpp:827
namespace f4m_140df9490 {
extern "C" void Actor_CheckActorValueDamaged(void* self, void* a, float b, float c);

struct Cls_140df9490 {
    uint8_t unk00[0x58];
    void* vtable58;
};

extern "C" void Actor_CheckActorValueDamaged_2(Cls_140df9490* self, void* a)
{
    void* vt = self->vtable58;
    float f0 = reinterpret_cast<float(__fastcall*)(void*)>(reinterpret_cast<void**>(vt)[2])(reinterpret_cast<char*>(self) + 0x58);
    void* vt2 = self->vtable58;
    float f1 = reinterpret_cast<float(__fastcall*)(void*, void*)>(reinterpret_cast<void**>(vt2)[1])(reinterpret_cast<char*>(self) + 0x58, a);
    Actor_CheckActorValueDamaged(self, a, f0, f1 - f0);
}
}   // namespace f4m_140df9490

// @f4 0x140df9640
// <lambda_ab90c027d56f68440f04014b18dddbac>::operator()   aiprocess.h:1380
namespace f4m_140df9650 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_ab90c027_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140df9650

// @f4 0x140df9670
// <lambda_1f78c9bf236d8608a3f4ec0fff6791a8>::operator()   aiprocess.h:1395
namespace f4m_140df9680 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_1f78c9bf_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140df9680

// @f4 0x140df9690
// DragonSoulGained::`anonymous namespace'::QEventSource   actor_actorvalueowner.cpp:69
namespace f4m_140df96a0 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_f(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140df96a0 {
public:
    BSTEventSource_140df96a0() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t DAT_145ac6ff8;
extern BSTEventSource_140df96a0 evtSource_f;
void QEventSource_2_destroy_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140df96a0* GetEventSource_140df96a0()
{
    if (!(DAT_145ac6ff8 & 1)) {
        DAT_145ac6ff8 |= 1;
        evtSource_f.BSTEventSource_140df96a0::BSTEventSource_140df96a0();
        atexit_f(QEventSource_2_destroy_evtSource);
    }
    return &evtSource_f;
}
}   // namespace f4m_140df96a0

// @f4 0x140df9730
// DragonSoulGained::NotifyOfDragonSoulGained   actor_actorvalueowner.cpp:86
namespace f4m_140df9740 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* DragonSoulGained_QEventSource();
void BSTEventSource_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void DragonSoulGained_NotifyOfDragonSoulGained()
{
    Scratch scratch;
    BSTEventSource_Notify(DragonSoulGained_QEventSource(), &scratch);
}
}   // namespace f4m_140df9740

// @f4 0x140df9760
// `anonymous namespace'::SetCachedValueFlag   actor_actorvalueowner.cpp:348
namespace f4m_140df9770 {
uint64_t BSTSingletonImplicit_QInstance();

void SetCachedValueFlag_f(int64_t argument1,int64_t argument2,char argument3)



{

  int64_t value1;

  int64_t value2;

  

  value1 = *(int64_t *)(argument1 + 0x300);

  if (value1 != 0) {

    value2 = BSTSingletonImplicit_QInstance();

    if (argument2 == *(int64_t *)(value2 + 0xd8)) {

      value1 = *(int64_t *)(value1 + 0x58);

      if (value1 != 0) {

        if (argument3 != '\0') {

          *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) | 0x200000;

          return;

        }

        *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) & 0xffdfffff;

        return;

      }

    }

    else {

      value2 = BSTSingletonImplicit_QInstance();

      if (argument2 == *(int64_t *)(value2 + 8)) {

        value1 = *(int64_t *)(value1 + 0x58);

        if (value1 != 0) {

          if (argument3 != '\0') {

            *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) | 0x400000;

            return;

          }

          *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) & 0xffbfffff;

          return;

        }

      }

      else {

        value2 = BSTSingletonImplicit_QInstance();

        if (argument2 == *(int64_t *)(value2 + 0x240)) {

          value1 = *(int64_t *)(value1 + 0x58);

          if (value1 != 0) {

            if (argument3 != '\0') {

              *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) | 0x800000;

              return;

            }

            *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) & 0xff7fffff;

            return;

          }

        }

        else {

          value2 = BSTSingletonImplicit_QInstance();

          if ((argument2 == *(int64_t *)(value2 + 0x1d0)) &&

             (value1 = *(int64_t *)(value1 + 0x58), value1 != 0)) {

            if (argument3 != '\0') {

              *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) | 0x1000000;

              return;

            }

            *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) & 0xfeffffff;

          }

        }

      }

    }

  }

  return;

}
}   // namespace f4m_140df9770

// @f4 0x140df98d0
// <lambda_c2498440aceb88bddea2f7d5ed60f53a>::operator()   actor_actorvalueowner.cpp:799
namespace f4m_140df98e0 {
void BShkbAnimationGraph_SetVariableImpl(char*, char*, float);
extern char FixedStrings_strReloadSpeedMult[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_c2498440_op_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        float value3 = *reinterpret_cast<float*>(value2);
        BShkbAnimationGraph_SetVariableImpl(value1, FixedStrings_strReloadSpeedMult, value3);
    }
    return 1;
}
}   // namespace f4m_140df98e0

// @f4 0x140df9910
// `anonymous namespace'::AttackConditionModified   actor_actorvalueowner.cpp:1006
namespace f4m_140df9920 {
class Unknown140df9920Value;

// The value holder at 0x58 of the actor; the class is not identified yet.
class Unknown140df9920Values {
public:
    virtual void Unk00();
    virtual float Unk08(Unknown140df9920Value* value);
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30(int kind, Unknown140df9920Value* value, float amount);
};

// The block at 0x418 of the actor; the class is not identified yet.
class Unknown140df9920Data {
public:
    bool IsFlag19Set() const { return (unk1d8 >> 19) & 1; }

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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint32_t unk1d8;
};

// The actor; the class is not identified yet.
class Unknown140df9920 {
public:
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
    Unknown140df9920Values unk58;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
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
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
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
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    Unknown140df9920Data* unk418;
};

// The table of values returned by BSTSingletonImplicit_QInstance; the class is not identified yet.
class Unknown14006b1f0 {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Unknown140df9920Value* unk20;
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
    Unknown140df9920Value* unk118;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    Unknown140df9920Value* unk1f8;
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
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    Unknown140df9920Value* unk328;
    Unknown140df9920Value* unk330;
};

class Unknown1459dbd88;

Unknown14006b1f0* BSTSingletonImplicit_QInstance();
float CombatFormulas_CalculateActorAimStability(Unknown140df9920* actor);
void Actor_DropAddOnObjects(Unknown140df9920* actor);
void ActorUtils_UnequipItems(Unknown140df9920* actor, Unknown140df9920Value* value);
void TESObjectREFR_AddKeyword(Unknown140df9920* actor, Unknown1459dbd88* sound);
void TESObjectREFR_RemoveKeyword(Unknown140df9920* actor, Unknown1459dbd88* sound);
void Actor_HandleDefaultAnimationsSwitch(Unknown140df9920* actor);
void Actor_HandleItemEquip(Unknown140df9920* actor, bool flag);

extern Unknown140df9920* TESObjectREFR_pPlayerRefr;
extern bool DAT_143794548;
extern Unknown1459dbd88* DAT_1459dbd88;
extern Unknown1459dbd88* DAT_1459dbdc0;
extern Unknown1459dbd88* DAT_1459dbdf8;
extern Unknown1459dbd88* DAT_1459dbe30;

// Reacts to a change of one of the actor's values.
void AttackConditionModified_f(Unknown140df9920* actor, Unknown140df9920Value* value, bool changed)
{
    if (changed && actor) {
        bool depleted = !(actor->unk58.Unk08(value) > 0.0f);
        if (actor == TESObjectREFR_pPlayerRefr) {
            Unknown140df9920Value* current = BSTSingletonImplicit_QInstance()->unk20;
            Unknown140df9920Value* target = BSTSingletonImplicit_QInstance()->unk20;
            actor->unk58.Unk30(1, target, CombatFormulas_CalculateActorAimStability(actor) - actor->unk58.Unk08(current));
            if (depleted && DAT_143794548 && !actor->unk418->IsFlag19Set()) {
                ActorUtils_UnequipItems(actor, value);
            }
        } else if (depleted && !actor->unk418->IsFlag19Set()) {
            if (value == BSTSingletonImplicit_QInstance()->unk1f8) {
                Actor_DropAddOnObjects(actor);
            }
            ActorUtils_UnequipItems(actor, value);
        }
        Unknown1459dbd88* sound = nullptr;
        if (value == BSTSingletonImplicit_QInstance()->unk1f8) {
            sound = DAT_1459dbd88;
        } else if (value == BSTSingletonImplicit_QInstance()->unk118) {
            sound = DAT_1459dbdc0;
        } else if (value == BSTSingletonImplicit_QInstance()->unk328) {
            sound = DAT_1459dbdf8;
        } else if (value == BSTSingletonImplicit_QInstance()->unk330) {
            sound = DAT_1459dbe30;
        }
        if (sound) {
            if (depleted) {
                TESObjectREFR_AddKeyword(actor, sound);
            } else {
                TESObjectREFR_RemoveKeyword(actor, sound);
            }
        }
        Actor_HandleDefaultAnimationsSwitch(actor);
        Actor_HandleItemEquip(actor, false);
    }
}
}   // namespace f4m_140df9920

// @f4 0x140df9ad0
// `anonymous namespace'::MobilityConditionModified   actor_actorvalueowner.cpp:1072
namespace f4m_140df9ae0 {
struct Actor;
struct BGSAction;

struct BGSKeyword;

struct ActorValueInfo;

struct ActionInputData { // ActionInput::Data  // src: PDB 1.10.155
    union {
        float fData;
        int iData;
        unsigned int uiData;
    };
};

struct ActionInput { // src: PDB 1.10.155
    void** vftable;
    void* spRef;
    void* spTargetRef;
    BGSAction* pAction;
    int ePriority;
    ActionInputData ActionData;
};

struct ActionOutput { // src: PDB 1.10.155
    BSFixedString AnimEvent;
    BSFixedString TargetAnimEvent;
    int iResult;
    void* pSequence;
    void* pAnimObjIdle;
    unsigned int uiSequenceIndex;
};

struct BGSActionData : ActionInput, ActionOutput { // src: PDB 1.10.155
    unsigned int uiFlags;
};

struct TESActionData : BGSActionData { // src: PDB 1.10.155
};

struct ActorState { // src: PDB 1.10.155
    union {
        struct {
            unsigned int nMoveMode : 14;
            unsigned int nFlyState : 3;
            unsigned int nLifeState : 4;
            unsigned int nKnockState : 4;
            unsigned int nMeleeAttackState : 3;
            unsigned int bTalkingToPlayer : 1;
            unsigned int bForceRun : 1;
            unsigned int bForceSneak : 1;
            unsigned int bHeadTracking : 1;
        };
        volatile unsigned int uFlags;
    };
};

struct IKeywordFormBaseVtbl {
    void* dtr;
    bool (*HasKeyword)(void* apSelf, const BGSKeyword* apKeyword, const void* apInstance);
};

struct ActorValueOwnerVtbl {
    void* dtr;
    float (*GetActorValue)(void* apSelf, const ActorValueInfo* apInfo);
};

struct ActorVtbl { // src: reasoned
    char pad0[0x600];
    bool (*IsDead)(Actor* apSelf, bool abIncludeDead);
};

struct Actor
{
    ActorVtbl* vtable;                      // 0x00
    char pad08[0x40];                       // 0x08
    void* pAnimationGraphManagerHolder;     // 0x48
    IKeywordFormBaseVtbl* pKeywordFormVtbl; // 0x50
    ActorValueOwnerVtbl* pValueOwnerVtbl;   // 0x58
    char pad60[0xd0];                       // 0x60
    ActorState State;                       // 0x130
};

struct ActorValue { // src: PDB 1.10.155
    char pad000[0x128];
    ActorValueInfo* pLEFT_MOBILITY_CONDITION;
    char pad130[0xd8];
    ActorValueInfo* pRIGHT_MOBILITY_CONDITION;
};

struct PlayerControls;

extern "C" {
extern const unsigned char DAT_142c4a270[];
extern const unsigned char DAT_142c4a2a8[];
extern const unsigned char FixedStrings_ActorMobilityNotFullyCrippled[];
extern Actor* TESObjectREFR_pPlayerRefr;
extern void* DAT_1459da218;
extern BGSKeyword* DAT_1459dbe68;
extern BGSKeyword* DAT_1459dbea0;
extern BGSKeyword* DAT_1459dbf10;
extern Actor* pPlayer_f;

ActorValue* BSTSingletonImplicit_QInstance();                             // ActorValue::QInstance  // src: PDB 1.10.155
void ActionInput_dtor(ActionInput* pInput);                 // ActionInput::~ActionInput  // src: PDB 1.10.155
void ActionInput_ctor(ActionInput* pInput, int ePriority, Actor* arRef, BGSAction* pAction, void* pTargetRef,
                   ActionInputData actionData);          // ActionInput::ActionInput  // src: PDB 1.10.155
void TESObjectREFR_AddKeyword(Actor* apActor, const BGSKeyword* apKeyword); // TESObjectREFR::AddKeyword  // src: PDB 1.10.155
void TESObjectREFR_RemoveKeyword(Actor* apActor, const BGSKeyword* apKeyword); // TESObjectREFR::RemoveKeyword  // src: PDB 1.10.155
void IAnimationGraphManagerHolder_SetGraphVariable(void* pManager, const BSFixedString* apName, bool abValue); // IAnimationGraphManagerHolder::SetGraphVariable  // src: PDB 1.10.155
void Actor_HandleDefaultAnimationsSwitch(Actor* apActor);                      // Actor::HandleDefaultAnimationsSwitch  // src: PDB 1.10.155
void Actor_HandleItemEquip(Actor* apActor, bool abEquip);        // Actor::HandleItemEquip  // src: PDB 1.10.155
bool Actor_IsKnockedOut(Actor* apActor);                      // Actor::IsKnockedOut  // src: PDB 1.10.155
bool Actor_IsKnockedDown(Actor* apActor);                      // Actor::IsKnockedDown  // src: PDB 1.10.155
void Actor_ClearPath(Actor* apActor);                      // Actor::ClearPath  // src: PDB 1.10.155
void Actor_ForceUpdateCachedMovementType(Actor* apActor);                      // Actor::ForceUpdateCachedMovementType  // src: PDB 1.10.155
bool Actor_GetWantSprinting(Actor* apActor);                      // Actor::GetWantSprinting  // src: PDB 1.10.155
bool Actor_GetMobilityCrippled(Actor* apActor);                      // Actor::GetMobilityCrippled  // src: PDB 1.10.155
void PlayerCharacter_ToggleControllerSprint(Actor* apActor);                      // PlayerCharacter::ToggleControllerSprint  // src: PDB 1.10.155
void PlayerControls_DoAction(void* pControls, int aeAction, int aePriority); // PlayerControls::DoAction  // src: PDB 1.10.155
bool BGSAnimationSystemUtils_RunActionOnActor(Actor* apActor, TESActionData* pData, bool abForce); // BGSAnimationSystemUtils::RunActionOnActor  // src: PDB 1.10.155
void BSFixedString_ctor(BSFixedString* pString);              // BSFixedString::BSFixedString  // src: PDB 1.10.155
void BSFixedString_dtor(BSFixedString* pString);              // BSFixedString::~BSFixedString  // src: PDB 1.10.155
}

// MobilityConditionModified  // src: PDB 1.10.155
void MobilityConditionModified_f(Actor* apActor, const ActorValueInfo* arInfo, bool abCrippleStatusChanged)
{
    if (apActor == nullptr)
        return;

    if (!abCrippleStatusChanged)
        return;

    if (apActor->vtable->IsDead(apActor, true))
        return;

    if (apActor == TESObjectREFR_pPlayerRefr
        && Actor_GetMobilityCrippled(pPlayer_f)
        && Actor_GetWantSprinting(pPlayer_f))
    {
        PlayerControls_DoAction(DAT_1459da218, 0x37, 2);
        PlayerCharacter_ToggleControllerSprint(pPlayer_f);
    }

    const BGSKeyword* injuredKeywords[2];
    injuredKeywords[0] = DAT_1459dbe68;
    injuredKeywords[1] = DAT_1459dbea0;

    unsigned int injuredCount = 0;
    const BGSKeyword** ppKeyword = injuredKeywords;
    for (unsigned __int64 remaining = 2; remaining != 0; --remaining)
    {
        if (apActor->pKeywordFormVtbl->HasKeyword(&apActor->pKeywordFormVtbl, *ppKeyword, nullptr))
            ++injuredCount;
        ++ppKeyword;
    }

    const BGSKeyword* pMobilityKeyword = injuredKeywords[0];
    ActorValue* pValues = BSTSingletonImplicit_QInstance();
    if (arInfo != pValues->pRIGHT_MOBILITY_CONDITION)
    {
        pValues = BSTSingletonImplicit_QInstance();
        if (arInfo != pValues->pLEFT_MOBILITY_CONDITION)
            goto SetMovementState;
        pMobilityKeyword = injuredKeywords[1];
    }

    float fMobilityValue = 0.0f;
    if (pMobilityKeyword != nullptr)
    {
        if (!(apActor->pValueOwnerVtbl->GetActorValue(&apActor->pValueOwnerVtbl, arInfo) > fMobilityValue))
            TESObjectREFR_AddKeyword(apActor, pMobilityKeyword);
        else
            TESObjectREFR_RemoveKeyword(apActor, pMobilityKeyword);
    }

SetMovementState:
    unsigned int healedCount = 0;
    ppKeyword = injuredKeywords;
    for (unsigned __int64 remaining = 2; remaining != 0; --remaining)
    {
        if (apActor->pKeywordFormVtbl->HasKeyword(&apActor->pKeywordFormVtbl, *ppKeyword, nullptr))
            ++healedCount;
        ++ppKeyword;
    }

    if (injuredCount < 2)
    {
        if (healedCount == 2)
        {
            if (apActor != TESObjectREFR_pPlayerRefr
                && !Actor_IsKnockedOut(apActor)
                && apActor->State.nLifeState != 7)
            {
                Actor_ClearPath(apActor);
                apActor->State.uFlags &= 0xFEFFFFFF;
                apActor->State.uFlags |= 0xE00000;
            }
            IAnimationGraphManagerHolder_SetGraphVariable(&apActor->pAnimationGraphManagerHolder,
                          (const BSFixedString*)FixedStrings_ActorMobilityNotFullyCrippled, false);
            goto UpdateAnimations;
        }
    }

    if (injuredCount == 2 && healedCount < 2)
    {
        if (apActor != TESObjectREFR_pPlayerRefr && Actor_IsKnockedDown(apActor))
            apActor->State.nKnockState = 0;
        IAnimationGraphManagerHolder_SetGraphVariable(&apActor->pAnimationGraphManagerHolder,
                      (const BSFixedString*)FixedStrings_ActorMobilityNotFullyCrippled, true);

        ActionInputData actionData;
        actionData.fData = 0.0f;
        TESActionData action;
        ActionInput_ctor(&action, 2, apActor, (BGSAction*)DAT_1459dbf10, nullptr, actionData);
        BSFixedString_ctor(&action.AnimEvent);
        BSFixedString_ctor(&action.TargetAnimEvent);
        action.pSequence = nullptr;
        action.pAnimObjIdle = nullptr;
        action.vftable = (void**)DAT_142c4a2a8;
        action.iResult = 0;
        action.uiSequenceIndex = 0;
        action.uiFlags = 0;
        BGSAnimationSystemUtils_RunActionOnActor(apActor, &action, false);
        action.vftable = (void**)DAT_142c4a270;
        BSFixedString_dtor(&action.TargetAnimEvent);
        BSFixedString_dtor(&action.AnimEvent);
        ActionInput_dtor(&action);
    }

UpdateAnimations:
    Actor_HandleDefaultAnimationsSwitch(apActor);
    Actor_HandleItemEquip(apActor, false);
    Actor_ForceUpdateCachedMovementType(apActor);
}
}   // namespace f4m_140df9ae0

// @f4 0x140df9e10
// `anonymous namespace'::PerceptionConditionModified   actor_actorvalueowner.cpp:1163
namespace f4m_140df9e20 {
class ActorValueInfo;
class PlayerCharacter;

// src: PC_PDB_2019 (ACTOR_VALUE_MODIFIER)
enum ACTOR_VALUE_MODIFIER
{
    ACTOR_VALUE_MODIFIER_PERMANENT = 0,
    ACTOR_VALUE_MODIFIER_TEMPORARY = 1,
    ACTOR_VALUE_MODIFIER_DAMAGE = 2
};

// src: PC_PDB_2019 (BSTSingletonImplicit<T>)
template <class T>
struct BSTSingletonImplicit
{
    static T& QInstance();
};

// src: PC_PDB_2019 (ActorValue, reduced: the actor value used here)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    char unk00[0x170];
    ActorValueInfo* Perception;             // 170
};

// src: PC_PDB_2019 (ActorValueOwner)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo);
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo);
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo& arInfo, float afValue);
    virtual float GetModifier(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo& arInfo);
    virtual void RestoreActorValue(const ActorValueInfo& arInfo, float afValue);
};

// src: PC_PDB_2019 (Actor, reduced: the ActorValueOwner base at 0x58)
class Actor
{
public:
    char unk00[0x58];
    ActorValueOwner kAVOwner;               // 58
};

// src: PC_PDB_2019 (PlayerCharacter, reduced)
class PlayerCharacter : public Actor
{
public:
    void UpdateConcussionIMod(bool abEnable);
};

// The player character singleton.
extern PlayerCharacter* TESObjectREFR_pPlayerRefr;

namespace
{
    // src: PC_PDB_2019 0x140df9e20 (Game/AI/Actor_ActorValueOwner.cpp)
    // When the head is crippled or healed, damages perception down to nothing or restores what was taken, and updates
    // the player's concussion image space.
    void PerceptionConditionModified(Actor* apActor, bool abCrippleStatusChanged, float afNewValue)
    {
        if (abCrippleStatusChanged && apActor)
        {
            if (afNewValue > 0.0f)
            {
                const ActorValueInfo& kDamaged = *ActorValue::QInstance().Perception;
                const ActorValueInfo& kRestored = *ActorValue::QInstance().Perception;
                apActor->kAVOwner.RestoreActorValue(kRestored,
                    apActor->kAVOwner.GetModifier(ACTOR_VALUE_MODIFIER_DAMAGE, kDamaged) * -1.0f);
                if (apActor == TESObjectREFR_pPlayerRefr)
                    static_cast<PlayerCharacter*>(apActor)->UpdateConcussionIMod(false);
            }
            else
            {
                const ActorValueInfo& kPermanent = *ActorValue::QInstance().Perception;
                const ActorValueInfo& kDamaged = *ActorValue::QInstance().Perception;
                apActor->kAVOwner.ModActorValue(ACTOR_VALUE_MODIFIER_DAMAGE, kDamaged,
                    -apActor->kAVOwner.GetPermanentActorValue(kPermanent));
                if (apActor == TESObjectREFR_pPlayerRefr)
                    static_cast<PlayerCharacter*>(apActor)->UpdateConcussionIMod(true);
            }
        }
    }
}
}   // namespace f4m_140df9e20

// @f4 0x140df9f20
// `anonymous namespace'::BrainConditionModified   actor_actorvalueowner.cpp:1207
namespace f4m_140df9f30 {
extern const float DAT_142c4b1b0;

struct Manager
{
    uint8_t unk00[0x10];
    void* unk10;
};

Manager* BSTSingletonImplicit_QInstance();

struct ValueSink
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void SetValue(void* owner, float value);
};

struct SinkOwner
{
    uint8_t unk00[0x58];
    ValueSink sink;

    int Actor_GetActorBaseAggression();
    void BrainConditionModified_f(bool enabled, float amount);
};

void SinkOwner::BrainConditionModified_f(bool enabled, float amount)
{
    if (enabled)
    {
        if (amount > 0.0f)
        {
            void* owner = BSTSingletonImplicit_QInstance()->unk10;
            sink.SetValue(owner, static_cast<float>(Actor_GetActorBaseAggression()));
        }
        else
        {
            void* owner = BSTSingletonImplicit_QInstance()->unk10;
            sink.SetValue(owner, DAT_142c4b1b0);
        }
    }
}
}   // namespace f4m_140df9f30

// @f4 0x140df9fd0
// <lambda_8e475e2eb9a25bc1d065771c1bee637f>::operator()   actor_actorvalueowner.cpp:1563
namespace f4m_140df9fe0 {
// Lambda body from Game/AI/Actor_ActorValueOwner.cpp (src: PC_PDB_2019 source file): restores one actor value by its
// restore rate times the elapsed time, skipping values flagged as not restored (ActorValueInfo::uFlags bit 28).
// The lambda's own name is not in the symbol map.

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

class ActorValueInfo
{
public:
    bool GetNoRestore() const { return (uFlags >> 28) & 1; }

    char pad000[0x16c];
    unsigned int uFlags;    // 16c
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo);
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo);
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float afDelta);
    virtual void ModActorValue(int aeModifier, const ActorValueInfo& arInfo, float afDelta);
    virtual float GetModifier(int aeModifier, const ActorValueInfo& arInfo);
    virtual void RestoreActorValue(const ActorValueInfo& arInfo, float afAmount);   // 40
};

class Actor
{
public:
    float GetRestoreActorValueRate(const ActorValueInfo& arInfo);

    char pad000[0x58];
    ActorValueOwner kActorValueOwner;   // 58
};

struct RestoreActorValuesFunctor
{
    BSContainer::ForEachResult lambda_8e475e2e_op_call(const ActorValueInfo& arInfo);

    Actor* pActor;          // 00
    float* pfTimeDelta;     // 08
};

BSContainer::ForEachResult RestoreActorValuesFunctor::lambda_8e475e2e_op_call(const ActorValueInfo& arInfo)
{
    if (!arInfo.GetNoRestore())
    {
        Actor* pOwner = pActor;
        float fTimeDelta = *pfTimeDelta;
        float fRate = pOwner->GetRestoreActorValueRate(arInfo);
        if (fRate > 0.0f)
            pOwner->kActorValueOwner.RestoreActorValue(arInfo, fRate * fTimeDelta);
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace f4m_140df9fe0

// @f4 0x140dfa060
// <lambda_41b1ae8c4966031a8896b3a4904ca7c5>::operator()   actor_actorvalueowner.cpp:1925
namespace f4m_140dfa070 {
struct Node
{
    Node* unknown000;
};

void Actor_ResetDamagePerSecond(void* object, void* target);

int lambda_41b1ae8c_op_call(Node* object, void* target)
{
    Actor_ResetDamagePerSecond(target, object->unknown000->unknown000);
    return 1;
}
}   // namespace f4m_140dfa070

// @f4 0x140dfa0a0
// <lambda_14b1c3db51a7cc0f8f7fc8734c6c8feb>::operator()   actor_actorvalueowner.cpp:2027
namespace f4m_140dfa0b0 {
uint64_t ActorValueStorage_RemoveBaseActorValue(uint64_t, uint64_t);
uint64_t CachedValues_SetActorValueDirty(uint64_t, uint64_t);
uint64_t CachedValues_SetPermanentActorValueDirty(uint64_t, uint64_t);

uint32_t lambda_14b1c3db_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arg2 + 0x16c);
    if (!((static_cast<uint8_t>((value101 >> 15)) & 1) == 0)) {
        const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(value291 + 0x300);
        if (!(value321 == 0)) {
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value321 + 0x58);
            if (!(value441 == 0)) {
                CachedValues_SetActorValueDirty(value441, arg2);
                const uint64_t value611 = *reinterpret_cast<const uint64_t*>(arg1);
                const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value611 + 0x300);
                const uint64_t value741 = *reinterpret_cast<const uint64_t*>(value671 + 0x58);
                CachedValues_SetPermanentActorValueDirty(value741, arg2);
            }
        }
        const uint64_t value831 = *reinterpret_cast<const uint64_t*>(arg1);
        ActorValueStorage_RemoveBaseActorValue((value831 + 0x338), arg2);
    }
    return 1;
}
}   // namespace f4m_140dfa0b0

// @f4 0x140dfa130
// <lambda_2af2606a22d3bd000c1577bd7ef109ab>::operator()   actor_actorvalueowner.cpp:2055
namespace f4m_140dfa140 {
uint64_t ActorValueStorage_RemoveBaseActorValue(uint64_t);
uint64_t CachedValues_SetPermanentActorValueDirty(uint64_t, uint64_t);
uint64_t CachedValues_SetActorValueDirty(uint64_t, uint64_t);

uint32_t lambda_2af2606a_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    ActorValueStorage_RemoveBaseActorValue((value131 + 0x338));
    const uint64_t value311 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value341 = *reinterpret_cast<const uint64_t*>(value311 + 0x300);
    if (!(value341 == 0)) {
        const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value341 + 0x58);
        if (!(value461 == 0)) {
            const uint32_t value551 = *reinterpret_cast<const uint32_t*>(arg2 + 0x16c);
            if (!((static_cast<uint8_t>((value551 >> 4)) & 1) == 0)) {
                CachedValues_SetActorValueDirty(value461, arg2);
            }
            const uint32_t value761 = *reinterpret_cast<const uint32_t*>(arg2 + 0x16c);
            if (!((static_cast<uint8_t>((value761 >> 5)) & 1) == 0)) {
                const uint64_t value891 = *reinterpret_cast<const uint64_t*>(value311 + 0x300);
                const uint64_t value991 = *reinterpret_cast<const uint64_t*>(value891 + 0x58);
                CachedValues_SetPermanentActorValueDirty(value991, arg2);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140dfa140

// @f4 0x140dfa250
// <lambda_af428bcd8bfdafbeed6175c1a584fba3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140dfa260 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_af428bcd_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140dfa260

// @f4 0x140dfa2d0
// <lambda_22a3eb46935ee81031ddf54d2381f00d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140dfa2e0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_22a3eb46_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140dfa2e0

// @f4 0x140dfa350
// <lambda_789c3fc26adede7d2355aa656d7800be>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140dfa360 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_789c3fc2_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140dfa360

// @f4 0x140dfa3e0
// <lambda_33fb302484bf3fd498774fecb663b8bb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140dfa3f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_33fb3024_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140dfa3f0

// @f4 0x140dfa430
// <lambda_33fb302484bf3fd498774fecb663b8bb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140dfa440 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_33fb3024(ManagedObject* const& object)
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
}   // namespace f4m_140dfa440

// @f4 0x140dfa4b0
// <lambda_297fc74434e63bc34958b4bfe26f74f0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140dfa4c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_297fc744_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140dfa4c0

// @f4 0x140dfa4d0
// <lambda_297fc74434e63bc34958b4bfe26f74f0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140dfa4e0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_297fc744(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140dfa4e0

// @f4 0x140dfa520
// <lambda_3d4dee58d7ae783eb47658763018863d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140dfa530 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3d4dee58_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140dfa530

// @f4 0x140dfa570
// <lambda_3d4dee58d7ae783eb47658763018863d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140dfa580 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3d4dee58(ManagedObject* const& object)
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
}   // namespace f4m_140dfa580

// @f4 0x140dfa640
// <lambda_178637ea90e7acb49d50eede55d2596b>::operator()   aiprocess.h:1441
namespace f4m_140dfa650 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_178637ea_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140dfa650

// @f4 0x140dfa680
// <lambda_e63b9c32aeb5c5e56a4231319dc0a63a>::operator()   aiprocess.h:1453
namespace f4m_140dfa690 {
void BSTArray_Add_2(void* apArg1);

int lambda_e63b9c32_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140dfa690

// @f4 0x140dfa6c0
// <lambda_3523f55069699f5248d513ee767cc8fb>::operator()   actorvalue.h:345
namespace f4m_140dfa6d0 {
struct Target_140dfa6d0
{
    uint8_t unk00[0x16c];
    uint32_t flags;
    uint32_t type;
    bool Bit1() const { return ((flags >> 1) & 1) != 0; }
    bool Bit28() const { return ((flags >> 0x1c) & 1) != 0; }
};

struct Dispatcher_140dfa6d0
{
    virtual void unk00() {}
    virtual void unk08() {}
    virtual void unk10() {}
    virtual void unk18() {}
    virtual void unk20() {}
    virtual void unk28() {}
    virtual void unk30() {}
    virtual void unk38() {}
    virtual void unk40(Target_140dfa6d0* target, float amount) {}
};

struct Object_140dfa6d0
{
    uint8_t unk00[0x58];
    Dispatcher_140dfa6d0 dispatcher;
};

struct FloatValue_140dfa6d0
{
    float value;
};

struct Node_140dfa6d0
{
    Object_140dfa6d0* object;
    FloatValue_140dfa6d0* scale;
};

struct TypeInfo_140dfa6d0
{
    uint32_t typeId;
};

struct Context_140dfa6d0
{
    TypeInfo_140dfa6d0* unk00;
    Node_140dfa6d0* unk08;
};

extern float Actor_GetRestoreActorValueRate(Object_140dfa6d0* object, Target_140dfa6d0* target);

// src: PC_PDB_2019 0x140dfa6d0
int lambda_3523f550_op_call(Context_140dfa6d0* context, Target_140dfa6d0* target)
{
    Context_140dfa6d0* savedContext = context;
    if (target != 0) {
        uint32_t typeId = context->unk00->typeId;
        if (typeId == 10 || target->type == typeId) {
            if (!target->Bit1()) {
                Node_140dfa6d0* node = savedContext->unk08;
                if (!target->Bit28()) {
                    float factor = node->scale->value;
                    Object_140dfa6d0* object = node->object;
                    float amount = Actor_GetRestoreActorValueRate(object, target);
                    if (amount > 0.0f) {
                        Dispatcher_140dfa6d0* dispatcher = &object->dispatcher;
                        dispatcher->unk40(target, amount * factor);
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140dfa6d0

// @f4 0x140dfa770
// <lambda_9e2b9b08d99c379fb046ecaf8d3c9d9f>::operator()   processlists.h:437
namespace f4m_140dfa780 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* self, void** out);
extern "C" void Actor_ResetDamagePerSecond(void* self, void* arg);

struct RefCounted_140dfa780 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_140dfa780 {
    void*** vtblSlot;
};

extern "C" uint32_t lambda_9e2b9b08_op_call(Cls_140dfa780* self, void* arg)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(arg, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void** vtbl = *self->vtblSlot;
        void* method = *vtbl;
        Actor_ResetDamagePerSecond(ptr, method);
        RefCounted_140dfa780* rc = reinterpret_cast<RefCounted_140dfa780*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** v = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(v[1])(rc);
        }
    }
    return true;
}
}   // namespace f4m_140dfa780

// @f4 0x140dfa810
// <lambda_2a9eff195047e8d7e2815b9b7e3eda97>::operator()   actorvalue.h:345
namespace f4m_140dfa820 {
struct Actor {
    __forceinline bool IsDead() const {
        return ((flags >> 1) & 1) != 0;
    }
    __forceinline bool IsTracked() const {
        return ((flags >> 15) & 1) != 0;
    }
    uint8_t unk000[0x16c];
    uint32_t flags;
    uint32_t type;
};

struct Middle {
    uint8_t unk00[0x58];
    void* target;
};

void CachedValues_SetActorValueDirty(void* target, Actor* actor);
void CachedValues_SetPermanentActorValueDirty(void* target, Actor* actor);

struct Tracker {
    void ActorValueStorage_RemoveBaseActorValue(Actor* actor);
};

struct Manager {
    uint8_t unk000[0x300];
    Middle* middle;
    uint8_t unk308[0x30];
    Tracker tracker;
};

struct ManagerRef {
    Manager* manager;
};

struct Handler {
    uint32_t lambda_2a9eff19_op_call(Actor* actor);

    uint32_t* type;
    ManagerRef* ref;
};

// Registers actor with the manager when it matches.
uint32_t Handler::lambda_2a9eff19_op_call(Actor* actor) {
    if (actor) {
        uint32_t wanted = *type;
        if (wanted == 10 || actor->type == wanted) {
            if (!actor->IsDead()) {
                ManagerRef* owner = ref;
                if (actor->IsTracked()) {
                Middle* middle = owner->manager->middle;
                if (middle && middle->target) {
                    CachedValues_SetActorValueDirty(middle->target, actor);
                    CachedValues_SetPermanentActorValueDirty(owner->manager->middle->target, actor);
                }
                owner->manager->tracker.ActorValueStorage_RemoveBaseActorValue(actor);
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140dfa820

// @f4 0x140dfa970
// <lambda_98bcd23a9d3603d0a249093d5b4dd0bd>::operator()   aiprocess.h:1441
namespace f4m_140dfa980 {
struct Form_140dfa980
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140dfa980
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140dfa980** form);

struct Functor_140dfa980
{
    const uint8_t* formType;
    Collector_140dfa980** collector;

    uint32_t operator()(Form_140dfa980** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_98bcd23a_op_call(Functor_140dfa980* self, Form_140dfa980** form)
{
    return (*self)(form);
}
}   // namespace f4m_140dfa980

// @f4 0x140dfae80
// Find<BSTEventSink<DragonSoulGained::Event> *,ArrayEqualFunctor<BSTEventSink<DragonSoulGained::Event> *,BSTEventSink<DragonSoulGained::Event> *>,BSTArrayHeapAllocator,BSTEventSink<DragonSoulGained::Eve   bstarrayalg.h:197
namespace f4m_140dfae90 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140dfae90

// @f4 0x140dfaed0
// Find<BSTEventSink<DragonSoulGained::Event> *,BSTArrayHeapAllocator,BSTEventSink<DragonSoulGained::Event> *>   bstarrayalg.h:220
namespace f4m_140dfaee0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140dfaee0

// @f4 0x140dfaf20
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ForEach<<lambda_9e2b9b08d99c379fb046ecaf8d3c9d9f> >   bstarray.h:712
namespace f4m_140dfaf30 {
class TESForm
{
public:
    virtual ~TESForm();

    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : object(0) {}

    T* object;
};

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t& handle, NiPointer<TESObjectREFR>& out);
void Actor_ResetDamagePerSecond(TESObjectREFR* ref, void* target);

struct TargetHolder
{
    void* target;
};

struct ResetFunctor
{
    TargetHolder** holder;
};

struct HandleArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t* begin()
    {
        uint32_t* first = 0;
        if (size)
            first = static_cast<uint32_t*>(data);
        return first;
    }

    uint32_t* end()
    {
        return size == 0 ? 0 : static_cast<uint32_t*>(data) + size;
    }

    int BSTArray_ForEach(ResetFunctor& functor);
};

int HandleArray::BSTArray_ForEach(ResetFunctor& functor)
{
    for (uint32_t handle : *this)
    {
        NiPointer<TESObjectREFR> ref;
        BSPointerHandleManagerInterface_GetSmartPointer(handle, ref);
        TESObjectREFR* refr = ref.object;
        if (refr)
        {
            Actor_ResetDamagePerSecond(refr, (*functor.holder)->target);
            refr->DecRefCount();
        }
    }
    return 1;
}
}   // namespace f4m_140dfaf30

// @f4 0x140dfafe0
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_f6fdfcddf87910f66a6825e4c4cfd689> >   bstarray.h:712
namespace f4m_140dfaff0 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_ForEach_2(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140dfaff0

// @f4 0x140dfb060
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<HoldWardSpellsActiveEffectVisitor>   bstarray.h:676
namespace f4m_140dfb070 {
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
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

class ActorValueInfo;

// src: PC_PDB_2019 (class name).  Reasoned field: the effect archetype.
class EffectSetting {
public:
    enum EffectArchetype {
        kArchetype_AccumulateMagnitude = 0x20
    };

    uint8_t unk00[0xd0];
    EffectArchetype eArchetype;
};

// src: PC_PDB_2019 (class and member names).  Reasoned field.
class ActiveEffect {
public:
    EffectSetting* QEffectSetting() const;

    uint8_t unk00[0x98];
    ActorValueInfo* pModifiedActorValue;
};

// src: PC_PDB_2019 (class and member names)
class AccumulatingValueModifierEffect : public ActiveEffect {
public:
    void BeginHold();
};

// src: PC_PDB_2019 (class name).  Reasoned field.
class ActorValue {
public:
    uint8_t unk00[0x270];
    ActorValueInfo* pWardPower;
};

// src: PC_PDB_2019 (class and member names)
template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (class names)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != nullptr; }

    T* pPtr;
};

// Starts holding every ward spell.  src: PC_PDB_2019 (class name)
class HoldWardSpellsActiveEffectVisitor {
public:
    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect)
    {
        if (arspEffect && arspEffect->QEffectSetting()->eArchetype == EffectSetting::kArchetype_AccumulateMagnitude) {
            AccumulatingValueModifierEffect* pEffect = static_cast<AccumulatingValueModifierEffect*>(arspEffect.get());
            if (pEffect->pModifiedActorValue == BSTSingletonImplicit<ActorValue>::QInstance().pWardPower) {
                pEffect->BeginHold();
            }
        }
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x140dfb070
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach(HoldWardSpellsActiveEffectVisitor&);
}   // namespace f4m_140dfb070

// @f4 0x140dfb0f0
// ActiveEffectList::ForEach<HoldWardSpellsActiveEffectVisitor>   magictarget.h:62
namespace f4m_140dfb100 {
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
}   // namespace f4m_140dfb100

// @f4 0x140dfb110
// MagicTarget::ForEachActiveEffect<HoldWardSpellsActiveEffectVisitor>   magictarget.h:258
namespace f4m_140dfb120 {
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
}   // namespace f4m_140dfb120

// @f4 0x140dfb150
// ActorValue::ForEachActorValue<<lambda_14b1c3db51a7cc0f8f7fc8734c6c8feb> >   actorvalue.h:330
namespace f4m_140dfb160 {
struct ActorValueInfo_140dfb160 {
    uint8_t unk000[0x16c];
    uint32_t flags;
    int32_t kind;
};
typedef ActorValueInfo_140dfb160 AVI;

struct ArrayIter_140dfb160 {
    AVI** ptr;
    AVI* operator*() const { return *ptr; }
    void operator++() { ++ptr; }
    bool operator!=(const ArrayIter_140dfb160& o) const { return ptr != o.ptr; }
};

struct AVArray_140dfb160 {
    AVI** data;
    uint64_t capacity;
    uint32_t size;
    ArrayIter_140dfb160 begin() { AVI** first = 0; if (size) first = data; ArrayIter_140dfb160 r = { first }; return r; }
    ArrayIter_140dfb160 end() { AVI** last; if (!size) last = 0; else last = data + size; ArrayIter_140dfb160 r = { last }; return r; }
};

struct Bridge_140dfb160 { uint8_t unk000[0x58]; void* sink; };
struct Storage_140dfb160 { uint32_t unk; };
struct OwnerLink_140dfb160 {
    uint8_t unk000[0x300];
    Bridge_140dfb160* bridge;
    uint8_t unk308[0x30];
    uint32_t unk338;
};
struct Owner_140dfb160 { OwnerLink_140dfb160* link; };

struct ActorValue_140dfb160 {
    uint8_t unk000[0x438];
    AVArray_140dfb160 mode5;
};
struct GlobalConfig_140dfb160 {
    uint8_t unk000[0x998];
    AVArray_140dfb160 all;
};

extern GlobalConfig_140dfb160* DAT_1458cf080;

ActorValue_140dfb160* BSTSingletonImplicit_QInstance();
int lambda_14b1c3db_op_call(Owner_140dfb160* owner, AVI* item);
void CachedValues_SetActorValueDirty(void* sink, AVI* item);
void CachedValues_SetPermanentActorValueDirty(void* sink, AVI* item);
void ActorValueStorage_RemoveBaseActorValue(uint32_t* field, AVI* item);

void ActorValue_ForEachActorValue(Owner_140dfb160* owner, int type)
{
    if (type == 5) {
        ActorValue_140dfb160* av = BSTSingletonImplicit_QInstance();
        for (AVI* info : av->mode5) {
            if (!info)
                continue;
            if (!lambda_14b1c3db_op_call(owner, info))
                return;
        }
        return;
    }
    GlobalConfig_140dfb160* cfg = DAT_1458cf080;
    for (AVI* info : cfg->all) {
        if (!info)
            continue;
        if (type == 10 || info->kind == type) {
            uint32_t flags = info->flags;
            if (!((uint8_t)(flags >> 1) & 1) && ((uint8_t)(flags >> 15) & 1)) {
                if (owner->link->bridge && owner->link->bridge->sink) {
                    CachedValues_SetActorValueDirty(owner->link->bridge->sink, info);
                    CachedValues_SetPermanentActorValueDirty(owner->link->bridge->sink, info);
                }
                ActorValueStorage_RemoveBaseActorValue(&owner->link->unk338, info);
            }
        }
    }
}
}   // namespace f4m_140dfb160

// @f4 0x140dfb290
// ActorValue::ForEachActorValue<<lambda_2af2606a22d3bd000c1577bd7ef109ab> >   actorvalue.h:330
namespace f4m_140dfb2a0 {
// addr: 0x140bb2c10
// src: public symbol name, PC_PDB_2019 0x140bb2c10
// ActorValue::ForEachActorValue<lambda>(arFunctor, aeType)

struct ActorValueInfo_140bb2c10
{
    char pad000[0x16c];
    unsigned int flags;
    int type;
};

struct AVInfoArray_140bb2c10
{
    ActorValueInfo_140bb2c10** data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
};

struct ActorValue_140bb2c10
{
    char pad000[0x438];
    AVInfoArray_140bb2c10 avList;
};

struct ActorValueOwnerList_140bb2c10
{
    char pad000[0x998];
    AVInfoArray_140bb2c10 avList;
};

struct Lambda_140bb2c10;

// BSTSingletonImplicit<ActorValue>::QInstance
ActorValue_140bb2c10& BSTSingletonImplicit_QInstance();
// lambda operator()
int lambda_2af2606a_op_call(const Lambda_140bb2c10* functor, ActorValueInfo_140bb2c10* info);
extern ActorValueOwnerList_140bb2c10* DAT_1458cf080;

void ActorValue_ForEachActorValue_2(const Lambda_140bb2c10& arFunctor, int aeType)
{
    if (aeType == 5)
    {
        AVInfoArray_140bb2c10& arr = BSTSingletonImplicit_QInstance().avList;
        ActorValueInfo_140bb2c10** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo_140bb2c10** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo_140bb2c10* info = *it;
            if (info)
            {
                if (!lambda_2af2606a_op_call(&arFunctor, info))
                    return;
            }
        }
    }
    else
    {
        AVInfoArray_140bb2c10& arr = DAT_1458cf080->avList;
        ActorValueInfo_140bb2c10** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo_140bb2c10** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo_140bb2c10* info = *it;
            if (info && (aeType == 10 || info->type == aeType) && !(bool)((info->flags >> 1) & 1))
            {
                if (!lambda_2af2606a_op_call(&arFunctor, info))
                    return;
            }
        }
    }
}
}   // namespace f4m_140dfb2a0

// @f4 0x140dfb370
// ActorValue::ForEachActorValue<<lambda_8e475e2eb9a25bc1d065771c1bee637f> >   actorvalue.h:330
namespace f4m_140dfb380 {
class ActorValueInfo;

// src: PC_PDB_2019 (singleton accessor)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: reasoned from the actor-value and form array layouts
template <class T>
struct FormArray : BSTArrayHeapAllocator, BSTArrayBase
{
    const T* begin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const T* end() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }
};

// src: PC_PDB_2019 (class and singleton fields)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    enum AVType
    {
        kCondition = 5,
        kAll = 10
    };

    template <class Functor>
    static void ForEachActorValue(const Functor& arFunctor, AVType aeType);

    ActorValueInfo* pABSORB_CHANCE;
    ActorValueInfo* pACTION_POINTS;
    ActorValueInfo* pAGGRESSION;
    ActorValueInfo* pAGILITY;
    ActorValueInfo* pAIM_STABILITY;
    ActorValueInfo* pALCHEMY;
    ActorValueInfo* pANIMATION_MULT;
    ActorValueInfo* pARMOR_PERKS;
    ActorValueInfo* pASSISTANCE;
    ActorValueInfo* pATTACK_DAMAGE_MULT;
    ActorValueInfo* pBLINDNESS;
    ActorValueInfo* pBLOCK;
    ActorValueInfo* pBLOODY_MESS;
    ActorValueInfo* pBOW_SPEED_BONUS;
    ActorValueInfo* pBOW_STAGGER_BONUS;
    ActorValueInfo* pBRAIN_CONDITION;
    ActorValueInfo* pCARRY_WEIGHT;
    ActorValueInfo* pCHARISMA;
    ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
    ActorValueInfo* pCONFIDENCE;
    ActorValueInfo* pCRITICAL_CHANCE;
    ActorValueInfo* pDAMAGE_RESISTANCE;
    ActorValueInfo* pDEAFNESS;
    ActorValueInfo* pENCHANTING;
    ActorValueInfo* pENDURANCE;
    ActorValueInfo* pENDURANCE_CONDITION;
    ActorValueInfo* pEXPERIENCE;
    ActorValueInfo* pHEALTH;
    ActorValueInfo* pHEAL_RATE_MULT;
    ActorValueInfo* pIDLE_CHATTER_TIME_MIN;
    ActorValueInfo* pIDLE_CHATTER_TIME_MAX;
    ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;
    ActorValueInfo* pINTELLIGENCE;
    ActorValueInfo* pINVISIBILITY;
    ActorValueInfo* pKARMA;
    ActorValueInfo* pLEFT_ATTACK_CONDITION;
    ActorValueInfo* pLEFT_ITEM_CHARGE;
    ActorValueInfo* pLEFT_MOBILITY_CONDITION;
    ActorValueInfo* pLEFT_WEAPON_SPEED_MULT;
    ActorValueInfo* pLOCKPICKING;
    ActorValueInfo* pLUCK;
    ActorValueInfo* pMASS;
    ActorValueInfo* pMELEE_DAMAGE;
    ActorValueInfo* pMORALITY;
    ActorValueInfo* pMOVEMENT_NOISE_MULT;
    ActorValueInfo* pNIGHT_EYE_BONUS;
    ActorValueInfo* pPERCEPTION;
    ActorValueInfo* pPERCEPTION_CONDITION;
    ActorValueInfo* pPICKPOCKET;
    ActorValueInfo* pPOISON_RESISTANCE;
    ActorValueInfo* pPOWER_ARMOR_BATTERY;
    ActorValueInfo* pPOWER_ARMOR_HEAD_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_TORSO_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_LEG_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_LEG_CONDITION;
    ActorValueInfo* pRAD_HEALTH_MAX;
    ActorValueInfo* pRADS;
    ActorValueInfo* pFATIGUE_AP_MAX;
    ActorValueInfo* pFATIGUE;
    ActorValueInfo* pREFLECT_DAMAGE;
    ActorValueInfo* pRESTORE_CONDITION_RATE;
    ActorValueInfo* pRIGHT_ATTACK_CONDITION;
    ActorValueInfo* pRIGHT_ITEM_CHARGE;
    ActorValueInfo* pRIGHT_MOBILITY_CONDITION;
    ActorValueInfo* pROTATION_SPEED_CONDITION;
    ActorValueInfo* pSHIELD_PERKS;
    ActorValueInfo* pSHOUT_RECOVERY_MULT;
    ActorValueInfo* pSNEAK;
    ActorValueInfo* pSPEECHCRAFT;
    ActorValueInfo* pSPEED_MULT;
    ActorValueInfo* pSTAMINA;
    ActorValueInfo* pSTRENGTH;
    ActorValueInfo* pSUSPICIOUS;
    ActorValueInfo* pTELEKINESIS;
    ActorValueInfo* pUNARMED_DAMAGE;
    ActorValueInfo* pVANS_PERK;
    ActorValueInfo* pWARD_POWER;
    ActorValueInfo* pWAITING_FOR_PLAYER;
    ActorValueInfo* pWATER_BREATHING;
    ActorValueInfo* pWATER_WALKING;
    ActorValueInfo* pWEAPON_SPEED_MULT;
    ActorValueInfo* pWEAP_RELOAD_SPEED_MULT;
    ActorValueInfo* pRESTORE_HEALTH_RATE;
    ActorValueInfo* pRESTORE_AP_RATE;
    ActorValueInfo* pAP_RATE_MULT;
    ActorValueInfo* pRESTORE_RADS_RATE;
    ActorValueInfo* pRADS_RATE_MULT;
    ActorValueInfo* pRESTORE_FATIGUE_RATE;
    ActorValueInfo* pFATIGUE_RATE_MULT;
    ActorValueInfo* pCONDITION_RATE_MULT;
    ActorValueInfo* pFIRE_RESISTANCE;
    ActorValueInfo* pELECTRICAL_RESISTANCE;
    ActorValueInfo* pFROST_RESISTANCE;
    ActorValueInfo* pMAGIC_RESISTANCE;
    ActorValueInfo* pRAD_INGESTION_RESISTANCE;
    ActorValueInfo* pRAD_EXPOSURE_RESISTANCE;
    ActorValueInfo* pENERGY;
    ActorValueInfo* pENERGY_RESISTANCE;
    ActorValueInfo* pPARALYSIS;
    ActorValueInfo* pATTACK_CONDITION_ALT1;
    ActorValueInfo* pATTACK_CONDITION_ALT2;
    ActorValueInfo* pATTACK_CONDITION_ALT3;
    ActorValueInfo* pPOWER_GENERATED;
    ActorValueInfo* pPOWER_RADIATION;
    ActorValueInfo* pPOWER_REQUIRED;
    ActorValueInfo* pRESOURCE_FOOD;
    ActorValueInfo* pRESOURCE_WATER;
    ActorValueInfo* pRESOURCE_SAFETY;
    ActorValueInfo* pRESOURCE_BED;
    ActorValueInfo* pRESOURCE_HAPPINESS;
    ActorValueInfo* pRESOURCE_ARTILLERY;
    ActorValueInfo* pWORKSHOP_ITEM_OVERLAP;
    ActorValueInfo* pWORKSHOP_ITEM_CLAMP_DIRECTION;
    ActorValueInfo* pWORKSHOP_ITEM_Z_OFFSET;
    ActorValueInfo* pWORKSHOP_PLAYER_OWNED;
    ActorValueInfo* pWORKSHOP_ACTOR_WOUNDED;
    ActorValueInfo* pWORKSHOP_STACKABLE_ITEM;
    ActorValueInfo* pWORKSHOP_SNAP_POINT_RADIUS;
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
    FormArray<ActorValueInfo*> conditionValues;
};

// src: RTTI (base classes) and reasoned member layout
class TESFullName : public BaseFormComponent
{
    BSFixedString fullName;
};

class TESDescription : public BaseFormComponent
{
    uint64_t unk08;
    uint64_t unk10;
};

class ActorValueInfo : public TESForm, public TESFullName, public TESDescription
{
    BSFixedString editorID;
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
    uint32_t unk168;

public:
    enum FlagBit { kSkipTypeScanBit = 1, kNoRestoreBit = 28 };

    uint32_t flags;
    ActorValue::AVType type;
};

// src: RTTI (owner interface) and PC_PDB_2019 (RestoreActorValue)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
    virtual void SetBaseActorValue(const ActorValueInfo&, float);
    virtual void SetActorValue(const ActorValueInfo&, float);
    virtual void ActorValueOperation6();
    virtual void ActorValueOperation7();
    virtual void RestoreActorValue(const ActorValueInfo&, float);
};

// src: RTTI (base subobjects)
class BSHandleRefObject : public NiRefObject {};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{};

// src: PC_PDB_2019 (restore rate accessor)
class Actor : public TESObjectREFR
{
public:
    float GetRestoreActorValueRate(const ActorValueInfo&);
};

// src: reasoned from TESDataHandler's form arrays and the actor-value form ID
class TESDataHandler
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

public:
    enum { kActorValueInfo = 0x62, kFormTypeCount = 0xA2 };
    FormArray<TESForm*> forms[kFormTypeCount];
};

extern "C" TESDataHandler* DAT_1458cf080;

// src: PC_PDB_2019 0x140dfb380
class lambda_8e475e2eb9a25bc1d065771c1bee637f
{
public:
    Actor* actor;
    const float* elapsedTime;
};

// src: PC_PDB_2019 0x140dfb380
template <>
void ActorValue::ForEachActorValue(const lambda_8e475e2eb9a25bc1d065771c1bee637f& arFunctor,
                                  ActorValue::AVType aeType)
{
    if (aeType == kCondition) {
        const auto& values = QInstance().conditionValues;
        for (const ActorValueInfo* info : values) {
            if (info) {
                const auto flags = info->flags;
                const auto restoreFlag = static_cast<uint8_t>(flags >> ActorValueInfo::kNoRestoreBit);
                if (!(restoreFlag & 1)) {
                    Actor* actor = arFunctor.actor;
                    const __m128 elapsed = _mm_load_ss(arFunctor.elapsedTime);
                    const __m128 rate = _mm_set1_ps(actor->GetRestoreActorValueRate(*info));
                    if (_mm_cvtss_f32(rate) > 0.0f) {
                        const float amount = _mm_cvtss_f32(_mm_mul_ss(elapsed, rate));
                        actor->RestoreActorValue(*info, amount);
                    }
                }
            }
        }
        return;
    }

    const auto& forms = DAT_1458cf080->forms[TESDataHandler::kActorValueInfo];
    for (const TESForm* form : forms) {
        const auto* info = static_cast<const ActorValueInfo*>(form);
        if (info && (aeType == kAll || info->type == aeType)) {
            const auto flags = info->flags;
            const auto typeFlag = static_cast<uint8_t>(flags >> ActorValueInfo::kSkipTypeScanBit);
            if (!(typeFlag & 1)) {
                const auto restoreFlag = static_cast<uint8_t>(flags >> ActorValueInfo::kNoRestoreBit);
                if (!(restoreFlag & 1)) {
                    Actor* actor = arFunctor.actor;
                    const float elapsed = _mm_cvtss_f32(_mm_load_ss(arFunctor.elapsedTime));
                    float rate = actor->GetRestoreActorValueRate(*info);
                    if (rate > 0.0f) {
                        rate *= elapsed;
                        actor->RestoreActorValue(*info, rate);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140dfb380

// @f4 0x140dfb5e0
// IAnimationGraphManagerHolder::ForEachAnimationGraph<<lambda_c2498440aceb88bddea2f7d5ed60f53a> >   ianimationgraphmanagerholder.h:110
namespace f4m_140dfb5f0 {
// IAnimationGraphManagerHolder_ForEachAnimationGraph: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_140dfb5f0 {
public:
    virtual ~Result_140dfb5f0();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph(Result_140dfb5f0* a_result, void* a_arg);

class Object_140dfb5f0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_140dfb5f0** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph(void* a_arg);
};

void Object_140dfb5f0::IAnimationGraphManagerHolder_ForEachAnimationGraph(void* a_arg)
{
    Result_140dfb5f0* result = 0;
    if (Unk04(&result)) {
        BSAnimationGraphManager_ForEachAnimationGraph(result, a_arg);
    }
    Result_140dfb5f0* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_140dfb5f0

// @f4 0x140dfb630
// BGSEquipSlot::ForEachBaseSlot<<lambda_eaa6391d8dff8ab17bca3b5861435907>,<lambda_ebdcf8e36932ee76e33ca81bbde3e8c8> >   bgsequipslot.h:126
namespace f4m_140dfb640 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_140dfb640

// @f4 0x140dfb700
// TESDataHandler::ForEachFormOfType<<lambda_0a1bb52984644f8db16cda0acde8464b> >   tesdatahandler.h:413
namespace f4m_140dfb710 {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int lambda_2af2606a_op_call(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void TESDataHandler_ForEachFormOfType(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (lambda_2af2606a_op_call(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace f4m_140dfb710

// @f4 0x140dfb790
// TESDataHandler::ForEachFormOfType<<lambda_2a9eff195047e8d7e2815b9b7e3eda97> >   tesdatahandler.h:413
namespace f4m_140dfb7a0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_2a9eff19_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_2(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_2a9eff19_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140dfb7a0

// @f4 0x140dfb800
// TESDataHandler::ForEachFormOfType<<lambda_3523f55069699f5248d513ee767cc8fb> >   tesdatahandler.h:413
namespace f4m_140dfb810 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_3523f550_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_3(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_3523f550_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140dfb810

// @f4 0x140dfb870
// ProcessLists::ForEachHighActor<<lambda_41b1ae8c4966031a8896b3a4904ca7c5> >   processlists.h:436
namespace f4m_140dfb880 {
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

void BSTArray_ForEach(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void Owner::ProcessLists_ForEachHighActor(Arg* arg)
{
    Arg* copy = arg;
    BSTArray_ForEach(&member, &copy);
}
}   // namespace f4m_140dfb880

// @f4 0x140dfb890
// Actor::ForEachMagicCaster<InterruptWardSpellsMagicCasterVisitor>   actor.h:2283
namespace f4m_140dfb8a0 {
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" bool MagicItem_HasActorValueEffect(void* a, void* b);
extern "C" void MagicCaster_InterruptCast(void* self, int flag);

struct Cls_140dfb8a0 {
    uint8_t unk00[0x3c8];
    void* slots[4];
};

extern "C" void Actor_ForEachMagicCaster(Cls_140dfb8a0* self)
{
    void** slot = self->slots;
    uint64_t count = 4;
    do {
        void* rbx = *slot;
        if (rbx != nullptr) {
            void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x28);
            if (rcx != nullptr) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                int result = reinterpret_cast<int(*)(void*)>(vtbl[0x348 / 8])(rcx);
                if (result == 2) {
                    void* rax = BSTSingletonImplicit_QInstance();
                    void* rcx2 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x28);
                    void* rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x270);
                    if (MagicItem_HasActorValueEffect(rcx2, rdx)) {
                        MagicCaster_InterruptCast(rbx, 0);
                    }
                }
            }
        }
        ++slot;
        --count;
    } while (count != 0);
}
}   // namespace f4m_140dfb8a0

// @f4 0x140dfb910
// BGSBodyPartData::ForEachPart<<lambda_2ce5df498f4c810a1327d38803ada42f> >   bgsbodypartdata.h:75
namespace f4m_140dfb920 {
// A body part carries the actor value owner used by the crippling test.
// src: PDB 1.10.155
struct BodyPart
{
    uint8_t pad00[0x100]; // 0x00
    void* actorValue;     // 0x100 Data.pActorValue
};

// The body part data holds the array of parts scanned by the visitor.
// src: PDB 1.10.155
struct BodyPartData
{
    uint8_t pad00[0x58];       // 0x00
    BodyPart* parts[26];       // 0x58 pPartArray
};

// The owner exposes an actor value subobject with a virtual table.
struct ValueOwner
{
    void** vtable; // 0x00
};

// The actor value subobject lives at +0x58 on the captured actor.
struct ActorValueHolder
{
    uint8_t pad00[0x58];   // 0x00
    ValueOwner valueOwner; // 0x58
};

// The visitor keeps a result byte and the actor whose values it reads.
struct CrippledVisitor
{
    uint8_t* result;       // 0x00 bresult
    ActorValueHolder* actor; // 0x08 __this
};

// Visits each body part until the visitor asks to stop.
// BGSBodyPartData::ForEachPart<Actor::IsCrippled::lambda>  src: PDB 1.10.155
void BGSBodyPartData_ForEachPart(BodyPartData* self, CrippledVisitor* visitor)
{
    bool keepGoing = true;
    unsigned int index = 0;
    BodyPart** part = self->parts;
    do
    {
        if (!keepGoing)
            break;
        if (*part != nullptr)
        {
            void* actorValue = (*part)->actorValue;
            int crippled = actorValue != nullptr &&
                !(((float (*)(ValueOwner*, void*))visitor->actor->valueOwner.vtable[1])(
                    &visitor->actor->valueOwner, actorValue) > 0.0f);
            *visitor->result = static_cast<uint8_t>(crippled);
            keepGoing = !*visitor->result;
        }
        ++index;
        ++part;
    } while (index < 26);
}
}   // namespace f4m_140dfb920

// @f4 0x140dfb9a0
// IsInArray<BSTEventSink<DragonSoulGained::Event> *,ArrayEqualFunctor<BSTEventSink<DragonSoulGained::Event> *,BSTEventSink<DragonSoulGained::Event> *>,BSTArrayHeapAllocator,BSTEventSink<DragonSoulGained   bstarrayalg.h:305
namespace f4m_140dfb9b0 {
struct BSTEventSinkDragonSoulGained_Event;  // BSTEventSink<DragonSoulGained::Event>

// BSTArray<BSTEventSink<DragonSoulGained::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDragonSoulGained_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DragonSoulGained::Event>*, BSTEventSink<DragonSoulGained::Event>*>: tells whether two items are the same.
struct BSTEventSinkDragonSoulGained_EventEqualFunctor {
    bool operator()(const BSTEventSinkDragonSoulGained_Event* a, const BSTEventSinkDragonSoulGained_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkDragonSoulGained_EventPtrArray& array, BSTEventSinkDragonSoulGained_Event*& key, BSTEventSinkDragonSoulGained_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkDragonSoulGained_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140dfb9b0

// @f4 0x140dfba00
// IsInArray<BSTEventSink<DragonSoulGained::Event> *,BSTArrayHeapAllocator,BSTEventSink<DragonSoulGained::Event> *>   bstarrayalg.h:310
namespace f4m_140dfba10 {
struct BSTEventSinkDragonSoulGained_Event;  // BSTEventSink<DragonSoulGained::Event>

// BSTArray<BSTEventSink<DragonSoulGained::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDragonSoulGained_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkDragonSoulGained_EventPtrArray& array, BSTEventSinkDragonSoulGained_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDragonSoulGained_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140dfba10

// @f4 0x140dfba60
// BSTArray<BSTEventSink<DragonSoulGained::Event> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<DragonSoulGained::Event> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140dfba70 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140dfba70

// @f4 0x140dfbaa0
// BSTEventSource<DragonSoulGained::Event>::BSTEventSource<DragonSoulGained::Event>   bstevent.h:126
namespace f4m_140dfbab0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DFBAB0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DFBAB0();
};

// Starts unlocked with empty lists.
LockedLists140DFBAB0::LockedLists140DFBAB0() : flag(false)
{
}
}   // namespace f4m_140dfbab0

// @f4 0x140dfbb50
// BSTArray<BSTEventSink<DragonSoulGained::Event> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<DragonSoulGained::Event> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140dfbb60 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140dfbb60

// @f4 0x140dfbbb0
// BSTEventSource<DragonSoulGained::Event>::~BSTEventSource<DragonSoulGained::Event>
namespace f4m_140dfbbc0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140dfbbc0

// @f4 0x140dfbca0
// HoldWardSpellsActiveEffectVisitor::operator()   actor_actorvalueowner.cpp:1806
namespace f4m_140dfbcb0 {
extern "C" void* ActiveEffect_QEffectSetting(void* self);
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void AccumulatingValueModifierEffect_BeginHold(void* self);

extern "C" int HoldWardSpellsActiveEffectVisitor_op_call(void* a1, void** a2)
{
    void* p = *a2;
    if (p != nullptr) {
        void* r = ActiveEffect_QEffectSetting(p);
        if (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(r) + 0xd0) == 0x20) {
            void* q = *a2;
            void* s = BSTSingletonImplicit_QInstance();
            void* t = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(s) + 0x270);
            if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(q) + 0x98) == t) {
                AccumulatingValueModifierEffect_BeginHold(q);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140dfbcb0

// @f4 0x140dfbcf0
// InterruptWardSpellsMagicCasterVisitor::operator()   actor_actorvalueowner.cpp:1783
namespace f4m_140dfbd00 {
// Dispatch table of the renderable object; the state query occupies slot 0x348.
struct GameObj;

struct GameObjVTable {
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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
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
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    int (*slot348)(GameObj* self);
};

// The object carries its dispatch table at offset 0.
struct GameObj {
    GameObjVTable* vtable;
};

// Process-wide table returned by the initializer; the lookup key sits at 0x270.
struct ProcessTable {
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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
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
    void* key;
};

// The caller's argument holds the target object at offset 0x28.
struct CallerArg {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    GameObj* obj;
};

extern "C" ProcessTable* BSTSingletonImplicit_QInstance();
extern "C" bool MagicItem_HasActorValueEffect(GameObj* object, void* key);
extern "C" void MagicCaster_InterruptCast(CallerArg* arg, int mode);

// Returns true on every path; the checks gate the side effects only.
bool InterruptWardSpellsMagicCasterVisitor_op_call(void* owner, CallerArg* arg) {
    if (!arg)
        return true;

    GameObj* obj = arg->obj;
    if (!obj)
        return true;

    GameObjVTable* vt = obj->vtable;
    if (vt->slot348(obj) != 2)
        return true;

    ProcessTable* table = BSTSingletonImplicit_QInstance();
    if (!MagicItem_HasActorValueEffect(arg->obj, table->key))
        return true;

    MagicCaster_InterruptCast(arg, 0);
    return true;
}
}   // namespace f4m_140dfbd00

// @f4 0x140dfbd60
// ModBaseActorValueFunctor::operator()   actor_actorvalueowner.cpp:289
namespace f4m_140dfbd70 {
extern "C" void ActorValueStorage_GetBaseValueAt(void* self, void* a, float* out);
extern "C" void ActorValueStorage_SetBaseActorValue(void* self, void* a, float value);

struct Cls_140dfbd70 {
    void* unk00;
    void* unk08;
    float unk10;
};

extern "C" float ModBaseActorValueFunctor_op_call(Cls_140dfbd70* self)
{
    float local = 0.0f;
    ActorValueStorage_GetBaseValueAt(static_cast<uint8_t*>(self->unk00) + 0x338, self->unk08, &local);
    float value = local + self->unk10;
    ActorValueStorage_SetBaseActorValue(static_cast<uint8_t*>(self->unk00) + 0x338, self->unk08, value);
    return value - local;
}
}   // namespace f4m_140dfbd70

// @f4 0x140dfbdd0
// SetBaseActorValueFunctor::operator()   actor_actorvalueowner.cpp:254
namespace f4m_140dfbde0 {
extern "C" void ActorValueStorage_GetBaseValueAt(void* self, void* a, float* out);
extern "C" void ActorValueStorage_SetBaseActorValue(void* self, void* a, float b);

struct Cls_140dfbde0 {
    void* ptr00;
    void* ptr08;
    float f10;
};

extern "C" float SetBaseActorValueFunctor_op_call(Cls_140dfbde0* self)
{
    float local = 0.0f;
    ActorValueStorage_GetBaseValueAt(reinterpret_cast<uint8_t*>(self->ptr00) + 0x338, self->ptr08, &local);
    ActorValueStorage_SetBaseActorValue(reinterpret_cast<uint8_t*>(self->ptr00) + 0x338, self->ptr08, self->f10);
    return self->f10 - local;
}
}   // namespace f4m_140dfbde0

// @f4 0x140dfbe30
// BSTArray<BSTEventSink<DragonSoulGained::Event> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140dfbe40 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140dfbe40

// @f4 0x140dfbe90
// BSTArray<BSTEventSink<DragonSoulGained::Event> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140dfbea0 {
struct BSTEventSinkDragonSoulGained_Event;  // BSTEventSink<DragonSoulGained::Event>

// BSTArray<BSTEventSink<DragonSoulGained::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDragonSoulGained_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkDragonSoulGained_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkDragonSoulGained_Event*));
}
}   // namespace f4m_140dfbea0

// @f4 0x140dfbed0
// BSTArray<BSTEventSink<DragonSoulGained::Event> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140dfbee0 {
struct BSTEventSinkDragonSoulGained_Event;  // BSTEventSink<DragonSoulGained::Event>

// BSTArray<BSTEventSink<DragonSoulGained::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDragonSoulGained_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDragonSoulGained_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140dfbee0

// @f4 0x140dfbf00
// BSTArray<BSTEventSink<DragonSoulGained::Event> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140dfbf10 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140dfbf10

// @f4 0x140dfbf10
// Actor::GetBaseActorValueDirect   actor.h:2373
namespace f4m_140dfbf20 {
struct Object;

struct Object
{
    uint8_t pad0[0x338];
    unsigned char m8; // +0x8
};

void ActorValueStorage_GetBaseValueAt(void*);

void Actor_GetBaseActorValueDirect(Object* apArg1)
{
    ActorValueStorage_GetBaseValueAt(&apArg1->m8);
}
}   // namespace f4m_140dfbf20

// @f4 0x140dfbf20
// BSTArray<BSTEventSink<DragonSoulGained::Event> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140dfbf30 {
struct BSTEventSinkDragonSoulGained_Event;  // BSTEventSink<DragonSoulGained::Event>

// BSTArray<BSTEventSink<DragonSoulGained::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDragonSoulGained_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDragonSoulGained_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkDragonSoulGained_Event*));
}
}   // namespace f4m_140dfbf30

// @f4 0x140dfbf50
// BSTEventSource<DragonSoulGained::Event>::Notify   bstevent.h:207
namespace f4m_140dfbf60 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140dfbf60Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140dfbf60Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140dfbf60;
class Unknown140dfbf60;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140dfbf60 {
public:
    virtual ~UnknownSink140dfbf60();
    virtual int ProcessEvent(const UnknownEvent140dfbf60* event, Unknown140dfbf60* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140dfbf60 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140dfbf60*> sinks;
    BSTArray<UnknownSink140dfbf60*> pendingRegisters;
    BSTArray<UnknownSink140dfbf60*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140dfbf60* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140dfbf60::BSTEventSource_Notify(const UnknownEvent140dfbf60* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140dfbf60

// @f4 0x140dfc250
// ActorValue::QBRAIN_CONDITION   actorvalue.h:206
namespace f4m_140dfc260 {
struct Ret {
    char m_pad_0x0[0x78];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_QInstance();
void* ActorValue_QBRAIN_CONDITION() { return *(void**)((char*)BSTSingletonImplicit_QInstance() + 0x78); }
}   // namespace f4m_140dfc260

// @f4 0x140dfc280
// ActorValue::QCOMBAT_HEALTH_REGEN_MULT   actorvalue.h:209
namespace f4m_140dfc290 {
struct ActorValueInfo;

// ActorValue  // src: PDB 1.10.155
struct ActorValue
{
    ActorValueInfo* pABSORB_CHANCE;
    ActorValueInfo* pACTION_POINTS;
    ActorValueInfo* pAGGRESSION;
    ActorValueInfo* pAGILITY;
    ActorValueInfo* pAIM_STABILITY;
    ActorValueInfo* pALCHEMY;
    ActorValueInfo* pANIMATION_MULT;
    ActorValueInfo* pARMOR_PERKS;
    ActorValueInfo* pASSISTANCE;
    ActorValueInfo* pATTACK_DAMAGE_MULT;
    ActorValueInfo* pBLINDNESS;
    ActorValueInfo* pBLOCK;
    ActorValueInfo* pBLOODY_MESS;
    ActorValueInfo* pBOW_SPEED_BONUS;
    ActorValueInfo* pBOW_STAGGER_BONUS;
    ActorValueInfo* pBRAIN_CONDITION;
    ActorValueInfo* pCARRY_WEIGHT;
    ActorValueInfo* pCHARISMA;
    ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
};

ActorValue* BSTSingletonImplicit_QInstance();  // BSTSingletonImplicit<ActorValue>::QInstance

// ActorValue::QCOMBAT_HEALTH_REGEN_MULT  // src: PDB 1.10.155
const ActorValueInfo* ActorValue_QCOMBAT_HEALTH_REGEN_MULT()
{
    return BSTSingletonImplicit_QInstance()->pCOMBAT_HEALTH_REGEN_MULT;
}
}   // namespace f4m_140dfc290

// @f4 0x140dfc2a0
// ActorValue::QCONDITION_RATE_MULT   actorvalue.h:283
namespace f4m_140dfc2b0 {
struct ActorValueInfo140dfc2b0;
// The actor value singletons.
struct ActorValues140dfc2b0 {
    char pad000[0x2d8];
    ActorValueInfo140dfc2b0* value2d8;  // 2D8
};
ActorValues140dfc2b0* BSTSingletonImplicit_QInstance();

// The actor value at slot 0x2d8 of the actor value list.
ActorValueInfo140dfc2b0* ActorValue_QCONDITION_RATE_MULT()
{
    return BSTSingletonImplicit_QInstance()->value2d8;
}
}   // namespace f4m_140dfc2b0

// @f4 0x140dfc300
// ActorValue::QFATIGUE_AP_MAX   actorvalue.h:250
namespace f4m_140dfc310 {
extern const uint64_t* BSTSingletonImplicit_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot1D8() {
    return BSTSingletonImplicit_QInstance()[59];
}
}   // namespace f4m_140dfc310

// @f4 0x140dfc320
// ActorValue::QFATIGUE_RATE_MULT   actorvalue.h:282
namespace f4m_140dfc330 {
extern const uint64_t* BSTSingletonImplicit_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot2D0() {
    return BSTSingletonImplicit_QInstance()[90];
}
}   // namespace f4m_140dfc330

// @f4 0x140dfc340
// ActorValue::QHEAL_RATE_MULT   actorvalue.h:219
namespace f4m_140dfc350 {
struct ActorValueInfo;

// ActorValue  // src: PDB 1.10.155
struct ActorValue
{
    ActorValueInfo* pABSORB_CHANCE;
    ActorValueInfo* pACTION_POINTS;
    ActorValueInfo* pAGGRESSION;
    ActorValueInfo* pAGILITY;
    ActorValueInfo* pAIM_STABILITY;
    ActorValueInfo* pALCHEMY;
    ActorValueInfo* pANIMATION_MULT;
    ActorValueInfo* pARMOR_PERKS;
    ActorValueInfo* pASSISTANCE;
    ActorValueInfo* pATTACK_DAMAGE_MULT;
    ActorValueInfo* pBLINDNESS;
    ActorValueInfo* pBLOCK;
    ActorValueInfo* pBLOODY_MESS;
    ActorValueInfo* pBOW_SPEED_BONUS;
    ActorValueInfo* pBOW_STAGGER_BONUS;
    ActorValueInfo* pBRAIN_CONDITION;
    ActorValueInfo* pCARRY_WEIGHT;
    ActorValueInfo* pCHARISMA;
    ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
    ActorValueInfo* pCONFIDENCE;
    ActorValueInfo* pCRITICAL_CHANCE;
    ActorValueInfo* pDAMAGE_RESISTANCE;
    ActorValueInfo* pDEAFNESS;
    ActorValueInfo* pENCHANTING;
    ActorValueInfo* pENDURANCE;
    ActorValueInfo* pENDURANCE_CONDITION;
    ActorValueInfo* pEXPERIENCE;
    ActorValueInfo* pHEALTH;
    ActorValueInfo* pHEAL_RATE_MULT;
};

ActorValue* BSTSingletonImplicit_QInstance();  // BSTSingletonImplicit<ActorValue>::QInstance

// ActorValue::QHEAL_RATE_MULT  // src: PDB 1.10.155
const ActorValueInfo* ActorValue_QHEAL_RATE_MULT()
{
    return BSTSingletonImplicit_QInstance()->pHEAL_RATE_MULT;
}
}   // namespace f4m_140dfc350

// @f4 0x140dfc370
// ActorValue::QRADS_RATE_MULT   actorvalue.h:280
namespace f4m_140dfc380 {
extern const uint64_t* BSTSingletonImplicit_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot2C0() {
    return BSTSingletonImplicit_QInstance()[88];
}
}   // namespace f4m_140dfc380

// @f4 0x140dfc390
// ActorValue::QRAD_HEALTH_MAX   actorvalue.h:248
namespace f4m_140dfc3a0 {
extern const uint64_t* BSTSingletonImplicit_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot1C8() {
    return BSTSingletonImplicit_QInstance()[57];
}
}   // namespace f4m_140dfc3a0

// @f4 0x140dfc3b0
// ActorValue::QRESTORE_FATIGUE_RATE   actorvalue.h:281
namespace f4m_140dfc3c0 {
extern const uint64_t* BSTSingletonImplicit_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot2C8() {
    return BSTSingletonImplicit_QInstance()[89];
}
}   // namespace f4m_140dfc3c0

// @f4 0x140dfc3d0
// ActorValue::QRESTORE_RADS_RATE   actorvalue.h:279
namespace f4m_140dfc3e0 {
extern const uint64_t* BSTSingletonImplicit_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot2B8() {
    return BSTSingletonImplicit_QInstance()[87];
}
}   // namespace f4m_140dfc3e0

// @f4 0x140dfc400
// BSTEventSource<DragonSoulGained::Event>::RegisterSink   bstevent.h:131
namespace f4m_140dfc410 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140dfc410

// @f4 0x140dfc5b0
// BSTArray<BSTEventSink<DragonSoulGained::Event> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140dfc5c0 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140dfc5c0

// @f4 0x140dfc690
// BSTEventSource<DragonSoulGained::Event>::UnregisterSink   bstevent.h:166
namespace f4m_140dfc6a0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140dfc6a0

// @f4 0x142aa69c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aa69d0 {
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
}   // namespace f4m_142aa69d0

// @f4 0x142aa69f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aa6a00 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aa6a00

// @f4 0x142aa6a00
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstscattertable.h:163
namespace f4m_142aa6a10 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142aa6a10()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142aa6a10

// @f4 0x142aa6a50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aa6a60 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aa6a60

// @f4 0x142aa6a60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aa6a70 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aa6a70

// @f4 0x142aa6a70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142aa6a80 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aa6a80

// @f4 0x142aa6a80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aa6a90 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142aa6a90

// @f4 0x142aa6a90
// BSAttachTechniques::`dynamic initializer for 'AttachTechniqueM''   bsattachtechniques.h:86
namespace f4m_142aa6aa0 {
void BSAttachTechniques_destroy_AttachTechniqueM();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void BSAttachTechniques_init_AttachTechniqueM()
{
    atexit_f(BSAttachTechniques_destroy_AttachTechniqueM);
}
}   // namespace f4m_142aa6aa0

// @f4 0x142aa6aa0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aa6ab0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aa6ab0

// @f4 0x142aa6ac0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aa6ad0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aa6ad0

// @f4 0x142aa6ae0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aa6af0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aa6af0

// @f4 0x142aa6b50
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aa6b60 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aa6b60

// @f4 0x142aa6b70
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aa6b80 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aa6b80

// @f4 0x142aa6b90
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142aa6ba0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142aa6ba0

// @f4 0x142aa6bb0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aa6bc0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aa6bc0

// @f4 0x142aa6bd0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aa6be0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aa6be0

// @f4 0x142aa6bf0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aa6c00 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ac6f94;
extern float DAT_145ac6f98;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ac6f94 = fBS2HkScaleSC_f;
	DAT_145ac6f98 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aa6c00

// @f4 0x142aa6c20
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aa6c30 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ac6f84;
extern float DAT_145ac6f88;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ac6f84 = fHk2BSScaleSC;
	DAT_145ac6f88 = fHk2BSScaleSC;
}
}   // namespace f4m_142aa6c30

// @f4 0x142bde7b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bde7c0 {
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
void DestroyNiPtrArray_142bde7c0() {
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
}   // namespace f4m_142bde7c0

// @f4 0x142bde810
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bde820 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bde820

// @f4 0x142bde820
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bde830 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bde830

// @f4 0x142bde830
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bde840 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bde840

// @f4 0x142bde840
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bde850 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bde850

// @f4 0x142bde850
// BSAttachTechniques::`dynamic atexit destructor for 'AttachTechniqueM''
namespace f4m_142bde860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143794518;
void BSTScatterTableBase_dtor(void *object);

void BSAttachTechniques_destroy_AttachTechniqueM() { BSTScatterTableBase_dtor(&DAT_143794518); }
}   // namespace f4m_142bde860

// @f4 0x142bde8a0
// `DragonSoulGained::`anonymous namespace'::QEventSource'::`2'::`dynamic atexit destructor for 'evtSource''
namespace f4m_142bde8b0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ac6fd8;
extern ElementArray DAT_145ac6fc0;
extern ElementArray DAT_145ac6fa8;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void QEventSource_2_destroy_evtSource() {
    DestroyArray(&DAT_145ac6fd8);
    DestroyArray(&DAT_145ac6fc0);
    DestroyArray(&DAT_145ac6fa8);
}
}   // namespace f4m_142bde8b0
