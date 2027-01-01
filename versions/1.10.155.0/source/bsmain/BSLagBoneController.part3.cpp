#include "f4_common.h"
#include <float.h>
#include "NiPoint3.h"

// @f4 0x141cfe900
// BSLagBoneController::CopyMembers   bslagbonecontroller.cpp:61
namespace f4m_141cfe910 {
extern __declspec(thread) int32_t etMemContextS;
struct PhysicsCloneContext;
struct AllocationContext
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() const
    {
        etMemContextS = previous;
    }
};
struct PhysicsConstraintState
{
    uint8_t constraintData[0x28];
    float previousLimit;
    uint8_t solverData[0x1c];
    float orientation[4];
    float pivot[3];
    float lowerLimit;
    float upperLimit;
    float limitStrength;
};

extern __declspec(thread) int32_t etMemContextS;
void NiTimeController_CopyMembers(PhysicsConstraintState* source, PhysicsConstraintState* clone,
                   PhysicsCloneContext* context);

void BSLagBoneController_CopyMembers(PhysicsConstraintState* source, PhysicsConstraintState* clone,
                   PhysicsCloneContext* context)
{
    AllocationContext allocationContext;
    allocationContext.Enter(0x74);
    NiTimeController_CopyMembers(source, clone, context);

    clone->lowerLimit = source->lowerLimit;
    float upperLimit = source->upperLimit;
    if (!(upperLimit < 1.57f))
    {
        upperLimit = 1.57f;
    }
    clone->upperLimit = upperLimit;
    clone->limitStrength = source->limitStrength;
    clone->pivot[0] = source->pivot[0];
    clone->pivot[1] = source->pivot[1];
    clone->pivot[2] = source->pivot[2];
    clone->orientation[0] = source->orientation[0];
    clone->orientation[1] = source->orientation[1];
    clone->orientation[2] = source->orientation[2];
    clone->orientation[3] = source->orientation[3];
    source->previousLimit = -FLT_MAX;

    allocationContext.Leave();
}
}   // namespace f4m_141cfe910
