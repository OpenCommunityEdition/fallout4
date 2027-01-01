#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <atomic>
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <stddef.h>
#include <stdint.h>
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <new>
#include <string.h>
#include <ctype.h>
#include "BSScrapArray.h"
#include "Actor.h"
#include "BSFixedString.h"

// @f4 0x140c4e180
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c4e190 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c4e190

// @f4 0x140c4e1d0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c4e1e0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c4e1e0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c4e1e0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c4e1e0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c4e1e0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140c4e1e0** item)
{
    EntryManager140c4e1e0* manager = DAT_1458cd0a0;
    Entry140c4e1e0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c4e1e0

// @f4 0x140c4e540
// ActiveEffect::~ActiveEffect   activeeffect.cpp:177
namespace f4m_140c4e550 {
// The base of intrusively reference-counted scene objects.  src: modding community
class NiRefObject {
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();

    void DecRefCount() throw()
    {
        long count = _InterlockedDecrement(&refCount);
        if (IsZero(count)) {
            DeleteThis();
        }
    }

    // Whether a reference count has run out.
    static bool IsZero(const long& count) throw() { return count == 0; }

    volatile long refCount;
};

// A counted reference to a scene object.  src: modding community
template <class Type>
class NiPointer {
public:
    ~NiPointer() throw()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    Type* object;
};

// A handle to a playing sound.
struct SoundHandle {
    bool BSSoundHandle_IsValid() const throw();
    void BSSoundHandle_Stop() throw();
    void BSSoundHandle_Release(bool flag) throw();

    uint64_t unk00;
    uint64_t unk08;
};

struct EffectList;
void ActiveEffectReferenceEffectController_dtor(EffectList* list) throw();

// The member at 0x10, destroyed by ActiveEffectReferenceEffectController_dtor.
struct EffectList {
    ~EffectList() throw() { ActiveEffectReferenceEffectController_dtor(this); }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct EffectSource {
    bool TESForm_IsCreated() throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct PlayerState {
    // Whether bit 1 of the flags at 0x360 is set.
    bool HasFlag1() const { return (flags >> 1) & 1; }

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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint32_t flags;
};

extern PlayerState* pSaveLoadGame;

struct SourceTracker {
    void BGSCreatedObjectManager_DecrementRef(EffectSource* source) throw();
};

extern SourceTracker* DAT_1458d0788;

// A magic effect that is active on a target.  src: RTTI
class ActiveEffect {
public:
    virtual ~ActiveEffect() throw();

    void ActiveEffect_StopHitEffects() throw();

    uint64_t unk08;
    EffectList unk10;
    SoundHandle sound;
    NiPointer<NiRefObject> unk40;
    EffectSource* source;
    uint64_t unk50;
    void* unk58;
};

// src: RTTI (the vtable this destructor installs)
ActiveEffect::~ActiveEffect() throw()
{
    if (unk58) {
        ActiveEffect_StopHitEffects();
    }
    if (sound.BSSoundHandle_IsValid()) {
        sound.BSSoundHandle_Stop();
        sound.BSSoundHandle_Release(true);
    }
    if (source && source->formType == 0x30 && source->TESForm_IsCreated()) {
        if (!(pSaveLoadGame && pSaveLoadGame->HasFlag1())) {
            DAT_1458d0788->BGSCreatedObjectManager_DecrementRef(source);
        }
    }
}
}   // namespace f4m_140c4e550

// @f4 0x140c4e600
// ActiveEffect::StopHitEffects   activeeffect.cpp:1032
namespace f4m_140c4e610 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

class Unknown140c4e610Item;

// One node of a singly linked list; the head node is allocated too.
struct Unknown140c4e610Node {
    Unknown140c4e610Item* item;
    Unknown140c4e610Node* next;
};

void BSSimpleList_dtor(Unknown140c4e610Node* node);

inline void Unknown140c4e610Free(void* block)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(block, false);
}

inline void Unknown140c4e610Delete(Unknown140c4e610Node* node)
{
    BSSimpleList_dtor(node);
    Unknown140c4e610Free(node);
}

// Visits the items of a list.  src: RTTI (StopHitEffectsVisitor)
// The class lives in an anonymous namespace, so its vtable is referenced by address.
struct StopHitEffectsVisitor {
    typedef int (*VisitFunction)(StopHitEffectsVisitor* visitor, Unknown140c4e610Item* item);

    const void* const* vtable;
};

// StopHitEffectsVisitor vtable.
extern const void* DAT_142d2d4d0[];

inline void Unknown140c4e610Visit(Unknown140c4e610Node* node, StopHitEffectsVisitor& visitor)
{
    int result = 1;
    while (node && (node->next || node->item) && result == 1) {
        result = reinterpret_cast<StopHitEffectsVisitor::VisitFunction>(visitor.vtable[1])(&visitor, node->item);
        node = node->next;
    }
}

class Unknown140c4e610 {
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
    uint64_t unk58;
    uint64_t unk60;
    Unknown140c4e610Node* unk68;

    void ActiveEffect_StopHitEffects();
};

// Stops the hit effects of every item in the list at 0x68, then frees the list.
void Unknown140c4e610::ActiveEffect_StopHitEffects()
{
    StopHitEffectsVisitor visitor;
    visitor.vtable = DAT_142d2d4d0;
    Unknown140c4e610Visit(unk68, visitor);
    Unknown140c4e610Node* list = unk68;
    if (list) {
        if (list->next) {
            Unknown140c4e610Node* next;
            do {
                Unknown140c4e610Node* node = list->next;
                next = node->next;
                node->next = nullptr;
                if (list->next) {
                    Unknown140c4e610Delete(list->next);
                }
                list->next = next;
            } while (next);
        }
        list->item = nullptr;
        if (unk68) {
            Unknown140c4e610Delete(unk68);
        }
        unk68 = nullptr;
    }
}
}   // namespace f4m_140c4e610

// @f4 0x140c4e740
// ActiveEffect::CheckTargetActorsOnly   activeeffect.cpp:201
namespace f4m_140c4e750 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

unsigned __int64 MagicTarget_GetTargetAsActor(unsigned __int64);

unsigned char ActiveEffect_CheckTargetActorsOnly(Object* apThis)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	unsigned __int64 r0 = MagicTarget_GetTargetAsActor(v0);
	unsigned __int64 v1 = r0;
	if (v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140c4e750

// @f4 0x140c4e850
// ActiveEffect::AdjustForPerks   activeeffect.cpp:896
namespace f4m_140c4e860 {
class TESForm;
class Actor;
class MagicTarget;
class MagicItem;
class PlayerCharacter;
class EffectItem;

class BSIntrusiveRefCounted {
public:
  long refCount;
  long DecRef() throw() { return _InterlockedDecrement(&refCount); }
};
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
  virtual ~TBO_InstanceData();
};
struct BSTSmartPointerIntrusiveRefCount {
  template <class T> static void Release(T *ptr) throw() {
    if (!ptr->DecRef())
      delete ptr;
  }
};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pointer;
  ~BSTSmartPointer() throw() {
    T *old = pointer;
    if (old)
      Policy::Release(old);
  }
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData) throw();
};

class EffectSetting {
public:
  char pad[0x70];
  unsigned int uiFlags; // 0x70
  bool GetFlag(unsigned bit) const throw() { return ((uiFlags >> bit) & 1) != 0; }
};
class EffectItem {
public:
  char pad[0x10];
  EffectSetting *pEffectSetting; // 0x10
};

extern Actor *MagicTarget_GetTargetAsActor(MagicTarget *self) throw();
extern bool BGSEntryPoint_HandleEntryPoint(int arg0, Actor *arg1, ...) throw();
extern bool EffectItem_IsHostile(EffectItem *self) throw();
extern int PlayerCharacter_GetDifficultyLevel(const PlayerCharacter *self) throw();
extern void GamePlayFormulas_GetDifficultyEffectMultipliers(int aDifficulty, bool aHostile, float &arfMagnitudeMult, float &arfDurationMult) throw();
extern Actor *TESObjectREFR_pPlayerRefr;
extern PlayerCharacter *pPlayer;

class ActiveEffect {
public:
  virtual ~ActiveEffect();
  virtual void AdjustForPerks(Actor *apCaster, MagicTarget *apTarget);
  char pad08[0x48 - 8];
  MagicItem *pSpell;   // 0x48
  EffectItem *pEffect; // 0x50
  char pad58[0x7c - 0x58];
  float fDuration;  // 0x7c
  float fMagnitude; // 0x80
};

// src: PC_PDB_2019 0x140c4e860
void ActiveEffect::AdjustForPerks(Actor *apCaster, MagicTarget *apTarget) {
  Actor *ptarget = apTarget ? MagicTarget_GetTargetAsActor(apTarget) : 0;
  BGSObjectInstance spellInstance(reinterpret_cast<TESForm *>(pSpell), 0);
  BGSObjectInstance targetInstance(reinterpret_cast<TESForm *>(ptarget), 0);
  if (apCaster) {
    BGSEntryPoint_HandleEntryPoint(0x1e, apCaster, &spellInstance, &targetInstance, &fDuration);
    BGSEntryPoint_HandleEntryPoint(0x1d, apCaster, &spellInstance, &targetInstance, &fMagnitude);
  }
  if (ptarget) {
    BGSEntryPoint_HandleEntryPoint(0x2a, ptarget, &spellInstance, &fDuration);
    BGSEntryPoint_HandleEntryPoint(0x29, ptarget, &spellInstance, &fMagnitude);
    if (ptarget == TESObjectREFR_pPlayerRefr &&
        (pEffect->pEffectSetting->GetFlag(19) || pEffect->pEffectSetting->GetFlag(20))) {
      float magnitudeMult = 1.0f;
      float durationMult = 1.0f;
      PlayerCharacter *pplayer = pPlayer;
      GamePlayFormulas_GetDifficultyEffectMultipliers(PlayerCharacter_GetDifficultyLevel(pplayer), EffectItem_IsHostile(pEffect), magnitudeMult, durationMult);
      if (pEffect->pEffectSetting->GetFlag(19))
        fMagnitude *= magnitudeMult;
      if (pEffect->pEffectSetting->GetFlag(20))
        fDuration *= durationMult;
    }
  }
}
}   // namespace f4m_140c4e860

// @f4 0x140c4eb50
// ActiveEffect::GetVisualsTarget   activeeffect.cpp:1252
namespace f4m_140c4eb60 {
// Hands out a value.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void* Get() = 0;  // vtable +0x10
};

// An object with an optional part at +0x58.  src: reasoned name
struct Owner {
    char unknown000[0x58];
    Part* part;

    void* ActiveEffect_GetVisualsTarget();
};

// The part's value, or null when there is no part.
void* Owner::ActiveEffect_GetVisualsTarget()
{
    return part ? part->Get() : 0;
}
}   // namespace f4m_140c4eb60

// @f4 0x140c4eb70
// ActiveEffect::QEffectSetting   activeeffect.cpp:255
namespace f4m_140c4eb80 {
// ActiveEffect_QEffectSetting: returns the pointer at +0x10 of the object held at +0x50.
// src: reasoned (name unknown)
struct Inner_140c4eb80 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};

struct Object_140c4eb80 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    Inner_140c4eb80* inner;  // 50

    void* ActiveEffect_QEffectSetting();
};

void* Object_140c4eb80::ActiveEffect_QEffectSetting()
{
    return inner->value;
}
}   // namespace f4m_140c4eb80

// @f4 0x140c4eb80
// ActiveEffect::GetMagnitude   activeeffect.cpp:818
namespace f4m_140c4eb90 {
class MagicFormulas {
public:
    static float CalcActiveEffectMagnitude(float afMagnitude, float afTimeRemaining, float afTaperCurve, float afTaperWeight, float afTaperDuration);
};class EffectSetting {
public:
    uint8_t pad00[0x70];
    uint32_t flags;
    uint8_t pad74[0x2c];
    float taperWeight;
    uint8_t pada4[0x20];
    float taperDuration;
    float taperCurve;
    float GetTaperWeight() const { if (!(flags & 0x600)) return taperWeight; return 0.0f; }
    float GetTaperDuration() const { if (!(flags & 0x600)) return taperDuration; return 0.0f; }
    float GetTaperCurve() const { if (!(flags & 0x600)) return taperCurve; return 0.0f; }
};
class EffectItem { public: uint8_t pad00[0x10]; EffectSetting* pEffectSetting; };
class ActiveEffect {
public:
    uint8_t pad00[0x50];
    EffectItem* pEffect;
    uint8_t pad58[0x20];
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    uint32_t uiFlags;
    float GetMagnitude() const;
};
// src: PC_PDB_2019 0x140c4eb90
float ActiveEffect::GetMagnitude() const {
    if (((uint8_t)(uiFlags >> 9) & 1) != 0) return fMagnitude;
    return MagicFormulas::CalcActiveEffectMagnitude(
        fMagnitude,
        fDuration - fElapsedSeconds,
        pEffect->pEffectSetting->GetTaperCurve(),
        pEffect->pEffectSetting->GetTaperWeight(),
        pEffect->pEffectSetting->GetTaperDuration());
}
}   // namespace f4m_140c4eb90

// @f4 0x140c4ed20
// ActiveEffect::SetEnchantmentSource   activeeffect.cpp:232
namespace f4m_140c4ed30 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ActiveEffect_SetEnchantmentSource(char* arg0, char* arg1, uint8_t arg2)
{
    *reinterpret_cast<char**>((arg0 + 0x60)) = arg1;
    if (arg2 != 0) {
        *reinterpret_cast<uint32_t*>((arg0 + 0x84)) |= 0x100;
        return;
    }
    *reinterpret_cast<uint32_t*>((arg0 + 0x84)) &= 0xFFFFFEFF;
}
}   // namespace f4m_140c4ed30

// @f4 0x140c4ed50
// ActiveEffect::CheckDisplacementSpellOnTarget   activeeffect.cpp:287
namespace f4m_140c4ed60 {
struct Result_140c4ed60 {
    uint8_t unk00[0x18];    
    uint8_t counter;        
};

struct Node_140c4ed60 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual Result_140c4ed60* unk38() = 0;
};

struct Owner_140c4ed60 {
    uint8_t unk00[0x48];        
    void* unk48;                
    uint8_t unk50[0x8];         
    Node_140c4ed60* unk58;      
    uint8_t unk60[0x10];        
    void* unk70;                
};

struct Local_140c4ed60 {
    void* unk00;    
    void* unk08;    
    bool unk10;     
};

void BSTArray_ForEach(Result_140c4ed60* result, Local_140c4ed60* local);

bool ActiveEffect_CheckDisplacementSpellOnTarget(Owner_140c4ed60* owner)
{
    Node_140c4ed60* node = owner->unk58;
    if (node)
    {
        Local_140c4ed60 local;
        local.unk00 = owner->unk70;
        local.unk08 = owner->unk48;
        bool flag = false;
        local.unk10 = flag;

        Result_140c4ed60* result = node->unk38();
        if (result)
        {
            ++result->counter;
            BSTArray_ForEach(result, &local);
            --result->counter;
            flag = local.unk10;
        }
        return flag;
    }
    return false;
}
}   // namespace f4m_140c4ed60

// @f4 0x140c4edd0
// ActiveEffect::Dispel   activeeffect.cpp:240
namespace f4m_140c4ede0 {
struct ActiveEffect; // src: PDB 1.10.155

extern "C" {
char ActiveEffect_ShouldUpdate(ActiveEffect *pEffect); // src: PDB 1.10.155 (ShouldUpdate)
void ActiveEffect_UpdateEffect(ActiveEffect *pEffect, float afValue); // reasoned (UpdateEffect)
extern unsigned __int64 DAT_1458d0898;
}

struct ActiveEffect // src: PDB 1.10.155
{
    void *vtable;
    char pad8[0x7C];
    unsigned int uiFlags; // offset 0x84
};

void ActiveEffect_Dispel(ActiveEffect *pEffect, char abForceNow) // src: PDB 1.10.155 (Dispel)
{
    unsigned int uiFlags = pEffect->uiFlags;
    if (((unsigned char)((unsigned int)uiFlags >> 0x12) & 1) == 0)
    {
        uiFlags |= 0x40000;
        pEffect->uiFlags = uiFlags;
        if (abForceNow
            || *(unsigned int *)((unsigned __int64)DAT_1458d0898 + 0x1E0) > 0
            || !ActiveEffect_ShouldUpdate(pEffect))
        {
            ActiveEffect_UpdateEffect(pEffect, 0.0f);
        }
    }
}
}   // namespace f4m_140c4ede0

// @f4 0x140c4f000
// ActiveEffect::EvaluateActiveStatus   activeeffect.cpp:336
namespace f4m_140c4f010 {
class Listener_140c4f010
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10();
    virtual void OnActiveChanged(void* effect);     // 0x58
};

// src: RTTI
class AbsorbEffect
{
public:
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual void v03(); virtual void v04(); virtual void v05();
    virtual void Update();                          // 0x30
    virtual void ActiveEffect_EvaluateActiveStatus();                   // 0x38

    bool IsActive() const { return (~(flags >> 15)) & 1; }
    bool IsBit17() const { return (flags >> 17) & 1; }
    bool IsBit18() const { return (flags >> 18) & 1; }

    char pad08[0x50];
    Listener_140c4f010* listener;   // 0x58
    char pad60[0x84 - 0x60];
    uint32_t flags;                 // 0x84
    uint32_t count;                 // 0x88
};

void ActiveEffect_StopHitEffects(AbsorbEffect* effect);

void AbsorbEffect::ActiveEffect_EvaluateActiveStatus()
{
    bool wasActive = IsActive();
    Update();
    if (count)
    {
        if (!IsActive() && IsBit17() && !IsBit18())
            flags &= 0xfffcffff;
    }
    if (count == 0)
        flags |= 0x8000;
    else
        flags &= 0xffff7fff;
    if (!IsActive() && wasActive)
        ActiveEffect_StopHitEffects(this);
    else if (IsActive() && !wasActive)
        flags &= 0xfffffff1;
    if (listener)
    {
        if (IsActive() != wasActive)
            listener->OnActiveChanged(this);
    }
}
}   // namespace f4m_140c4f010

// @f4 0x140c4f0e0
// ActiveEffect::ShouldUpdate   activeeffect.cpp:1062
namespace f4m_140c4f0f0 {
// src: PC_PDB_2019 0x140c4f0f0

// Slot 103 is pure in MagicItem; SpellItem's override returns the dword at +0x110 (a type code).
class MagicItem {
public:
    virtual ~MagicItem();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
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
    virtual int VirtualSlot103() const;
};

class EffectSetting {
public:
    bool GetFlag(unsigned int uiBit) const { return ((uiFlags >> uiBit) & 1) != 0; }

    void* pUnknown000[14];  // 0x00 .. 0x6F
    unsigned int uiFlags;   // 0x70
};

class EffectItem {
public:
    float fMagnitude;               // 0x00
    unsigned int uiArea;            // 0x04
    unsigned int uiDuration;        // 0x08
    EffectSetting* pEffectSetting;  // 0x10
};

class ActiveEffect {
public:
    virtual ~ActiveEffect();

    bool ShouldUpdate() const;

    bool GetFlag(unsigned int uiBit) const { return ((uiFlags >> uiBit) & 1) != 0; }

    // The slot-103 type codes the extra checks below apply to.
    static bool IsCheckedSpellType(int iType) { return iType == 1 || iType == 4 || iType == 10; }

    unsigned int uiRefCount;          // 0x08 (BSIntrusiveRefCounted)
    void* HitEffectController[4];     // 0x10 (ActiveEffectReferenceEffectController)
    unsigned int PersistentSound[2];  // 0x30 (BSSoundHandle)
    unsigned int hCaster;             // 0x38
    void* spSourceNode;               // 0x40
    MagicItem* pSpell;                // 0x48
    EffectItem* pEffect;              // 0x50
    void* pTarget;                    // 0x58
    void* pSource;                    // 0x60
    void* pHitEffects;                // 0x68
    MagicItem* pDisplacementSpell;    // 0x70
    float fElapsedSeconds;            // 0x78
    float fDuration;                  // 0x7C
    float fMagnitude;                 // 0x80
    unsigned int uiFlags;             // 0x84
};

bool ActiveEffect::ShouldUpdate() const {
    const bool bUpdate = !GetFlag(31);
    if (bUpdate && pSpell && IsCheckedSpellType(pSpell->VirtualSlot103()) && pEffect->pEffectSetting->GetFlag(1) && GetFlag(16)) {
        if (GetFlag(7) || pDisplacementSpell || GetFlag(18) || GetFlag(6) || GetFlag(5)) {
            return true;
        }
        return false;
    }
    return bUpdate;
}
}   // namespace f4m_140c4f0f0

// @f4 0x140c4f330
// ActiveEffect::EnableAudioVisuals   activeeffect.cpp:1046
namespace f4m_140c4f340 {
// src: PC_PDB_2019 0x140c4f340
struct ActiveEffect {
    virtual void Slot0();
    char pad[0x84 - 8];
    uint32_t uiFlags;
    void SetBit(uint32_t m, bool on) { if (on) uiFlags |= m; else uiFlags &= ~m; }
    void EnableAudioVisuals(bool abOn);
};
void ActiveEffect::EnableAudioVisuals(bool abOn)
{
    SetBit(4, !abOn); SetBit(2, !abOn); SetBit(8, !abOn);
}
}   // namespace f4m_140c4f340

// @f4 0x140c4f370
// ActiveEffect::SetLoadCasting   activeeffect.cpp:1054
namespace f4m_140c4f380 {
struct Flags_140c4f380 {
    uint32_t value;
    void Set(uint32_t mask) { value |= mask; }
    void Clear(uint32_t mask) { value &= mask; }
};

struct Cls_140c4f380 {
    uint8_t unk00[0x84];
    Flags_140c4f380 flags;
};

extern "C" void ActiveEffect_SetLoadCasting(Cls_140c4f380* self, bool enable)
{
    if (enable) {
        self->flags.Set(4);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        self->flags.Set(0x10);
    } else {
        self->flags.Clear(0xfffffffb);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        self->flags.Clear(0xffffffef);
    }
}
}   // namespace f4m_140c4f380

// @f4 0x140c4f3a0
// ActiveEffect::IsCausingHealthDamage   activeeffect.cpp:1243
namespace f4m_140c4f3b0 {
class ActiveEffect;

bool ActiveEffect_IsCausingHealthDamage(const ActiveEffect*)
{
    return false;
}
}   // namespace f4m_140c4f3b0

// @f4 0x140c4f3b0
// ActiveEffect::IsCausingRadDamage   activeeffect.cpp:1247
namespace f4m_140c4f3c0 {
class ActiveEffect;

bool ActiveEffect_IsCausingRadDamage(const ActiveEffect*)
{
    return false;
}
}   // namespace f4m_140c4f3c0

// @f4 0x140c4f3c0
// ActiveEffect::SaveGame   activeeffect.cpp:640
namespace f4m_140c4f3d0 {
class BGSSaveGameBuffer;
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *, unsigned);
class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *data;
  unsigned capacity, position;
  void BGSSaveGameBuffer_SaveDataEndian(const void *source, unsigned bytes, unsigned elementSize,
                     unsigned flags);
  template <class T>
  void SaveData(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes == sizeof(T)) {
      T value = *source;
      unsigned end = position + sizeof(T);
      if (end > capacity)
        BGSSaveGameBuffer_ExpandBuffer(this, end);
      *reinterpret_cast<T *>(data + position) = value;
      position = end;
    } else {
      BGSSaveGameBuffer_SaveDataEndian(source, bytes, sizeof(T), flags);
    }
  }
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

class TESForm { char formState[32]; };
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long references;
    void DecRefCount() {
        unsigned remaining = _InterlockedDecrement(&references);
        if ((remaining & 0x3ff) == 0)
            DeleteThis();
    }
};
class Actor : public TESForm {
public:
    BSHandleRefObject handleRef;
};
class MagicTarget;
extern bool BSPointerHandleManagerInterface_GetSmartPointer(void *aHandle, void *spSmartPointerOut);
extern void BGSSaveGameBuffer_SaveFormID(BGSSaveGameBuffer *, TESForm const *, unsigned);
extern unsigned MagicTarget_GetMagicTargetFormID(MagicTarget *);
extern void BGSSaveGameBuffer_SaveFormID_2(BGSSaveGameBuffer *, unsigned, unsigned);
extern unsigned BGSSaveGameBuffer_StartVariableSizedValue(BGSSaveGameBuffer *);
extern void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer *, unsigned, unsigned);

struct ReferenceEffect {
    struct Methods {
        void *baseMethods[47];
        unsigned (*GetType)(ReferenceEffect *);
        void (*SaveGame)(ReferenceEffect *, BGSSaveFormBuffer *);
    } *methods;
};
struct EffectListIterator {
    typedef BSSimpleList<ReferenceEffect *> Node;
    Node *node;
    EffectListIterator(Node *p) : node(p) {}
    ReferenceEffect *operator*() const { return node->m_item; }
    void operator++() { node = node->m_pkNext; }
    bool operator!=(const EffectListIterator &end) const { return node != end.node; }
};
struct ActiveEffectReferenceEffectController {
    struct Methods {
        void *baseMethods[33];
        void (*SaveGame)(const ActiveEffectReferenceEffectController *, BGSSaveFormBuffer *);
    } *methods;
    char effectState[24];
};
class ActiveEffect {
    char refCount[8];
    ActiveEffectReferenceEffectController HitEffectController;
    char PersistentSound[8];
    unsigned hCaster;
    void *spSourceNode, *pSpell, *pEffect;
    MagicTarget *pTarget;
    TESForm *pSource;
    BSSimpleList<ReferenceEffect *> *pHitEffects;
    TESForm *pDisplacementSpell;
    float fElapsedSeconds, fDuration, fMagnitude;
    unsigned uiFlags, eConditionStatus;
    unsigned short usUniqueID;
    unsigned eCastingSource;
public:
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
};

// src: PC_PDB_2019 0x140c4f3d0
void ActiveEffect::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveData(&fElapsedSeconds, sizeof(float));
    apSaveGameBuffer->SaveData(&fMagnitude, sizeof(float));
    apSaveGameBuffer->SaveData(&fDuration, sizeof(float));
    unsigned uisaveFlags = uiFlags & ~0xc00u;
    apSaveGameBuffer->SaveData(&uisaveFlags, sizeof(uisaveFlags));
    unsigned handle = hCaster;
    Actor *resolved = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&handle, &resolved);
    Actor *caster = resolved;
    BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, caster, 0);
    if (caster)
        caster->handleRef.DecRefCount();
    BGSSaveGameBuffer_SaveFormID_2(apSaveGameBuffer, pTarget ? MagicTarget_GetMagicTargetFormID(pTarget) : 0, 0);
    BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, pDisplacementSpell, 0);
    BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, pSource, 0);

    unsigned count = 0;
    unsigned position = BGSSaveGameBuffer_StartVariableSizedValue(apSaveGameBuffer);
    for (EffectListIterator node(pHitEffects), end(0); node != end; ++node) {
        ReferenceEffect *effect = *node;
        if (effect) {
            unsigned char chitEffectType = static_cast<unsigned char>(effect->methods->GetType(effect));
            apSaveGameBuffer->SaveData(&chitEffectType, sizeof(chitEffectType));
            effect->methods->SaveGame(effect, apSaveGameBuffer);
            ++count;
        }
    }
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, count, position);
    apSaveGameBuffer->BGSSaveGameBuffer_SaveDataEndian(&eConditionStatus, 4, 4, 0);
    apSaveGameBuffer->SaveData(&usUniqueID, sizeof(usUniqueID));
    HitEffectController.methods->SaveGame(&HitEffectController, apSaveGameBuffer);
    apSaveGameBuffer->BGSSaveGameBuffer_SaveDataEndian(&eCastingSource, 4, 4, 0);
}
}   // namespace f4m_140c4f3d0

// @f4 0x140c4f9f0
// ActiveEffect::FinishLoadGame   activeeffect.cpp:738
namespace f4m_140c4fa00 {
class Node_140c4fa00;

struct Inner_140c4fa00
{
    uint8_t unk00[0x70];
    uint32_t flags;             
};

struct Middle_140c4fa00
{
    uint8_t unk00[0x10];
    Inner_140c4fa00* inner;     
};

struct ListEntry_140c4fa00
{
    Node_140c4fa00* node;       
    ListEntry_140c4fa00* next;  
};

class Node_140c4fa00
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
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
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190(void* arg);
};

struct Root_140c4fa00
{
    uint8_t unk00[0x50];
    Middle_140c4fa00* middle;   
    uint8_t unk58[0x10];
    ListEntry_140c4fa00* list;  
};

extern void* DAT_1458cee98;

void ActiveEffect_StartSound(Root_140c4fa00* root, void* arg);
void ProcessLists_AddTempEffect(void* manager, Node_140c4fa00* node);

void ActiveEffect_FinishLoadGame(Root_140c4fa00* root, void* arg)
{
    Inner_140c4fa00* inner = root->middle->inner;
    uint32_t flags = inner->flags;
    if ((uint8_t)(flags >> 0xc) & 1)
        ActiveEffect_StartSound(root, arg);

    for (ListEntry_140c4fa00* entry = root->list; entry != 0; entry = entry->next)
    {
        Node_140c4fa00* node = entry->node;
        if (node != 0)
        {
            node->unk190(arg);
            ProcessLists_AddTempEffect(DAT_1458cee98, node);
        }
    }
}
}   // namespace f4m_140c4fa00

// @f4 0x140c4fa70
// ActiveEffect::Revert   activeeffect.cpp:752
namespace f4m_140c4fa80 {
// src: REASONED sets the field to the observed constant.
void SetDwordAt90To4(uint32_t* fields) {
    fields[36] = 0x4;
}
}   // namespace f4m_140c4fa80

// @f4 0x140c4fa90
// ActiveEffect::SaveActiveEffect   activeeffect.cpp:760
namespace f4m_140c4faa0 {
// src: PC_PDB_2019 0x140c4faa0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumeration names, slots, bases, layouts, the save
// helpers' layering)

class TESForm;

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveData overload
// used here and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any
// other size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned char 0x140043f00; SaveSimpleData<unsigned char> 0x1400419d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned char* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned char))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned char), aiUnusuedMetaDataArg);
    }
    unsigned int GetBufferPosition() const { return iBufferPosition; }
    unsigned int StartVariableSizedValue();
    void SaveVariableSizedValue(unsigned int aiVariableValue);
    void SaveVariableSizedValue(unsigned int aiVariableValue, unsigned int aiPosition);
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

class BGSLoadFormBuffer;

// src: PDB 1.10.155 (the virtual destructor)
class TESForm
{
public:
    virtual ~TESForm();
};

namespace EffectArchetypes
{
    // src: PDB 1.10.155 (the enumeration's name; its enumerators are not needed here)
    enum ArchetypeID
    {
    };
}

// src: PDB 1.10.155 (base, the archetype in its data, QEffectArchetype; the size of the part used here)
class EffectSetting : public TESForm
{
public:
    EffectArchetypes::ArchetypeID QEffectArchetype() const { return eArchetype; }

private:
    uint8_t unknown008[0xC8];
    EffectArchetypes::ArchetypeID eArchetype;
};

// src: PDB 1.10.155 (member; the size, 0x28)
class EffectItem
{
public:
    uint8_t unknown000[0x10];
    EffectSetting* pEffectSetting;
    uint8_t unknown018[0x10];
};

// src: PDB 1.10.155 (base, GetEffectItemIndex)
class MagicItem : public TESForm
{
public:
    unsigned int GetEffectItemIndex(EffectItem* apEffect) const;
};

// src: PDB 1.10.155 (the virtual destructor, slots 1 to 10, SaveGame and LoadGame in slots 11 and 12, members,
// SaveActiveEffect; the size, 0x98)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    void SaveActiveEffect(BGSSaveFormBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown008[0x40];
    MagicItem* pSpell;
    EffectItem* pEffect;
    uint8_t unknown058[0x40];
};

// Saves the effect's spell and the index of its effect item in the spell, the effect's archetype, then the effect's
// own data behind a size reserved in front of it and filled in after it. The metadata argument is unused by these
// writes and the game's code shows no value for it: written 0.
void ActiveEffect::SaveActiveEffect(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveFormID(pSpell, 0);
    unsigned char ceffectIndex = static_cast<unsigned char>(pSpell->GetEffectItemIndex(pEffect));
    apSaveGameBuffer->SaveData(&ceffectIndex, sizeof(ceffectIndex), 0);
    apSaveGameBuffer->SaveVariableSizedValue(pEffect->pEffectSetting->QEffectArchetype());
    unsigned int sizePosition = apSaveGameBuffer->StartVariableSizedValue();
    unsigned int dataStart = apSaveGameBuffer->GetBufferPosition();
    SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveVariableSizedValue(apSaveGameBuffer->GetBufferPosition() - dataStart, sizePosition);
}
}   // namespace f4m_140c4faa0

// @f4 0x140c4fb50
// ActiveEffect::LoadActiveEffect   activeeffect.cpp:780
namespace f4m_140c4fb60 {
class Actor;
class TESBoundObject;
class TESForm {
public:
    virtual ~TESForm();
};
struct EffectSetting {
    char effectState[0xd0];
    int archetype;
};
class EffectItem {
public:
    char effectData[0x10];
    EffectSetting* pEffectSetting;
};
class MagicItem : public TESForm {
    char formState[0x90];
    struct Effects : BSTArrayHeapAllocator, BSTArrayBase {} effects;
public:
    EffectItem* GetEffectItemByIndex(unsigned index) const {
        return index < effects.size ? static_cast<EffectItem**>(effects.data)[index] : 0;
    }
};
class BGSLoadGameBuffer {
public:
    char bufferState[0x24];
    unsigned currentOffset;
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
extern bool BGSLoadGameBuffer_LoadFormID(BGSLoadGameBuffer* self, unsigned& aiFormID);
extern TESForm* TESForm_GetFormByNumericID(unsigned aiSearchID);
extern void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer* self, void* apData, unsigned auiSize, unsigned auiElementSize);
extern unsigned BGSLoadGameBuffer_LoadVariableSizedValue(BGSLoadGameBuffer* self);
class ActiveEffect {
public:
    struct Methods {
        void* effectMethods[12];
        void (*LoadGame)(ActiveEffect*, BGSLoadFormBuffer*);
    } *methods;
    static ActiveEffect* LoadActiveEffect(BGSLoadFormBuffer* apLoadGameBuffer);
};
extern ActiveEffect* ActiveEffectFactory_Activate(Actor* apCaster,int aeCastingSource,MagicItem* apSpell,EffectItem* apEffectItem,TESBoundObject* apSource,bool abWornEnchantment);
extern const char DAT_142d2d470[];
extern void SaveGameWarning(const char* format,...);

// src: PC_PDB_2019 0x140c4fb60
ActiveEffect* ActiveEffect::LoadActiveEffect(BGSLoadFormBuffer* apLoadGameBuffer) {
    unsigned formID = 0;
    BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, formID);
    MagicItem* spell = dynamic_cast<MagicItem*>(TESForm_GetFormByNumericID(formID));
    unsigned char ceffectIndex = 0;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &ceffectIndex, 1, 1);
    unsigned savedArchetype = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    EffectItem* effect = spell ? spell->GetEffectItemByIndex(ceffectIndex) : 0;
    int archetype = effect ? effect->pEffectSetting->archetype : -1;
    unsigned size = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    unsigned start = apLoadGameBuffer->currentOffset;
    ActiveEffect* result = 0;
    if (static_cast<unsigned>(archetype) == savedArchetype) {
        result = ActiveEffectFactory_Activate(0, 4, spell, effect, 0, false);
        result->methods->LoadGame(result, apLoadGameBuffer);
    }
    if (apLoadGameBuffer->currentOffset < start + size)
        apLoadGameBuffer->currentOffset = start + size;
    if (!result)
        SaveGameWarning(DAT_142d2d470, ceffectIndex, savedArchetype);
    return result;
}
}   // namespace f4m_140c4fb60

// @f4 0x140c4fca0
// ActiveEffect::IsCaster   activeeffect.cpp:811
namespace f4m_140c4fcb0 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_2(void* a, void* b);

struct RefCountBase_140c4fcb0 {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

struct RefCounted_140c4fcb0 {
    uint8_t unk00[0x20];
    RefCountBase_140c4fcb0 base;
};

extern "C" bool ActiveEffect_IsCaster(void* self, void* other)
{
    uint32_t id = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x38);
    void* result = nullptr;
    uint32_t key = id;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&key, &result);
    RefCounted_140c4fcb0* obj = static_cast<RefCounted_140c4fcb0*>(result);
    bool same = (obj == other);
    if (obj != nullptr) {
        RefCountBase_140c4fcb0* base = &obj->base;
        long prev = _InterlockedExchangeAdd(&base->refCount, -1);
        if (((prev - 1) & 0x3FF) == 0) {
            void** vtbl = base->vtable;
            reinterpret_cast<void(*)(RefCountBase_140c4fcb0*)>(vtbl[1])(base);
        }
    }
    return same;
}
}   // namespace f4m_140c4fcb0

// @f4 0x140c4fd10
// ActiveEffect::Compare   activeeffect.cpp:833
namespace f4m_140c4fd20 {
class BGSLocalizedString
{
public:
	const char*	QString() const;	// 00
private:
	const char*	pString;		// 00
};

// Effect setting flags used for sorting: bit 9 flags an effect without a duration,
// bit 10 one without a magnitude. Both sort as if they held the largest value.
class EffectSetting
{
public:
	bool	IsNoDuration() const { return (uiFlags & 0x200) != 0; }
	bool	IsNoMagnitude() const { return (uiFlags & 0x400) != 0; }

	void*		pUnk00;			// 00
	void*		pUnk08;			// 08
	void*		pUnk10;			// 10
	void*		pUnk18;			// 18
	void*		pUnk20;			// 20
	void*		pUnk28;			// 28
	void*		pUnk30;			// 30
	void*		pUnk38;			// 38
	void*		pUnk40;			// 40
	void*		pUnk48;			// 48
	void*		pUnk50;			// 50
	void*		pUnk58;			// 58
	void*		pUnk60;			// 60
	void*		pUnk68;			// 68
	unsigned int	uiFlags;		// 70
};

class EffectItem
{
public:
	void*				pUnk00;			// 00
	void*				pUnk08;			// 08
	EffectSetting*			pEffectSetting;		// 10

	const BGSLocalizedString&	GetEffectName() const;
};

class ActiveEffect
{
public:
	virtual int	Compare(ActiveEffect* apCompare);	// 00
	void*		pUnk08;			// 08
	void*		pUnk10;			// 10
	void*		pUnk18;			// 18
	void*		pUnk20;			// 20
	void*		pUnk28;			// 28
	void*		unkPersistentSound;	// 30
	void*		hCaster;		// 38
	void*		spSourceNode;		// 40
	void*		pSpell;			// 48
	EffectItem*	pEffect;		// 50
	void*		pTarget;		// 58
	void*		pSource;		// 60
	void*		pHitEffects;		// 68
	void*		pDisplacementSpell;	// 70
	float		fElapsedSeconds;	// 78
	float		fDuration;		// 7c
	float		fMagnitude;		// 80
	unsigned int	uiFlags;		// 84
	int		eConditionStatus;	// 88
	unsigned short	usUniqueID;		// 8c
	int		eCastingSource;		// 90

	float		GetMagnitude() const;
};

int BSsprintf(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

// src: PC_PDB_2019 0x140c4fd20
int ActiveEffect::Compare(ActiveEffect* apCompare)
{
	char		ucompare1[0x100];
	char		ucompare2[0x100];
	EffectItem*	pEffect;

	pEffect = this->pEffect;
	BSsprintf(ucompare2, 0x100, "%c%.30s%.1f%.1f", 'A',
		pEffect->GetEffectName().QString(),
		pEffect->pEffectSetting->IsNoMagnitude() ? 1000.0f : this->GetMagnitude(),
		pEffect->pEffectSetting->IsNoDuration() ? 1000.0f : this->fDuration);

	pEffect = apCompare->pEffect;
	BSsprintf(ucompare1, 0x100, "%c%.30s%.1f%.1f", 'A',
		pEffect->GetEffectName().QString(),
		pEffect->pEffectSetting->IsNoMagnitude() ? 1000.0f : apCompare->GetMagnitude(),
		pEffect->pEffectSetting->IsNoDuration() ? 1000.0f : apCompare->fDuration);

	return _stricmp(ucompare2, ucompare1);
}
}   // namespace f4m_140c4fd20

// @f4 0x140c4fe70
// ActiveEffect::ForEachHitEffect   activeeffect.cpp:937
namespace f4m_140c4fe80 {
class ReferenceEffect;

class ActiveEffect
{
public:
    class HitEffectVisitor
    {
    public:
        virtual ~HitEffectVisitor();
        virtual int Visit(ReferenceEffect* apEffect);
    };

    void ForEachHitEffect(HitEffectVisitor& arVisitor);

    char pad0[0x68];
    BSSimpleList<ReferenceEffect*>* pHitEffects;
};

// src: PC_PDB_2019 0x140c4fe80
void ActiveEffect::ForEachHitEffect(HitEffectVisitor& arVisitor)
{
    int result = 1;
    for (BSSimpleList<ReferenceEffect*>* node = pHitEffects; node && (node->m_pkNext || node->m_item) && result == 1; node = node->m_pkNext)
        result = arVisitor.Visit(node->m_item);
}
}   // namespace f4m_140c4fe80

// @f4 0x140c4fed0
// ActiveEffect::InRange   activeeffect.cpp:979
namespace f4m_140c4fee0 {
class Actor;
class EffectItem;
class HandleManager;
class MagicItem;
class MagicTarget;
class NiNode;

// src: PC_PDB_2019 ActiveEffect layout
class BSIntrusiveRefCounted {
    uint32_t refCount;
};

// src: PC_PDB_2019 ActiveEffect layout
class ActiveEffectReferenceEffectController {
    // The controller is embedded. Its internals are unused here.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
};

// src: modding community
class BSSoundHandle {
    uint32_t soundID;
    uint32_t : 32;
};

// src: PC_PDB_2019 GetSmartPointer declaration
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>& handle,
                                NiPointer<T>& pointer) throw();
};

// src: RTTI and modding community
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & kReferenceCountMask) == 0)
            DeleteThis();
    }

private:
    enum { kReferenceCountMask = 0x3ff };
    volatile long refCount;
};

// src: modding community and the position member access
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // Partial layout. Only the inherited reference count and position are used.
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
    __m128 position;
};

// src: PC_PDB_2019 Actor layout
class Actor : public TESObjectREFR {};

// src: PC_PDB_2019 callee declaration
class EffectItem {
public:
    int GetArea() const;
};

// src: PC_PDB_2019 callee declaration
class MagicTarget {
public:
    Actor* GetTargetAsActor();
};

extern const float DAT_14372d328;

// src: PC_PDB_2019 ActiveEffect layout
class ActiveEffect : public BSIntrusiveRefCounted {
public:
    virtual ~ActiveEffect();
    bool InRange(Actor* apCasterOverride) const;

private:
    // src: reasoned accessors for effect range and participants
    int GetArea() const { return pEffect ? pEffect->GetArea() : 0; }
    Actor* GetTargetActor() const { return pTarget ? pTarget->GetTargetAsActor() : nullptr; }

    Actor* ResolveCaster(Actor* caster) const
    {
        if (!caster) {
            NiPointer<Actor> spcaster;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                decltype(hCaster)(hCaster), spcaster);
            caster = spcaster.get();
        }
        return caster;
    }

    static bool ContainsTarget(Actor* caster, Actor* target, int area)
    {
        if (!target || !caster || (area <= 0 && target != caster))
            return false;

        const float range = static_cast<float>(area) * DAT_14372d328;
        __m128 displacement = _mm_sub_ps(caster->position, target->position);
        displacement = _mm_mul_ps(displacement, displacement);
        __m128 yz = _mm_shuffle_ps(displacement, displacement, _MM_SHUFFLE(2, 1, 2, 1));
        displacement = _mm_add_ss(displacement, yz);
        yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
        displacement = _mm_add_ss(displacement, yz);
        return range * range >= _mm_cvtss_f32(displacement);
    }

    ActiveEffectReferenceEffectController HitEffectController;
    BSSoundHandle PersistentSound;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hCaster;
    NiPointer<NiNode> spSourceNode;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
};

// src: PC_PDB_2019 0x140c4fee0
bool ActiveEffect::InRange(Actor* apCasterOverride) const
{
    return ContainsTarget(ResolveCaster(apCasterOverride), GetTargetActor(), GetArea());
}
}   // namespace f4m_140c4fee0

// @f4 0x140c4ffc0
// ActiveEffect::ShouldDispelOnDeath   activeeffect.cpp:1161
namespace f4m_140c4ffd0 {
// src: reasoned (effect setting data; flag bit 28 at 0x70)
struct EffectSetting_140c4ffd0
{
    bool IsDetrimental() const { return (flags >> 28) & 1; }

    uint8_t  unk00[0x70];
    uint32_t flags; // 0x70
};

// src: reasoned
struct EffectItem_140c4ffd0
{
    uint8_t                  unk00[0x10];
    EffectSetting_140c4ffd0* setting; // 0x10
};

// src: RTTI
class AbsorbEffect
{
public:
    bool ActiveEffect_ShouldDispelOnDeath() const;

    uint8_t               unk00[0x50];
    EffectItem_140c4ffd0* effect; // 0x50
};

// Virtual slot 19: whether the effect is beneficial (setting flag bit 28 clear).
bool AbsorbEffect::ActiveEffect_ShouldDispelOnDeath() const
{
    return !effect->setting->IsDetrimental();
}
}   // namespace f4m_140c4ffd0

// @f4 0x140c4ffe0
// ActiveEffect::GetAllowMultipleCastingSourceStacking   activeeffect.cpp:1168
namespace f4m_140c4fff0 {
class ActiveEffect;

bool ActiveEffect_GetAllowMultipleCastingSourceStacking(const ActiveEffect*)
{
    return false;
}
}   // namespace f4m_140c4fff0

// @f4 0x140c4fff0
// ActiveEffect::SetExplosionLocation   activeeffect.cpp:1237
namespace f4m_140c50000 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ActiveEffect_SetExplosionLocation(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x10)))[30]((arg0 + 0x10));
}
}   // namespace f4m_140c50000

// @f4 0x140c50010
// ActiveEffect::ClearTarget   activeeffect.cpp:156
namespace f4m_140c50020 {
void ActiveEffect_StopHitEffects();
extern char* DAT_1458cf080;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ActiveEffect_ClearTarget(char* arg0)
{
    char* value1 = DAT_1458cf080;
    uint8_t value2 = *reinterpret_cast<uint8_t*>((value1 + 0x100D));
    if (value2 == 0) {
        ActiveEffect_StopHitEffects();
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x58));
        if (value4 != 0) {
            char* value5 = *reinterpret_cast<char**>(arg0);
            (*reinterpret_cast<void (***)(char*)>(arg0))[21](arg0);
            *reinterpret_cast<char**>((arg0 + 0x58)) = 0;
        }
    }
}
}   // namespace f4m_140c50020

// @f4 0x140c50060
// ActiveEffect::ClearTargetImpl   activeeffect.cpp:173
namespace f4m_140c50070 {
class ActiveEffect;

// src: RTTI (slot 21 of ActiveEffect's vtable, shared with 16 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ActiveEffect_ClearTargetImpl(ActiveEffect* object)
{
}
}   // namespace f4m_140c50070

// @f4 0x140c50140
// ActiveEffect::CanFinish   activeeffect.cpp:967
namespace f4m_140c50150 {
// Whether the effect may finish: when none of the flag bits 0x60 is set, when bit 15 is set, or when the object at
// +0x48 passes MagicItem_IsPermanent.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// The object at +0x48 of an active effect (its type is not named by an allowed source)
class ActiveEffectObject048
{
public:
    bool MagicItem_IsPermanent() const;
};

// src: RTTI (ActiveEffect); fields are named by their offset
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    bool IsBitClear(uint32_t bit) const { return (~(unknown084 >> bit) & 1) != 0; }
    bool ActiveEffect_CanFinish() const;

    unsigned char unknown008[0x40];
    ActiveEffectObject048* unknown048;   // 048
    unsigned char unknown050[0x34];
    uint32_t unknown084;                 // 084 (flags)
};

bool ActiveEffect::ActiveEffect_CanFinish() const
{
    if (!(unknown084 & 0x60) || !IsBitClear(15) || unknown048->MagicItem_IsPermanent())
        return true;
    return false;
}
}   // namespace f4m_140c50150

// @f4 0x140c50820
// ActiveEffect::StartSound   activeeffect.cpp:576
namespace f4m_140c50830 {
class BSSoundHandle {
public:
    unsigned instance;
    bool assumeSuccess;
    unsigned char state;
    BSSoundHandle() : instance(~0u), assumeSuccess(false), state(0) {}
};
class BSISoundDescriptor {};
class BGSSoundDescriptorForm { public: char base[0x20]; BSISoundDescriptor descriptor; };
class Actor { public: BSSoundHandle PlayASound(const BGSSoundDescriptorForm &, bool); };
class MagicTarget {
public:
    struct Table { void *base[2]; TESObjectREFR *(*GetTargetStatsObject)(MagicTarget *); } *table;
};
class MagicItem {
public:
    struct Table { void *base[0x67]; int (*GetSpellType)(MagicItem *); } *table;
};
class EffectSetting { public: char base[0x70]; unsigned flags; };
class EffectItem { public: char data[0x10]; EffectSetting *pEffectSetting; };
class BSAudioManager {};
class BSAudio : public BSAudioManager {};
extern BGSSoundDescriptorForm *EffectSetting_GetSound(const EffectSetting *, int);
extern Actor *MagicTarget_GetTargetAsActor(MagicTarget *);
extern BSAudio &BSAudioManager_QInstance();
extern float BSAudioManager_GetListenerDistance(const BSAudioManager *, const NiPoint3 &);
extern bool BSAudioManager_GetSoundHandle(BSAudioManager *, BSSoundHandle &, const BSISoundDescriptor &, float, unsigned, void *);
extern bool BSSoundHandle_SetPosition(BSSoundHandle *, const NiPoint3 &);
extern bool BSSoundHandle_Play(BSSoundHandle *);
extern unsigned BSSoundHandle_IsValid(const BSSoundHandle *);
extern bool BSSoundHandle_Stop(BSSoundHandle *);
extern bool BSSoundHandle_Release(BSSoundHandle *, bool);
class ActiveEffect {
    char base[0x30];
    BSSoundHandle PersistentSound;
    unsigned hCaster;
    void *spSourceNode;
    MagicItem *pSpell;
    EffectItem *pEffect;
    MagicTarget *pTarget;
    EffectSetting *GetBaseObject() const { return pEffect->pEffectSetting; }
protected:
    void StartSound();
};

// src: PC_PDB_2019 0x140c50830
void ActiveEffect::StartSound() {
    BGSSoundDescriptorForm *sound = EffectSetting_GetSound(GetBaseObject(), 5);
    if (sound && pTarget && pSpell->table->GetSpellType(pSpell) != 4) {
        BSSoundHandle soundHandle;
        Actor *actor = MagicTarget_GetTargetAsActor(pTarget);
        bool persistent = (GetBaseObject()->flags & 0x1000) != 0;
        if (actor) {
            soundHandle = actor->PlayASound(*sound, true);
        } else if (TESObjectREFR *target = pTarget->table->GetTargetStatsObject(pTarget)) {
            const NiPoint3 &position = target->data.Location;
            float distance = BSAudioManager_GetListenerDistance(&BSAudioManager_QInstance(), position);
            BSAudioManager_GetSoundHandle(&BSAudioManager_QInstance(), soundHandle, sound->descriptor, distance, 0x10, 0);
            BSSoundHandle_SetPosition(&soundHandle, position);
            BSSoundHandle_Play(&soundHandle);
        }
        if (persistent) {
            if (BSSoundHandle_IsValid(&PersistentSound) & 0xff) {
                BSSoundHandle_Stop(&PersistentSound);
                BSSoundHandle_Release(&PersistentSound, true);
            }
            PersistentSound = soundHandle;
        }
    }
}
}   // namespace f4m_140c50830

// @f4 0x140c50980
// ActiveEffect::StartHitEffects   activeeffect.cpp:369
namespace f4m_140c50990 {
class EffectHandle {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void* GetPrimary();
    virtual void* GetSecondary();
};

class Owner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void* GetTarget();

    uint64_t unk08;
    EffectHandle handle;
};

bool PlayerCharacter_AllowHitEffects(Owner* owner);
void ActiveEffectReferenceEffectController_SetTarget(EffectHandle* handle, void* target);
void TaskQueueInterface_QueueMHEInstantiateHitEffects(void* manager, Owner* owner);
extern void* TaskQueueInterface_pInstance;

// When the handle holds something and the owner is ready, rebinds the handle to the owner's target and notifies the manager.
void ActiveEffect_StartHitEffects(Owner* owner) {
    if (owner->handle.GetPrimary() || owner->handle.GetSecondary()) {
        if (PlayerCharacter_AllowHitEffects(owner)) {
            ActiveEffectReferenceEffectController_SetTarget(&owner->handle, owner->GetTarget());
            TaskQueueInterface_QueueMHEInstantiateHitEffects(TaskQueueInterface_pInstance, owner);
        }
    }
}
}   // namespace f4m_140c50990

// @f4 0x140c50c10
// ActiveEffect::CheckCustomSkillUseConditions   activeeffect.cpp:1226
namespace f4m_140c50c20 {
class ActiveEffect;

bool ActiveEffect_CheckCustomSkillUseConditions(const ActiveEffect*)
{
    return true;
}
}   // namespace f4m_140c50c20

// @f4 0x140c50c20
// ActiveEffect::GetCustomSkillUseMagnitudeMultiplier   activeeffect.cpp:1231
namespace f4m_140c50c30 {
float ActiveEffect_GetCustomSkillUseMagnitudeMultiplier()
{
    return 1.0f;
}
}   // namespace f4m_140c50c30

// @f4 0x140c50d60
// `anonymous namespace'::ShouldDeferAudioVisual   activeeffect.cpp:394
namespace f4m_140c50d70 {
void* TESObjectREFR_Get3D(void*);

bool ShouldDeferAudioVisual_f(void* object)
{
    if (object != 0) {
        if (TESObjectREFR_Get3D(object) == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140c50d70

// @f4 0x140c50d90
// ActiveEffect::ResetMagnitude<MagicTarget::IPostCreationModification>   activeeffect.cpp:1351
namespace f4m_140c50da0 {
extern "C" float EffectItem_GetMagnitude(void* self);
extern "C" void ActiveEffect_Adjust(void* self, float a, uint32_t b);
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_2(void* a, void* b);

struct Cls_140c50da0 {
    void** vtbl;
    uint8_t unk08[0x30];
    uint32_t unk38;
    uint8_t unk3c[0x14];
    void* unk50;
    void* unk58;
    uint8_t unk60[0x20];
    float unk80;
};

struct RefCounted_140c50da0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void ActiveEffect_ResetMagnitude(Cls_140c50da0* self, float a, void* r8, void* r9)
{
    float f = EffectItem_GetMagnitude(self->unk50);
    self->unk80 = f;
    if (r9 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(r9);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[1])(r9, self);
    }
    ActiveEffect_Adjust(self, a, 0);
    void* rdi = r8;
    if (rdi == nullptr) {
        uint32_t v = self->unk38;
        void* out = nullptr;
        uint32_t key = v;
        BSPointerHandleManagerInterface_GetSmartPointer_2(&key, &out);
        rdi = out;
        if (rdi != nullptr) {
            RefCounted_140c50da0* rc = reinterpret_cast<RefCounted_140c50da0*>(reinterpret_cast<uint8_t*>(rdi) + 0x20);
            long old = _InterlockedExchangeAdd(&rc->refCount, -1);
            long val = old - 1;
            if ((val & 0x3ff) == 0) {
                void** vtbl2 = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
            }
        }
    }
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*, void*, void*)>(vtbl[1])(self, rdi, self->unk58);
    void** vtbl3 = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*, void*)>(vtbl3[2])(self, self->unk58);
}
}   // namespace f4m_140c50da0

// @f4 0x140c50e70
// <lambda_7bad845ec302cb52d17095574ea1d80d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c50e80 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_7bad845e_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140c50e80

// @f4 0x140c50ef0
// <lambda_e66890e6cea6a9cecb57ee60c79058e7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c50f00 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e66890e6_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c50f00

// @f4 0x140c50f70
// <lambda_1501d0e5ab20d21e71eb5107789668b1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c50f80 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_1501d0e5_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c50f80

// @f4 0x140c51000
// <lambda_1f7cfdda1ff8406f4d66e7060240b362>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c51010 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1f7cfdda_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c51010

// @f4 0x140c51050
// <lambda_1f7cfdda1ff8406f4d66e7060240b362>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c51060 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1f7cfdda(ManagedObject* const& object)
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
}   // namespace f4m_140c51060

// @f4 0x140c510d0
// <lambda_a1f69a2a255dc86dfe46f56aba7759b1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c510e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_a1f69a2a_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c510e0

// @f4 0x140c510f0
// <lambda_a1f69a2a255dc86dfe46f56aba7759b1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c51100 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_a1f69a2a(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c51100

// @f4 0x140c51120
// <lambda_45f838bfa29744e4fe49ea2eaff56bad>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c51130 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c51130 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c51130 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c51130* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c51130* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_45f838bf_op_call(void* context, Entry140c51130** item)
{
    EntryManager140c51130* manager = DAT_1458cd0a0;
    Entry140c51130* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c51130

// @f4 0x140c51170
// <lambda_45f838bfa29744e4fe49ea2eaff56bad>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c51180 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_45f838bf(ManagedObject* const& object)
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
}   // namespace f4m_140c51180

// @f4 0x140c511f0
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::FindAppropriateDisplaceEffect>   bstarray.h:676
namespace f4m_140c51200 {
namespace MagicSystem
{
    enum SpellType
    {
        kSpell,
        kDisease,
        kPower,
        kLesserPower,
        kAbility,
        kPoison,
        kEnchantment,
        kAlchemy
    };
}

class MagicItem
{
public:
    virtual ~MagicItem();
    virtual void Unk001(); virtual void Unk002(); virtual void Unk003(); virtual void Unk004(); virtual void Unk005(); virtual void Unk006();
    virtual void Unk007(); virtual void Unk008(); virtual void Unk009(); virtual void Unk010(); virtual void Unk011(); virtual void Unk012();
    virtual void Unk013(); virtual void Unk014(); virtual void Unk015(); virtual void Unk016(); virtual void Unk017(); virtual void Unk018();
    virtual void Unk019(); virtual void Unk020(); virtual void Unk021(); virtual void Unk022(); virtual void Unk023(); virtual void Unk024();
    virtual void Unk025(); virtual void Unk026(); virtual void Unk027(); virtual void Unk028(); virtual void Unk029(); virtual void Unk030();
    virtual void Unk031(); virtual void Unk032(); virtual void Unk033(); virtual void Unk034(); virtual void Unk035(); virtual void Unk036();
    virtual void Unk037(); virtual void Unk038(); virtual void Unk039(); virtual void Unk040(); virtual void Unk041(); virtual void Unk042();
    virtual void Unk043(); virtual void Unk044(); virtual void Unk045(); virtual void Unk046(); virtual void Unk047(); virtual void Unk048();
    virtual void Unk049(); virtual void Unk050(); virtual void Unk051(); virtual void Unk052(); virtual void Unk053(); virtual void Unk054();
    virtual void Unk055(); virtual void Unk056(); virtual void Unk057(); virtual void Unk058(); virtual void Unk059(); virtual void Unk060();
    virtual void Unk061(); virtual void Unk062(); virtual void Unk063(); virtual void Unk064(); virtual void Unk065(); virtual void Unk066();
    virtual void Unk067(); virtual void Unk068(); virtual void Unk069(); virtual void Unk070(); virtual void Unk071(); virtual void Unk072();
    virtual void Unk073(); virtual void Unk074(); virtual void Unk075(); virtual void Unk076(); virtual void Unk077(); virtual void Unk078();
    virtual void Unk079(); virtual void Unk080(); virtual void Unk081(); virtual void Unk082(); virtual void Unk083(); virtual void Unk084();
    virtual void Unk085(); virtual void Unk086(); virtual void Unk087(); virtual void Unk088(); virtual void Unk089(); virtual void Unk090();
    virtual void Unk091(); virtual void Unk092(); virtual void Unk093(); virtual void Unk094(); virtual void Unk095(); virtual void Unk096();
    virtual void Unk097(); virtual void Unk098(); virtual void Unk099(); virtual void Unk100(); virtual void Unk101(); virtual void Unk102();
    virtual MagicSystem::SpellType GetSpellType() const;
};

class AlchemyItem : public MagicItem
{
public:
    struct Data
    {
        int32_t iCostOverride;
        uint32_t uiFlags;
        MagicItem* pAddictionItem;
    };

    uint8_t baseClasses[0x1a0];
    Data data;
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    bool IsActive() const
    {
        return static_cast<uint8_t>(~(uiFlags >> 15)) & 1;
    }

    uint64_t unknown08, unknown10, unknown18, unknown20, unknown28;
    uint64_t unknown30, unknown38, unknown40;
    MagicItem* pSpell;
    uint64_t unknown50, unknown58, unknown60, unknown68, unknown70;
    uint64_t unknown78;
    uint32_t unknown80;
    uint32_t uiFlags;
};

enum ForEachResult { kStop, kContinue };

struct FindAppropriateDisplaceEffect
{
    MagicItem* spell;
    MagicItem* addiction;
    bool found;

    ForEachResult operator()(ActiveEffect* const& apEffect)
    {
        found = apEffect && apEffect->IsActive() &&
                (apEffect->pSpell == spell ||
                 (apEffect->pSpell->GetSpellType() == MagicSystem::kAlchemy &&
                  static_cast<AlchemyItem*>(apEffect->pSpell)->data.pAddictionItem == addiction));
        return found ? kStop : kContinue;
    }
};

class ActiveEffectList : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(ActiveEffect** apEntry) : entry(apEntry) {}
        ActiveEffect*& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        ActiveEffect** entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data));
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data) + size);
    }

    ForEachResult BSTArray_ForEach(FindAppropriateDisplaceEffect& arFunctor) const;
};

// src: PC_PDB_2019 0x140c51200 (BSTArray<BSTSmartPointer<ActiveEffect>>::ForEach<FindAppropriateDisplaceEffect>; placeholder name)
ForEachResult ActiveEffectList::BSTArray_ForEach(FindAppropriateDisplaceEffect& arFunctor) const
{
    ForEachResult result = kContinue;
    for (iterator it = begin(), last = end(); it != last; ++it) {
        result = arFunctor(*it);
        if (result != kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_140c51200

// @f4 0x140c512c0
// ActiveEffectList::ForEach<`anonymous namespace'::FindAppropriateDisplaceEffect>   magictarget.h:62
namespace f4m_140c512d0 {
class TESObjectREFR;

void BSTArray_ForEach(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach()
{
    unk18++;
    BSTArray_ForEach(this);
    unk18--;
}
}   // namespace f4m_140c512d0

// @f4 0x140c512e0
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::CollectUsedUniqueIDsFunctor>   bstarray.h:676
namespace f4m_140c512f0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// An effect running on a magic target.  src: PC_PDB_2019 ActiveEffect (usUniqueID at 0x8c)
class ActiveEffect {
public:
    virtual ~ActiveEffect();

    uint32_t refCount;
    void* hitEffectControllerVtable;
    void* hitEffectControllerEffect;
    void* hitEffectControllerTarget;
    void* hitEffectControllerAttach;
    void* PersistentSound;
    uint32_t hCaster;
    void* spSourceNode;
    void* pSpell;
    void* pEffect;
    void* pTarget;
    void* pSource;
    void* pHitEffects;
    void* pDisplacementSpell;
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    uint32_t uiFlags;
    uint32_t eConditionStatus;
    uint16_t usUniqueID;
};

// A reference to an ActiveEffect.  src: PC_PDB_2019 BSTSmartPointer<ActiveEffect>
struct Unknown140c512f0Ptr {
    ActiveEffect* pObject;
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown140c512f0Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140c512f0Functor {
    const void* const* vtable;
    Unknown140c512f0Allocator* allocator;
};

// The result of one visit.  src: PC_PDB_2019 BSContainer::ForEachResult
enum Unknown140c512f0Result {
    kStop = 0,
    kContinue = 1,
};

// Collects the unique ids of the effects.  src: PC_PDB_2019 (anonymous namespace)::CollectUsedUniqueIDsFunctor
struct Unknown140c512f0Collect {
    Unknown140c512f0Result operator()(const Unknown140c512f0Ptr& effect)
    {
        if (effect.pObject) {
            uint16_t id = effect.pObject->usUniqueID;
            if (id) {
                Unknown140c512f0Functor functor;
                functor.vtable = DAT_142c49db8;
                functor.allocator = &allocator;
                uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint16_t));
                functor.vtable = DAT_142c496c8;
                uint16_t* slot = static_cast<uint16_t*>(allocator.data) + index;
                if (slot) {
                    *slot = id;
                }
            }
        }
        return kContinue;
    }

    Unknown140c512f0Allocator allocator;
    BSTArrayBase base;
};

// A position in the array.
class Unknown140c512f0Iterator {
public:
    explicit Unknown140c512f0Iterator(Unknown140c512f0Ptr* item) : item(item) {}
    Unknown140c512f0Ptr*& Get() { return item; }
    Unknown140c512f0Ptr& operator*() const { return *item; }
    Unknown140c512f0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140c512f0Iterator& other) const { return item != other.item; }

    Unknown140c512f0Ptr* item;
};

// A BSTArray<BSTSmartPointer<ActiveEffect>> on the heap allocator.
class Unknown140c512f0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140c512f0Iterator begin()
    {
        Unknown140c512f0Ptr* first = nullptr;
        if (size) {
            first = static_cast<Unknown140c512f0Ptr*>(data);
        }
        return Unknown140c512f0Iterator(first);
    }
    Unknown140c512f0Iterator end()
    {
        Unknown140c512f0Ptr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140c512f0Ptr*>(data) + size;
        }
        return Unknown140c512f0Iterator(last);
    }

    // Visits every effect until the functor stops.  src: PC_PDB_2019 0x140c512f0 (BSTArray::ForEach)
    Unknown140c512f0Result BSTArray_ForEach_2(Unknown140c512f0Collect& functor);
};

Unknown140c512f0Result Unknown140c512f0Array::BSTArray_ForEach_2(Unknown140c512f0Collect& functor)
{
    Unknown140c512f0Result result = kContinue;
    for (auto& item : *this) {
        result = functor(item);
        if (result != kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140c512f0

// @f4 0x140c513b0
// ActiveEffectList::ForEach<`anonymous namespace'::CollectUsedUniqueIDsFunctor>   magictarget.h:62
namespace f4m_140c513c0 {
class TESObjectREFR;

void BSTArray_ForEach_2(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_2();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_2()
{
    unk18++;
    BSTArray_ForEach_2(this);
    unk18--;
}
}   // namespace f4m_140c513c0

// @f4 0x140c513d0
// MagicTarget::ForEachActiveEffect<`anonymous namespace'::FindAppropriateDisplaceEffect>   magictarget.h:258
namespace f4m_140c513e0 {
extern "C" void BSTArray_ForEach(void* object, void* argument);

// A reference-counted object with a byte liveness count.  src: reasoned name
struct RefCounted18
{
    void* m_pVtable;       // 0x00
    uint8_t m_auGap08[0x10];
    uint8_t m_uRefCount;   // 0x18
};

// The host's virtual getter.  src: reasoned name
struct GetterVtbl
{
    void* m_apSlots[7];
    RefCounted18* (*m_pfnGet)(void* self);
};

// The object the getter is called on.  src: reasoned name
struct GetterHost
{
    GetterVtbl* m_pVtable;  // 0x00
};

// src: reasoned name — calls the getter and applies the argument to a live result.
void MagicTarget_ForEachActiveEffect(GetterHost* self, void* argument)
{
    RefCounted18* result = self->m_pVtable->m_pfnGet(self);
    if (result)
    {
        ++result->m_uRefCount;
        BSTArray_ForEach(result, argument);
        --result->m_uRefCount;
    }
}
}   // namespace f4m_140c513e0

// @f4 0x140c51410
// MagicTarget::ForEachActiveEffect<`anonymous namespace'::CollectUsedUniqueIDsFunctor>   magictarget.h:258
namespace f4m_140c51420 {
void BSTArray_ForEach_2(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MagicTarget_ForEachActiveEffect_2(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[7](arg0);
    if (result2 != 0) {
        *reinterpret_cast<uint8_t*>((result2 + 0x18)) += 1;
        BSTArray_ForEach_2(result2, arg1);
        *reinterpret_cast<uint8_t*>((result2 + 0x18)) -= 1;
    }
}
}   // namespace f4m_140c51420

// @f4 0x140c51450
// ReplaceTagsWithText<ActiveEffectReplaceTagsFunc>   globalfunc.h:166
namespace f4m_140c51460 {
// ReplaceTagsWithText<ActiveEffectReplaceTagsFunc> (src: PC_PDB_2019 0x140c51460): copies the text into a scrap buffer, then rebuilds
// it with each <tag.member=label> replaced by what the functor gives for it ("Cap" in the member capitalizes
// the first letter of the replacement); a tag the functor does not know, and any other '<', is copied as it is.
// The body is the one of its sibling instance ReplaceTagsWithText<EffectItemReplaceTagsFunc> (0x14006da50).
// src: f4decomp symbol map (ScrapHeap::Allocate and Deallocate, MemoryManager::GetThreadScrapHeap and
//      UpdateInitState, BSStringT::Set, QLength and operator+=, ActiveEffectReplaceTagsFunc::operator())
// src: PDB 1.10.155 (MemoryManager::Instance, BSStringT's template arguments, members and member functions,
//      the parameter names)

class ScrapHeap
{
public:
    void* Allocate(size_t aSize, size_t aAlignment);
    void Deallocate(void* apMemory);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};

template <class, int> class DynamicMemoryManagementPol;
template <class, int, template <class, int> class> class BSStringT;

template <>
class BSStringT<char, -1, DynamicMemoryManagementPol>
{
public:
    bool Set(const char* apString, size_t aMaxLength);
    const char* QString() const { return pString ? pString : ""; }
    size_t QByteLength() const { return sLen == 0xFFFF ? strlen(pString) : sLen; }
    size_t QByteLengthWithNull() const { return QByteLength() + 1; }
    size_t QLength() const { return sLen == 0xFFFF ? static_cast<unsigned int>(strlen(pString)) : sLen; }
    void SetLength(size_t auiLength) { sLen = static_cast<unsigned short>(auiLength <= 0xFFFF ? auiLength : 0xFFFF); }
    void SetChar(size_t auiIndex, const char& arChar)
    {
        if (pString && auiIndex < QLength())
        {
            pString[auiIndex] = arChar;
            if (arChar == 0)
                SetLength(auiIndex);
        }
    }
    BSStringT& operator+=(const char* apString);

    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 0x140c51a50 (its operator(), defined in the game's ActiveEffect.cpp)
class ActiveEffectReplaceTagsFunc
{
public:
    const char* operator()(const char* apTag, const char* apMember, const char* apLabel);
};

template <class ReplaceFunc>
void ReplaceTagsWithText(BSString& aInOutText, ReplaceFunc& arReplaceFunc);

template <>
void ReplaceTagsWithText<ActiveEffectReplaceTagsFunc>(BSString& aInOutText, ActiveEffectReplaceTagsFunc& arReplaceFunc)
{
    if (!strchr(aInOutText.QString(), '<'))
        return;

    unsigned int uiBufferSize = static_cast<unsigned int>(aInOutText.QByteLengthWithNull());
    char* pBuffer = static_cast<char*>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiBufferSize, 8));
    strcpy_s(pBuffer, uiBufferSize, aInOutText.QString());
    aInOutText.Set("", 0);

    char* pText = pBuffer;
    char* pTagStart = strchr(pBuffer, '<');
    while (pTagStart)
    {
        bool bReplaced = false;
        char* pTagEnd = strchr(pTagStart, '>');
        if (pTagEnd)
        {
            *pTagEnd = 0;
            char* pMember = strchr(pTagStart, '.');
            if (pMember && pMember > pTagEnd)
                pMember = NULL;
            char* pLabel = strchr(pTagStart, '=');
            if (pLabel && pLabel > pTagEnd)
                pLabel = NULL;
            if (pMember)
                *pMember++ = 0;
            if (pLabel)
                *pLabel++ = 0;

            bool bCapitalize = false;
            if (pMember)
            {
                char* pCap = strstr(pMember, "Cap");
                if (pCap)
                {
                    bCapitalize = true;
                    *pCap = 0;
                }
            }

            const char* pReplacement = arReplaceFunc(pTagStart + 1, pMember, pLabel);
            if (pReplacement)
            {
                *pTagStart = 0;
                aInOutText += pText;
                unsigned int uiStart = 0;
                if (bCapitalize)
                    uiStart = static_cast<unsigned int>(aInOutText.QLength());
                aInOutText += pReplacement;
                if (bCapitalize && *pReplacement && !isupper(static_cast<unsigned char>(*pReplacement)))
                    aInOutText.SetChar(uiStart, static_cast<char>(toupper(static_cast<unsigned char>(*pReplacement))));
                pText = pTagEnd + 1;
                bReplaced = true;
            }
            else
            {
                *pTagEnd = '>';
                if (pMember)
                    pMember[-1] = '.';
                if (pLabel)
                    pLabel[-1] = '=';
            }
        }
        if (!bReplaced)
        {
            *pTagStart = 0;
            aInOutText += pText;
            aInOutText += "<";
            pText = pTagStart + 1;
        }
        pTagStart = strchr(pText, '<');
    }
    aInOutText += pText;
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pBuffer);
}
}   // namespace f4m_140c51460

// @f4 0x140c51780
// BSScrapArray<unsigned short>::BSScrapArray<unsigned short>   bsscraparray.inl:35
namespace f4m_140c51790 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<ushort>: a BSTArray<ushort, BSScrapArrayAllocator>.
class UshortScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    UshortScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
UshortScrapArray* UshortScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(uint16_t));
    return this;
}
}   // namespace f4m_140c51790

// @f4 0x140c51810
// BSTArray<unsigned short,BSScrapArrayAllocator>::BSTArray<unsigned short,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_140c51820 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<ushort, BSScrapArrayAllocator>
class UshortScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    UshortScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
UshortScrapBSTArray* UshortScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(uint16_t));
    return this;
}
}   // namespace f4m_140c51820

// @f4 0x140c518e0
// `anonymous namespace'::CollectUsedUniqueIDsFunctor::CollectUsedUniqueIDsFunctor   activeeffect.cpp:62
namespace f4m_140c518f0 {
void BSTArrayBase_ctor(char*);
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char DAT_142c49db8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* CollectUsedUniqueIDsFunctor_ctor(char* arg0)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<char**>(((arg0 + 0x18) - 0x18)) = 0;
    *reinterpret_cast<char**>(((arg0 + 0x18) - 0x10)) = 0;
    *reinterpret_cast<uint32_t*>(((arg0 + 0x18) - 0x8)) = 0;
    BSTArrayBase_ctor((arg0 + 0x18));
    out1.f0 = DAT_142c49db8;
    out1.f8 = arg0;
    BSTArrayBase_InitialReserve((arg0 + 0x18), &out1, 0x100, 2);
    return arg0;
}
}   // namespace f4m_140c518f0

// @f4 0x140c51990
// ActiveEffectReplaceTagsFunc::~ActiveEffectReplaceTagsFunc
namespace f4m_140c519a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void ActiveEffectReplaceTagsFunc_dtor(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_140c519a0

// @f4 0x140c519f0
// `anonymous namespace'::CollectUsedUniqueIDsFunctor::~CollectUsedUniqueIDsFunctor
namespace f4m_140c51a00 {
void BSScrapArrayAllocator_Deallocate(void* array);
void BSTArrayBase_dtor(void* base);

// src: REASONED; Releases the small array storage and base.
void CollectUsedUniqueIDsFunctor_dtor(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        BSScrapArrayAllocator_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x18);
}
}   // namespace f4m_140c51a00

// @f4 0x140c51a40
// ActiveEffectReplaceTagsFunc::operator()   activeeffect.cpp:1268
namespace f4m_140c51a50 {
// Replaces one tag of an active effect's description text: the magnitude
// (adjusted for negation, percentage display and difficulty), the duration
// (rounded), the area, or the value of a named global; any other tag is kept
// as it is. The result is written between the prefix and suffix and returned.

class DynamicMemoryManagementPol;

extern char DAT_142c4bb83[];

template <class CharT, int Capacity, class Policy>
class BSStringT
{
public:
    bool Set(const CharT* text, size_t length);

    const CharT* c_str() const { return data ? data : DAT_142c4bb83; }

    CharT*   data;
    uint16_t size;
    uint16_t capacity;
};

class BSString : public BSStringT<char, -1, DynamicMemoryManagementPol>
{
};

int FormatBSString(BSString* out, const char* format, ...);

class ActorValueInfo
{
public:
    uint8_t  pad000[0x16c];
    uint32_t flags;

    bool IsPercentage() const { return ((flags >> 23) & 1) != 0; }
};

class EffectSetting
{
public:
    bool ShouldNegateMagnitude(const ActorValueInfo& actorValue);

    uint8_t         pad000[0x70];
    uint32_t        flags;
    uint8_t         pad074[0x64];
    ActorValueInfo* primaryActorValue;

    bool IsDetrimental() const { return ((flags >> 1) & 1) != 0; }
    bool HidesDuration() const { return ((flags >> 9) & 1) != 0; }
    bool HidesMagnitude() const { return ((flags >> 10) & 1) != 0; }
    bool HidesArea() const { return ((flags >> 11) & 1) != 0; }
};

class Effect
{
public:
    uint32_t GetHostileFlag() const;
    bool IsHostile() const { return static_cast<uint8_t>(GetHostileFlag()) != 0; }
};

class EffectItem : public Effect
{
public:
    int GetArea() const;

    uint8_t        pad000[0x10];
    EffectSetting* setting;
};

class ActiveEffect
{
public:
    float GetMagnitude() const;

    uint8_t     pad000[0x50];
    EffectItem* effect;
    uint8_t     pad058[0x24];
    float       duration;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    uint8_t         pad000[0xd8];
    ActorValueInfo* health;
};

class Actor
{
public:
    float DifficultyLevelAdjustHealthModifier(float value);
};

struct TESForm
{
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct TESGlobal : TESForm
{
    uint8_t pad1b[0x15];
    float   value;
};

extern Actor* pPlayer;
extern char DAT_142c4e2d0[];
extern char DAT_142c4e2dc[];
extern const float DAT_142c4b7a8;
extern const float DAT_142c4b1a0;

TESForm* TESForm_GetFormByEditorID(const char* editorID);

inline float RoundToNearest(float value)
{
    int whole = static_cast<int>(value);
    return static_cast<float>(whole + (value - static_cast<float>(whole) >= DAT_142c4b1a0));
}

struct ActiveEffectReplaceTagsFunc
{
    BSString      text;
    ActiveEffect* activeEffect;
    const char*   prefix;
    const char*   suffix;

    const char* ActiveEffectReplaceTagsFunc_op_call(const char* tag, const char* unused, const char* label);
};

const char* ActiveEffectReplaceTagsFunc::ActiveEffectReplaceTagsFunc_op_call(const char* tag, const char* unused, const char* label)
{
    text.Set(DAT_142c4bb83, 0);
    if (activeEffect)
    {
        if (!_stricmp(tag, DAT_142c4e2d0))
        {
            if (!activeEffect->effect->setting->HidesMagnitude())
            {
                float magnitude = activeEffect->GetMagnitude();
                ActorValueInfo* actorValue = activeEffect->effect->setting->primaryActorValue;
                if (actorValue)
                {
                    if (activeEffect->effect->setting->ShouldNegateMagnitude(*actorValue))
                        magnitude = -magnitude;
                    if (actorValue->IsPercentage())
                        magnitude *= DAT_142c4b7a8;
                }
                if (ActorValue::QInstance().health == actorValue && activeEffect->effect->IsHostile() &&
                    !activeEffect->effect->setting->IsDetrimental())
                    magnitude = pPlayer->DifficultyLevelAdjustHealthModifier(magnitude);
                FormatBSString(&text, "%s%u%s", prefix, static_cast<uint32_t>(magnitude), suffix);
            }
        }
        else if (!_stricmp(tag, DAT_142c4e2dc))
        {
            if (!activeEffect->effect->setting->HidesDuration())
                FormatBSString(&text, "%s%u%s", prefix, static_cast<uint32_t>(RoundToNearest(activeEffect->duration)), suffix);
        }
        else if (!_stricmp(tag, "AREA"))
        {
            if (!activeEffect->effect->setting->HidesArea())
                FormatBSString(&text, "%s%d%s", prefix, activeEffect->effect->GetArea(), suffix);
        }
        else if (!_stricmp(tag, "GLOBAL"))
        {
            TESForm* form = TESForm_GetFormByEditorID(label);
            if (form && form->formType == 0xb)
                FormatBSString(&text, "%s%u%s", prefix, static_cast<uint32_t>(static_cast<TESGlobal*>(form)->value), suffix);
        }
        else
        {
            FormatBSString(&text, "%s%s%s", prefix, tag, suffix);
        }
    }
    return text.c_str();
}
}   // namespace f4m_140c51a50

// @f4 0x140c51cd0
// `anonymous namespace'::CollectUsedUniqueIDsFunctor::operator()   activeeffect.cpp:96
namespace f4m_140c51ce0 {
struct ScrapArray16_140c51ce0 : BSScrapArrayAllocator {
    BSTArrayBase base;
};
struct Source_140c51ce0 {
    char pad[0x8c];
    uint16_t value;
};

int CollectUsedUniqueIDsFunctor_op_call(ScrapArray16_140c51ce0* array, Source_140c51ce0** source) {
    Source_140c51ce0* s = *source;
    if (s) {
        uint16_t value = s->value;
        if (value) {
            uint32_t capacity = array->capacity;
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
            uint32_t index = array->base.AddUninitialized(functor, capacity, 2);
            uint16_t* slot = (uint16_t*)array->data + index;
            if (slot)
                *slot = value;
        }
    }
    return 1;
}
}   // namespace f4m_140c51ce0

// @f4 0x140c51d60
// `anonymous namespace'::FindAppropriateDisplaceEffect::operator()   activeeffect.cpp:266
namespace f4m_140c51d70 {
class Ref_140c51d70 {
public:
    virtual ~Ref_140c51d70();
    virtual void V008();
    virtual void V010();
    virtual void V018();
    virtual void V020();
    virtual void V028();
    virtual void V030();
    virtual void V038();
    virtual void V040();
    virtual void V048();
    virtual void V050();
    virtual void V058();
    virtual void V060();
    virtual void V068();
    virtual void V070();
    virtual void V078();
    virtual void V080();
    virtual void V088();
    virtual void V090();
    virtual void V098();
    virtual void V0a0();
    virtual void V0a8();
    virtual void V0b0();
    virtual void V0b8();
    virtual void V0c0();
    virtual void V0c8();
    virtual void V0d0();
    virtual void V0d8();
    virtual void V0e0();
    virtual void V0e8();
    virtual void V0f0();
    virtual void V0f8();
    virtual void V100();
    virtual void V108();
    virtual void V110();
    virtual void V118();
    virtual void V120();
    virtual void V128();
    virtual void V130();
    virtual void V138();
    virtual void V140();
    virtual void V148();
    virtual void V150();
    virtual void V158();
    virtual void V160();
    virtual void V168();
    virtual void V170();
    virtual void V178();
    virtual void V180();
    virtual void V188();
    virtual void V190();
    virtual void V198();
    virtual void V1a0();
    virtual void V1a8();
    virtual void V1b0();
    virtual void V1b8();
    virtual void V1c0();
    virtual void V1c8();
    virtual void V1d0();
    virtual void V1d8();
    virtual void V1e0();
    virtual void V1e8();
    virtual void V1f0();
    virtual void V1f8();
    virtual void V200();
    virtual void V208();
    virtual void V210();
    virtual void V218();
    virtual void V220();
    virtual void V228();
    virtual void V230();
    virtual void V238();
    virtual void V240();
    virtual void V248();
    virtual void V250();
    virtual void V258();
    virtual void V260();
    virtual void V268();
    virtual void V270();
    virtual void V278();
    virtual void V280();
    virtual void V288();
    virtual void V290();
    virtual void V298();
    virtual void V2a0();
    virtual void V2a8();
    virtual void V2b0();
    virtual void V2b8();
    virtual void V2c0();
    virtual void V2c8();
    virtual void V2d0();
    virtual void V2d8();
    virtual void V2e0();
    virtual void V2e8();
    virtual void V2f0();
    virtual void V2f8();
    virtual void V300();
    virtual void V308();
    virtual void V310();
    virtual void V318();
    virtual void V320();
    virtual void V328();
    virtual void V330();
    virtual int GetType();
    unsigned char pad08[0x1a8];
    void* pOwner;
};

struct Effect_140c51d70 {
    unsigned char pad00[0x48];
    Ref_140c51d70* pRef;
    unsigned char pad50[0x34];
    uint32_t uiFlags;
    bool IsActive() const { return (~(uiFlags >> 15) & 1) != 0; }
};

struct Matcher_140c51d70 {
    Ref_140c51d70* pTarget;
    void* pOwner;
    bool bMatched;
};

// src: PC_PDB_2019 0x140c51d70
int FindAppropriateDisplaceEffect_op_call(Matcher_140c51d70* apMatcher, Effect_140c51d70** appEffect)
{
    Effect_140c51d70* pEffect = *appEffect;
    apMatcher->bMatched = pEffect && pEffect->IsActive() &&
        (pEffect->pRef == apMatcher->pTarget ||
         (pEffect->pRef->GetType() == 7 && (*appEffect)->pRef->pOwner == apMatcher->pOwner));
    return apMatcher->bMatched ? 0 : 1;
}
}   // namespace f4m_140c51d70

// @f4 0x140c51de0
// `anonymous namespace'::StopHitEffectsVisitor::operator()   activeeffect.cpp:1022
namespace f4m_140c51df0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t StopHitEffectsVisitor_op_call(void* arg0, char* arg1)
{
    *reinterpret_cast<uint8_t*>((arg1 + 0x40)) = 0x1;
    *reinterpret_cast<char**>((arg1 + 0x30)) = 0;
    return 1;
}
}   // namespace f4m_140c51df0

// @f4 0x140c51e00
// ActiveEffect::`scalar deleting destructor'
namespace f4m_140c51e10 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ActiveEffect;

void ActiveEffect_dtor(ActiveEffect* object);  // ActiveEffect's destructor

// src: RTTI (slot 0 of ActiveEffect's vtable, .?AVActiveEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActiveEffect* object, unsigned int flags)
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
}   // namespace f4m_140c51e10

// @f4 0x140c51e60
// ActiveEffectReferenceEffectController::`scalar deleting destructor'
namespace f4m_140c51e70 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ActiveEffectReferenceEffectController;

void ActiveEffectReferenceEffectController_dtor(ActiveEffectReferenceEffectController* object);  // ActiveEffectReferenceEffectController's destructor

// src: RTTI (slot 0 of ActiveEffectReferenceEffectController's vtable, .?AVActiveEffectReferenceEffectController@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActiveEffectReferenceEffectController* object, unsigned int flags)
{
    ActiveEffectReferenceEffectController_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c51e70

// @f4 0x140c51ec0
// ActiveEffect::ForEachHitEffectVisitor::`scalar deleting destructor'
namespace f4m_140c51ed0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVForEachHitEffectVisitor@ActiveEffect@@)
class ActiveEffect {
public:
    class ForEachHitEffectVisitor {
    public:
        virtual ~ForEachHitEffectVisitor() {}
    };
};

// src: RTTI (slot 0 of ActiveEffect::ForEachHitEffectVisitor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActiveEffect::ForEachHitEffectVisitor* object, unsigned int flags)
{
    object->ActiveEffect::ForEachHitEffectVisitor::~ForEachHitEffectVisitor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c51ed0

// @f4 0x140c51f10
// `anonymous namespace'::StopHitEffectsVisitor::`scalar deleting destructor'
namespace f4m_140c51f20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVForEachHitEffectVisitor@ActiveEffect@@)
class ActiveEffect {
public:
    class ForEachHitEffectVisitor {
    public:
        virtual ~ForEachHitEffectVisitor() {}
    };
};

// src: RTTI (.?AVStopHitEffectsVisitor@?A0xfc20e86a@@; in an anonymous namespace in the original)
class StopHitEffectsVisitor : public ActiveEffect::ForEachHitEffectVisitor {
public:
    virtual ~StopHitEffectsVisitor() {}
};

// src: RTTI (slot 0 of StopHitEffectsVisitor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(StopHitEffectsVisitor* object, unsigned int flags)
{
    object->StopHitEffectsVisitor::~StopHitEffectsVisitor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c51f20

// @f4 0x140c51f60
// BSTArray<unsigned short,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_140c51f70 {
struct Object;
struct Arg1;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	unsigned short u0;
};

struct Elem2_8
{
	unsigned short u0;
};



unsigned int BSTArray_Add(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 2);
	Elem2_8* v1 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned short)apArg1->u0;
	}
	return r0;
}
}   // namespace f4m_140c51f70

// @f4 0x140c51fc0
// BSSimpleList<ReferenceEffect *>::AddHead   bssimplelist.inl:93
namespace f4m_140c51fd0 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140c51fd0

// @f4 0x140c52060
// ActiveEffect::Finish   activeeffect.h:334
namespace f4m_140c52070 {
class ActiveEffect;

// src: RTTI (slot 23 of ActiveEffect's vtable, shared with 9 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ActiveEffect_Finish(ActiveEffect* object)
{
}
}   // namespace f4m_140c52070

// @f4 0x140c52070
// ActiveEffect::FromWornEnchantment   activeeffect.h:242
namespace f4m_140c52080 {
struct Obj {
    char m_pad_0x0[0x84];
    unsigned m_value;
};

unsigned ActiveEffect_FromWornEnchantment(Obj* self) { return (self->m_value >> 8) & 1; }
}   // namespace f4m_140c52080

// @f4 0x140c52080
// MagicItem::GetEffect   magicitem.h:370
namespace f4m_140c52090 {
// MagicItem_GetEffect: entry a_index of the pointer array at +0x98, or null when a_index is not below the count at +0xA8.
// src: reasoned (name unknown)
struct Object_140c52090 {
    uint64_t unk00;  // 00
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
    void**   data;  // 98
    uint32_t capacity;  // A0
    uint32_t unkA4;  // A4
    uint32_t count;  // A8

    void* MagicItem_GetEffect(uint32_t a_index);
};

void* Object_140c52090::MagicItem_GetEffect(uint32_t a_index)
{
    return a_index < count ? data[a_index] : 0;
}
}   // namespace f4m_140c52090

// @f4 0x140c520a0
// MagicItem::GetEffect   magicitem.h:369
namespace f4m_140c520b0 {
// MagicItem_GetEffect_2: entry a_index of the pointer array at +0x98, or null when a_index is not below the count at +0xA8.
// src: reasoned (name unknown)
struct Object_140c520b0 {
    uint64_t unk00;  // 00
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
    void**   data;  // 98
    uint32_t capacity;  // A0
    uint32_t unkA4;  // A4
    uint32_t count;  // A8

    void* MagicItem_GetEffect_2(uint32_t a_index);
};

void* Object_140c520b0::MagicItem_GetEffect_2(uint32_t a_index)
{
    return a_index < count ? data[a_index] : 0;
}
}   // namespace f4m_140c520b0

// @f4 0x140c520c0
// BSSimpleList<ReferenceEffect *>::GetNext   bssimplelist.inl:86
namespace f4m_140c520d0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_GetNext(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140c520d0

// @f4 0x140c520d0
// `anonymous namespace'::CollectUsedUniqueIDsFunctor::GetUnusedID   activeeffect.cpp:67
namespace f4m_140c520e0 {
extern "C" void QuickSort(void* object);

// A sorted table of 16-bit ids with one spare slot.  src: reasoned name
struct HandleTable
{
    uint8_t m_auGap00[8];
    uint16_t* m_pIds;       // 0x08
    uint8_t m_auGap10[8];
    uint32_t m_uiCount;     // 0x18
};

// src: reasoned name — returns the first id that the table does not contain.
uint16_t CollectUsedUniqueIDsFunctor_GetUnusedID(HandleTable* self)
{
    QuickSort(self);

    uint16_t result = 0;
    uint16_t highest = 0;

    for (uint32_t i = 0; i < self->m_uiCount; ++i)
    {
        if (result != 0)
            break;

        if (self->m_pIds[i] > highest + 1)
            result = highest + 1;
        else
            highest = self->m_pIds[i];
    }

    if (result == 0 && highest < 0xffff)
        result = highest + 1;

    return result;
}
}   // namespace f4m_140c520e0

// @f4 0x140c52160
// BSTArray<unsigned short,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140c52170 {
// BSTArray_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 2-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_140c52170 {
    void BSTArray_InitialReserve(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_140c52170::BSTArray_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 2);
}
}   // namespace f4m_140c52170

// @f4 0x140c522e0
// ActiveEffect::Start   activeeffect.h:329
namespace f4m_140c522f0 {
class ActiveEffect;

// src: RTTI (slot 22 of ActiveEffect's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ActiveEffect_Start(ActiveEffect* object)
{
}
}   // namespace f4m_140c522f0

// @f4 0x140c522f0
// ActiveEffect::Update   activeeffect.h:193
namespace f4m_140c52300 {
class ActiveEffect;

// src: RTTI (slot 5 of ActiveEffect's vtable, shared with 8 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ActiveEffect_Update(ActiveEffect* object)
{
}
}   // namespace f4m_140c52300

// @f4 0x142a942a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a942b0 {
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
}   // namespace f4m_142a942b0

// @f4 0x142a942d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a942e0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a942e0

// @f4 0x142a942e0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a942f0 {
// A 3x3 rotation stored as three padded rows.
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Sets the static matrix to the identity.
void init_Identity()
{
    for (int row = 0; row < 3; ++row)
        for (int column = 0; column < 4; ++column)
            Render_Matrix3x4_Identity.entry[row][column] = 0.0f;
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142a942f0

// @f4 0x142a94330
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a94340 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a94340

// @f4 0x142a94340
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a94350 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a94350

// @f4 0x142a94350
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a94360 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a94360

// @f4 0x142a94360
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a94370 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a94370

// @f4 0x142a94370
// BSAttachTechniques::`dynamic initializer for 'AttachTechniqueM''   bsattachtechniques.h:86
namespace f4m_142a94380 {
void atexit_f(void (*)());
void BSAttachTechniques_destroy_AttachTechniqueM();

void BSAttachTechniques_init_AttachTechniqueM()
{
    atexit_f(BSAttachTechniques_destroy_AttachTechniqueM);
}
}   // namespace f4m_142a94380

// @f4 0x142a94380
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a94390 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a94390

// @f4 0x142a943a0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a943b0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a943b0

// @f4 0x142a943c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a943d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a943d0

// @f4 0x142a943d0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a943e0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a943e0

// @f4 0x142a943f0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a94400 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a94400

// @f4 0x142a94410
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a94420 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a94420

// @f4 0x142a94430
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a94440 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a94440

// @f4 0x142a94450
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a94460 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a69ef4;
extern float DAT_145a69ef8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a69ef4 = fBS2HkScaleSC_f;
	DAT_145a69ef8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a94460

// @f4 0x142a94480
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a94490 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a69ee4;
extern float DAT_145a69ee8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a69ee4 = fHk2BSScaleSC;
	DAT_145a69ee8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a94490

// @f4 0x142bd4790
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd47a0 {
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
void DestroyNiPtrArray_142bd47a0() {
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
}   // namespace f4m_142bd47a0

// @f4 0x142bd47f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd4800 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd4800

// @f4 0x142bd4800
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd4810 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd4810

// @f4 0x142bd4810
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bd4820 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd4820

// @f4 0x142bd4820
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd4830 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd4830

// @f4 0x142bd4830
// BSAttachTechniques::`dynamic atexit destructor for 'AttachTechniqueM''
namespace f4m_142bd4840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143786350;
void BSTScatterTableBase_dtor(void *object);

void BSAttachTechniques_destroy_AttachTechniqueM() { BSTScatterTableBase_dtor(&DAT_143786350); }
}   // namespace f4m_142bd4840
