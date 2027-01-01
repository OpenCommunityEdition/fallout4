#include "f4_common.h"
#include <intrin.h>

// @f4 0x14123d9c0
// CombatAIFormulas::CalcCastOffensiveConcentrationMagicCastTime   combataiformulas_magic.cpp:76
namespace f4m_14123d9d0 {
struct Actor;
struct MagicItem;

extern float DAT_143721ed8;
extern float DAT_143721ef0;

float CombatAIFormulas_CalcModifiedOffensiveMult(Actor* apActor, MagicItem const* apMagic);
float BSRandom_Float(float lo, float hi);
float LerpByFactor(float a, float b, float t);

// src: PC_PDB_2019 0x14123d9d0
struct CombatAIFormulas {
    static float CalcCastOffensiveConcentrationMagicCastTime(Actor* apActor, MagicItem const* apMagic);
};

float CombatAIFormulas::CalcCastOffensiveConcentrationMagicCastTime(Actor* apActor, MagicItem const* apMagic)
{
    float base = CombatAIFormulas_CalcModifiedOffensiveMult(apActor, apMagic);
    float lerped = LerpByFactor(base, DAT_143721ed8, DAT_143721ef0);
    float rnd = BSRandom_Float(DAT_143721ed8, lerped);
    void const* const* vtable = *reinterpret_cast<void const* const* const*>(apMagic);
    float extra = reinterpret_cast<float (*)(void const*)>(vtable[120])(apMagic);
    return rnd + extra;
}
}   // namespace f4m_14123d9d0

// @f4 0x14123da20
// CombatAIFormulas::CalcCastOffensiveConcentrationMagicWaitTime   combataiformulas_magic.cpp:88
namespace f4m_14123da30 {
extern float DAT_143721f08;
extern float DAT_143721f20;

float CombatAIFormulas_CalcModifiedOffensiveMult();
float LerpByFactor(float a, float b, float factor);
float BSRandom_Float(float a, float b);

struct AnimData_14123da30 {
    void* vtable;
};

struct VTable_14123da30 {
    void* unk00[0x3c0 / 8];
    float (*getFloat)(AnimData_14123da30* obj);
};

float CombatAIFormulas_CalcCastOffensiveConcentrationMagicWaitTime(float unused, AnimData_14123da30* anim)
{
    float start = CombatAIFormulas_CalcModifiedOffensiveMult();
    float blended = LerpByFactor(start, DAT_143721f20, DAT_143721f08);
    float target = BSRandom_Float(DAT_143721f08, blended);
    VTable_14123da30* vtable = (VTable_14123da30*)anim->vtable;
    float current = vtable->getFloat(anim);
    float diff = target - current;
    if (diff > DAT_143721f08)
        return diff;
    return DAT_143721f08;
}
}   // namespace f4m_14123da30

// @f4 0x14123da90
// CombatAIFormulas::CalcRestorePercentage   combataiformulas_magic.cpp:101
namespace f4m_14123daa0 {
// src: PC_PDB_2019 0x14123daa0
// CombatAIFormulas::CalcRestorePercentage

struct Actor;
struct ActorValueInfo;

// Minimal view of the actor-value singleton: only the field this function reads.
struct ActorValueSingleton {
    char reserved[0xd8];
    const ActorValueInfo* currentValue;
};

extern "C" {
    float CombatAIFormulas_CalcDefensiveMult(Actor* apActor, const ActorValueInfo* apActorValue);
    ActorValueSingleton* BSTSingletonImplicit_QInstance(void);
    float CombatAIFormulas_Interpolate(float a, float b, float c);
    extern float DAT_143722028;
    extern float DAT_143722040;
}

float CombatAIFormulas_CalcRestorePercentage(Actor* apActor, const ActorValueInfo* apActorValue)
{
    float defensiveMult = CombatAIFormulas_CalcDefensiveMult(apActor, apActorValue);
    ActorValueSingleton* values = BSTSingletonImplicit_QInstance();
    if (values->currentValue == apActorValue) {
        return CombatAIFormulas_Interpolate(defensiveMult, DAT_143722028, DAT_143722040);
    }
    return 0.0f;
}
}   // namespace f4m_14123daa0

// @f4 0x14123daf0
// CombatAIFormulas::CalcRestoreRestrictTime   combataiformulas_magic.cpp:115
namespace f4m_14123db00 {
char* BSTSingletonImplicit_QInstance();
extern float DAT_143722058;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float CombatAIFormulas_CalcRestoreRestrictTime(char* arg0)
{
    char* result1 = BSTSingletonImplicit_QInstance();
    char* value2 = *reinterpret_cast<char**>((result1 + 0xD8));
    if (value2 == arg0) {
        float value3 = DAT_143722058;
        return value3;
    }
    return 0.0f;
}
}   // namespace f4m_14123db00

// @f4 0x14123dc40
// <lambda_983eea82e688d12f44674424816a91aa>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14123dc50 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_983eea82_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123dc50

// @f4 0x14123ddf0
// <lambda_7d922c54b7d37600b5bd54444085277f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14123de00 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14123de00 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14123de00 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14123de00* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry14123de00* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_7d922c54_op_call(void* context, Entry14123de00** item)
{
    EntryManager14123de00* manager = DAT_1458cd0a0;
    Entry14123de00* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14123de00
