#include "f4_common.h"
#include <cmath>

// @f4 0x140a0da20
// HUDMenuUtils::CalculatePercentRelativeToAdjustedMaximumValue   hudactorvaluemeterbase.cpp:30
namespace f4m_140a0da30 {
class ActorValueInfo;

struct ActorValueOwner;

struct ActorValueVTable
{
    uint64_t slot00;
    float (*getActorValue)(ActorValueOwner* self, ActorValueInfo const& info);
    uint64_t slot10, slot18, slot20, slot28, slot30;
    float (*getAdjustedMaximum)(ActorValueOwner* self, int type, ActorValueInfo const& info);
};

struct ActorValueOwner
{
    ActorValueVTable* vtable;
};

struct GlobalState
{
    uint64_t pad00, pad08, pad10, pad18, pad20, pad28, pad30, pad38, pad40, pad48, pad50;
    ActorValueOwner actorValues;
};

extern "C" {
extern GlobalState* pPlayer;
extern float DAT_142c4b7a8;
extern float DAT_142c4caf0;
}

namespace HUDMenuUtils
{
float CalculatePercentRelativeToAdjustedMaximumValue(ActorValueInfo const& arInfo);
}

// src: PC_PDB_2019 0x140a0da30
float HUDMenuUtils::CalculatePercentRelativeToAdjustedMaximumValue(ActorValueInfo const& arInfo)
{
    float current = pPlayer->actorValues.vtable->getActorValue(
        &pPlayer->actorValues, arInfo);
    if (current > 0.0f)
    {
    }
    else
    {
        current = 0.0f;
    }

    ActorValueOwner* owner = &pPlayer->actorValues;
    float maximum = owner->vtable->getActorValue(owner, arInfo);
    float adjusted = owner->vtable->getAdjustedMaximum(owner, 2, arInfo);
    float range = maximum - adjusted;

    float result;
    if (range > 0.0f)
    {
        float magnitude = fabsf(range);
        if (magnitude > DAT_142c4caf0)
            result = current / range * DAT_142c4b7a8;
        else
            result = DAT_142c4b7a8;
    }
    else
    {
        result = DAT_142c4b7a8;
    }
    return result;
}
}   // namespace f4m_140a0da30
