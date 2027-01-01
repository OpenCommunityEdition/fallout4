#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x14256a310
// MovementArbitrationVectorAdd::Arbitrate   movementarbitrationvectoradd.cpp:37
namespace f4m_14256a320 {
// src: PDB 1.10.155
struct __declspec(align(16)) NiPoint3A
{
    float x;
    float y;
    float z;
};

// src: PDB 1.10.155
struct __declspec(align(16)) MovementVector
{
    NiPoint3A EulerAngles;
    float fSpeed;
};

// src: PDB 1.10.155
struct WeightedModifier
{
    float fWeight;
    MovementVector Value;
};

// src: PDB 1.10.155
struct WeightedModifierVisitorVtbl
{
    void* Destructor;
    bool (*GetFirst)(void* aVisitor, WeightedModifier* aModifier);
    bool (*GetNext)(void* aVisitor, WeightedModifier* aModifier);
};

// src: PDB 1.10.155
struct WeightedModifierVisitor
{
    WeightedModifierVisitorVtbl* vtable;
};

// src: PDB 1.10.155
struct MovementArbitrationVectorAdd
{
    bool Arbitrate(WeightedModifierVisitor* aVisitor, MovementVector* aRetValue);
};

extern "C"
{
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern const float DAT_142c49190;
float atan2f_f(float aY, float aX);
void MovementUtils_ComputeDirectionFromEulerAngles(const NiPoint3A* aEulerAngles, NiPoint3A* aDirection);
bool MovementArbitrationMaxWeight_DoArbitrate(WeightedModifierVisitor* aVisitor, MovementVector* aRetValue);
}

bool MovementArbitrationVectorAdd::Arbitrate(WeightedModifierVisitor* aVisitor, MovementVector* aRetValue)
{
    NiPoint3A direction;
    WeightedModifier modifier;

    float z = DAT_145c08da8;
    modifier.fWeight = 0.0f;
    modifier.Value.fSpeed = 0.0f;
    modifier.Value.EulerAngles.z = z;
    float x = NiPoint3_ZERO;
    float y = DAT_145c08da4;
    modifier.Value.EulerAngles.y = y;
    modifier.Value.EulerAngles.x = x;

    if (aVisitor->vtable->GetFirst(aVisitor, &modifier))
    {
        do
        {
            if (modifier.fWeight != 0.0f)
            {
                float dx, dy, dz;
                if (modifier.Value.fSpeed > 0.0f)
                {
                    MovementUtils_ComputeDirectionFromEulerAngles(&modifier.Value.EulerAngles, &direction);
                    dx = direction.x * modifier.Value.fSpeed;
                    dy = direction.y * modifier.Value.fSpeed;
                    dz = direction.z * modifier.Value.fSpeed;
                }
                else
                {
                    dx = NiPoint3_ZERO;
                    dy = DAT_145c08da4;
                    dz = DAT_145c08da8;
                }
                direction.z = dz;
                direction.y = dy;
                direction.x = dx;
                x += dx;
                y += dy;
                z += dz;
            }
        } while (aVisitor->vtable->GetNext(aVisitor, &modifier));
    }

    if (x == NiPoint3_ZERO && y == DAT_145c08da4 && z == DAT_145c08da8)
        return MovementArbitrationMaxWeight_DoArbitrate(aVisitor, aRetValue);

    float horizontal = x * x;
    horizontal += y * y;
    float pitch = atan2f_f(z, sqrtf(horizontal));
    aRetValue->EulerAngles.y = 0.0f;
    aRetValue->EulerAngles.x = -pitch;
    aRetValue->EulerAngles.z = atan2f_f(x, y);
    aRetValue->fSpeed = sqrtf(z * z + horizontal);
    return true;
}
}   // namespace f4m_14256a320
