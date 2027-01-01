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
