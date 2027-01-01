#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include "Actor.h"
#include "ActorValue.h"
#include "BSIntrusiveRefCounted.h"

// @f4 0x140c5fef0
// InvisibilityEffect::Instantiate   invisibilityeffect.cpp:112
namespace f4m_140c5ff00 {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d2f8a8[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ValueModifierEffect_ctor(void* mem, void* a, void* b, void* c);
}

struct _140c5ff00_Tls {
    uint32_t prev;
    _140c5ff00_Tls(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~_140c5ff00_Tls() { etMemContextS = prev; }
};

struct _140c5ff00_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c5ff00(void* a, void* b, void* c) {
    _140c5ff00_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c5ff00_Obj* obj = (_140c5ff00_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0xa8, 0, false);
    if (obj) {
        ValueModifierEffect_ctor(obj, a, b, c);
        obj->vtbl = DAT_142d2f8a8;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c5ff00

// @f4 0x140c5ffb0
// InvisibilityEffect::FinishLoadGame   invisibilityeffect.cpp:122
namespace f4m_140c5ffc0 {
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    virtual unsigned char GetVersion();

    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
};

class BGSLoadFormData
{
public:
    Actor* GetActor();
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

namespace MagicSystem
{
    // src: PC_PDB_2019 0x14007b900
    float GetInvisibilityMaxRefraction();
    // src: PC_PDB_2019 0x14007b910
    float GetInvisibilityMinRefraction();
}

class ActiveEffect : public BSIntrusiveRefCounted
{
public:
    virtual ~ActiveEffect();
    virtual void AdjustForPerks(Actor* apCaster, MagicTarget* apTarget);
    virtual void OnAdd(MagicTarget* apTarget);
    virtual void OnRemove();
    virtual TESObjectREFR* GetVisualsTarget() const;
    virtual void Update(float afDelta);
    virtual void EvaluateConditions(float afTimeDelta, bool abForceUpdate);
    virtual void EvaluateActiveStatus(float afTimeDelta, bool abForceUpdate);
    virtual bool IsCausingHealthDamage();
    virtual bool IsCausingRadDamage();
    virtual void SetLocation(const NiPoint3& arLocation);
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

class ValueModifierEffect : public ActiveEffect
{
};

class InvisibilityEffect : public ValueModifierEffect
{
public:
    virtual void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

// Actor virtual slots not yet declared in Actor.h: SetAlpha (slot 252, +0x7e0) and SetRefraction (slot 232, +0x740).
typedef void (*ActorSetAlphaFn)(Actor*, float);
typedef void (*ActorSetRefractionFn)(Actor*, bool, float);

// Q14: separate min/max inline helpers with !(afValue >= afMin) so the lower clamp keeps `comiss xmm7, xmm6; jae` under both /O2 and /O2 /fp:fast
static inline float ClampUpperFloat(float afValue, float afMax)
{
    return afValue > afMax ? afMax : afValue;
}

static inline float ClampLowerFloat(float afValue, float afMin)
{
    return !(afValue >= afMin) ? afMin : afValue;
}

// src: PC_PDB_2019 0x140c5ffc0
void InvisibilityEffect::FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Actor* pActor = apLoadGameBuffer->GetActor();
    ActiveEffect::FinishLoadGame(apLoadGameBuffer);
    (*(ActorSetAlphaFn**)pActor)[252](pActor, 1.0f);

    ActorValueInfo* pInvisibility = ActorValue::QInstance().pINVISIBILITY;
    float fInvisibility = static_cast<ActorValueOwner*>(pActor)->GetActorValue(*pInvisibility) * 0.01f;

    float fRefraction = 0.0f;
    // Q14: clamp inside the condition so the compiler threads the 1.0f branch past the > 0.0f test and places the upper check after the tail jump
    if ((fInvisibility = ClampUpperFloat(ClampLowerFloat(fInvisibility, 0.0f), 1.0f)) > 0.0f)
    {
        float fMaxRefraction = MagicSystem::GetInvisibilityMaxRefraction();
        float fMinRefraction = MagicSystem::GetInvisibilityMinRefraction();
        fRefraction = (fMaxRefraction - fMinRefraction) * (1.0f - fInvisibility) + fMinRefraction;
    }

    (*(ActorSetRefractionFn**)pActor)[232](pActor, true, fRefraction);
}
}   // namespace f4m_140c5ffc0

// @f4 0x140c60110
// InvisibilityEffect::Start   invisibilityeffect.cpp:46
namespace f4m_140c60120 {
class ActorValueInfo;

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    char precedingValues[0x108];
    const ActorValueInfo* invisibility;  // src: STRING "Invisibility"
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
};

class Actor {
public:
    void SetAlpha(float alpha)
    {
        typedef void (*SetAlphaFn)(Actor*, float);
        reinterpret_cast<SetAlphaFn>(vtable[0x7e0 / sizeof(void*)])(this, alpha);
    }

    void SetRefraction(bool enabled, float amount)
    {
        typedef void (*SetRefractionFn)(Actor*, bool, float);
        reinterpret_cast<SetRefractionFn>(vtable[0x740 / sizeof(void*)])(this, enabled, amount);
    }

    const ActorValueOwner& GetActorValueOwner() const { return actorValues; }

private:
    const void* const* vtable;
    char beforeActorValues[0x58 - sizeof(void*)];
    ActorValueOwner actorValues;
};

class MagicTarget {
public:
    Actor* GetTargetAsActor();
};

class ActiveEffect {
protected:
    virtual void Start();

    char beforeTarget[0x58 - sizeof(void*)];
    MagicTarget* target;
};

class ValueModifierEffect : public ActiveEffect {
protected:
    virtual void Start();
};

class InvisibilityEffect : public ValueModifierEffect {
protected:
    virtual void Start();
};

namespace MagicSystem {
float GetInvisibilityMaxRefraction();
float GetInvisibilityMinRefraction();
}

// src: PC_PDB_2019 0x140c60120
void InvisibilityEffect::Start()
{
    Actor* actor = target ? target->GetTargetAsActor() : 0;
    ValueModifierEffect::Start();
    if (actor) {
        actor->SetAlpha(1.0f);
        const ActorValueInfo& invisibilityValue = *ActorValue::QInstance().invisibility;
        const float value = actor->GetActorValueOwner().GetActorValue(invisibilityValue) * 0.01f;
        float invisibility = 0.0f;
        if (value >= 0.0f) {
            invisibility = value;
            if (invisibility > 1.0f)
                invisibility = 1.0f;
        }
        const float maximum = MagicSystem::GetInvisibilityMaxRefraction();
        const float minimum = MagicSystem::GetInvisibilityMinRefraction();
        actor->SetRefraction(true, minimum + (maximum - minimum) * (1.0f - invisibility));
    }
}
}   // namespace f4m_140c60120

// @f4 0x142a963c0
// `anonymous namespace'::`dynamic initializer for 'chameleonRegistrar''   invisibilityeffect.cpp:32
namespace f4m_142a963d0 {
extern unsigned char DAT_145a6a411[];

void ActiveEffect_CheckTargetActorsOnly();
void InvisibilityEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_chameleonRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a411, 49, InvisibilityEffect_Instantiate, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace f4m_142a963d0

// @f4 0x142a96470
// `anonymous namespace'::`dynamic initializer for 'invisibilityRegistrar''   invisibilityeffect.cpp:31
namespace f4m_142a96480 {
extern unsigned char DAT_145a6a410[];

void ActiveEffect_CheckTargetActorsOnly();
void InvisibilityEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_invisibilityRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a410, 11, InvisibilityEffect_Instantiate, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace f4m_142a96480
