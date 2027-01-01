#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x141f95c80
// hknpVehicleDefaultAnalogDriverInput::calcBrakeInput   hknpvehicledefaultanalogdriverinput.cpp:58
namespace f4m_141f95c90 {
struct FlagHolder_141f95c90
{
    uint8_t unk00[0x118];
    uint8_t flag118;            
};

struct FlagHolder2_141f95c90
{
    uint8_t unk00[0x1C];
    uint8_t flag1C;             
};

struct ValueHolder_141f95c90
{
    uint8_t unk00[0x14];
    float value14;              
};

extern uint32_t DAT_142c49190;

float hknpVehicleDefaultAnalogDriverInput_calcBrakeInput(FlagHolder2_141f95c90* a, void* unused, FlagHolder_141f95c90* b, ValueHolder_141f95c90* c)
{
    float result;
    if (b->flag118 != 0 && a->flag1C != 0)
        result = -c->value14;
    else
        result = c->value14;

    if (result < 0.0f)
        result = 0.0f;

    return result;
}
}   // namespace f4m_141f95c90

// @f4 0x141f96010
// hknpVehicleDefaultAnalogDriverInput::calcSteeringInput   hknpvehicledefaultanalogdriverinput.cpp:75
namespace f4m_141f96020 {
// src: PC_PDB_2019 0x141f96020
// hknpVehicleDefaultAnalogDriverInput::calcSteeringInput

struct hknpVehicleInstance;

struct hknpVehicleDriverInputAnalogStatus
{
    void* m_vtable;
    void* m_referenceCount;
    float m_positionX;     // 0x10
    float m_positionY;     // 0x14
};

struct hknpVehicleDefaultAnalogDriverInput
{
    struct FilteredDriverInputOutput;

    void* m_vtable;
    void* m_referenceCount;
    float m_slopeChangePointX;  // 0x10
    float m_initialSlope;       // 0x14
    float m_deadZone;           // 0x18

    float calcSteeringInput(float deltaTime, const hknpVehicleInstance* vehicle,
                            const hknpVehicleDriverInputAnalogStatus* deviceStatus,
                            FilteredDriverInputOutput& filteredOut) const;
};

float hknpVehicleDefaultAnalogDriverInput::calcSteeringInput(float deltaTime, const hknpVehicleInstance* vehicle,
                                                             const hknpVehicleDriverInputAnalogStatus* deviceStatus,
                                                             FilteredDriverInputOutput& filteredOut) const
{
    float position = deviceStatus->m_positionX;
    float result = 0.0f;
    float absPosition = hkMath::fabs(position);

    if (absPosition >= m_deadZone)
    {
        float sign = position > 0.0f ? 1.0f : -1.0f;

        if (absPosition < m_slopeChangePointX)
        {
            return (absPosition - m_deadZone) * m_initialSlope * sign;
        }
        else
        {
            float deadToChange = m_slopeChangePointX - m_deadZone;
            float valueAtChange = deadToChange * m_initialSlope;
            float secondSlope = (1.0f - valueAtChange) / (1.0f - m_deadZone - deadToChange);
            return (secondSlope * (absPosition - m_slopeChangePointX) + valueAtChange) * sign;
        }
    }
    return result;
}
}   // namespace f4m_141f96020
