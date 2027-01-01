#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <new>

// @f4 0x140f3bd40
// MovementPlannerAgentDirectControl::MovementPlannerAgentDirectControl   movementplanneragentdirectcontrol.cpp:37
namespace f4m_140f3bd50 {
class BSReadWriteLock {
public:
    BSReadWriteLock();

    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class MovementAgent {
public:
    virtual ~MovementAgent();

    void* unk08;
    void* unk10;
};

class IMovementPlannerAgent {
public:
    virtual ~IMovementPlannerAgent();
};

class MovementPlannerAgent : public MovementAgent, public IMovementPlannerAgent {
public:
    MovementPlannerAgent();
};

class IMovementQueryState {
public:
    virtual ~IMovementQueryState();
    virtual bool CanIgnoreFaceTarget() const = 0;
};

class IMovementControllerRegisterInterface;

extern NiPoint3 NiPoint3_ZERO;
extern NiPoint3 NiPoint3_INFINITY_POINT3;

struct __declspec(align(16)) MovementVector {
    MovementVector() : eType(0)
    {
        Vector.x = NiPoint3_ZERO.x;
        Vector.y = NiPoint3_ZERO.y;
        Vector.z = NiPoint3_ZERO.z;
    }

    NiPoint3 Vector;
    float unk0C;
    uint32_t eType;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
};

struct BSPathingFaceTarget {
    BSPathingFaceTarget() : eType(0)
    {
        // Q14: the reference stands in for NiPoint3's copy constructor, which the shared header does not declare yet.
        NiPoint3& point = Point;
        point.x = NiPoint3_INFINITY_POINT3.x;
        point.y = NiPoint3_INFINITY_POINT3.y;
        point.z = NiPoint3_INFINITY_POINT3.z;
        fAngle = 0.0f;
        unk14 = FLT_MAX;
        unk18 = FLT_MAX;
    }

    uint32_t eType;
    NiPoint3 Point;
    float fAngle;
    float unk14;
    float unk18;
    uint32_t unk1C;
};

class MovementPlannerAgentDirectControl : public MovementPlannerAgent, public IMovementQueryState {
public:
    MovementPlannerAgentDirectControl();
    virtual ~MovementPlannerAgentDirectControl();
    virtual bool CanIgnoreFaceTarget() const;

    IMovementControllerRegisterInterface* pRegisterInterface;
    BSReadWriteLock Lock;
    MovementVector TargetVector;
    BSPathingFaceTarget Target;
};

// src: PC_PDB_2019 0x140f3bd50
MovementPlannerAgentDirectControl::MovementPlannerAgentDirectControl()
    : pRegisterInterface(0)
{
}
}   // namespace f4m_140f3bd50
