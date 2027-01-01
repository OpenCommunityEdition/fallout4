#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417bf7a0
// hkpConstraintDataUtils::convertToPowered   hkpconstraintdatautils.cpp:43
namespace f4m_1417bf7b0 {
class hkOstream
{
public:
    virtual ~hkOstream();
    hkOstream& operator<<(const char* text);

    char reserved[0x18];
};

class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buf, int bufSize);
    virtual ~hkErrStream();
};

extern const char DAT_142dc6c90[];
void hkError_messageWarning(int id, const char* description, const char* file, int line);

class hkBool
{
public:
    hkBool(bool b) : m_bool(b) {}
    char m_bool;
};

struct hkpConstraintRuntime;

class hkpConstraintMotor;

class hkpConstraintData
{
public:
    virtual ~hkpConstraintData();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual int getType() const;
};

class hkpLimitedHingeConstraintData : public hkpConstraintData
{
public:
    void setMotor(hkpConstraintMotor* motor);
    void setMotorEnabled(hkpConstraintRuntime* runtime, hkBool enabled);
};

class hkpRagdollConstraintData : public hkpConstraintData
{
public:
    void setTwistMotor(hkpConstraintMotor* motor);
    void setPlaneMotor(hkpConstraintMotor* motor);
    void setConeMotor(hkpConstraintMotor* motor);
    void setMotorsEnabled(hkpConstraintRuntime* runtime, hkBool enabled);
};

namespace hkpConstraintDataUtils
{
void convertToPowered(hkpConstraintData* data, hkpConstraintMotor* motor, hkBool enableMotors);
}

// src: PC_PDB_2019 0x1417bf7b0
void hkpConstraintDataUtils::convertToPowered(hkpConstraintData* data, hkpConstraintMotor* motor, hkBool enableMotors)
{
    switch (data->getType())
    {
    case 2:
    {
        hkpLimitedHingeConstraintData* hinge = static_cast<hkpLimitedHingeConstraintData*>(data);
        hinge->setMotor(motor);
        hinge->setMotorEnabled(0, enableMotors);
        return;
    }
    case 7:
    {
        hkpRagdollConstraintData* ragdoll = static_cast<hkpRagdollConstraintData*>(data);
        ragdoll->setTwistMotor(motor);
        ragdoll->setPlaneMotor(motor);
        ragdoll->setConeMotor(motor);
        ragdoll->setMotorsEnabled(0, enableMotors);
        return;
    }
    default:
    {
        char assertBuf[0x200];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << DAT_142dc6c90;
        hkError_messageWarning(0xabba1b34, assertBuf, "Data\\hkpConstraintDataUtils.cpp", 0x42);
        return;
    }
    }
}
}   // namespace f4m_1417bf7b0

// @f4 0x1417bf8b0
// hkpConstraintDataUtils::createLimited   hkpconstraintdatautils.cpp:73
namespace f4m_1417bf8c0 {
class hkpConstraintData : public hkReferencedObject {
public:
  virtual int getType() const;
  hkUlong m_userData;
};
struct hkpSetLocalTransformsConstraintAtom {
  hkUint16 m_type;
  hkTransformf m_transformA, m_transformB;
};
struct hkpSetLocalRotationsConstraintAtom {
  hkUint16 m_type;
  hkRotationf m_rotationA, m_rotationB;
};
struct hkpTwistLimitConstraintAtom {
  hkUint16 m_type;
  hkUint8 m_isEnabled, m_twistAxis, m_refAxis;
  float m_minAngle, m_maxAngle, m_angularLimitsTauFactor;
  hkUint8 m_padding[12];
};
struct hkpConeLimitConstraintAtom {
  hkUint16 m_type;
  hkUint8 m_isEnabled, m_twistAxisInA, m_refAxisInB, m_angleMeasurementMode, m_memOffsetToAngleOffset;
  float m_minAngle, m_maxAngle, m_angularLimitsTauFactor;
  hkUint8 m_padding[12];
};
struct hkpAngLimitConstraintAtom {
  hkUint16 m_type;
  hkUint8 m_isEnabled, m_limitAxis;
  float m_minAngle, m_maxAngle, m_angularLimitsTauFactor;
};
struct hkp2dAngConstraintAtom {
  hkUint16 m_type;
  hkUint8 m_freeRotationAxis, m_padding[12];
};
class hkpLimitedHingeConstraintData : public hkpConstraintData {
public:
  hkpSetLocalTransformsConstraintAtom m_transforms;
  char m_stabilizationMotorAndFriction[72];
  hkpAngLimitConstraintAtom m_angLimit;
  hkp2dAngConstraintAtom m_2dAng;
};
class hkpRagdollConstraintData : public hkpConstraintData {
public:
  hkpSetLocalTransformsConstraintAtom m_transforms;
  char m_stabilizationMotorsAndFriction[128];
  hkpTwistLimitConstraintAtom m_twistLimit;
  hkpConeLimitConstraintAtom m_coneLimit, m_planesLimit;
};
class hkpHingeLimitsData : public hkpConstraintData {
public:
  hkpHingeLimitsData();
  hkpSetLocalRotationsConstraintAtom m_rotations;
  hkpAngLimitConstraintAtom m_angLimit;
  hkp2dAngConstraintAtom m_2dAng;
};
class hkpRagdollLimitsData : public hkpConstraintData {
public:
  hkpRagdollLimitsData();
  void setConeLimitStabilization(hkBool);
  hkpSetLocalRotationsConstraintAtom m_rotations;
  hkpTwistLimitConstraintAtom m_twistLimit;
  hkpConeLimitConstraintAtom m_coneLimit, m_planesLimit;
};
extern void hkReferencedObject_addReference(const hkReferencedObject *);
extern int hkError_messageWarning(int,const char*,const char*,int);
extern const char DAT_142dc6cf0[];
namespace hkpConstraintDataUtils {
// src: PC_PDB_2019 0x1417bf8c0
hkpConstraintData *createLimited(const hkpConstraintData *data) {
  hkpConstraintData *result = 0;
  switch (data->getType()) {
  case 2: {
    const hkpLimitedHingeConstraintData *hinge = static_cast<const hkpLimitedHingeConstraintData*>(data);
    hkpHingeLimitsData *limits = new hkpHingeLimitsData;
    limits->m_rotations.m_rotationA = hinge->m_transforms.m_transformA.getRotation();
    limits->m_rotations.m_rotationB = hinge->m_transforms.m_transformB.getRotation();
    limits->m_angLimit = hinge->m_angLimit;
    limits->m_2dAng = hinge->m_2dAng;
    result=limits;
    break;
  }
  case 7: {
    const hkpRagdollConstraintData *ragdoll = static_cast<const hkpRagdollConstraintData*>(data);
    hkpRagdollLimitsData *limits = new hkpRagdollLimitsData;
    limits->m_rotations.m_rotationA = ragdoll->m_transforms.m_transformA.getRotation();
    limits->m_rotations.m_rotationB = ragdoll->m_transforms.m_transformB.getRotation();
    limits->m_twistLimit = ragdoll->m_twistLimit;
    limits->m_planesLimit = ragdoll->m_planesLimit;
    limits->m_coneLimit = ragdoll->m_coneLimit;
    limits->setConeLimitStabilization(ragdoll->m_coneLimit.m_memOffsetToAngleOffset != 0);
    result=limits;
    break;
  }
  case 18: case 19:
    hkReferencedObject_addReference(result);
    return 0;
  default: {
    char assertBuf[512];
    hkErrStream ostr(assertBuf,sizeof(assertBuf));
    ostr << DAT_142dc6cf0;
    hkError_messageWarning(0xabbad7da,assertBuf,"Data\\hkpConstraintDataUtils.cpp",123);
    return 0;
  }
  }
  return result;
}
}
}   // namespace f4m_1417bf8c0

// @f4 0x1417bfd00
// hkpConstraintDataUtils::getConstraintMotors   hkpconstraintdatautils.cpp:197
namespace f4m_1417bfd10 {
class hkpConstraintMotor;

class hkpConstraintData : public hkReferencedObject {
public:
    enum ConstraintType {
        CONSTRAINT_TYPE_LIMITEDHINGE = 2,
        CONSTRAINT_TYPE_RAGDOLL = 7
    };

    virtual int getType() const = 0;

protected:
    hkUlong m_userData;
};

struct hkpConstraintAtom {
    hkUint16 m_type;
};

struct hkpSetLocalTransformsConstraintAtom : hkpConstraintAtom {
    hkTransformf m_transformA;
    hkTransformf m_transformB;
};

struct hkpSetupStabilizationAtom : hkpConstraintAtom {
    hkBool m_enabled;
    hkReal m_maxLinearImpulse;
    hkReal m_maxAngularImpulse;
    hkReal m_maxAngle;
};

struct hkpAngMotorConstraintAtom : hkpConstraintAtom {
    hkBool m_isEnabled;
    hkUint8 m_motorAxis;
    hkInt16 m_initializedOffset;
    hkInt16 m_previousTargetAngleOffset;
    hkInt16 m_correspondingAngLimitSolverResultOffset;
    hkReal m_targetAngle;
    hkpConstraintMotor* m_motor;
};

class hkpLimitedHingeConstraintData : public hkpConstraintData {
public:
    __forceinline hkpConstraintMotor* getMotor() const { return m_atoms.m_angMotor.m_motor; }

private:
    struct Atoms {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpSetupStabilizationAtom m_setupStabilization;
        hkpAngMotorConstraintAtom m_angMotor;
    };
    Atoms m_atoms;
};

class hkpRagdollConstraintData : public hkpConstraintData {
public:
    hkpConstraintMotor* getPlaneMotor() const;
};

extern hkpConstraintMotor* hkpRagdollConstraintData_getConeMotor(const hkpRagdollConstraintData*); // Cone motor getter.
extern hkpConstraintMotor* hkpRagdollConstraintData_getPlaneMotor(const hkpRagdollConstraintData*); // Twist motor getter.
extern int hkError_messageWarning(int id, const char* message, const char* file, int line);

namespace hkpConstraintDataUtils {
// src: PC_PDB_2019 0x1417bfd10
hkResult getConstraintMotors(const hkpConstraintData* constraint, hkpConstraintMotor*& firstMotor,
                             hkpConstraintMotor*& secondMotor, hkpConstraintMotor*& thirdMotor)
{
    switch (constraint->getType()) {
    case hkpConstraintData::CONSTRAINT_TYPE_LIMITEDHINGE:
        firstMotor = static_cast<const hkpLimitedHingeConstraintData*>(constraint)->getMotor();
        secondMotor = 0;
        thirdMotor = 0;
        break;
    case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL: {
        const hkpRagdollConstraintData* ragdoll = static_cast<const hkpRagdollConstraintData*>(constraint);
        firstMotor = ragdoll->getPlaneMotor();
        secondMotor = hkpRagdollConstraintData_getConeMotor(ragdoll);
        thirdMotor = hkpRagdollConstraintData_getPlaneMotor(ragdoll);
        break;
    }
    default: {
        firstMotor = secondMotor = thirdMotor = 0;
        {
            char message[512];
            hkErrStream stream(message, sizeof(message));
            stream << "This type of constraint does not have motors";
            hkError_messageWarning(static_cast<int>(0xabbae233u), message, "Data\\hkpConstraintDataUtils.cpp", 222);
        }
        return HK_FAILURE;
    }
    }
    return HK_SUCCESS;
}
}
}   // namespace f4m_1417bfd10

// @f4 0x1417c1690
// hkpConstraintDataUtils_copyAtoms<hkpHingeLimitsData>   hkpconstraintdatautils.cpp:918
namespace f4m_1417c16a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" void hkString_memCpy(void* dst, const void* src, int nbytes);

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

struct hkMemoryRouter {
    unsigned char pad[0x58];
    hkMemoryAllocator* m_heap;
};

class hkpHingeLimitsData {
public:
    unsigned char pad[0x20];
    unsigned char m_atoms[0x90];

    void* operator new(size_t nbytes) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        return router->m_heap->blockAlloc(static_cast<int>(nbytes));
    }

    hkpHingeLimitsData();
};

template <typename T>
T* hkpConstraintDataUtils_copyAtoms(const T* data);

// src: PC_PDB_2019 0x1417c16a0
template <>
hkpHingeLimitsData* hkpConstraintDataUtils_copyAtoms<hkpHingeLimitsData>(const hkpHingeLimitsData* data) {
    hkpHingeLimitsData* newData = new hkpHingeLimitsData();
    hkString_memCpy(newData->m_atoms, data->m_atoms, sizeof(newData->m_atoms));
    return newData;
}
}   // namespace f4m_1417c16a0
