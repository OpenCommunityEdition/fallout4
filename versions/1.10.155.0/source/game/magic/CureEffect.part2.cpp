#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140c59070
// CureEffect::InstantiateCureDisease   cureeffect.cpp:76
namespace f4m_140c59080 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140c59080
{
    explicit ScopedMemoryContext_140c59080(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140c59080() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class Actor;
class MagicItem;
class EffectItem;

class ActiveEffect
{
public:
    ActiveEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    virtual ~ActiveEffect();

    char pad08[0x98 - 8];
};

// src: RTTI (class name)
class CureEffect : public ActiveEffect
{
public:
    CureEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
        : ActiveEffect(apCaster, apSpell, apEffect), eSpellType(1), eArchetypeID(-1) {}
    virtual ~CureEffect();

    static ActiveEffect* InstantiateCureDisease(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);

    int eSpellType;                 // 0x98
    int eArchetypeID;               // 0x9c
};

// src: PC_PDB_2019 0x140c59080
ActiveEffect* CureEffect::InstantiateCureDisease(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    ScopedMemoryContext_140c59080 scope(0x5c);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0xa0, 0, false);
    return memory ? new (memory) CureEffect(apCaster, apSpell, apEffect) : 0;
}
}   // namespace f4m_140c59080

// @f4 0x140c59150
// CureEffect::InstantiateCureParalysis   cureeffect.cpp:88
namespace f4m_140c59160 {
// Creates the active effect that cures paralysis.

// The thread's current memory context (allocations are filed under it).
extern __declspec(thread) uint32_t etMemContextS;

// Files the thread's allocations under one memory context for the life of the object.  src: reasoned name
struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) { previous = etMemContextS; etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = previous; }

    uint32_t previous;
};

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

class Actor;
class MagicItem;
class EffectItem;

// src: PC_PDB_2019 (class name)
class ActiveEffect {
public:
    // src: PC_PDB_2019 0x140c4e360
    ActiveEffect(Actor* target, MagicItem* item, EffectItem* effect);
    // src: PC_PDB_2019 0x140c4e550
    virtual ~ActiveEffect();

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
};

// src: PC_PDB_2019 (class name)
class CureEffect : public ActiveEffect {
public:
    CureEffect(Actor* target, MagicItem* item, EffectItem* effect, uint32_t cureType)
        : ActiveEffect(target, item, effect), unk98(0), cureType(cureType) {}

    // src: PC_PDB_2019 0x140c59080
    static ActiveEffect* InstantiateCureDisease(Actor* target, MagicItem* item, EffectItem* effect);
    // src: PC_PDB_2019 0x140c59160
    static ActiveEffect* InstantiateCureParalysis(Actor* target, MagicItem* item, EffectItem* effect);
    // src: PC_PDB_2019 0x140c59320
    static ActiveEffect* InstantiateCurePoison(Actor* target, MagicItem* item, EffectItem* effect);

    uint32_t unk98;
    uint32_t cureType;  // src: reasoned name
};

// src: PC_PDB_2019 0x140c59160
ActiveEffect* CureEffect::InstantiateCureParalysis(Actor* target, MagicItem* item, EffectItem* effect)
{
    ScopedMemoryContext context(0x5C);
    return new (MemoryManager::Instance().Allocate(sizeof(CureEffect), 0, false)) CureEffect(target, item, effect, 0x15);
}
}   // namespace f4m_140c59160

// @f4 0x140c59310
// CureEffect::InstantiateCurePoison   cureeffect.cpp:112
namespace f4m_140c59320 {
// Creates the active effect that cures poison.

// The thread's current memory context (allocations are filed under it).
extern __declspec(thread) uint32_t etMemContextS;

// Files the thread's allocations under one memory context for the life of the object.  src: reasoned name
struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) { previous = etMemContextS; etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = previous; }

    uint32_t previous;
};

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

class Actor;
class MagicItem;
class EffectItem;

// src: PC_PDB_2019 (class name)
class ActiveEffect {
public:
    // src: PC_PDB_2019 0x140c4e360
    ActiveEffect(Actor* target, MagicItem* item, EffectItem* effect);
    // src: PC_PDB_2019 0x140c4e550
    virtual ~ActiveEffect();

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
};

// src: PC_PDB_2019 (class name)
class CureEffect : public ActiveEffect {
public:
    CureEffect(Actor* target, MagicItem* item, EffectItem* effect, uint32_t value98, uint32_t cureType)
        : ActiveEffect(target, item, effect), unk98(value98), cureType(cureType) {}

    // src: PC_PDB_2019 0x140c59080
    static ActiveEffect* InstantiateCureDisease(Actor* target, MagicItem* item, EffectItem* effect);
    // src: PC_PDB_2019 0x140c59160
    static ActiveEffect* InstantiateCureParalysis(Actor* target, MagicItem* item, EffectItem* effect);
    // src: PC_PDB_2019 0x140c59320
    static ActiveEffect* InstantiateCurePoison(Actor* target, MagicItem* item, EffectItem* effect);

    uint32_t unk98;
    uint32_t cureType;  // src: reasoned name
};

// src: PC_PDB_2019 0x140c59320
ActiveEffect* CureEffect::InstantiateCurePoison(Actor* target, MagicItem* item, EffectItem* effect)
{
    ScopedMemoryContext context(0x5C);
    return new (MemoryManager::Instance().Allocate(sizeof(CureEffect), 0, false)) CureEffect(target, item, effect, 5, 0xFFFFFFFF);
}
}   // namespace f4m_140c59320
