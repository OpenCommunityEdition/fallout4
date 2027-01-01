#include "f4_common.h"
#include <cstdint>
#include <new>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x14176fd70
// hknpApiCommandProcessor::print   hknpcommands.cpp:44
namespace f4m_14176fd80 {
struct Command
{
    uint32_t header; // +0x0
    uint16_t type; // +0x4
    uint32_t id; // +0x8
};

struct MotionCommand : Command
{
    uint32_t motionId; // +0xc
};

struct AddCommand : Command
{
    int additionMode; // +0xc
    char additionFlags; // +0x10
    hkBool lastAdded; // +0x11
};

struct DetachCommand : Command
{
    int updateMode; // +0xc
};

struct TransformCommand : Command
{
    int activation; // +0xc
    hkTransformf transform; // +0x10
};

struct OrientationCommand : Command
{
    int pivot; // +0xc
    int orientationActivation; // +0x10
    hkQuaternionf orientation; // +0x20
};

struct VectorCommand : Command
{
    hkVector4f vector; // +0x10
    hkVector4f secondVector; // +0x20
};

struct ReintegrationCommand : Command
{
    float fraction; // +0xc
};

struct MassCommand : Command
{
    float massOrNegativeDensity; // +0xc
};

struct LookAheadCommand : Command
{
    float distance; // +0xc
};

struct AttachCommand : Command
{
    int compoundId; // +0xc
    int inertia; // +0x10
};

struct ShapeCommand : Command
{
    uint32_t reservedc; // +0xc
    int shape; // +0x10
};

struct PropertiesCommand : Command
{
    uint16_t propertiesId; // +0xc
};

struct MaterialCommand : Command
{
    uint16_t materialId; // +0xc
    char materialCacheBehavior; // +0xe
};

struct QualityCommand : Command
{
    char qualityId; // +0xc
    char qualityCacheBehavior; // +0xd
};

struct ToggleCommand : Command
{
    hkBool enabled; // +0xc
};

struct FilterCommand : Command
{
    uint32_t filterInfo; // +0xc
};

struct FlagsCommand : Command
{
    uint8_t enableFlags; // +0xc
    uint32_t flags; // +0x10
};

struct MaterialValueCommand : Command
{
    uint16_t targetMaterial; // +0xc
    hkHalf halfValue; // +0xe
};

hkOstream* hkOstream_op_shift_left(hkOstream*, uint32_t);
hkOstream* hkOstream_op_shift_left_2(hkOstream*, int);
hkOstream* hkOstream_op_shift_left_3(hkOstream*, hkBool);
hkOstream* hkOstream_op_shift_left_4(hkOstream*, char);
hkOstream* hkOstream_op_shift_left_5(hkOstream*, uint16_t);
hkOstream* hkOstream_op_shift_left_6(hkOstream*, float);
hkOstream* hkOstream_op_shift_left_7(hkOstream*, const hkVector4f&);
hkOstream* hkOstream_op_shift_left_8(hkOstream*, const hkTransformf&);
hkOstream* hkOstream_op_shift_left_9(hkOstream*, const hkQuaternionf&);
hkOstream* hkOstream_op_shift_left_10(hkOstream*, const char*);

class hknpApiCommandProcessor
{
public:
    void hknpApiCommandProcessor_print(const Command& command, hkOstream& stream) const;
};

void hknpApiCommandProcessor::hknpApiCommandProcessor_print(const Command& command, hkOstream& stream) const
{
    switch (command.type)
    {
    case 0:
    {
        uint32_t motion = reinterpret_cast<const MotionCommand&>(command).motionId;
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "createBody Id="), bodyId), " motionId="), motion);
        break;
    }
    case 1:
    {
        char flags = reinterpret_cast<const AddCommand&>(command).additionFlags;
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left_3(hkOstream_op_shift_left_10(hkOstream_op_shift_left_4(hkOstream_op_shift_left_10(hkOstream_op_shift_left_2(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "addBody Id="), bodyId), " additionMode="), reinterpret_cast<const AddCommand&>(command).additionMode), " additionFlags="), flags), " isLastInBatch="), reinterpret_cast<const AddCommand&>(command).lastAdded);
        break;
    }
    case 2:
    {
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "destroyBody Id="), bodyId);
        break;
    }
    case 3:
    {
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left_3(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "removeBody Id="), bodyId), " isLastInBatch="), reinterpret_cast<const ToggleCommand&>(command).enabled);
        break;
    }
    case 4:
    {
        uint32_t compound = reinterpret_cast<const AttachCommand&>(command).compoundId;
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left_2(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "atachBody Id="), bodyId), " to "), compound), " updateInertia="), reinterpret_cast<const AttachCommand&>(command).inertia);
        break;
    }
    case 5:
    {
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left_2(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "detachBody Id="), bodyId), " updateInertia="), reinterpret_cast<const DetachCommand&>(command).updateMode);
        break;
    }
    case 6:
    {
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left_2(hkOstream_op_shift_left_10(hkOstream_op_shift_left_8(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "setBodyTransform Id="), bodyId), " transform="), reinterpret_cast<const TransformCommand&>(command).transform), " activationBehavior="), reinterpret_cast<const TransformCommand&>(command).activation);
        break;
    }
    case 7:
    {
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left_2(hkOstream_op_shift_left_10(hkOstream_op_shift_left_7(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "setBodyPosition Id="), bodyId), " position="), reinterpret_cast<const VectorCommand&>(command).vector), " activationBehavior="), reinterpret_cast<const TransformCommand&>(command).activation);
        break;
    }
    case 8:
    {
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left_2(hkOstream_op_shift_left_10(hkOstream_op_shift_left_2(hkOstream_op_shift_left_10(hkOstream_op_shift_left_9(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "setBodyOrientation Id="), bodyId), " orientation="), reinterpret_cast<const OrientationCommand&>(command).orientation), " pivot="), reinterpret_cast<const OrientationCommand&>(command).pivot), " activationBehavior="), reinterpret_cast<const OrientationCommand&>(command).orientationActivation);
        break;
    }
    case 9:
    {
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left_7(hkOstream_op_shift_left_10(hkOstream_op_shift_left_7(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "setBodyVelocity Id="), bodyId), " linearVelocity="), reinterpret_cast<const VectorCommand&>(command).vector), " angularVelocity="), reinterpret_cast<const VectorCommand&>(command).secondVector);
        break;
    }
    case 10:
    {
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left_7(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "setBodyLinearVelocity Id="), bodyId), " linearVelocity="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 11:
    {
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left_7(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "setBodyAngularVelocity Id="), bodyId), " angularVelocity="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 12:
    {
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left_7(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "applyLinearImpulse Id="), bodyId), " impulse="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 13:
    {
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left_7(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "applyAngularImpulse Id="), bodyId), " impulse="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 14:
    {
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left_7(hkOstream_op_shift_left_10(hkOstream_op_shift_left_7(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "applyPointImpulse Id="), bodyId), " impulse="), reinterpret_cast<const VectorCommand&>(command).vector), " position="), reinterpret_cast<const VectorCommand&>(command).secondVector);
        break;
    }
    case 15:
    {
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left_7(hkOstream_op_shift_left_10(hkOstream_op_shift_left_7(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "setPointVelocity Id="), bodyId), " velocity="), reinterpret_cast<const VectorCommand&>(command).vector), " position="), reinterpret_cast<const VectorCommand&>(command).secondVector);
        break;
    }
    case 16:
    {
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left_6(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "reintegrateBody Id="), bodyId), " t="), reinterpret_cast<const ReintegrationCommand&>(command).fraction);
        break;
    }
    case 17:
    {
        uint32_t motion = reinterpret_cast<const MotionCommand&>(command).motionId;
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "setBodyMotion Id="), bodyId), " motionId="), motion);
        break;
    }
    case 18:
    {
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left_6(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "setBodyMass Id="), bodyId), " massOrNegativeDensity="), reinterpret_cast<const MassCommand&>(command).massOrNegativeDensity);
        break;
    }
    case 19:
    {
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left_7(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "setBodyCenterOfMass Id="), bodyId), " com="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 20:
    {
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left_2(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "setBodyShape Id="), bodyId), " shape="), reinterpret_cast<const ShapeCommand&>(command).shape);
        break;
    }
    case 21:
    {
        uint16_t properties = reinterpret_cast<const PropertiesCommand&>(command).propertiesId;
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left_5(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "setBodyMotionProperties Id="), bodyId), " propertiesId="), properties);
        break;
    }
    case 22:
    {
        uint16_t material = reinterpret_cast<const MaterialCommand&>(command).materialId;
        uint32_t bodyId = command.id;
        char behavior = reinterpret_cast<const MaterialCommand&>(command).materialCacheBehavior;
        hkOstream_op_shift_left_4(hkOstream_op_shift_left_10(hkOstream_op_shift_left_5(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "setBodyMaterial Id="), bodyId), " materialId="), material), " cacheBehavior="), behavior);
        break;
    }
    case 23:
    {
        char quality = reinterpret_cast<const QualityCommand&>(command).qualityId;
        uint32_t bodyId = command.id;
        hkOstream* out = hkOstream_op_shift_left_4(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "setBodyQuality Id="), bodyId), " qualityId="), quality);
        char behavior = reinterpret_cast<const QualityCommand&>(command).qualityCacheBehavior;
        hkOstream_op_shift_left_4(hkOstream_op_shift_left_10(out, " cacheBehavior="), behavior);
        break;
    }
    case 24:
    {
        uint32_t bodyId = command.id;
        if (static_cast<bool>(reinterpret_cast<const ToggleCommand&>(command).enabled))
            hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "activateBody Id="), bodyId);
        else
            hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "deactivateBody Id="), bodyId);
        break;
    }
    case 25:
    {
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "setBodyCollisionFilterInfo Id="), bodyId), " filterInfo="), reinterpret_cast<const FilterCommand&>(command).filterInfo);
        break;
    }
    case 26:
    {
        bool enable = reinterpret_cast<const FlagsCommand&>(command).enableFlags != 0;
        uint32_t bodyId = command.id;
        const char* action = enable ? "enable" : "disable";
        hkOstream_op_shift_left(hkOstream_op_shift_left_10(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "updateBodyFlagsCommand Id="), bodyId), action), " flags="), reinterpret_cast<const FlagsCommand&>(command).flags);
        break;
    }
    case 27:
    {
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "rebuildBodyCollisionCaches Id="), bodyId);
        break;
    }
    case 28:
    {
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "updateBodyCollisionCaches Id="), bodyId);
        break;
    }
    case 29:
    {
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left_3(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "enableBodyDeactivationCommand Id="), bodyId), "value="), reinterpret_cast<const ToggleCommand&>(command).enabled);
        break;
    }
    case 30:
    {
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left_7(hkOstream_op_shift_left_10(hkOstream_op_shift_left_6(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "setBodyCollisionLookAheadDistance Id="), bodyId), " distance="), reinterpret_cast<const LookAheadCommand&>(command).distance), " tempExpansionVelocity="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    {
        uint32_t bodyId = command.id;
        hkOstream_op_shift_left(hkOstream_op_shift_left_10(&stream, "Reserved "), bodyId);
        break;
    }
    case 40:
        hkOstream_op_shift_left_7(hkOstream_op_shift_left_10(&stream, "setGravity "), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    case 41:
    {
        float value = reinterpret_cast<const MaterialValueCommand&>(command).halfValue.getFloat32();
        uint16_t material = reinterpret_cast<const MaterialValueCommand&>(command).targetMaterial;
        hkOstream_op_shift_left_6(hkOstream_op_shift_left_10(hkOstream_op_shift_left_5(hkOstream_op_shift_left_10(&stream, "setMaterialFriction Id="), material), " dynamicFriction="), value);
        break;
    }
    case 42:
    {
        float value = reinterpret_cast<const MaterialValueCommand&>(command).halfValue.getFloat32();
        uint16_t material = reinterpret_cast<const MaterialValueCommand&>(command).targetMaterial;
        hkOstream_op_shift_left_6(hkOstream_op_shift_left_10(hkOstream_op_shift_left_5(hkOstream_op_shift_left_10(&stream, "setMaterialRestitution Id="), material), " restitution="), value);
        break;
    }
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 48:
    case 49:
    case 50:
        break;
    default:
        return;
    }
}
}   // namespace f4m_14176fd80

// @f4 0x1417706b0
// hknpAddBodyCommand::executeCommand   hknpcommands.inl:23
namespace f4m_1417706c0 {
struct hknpBodyId
{
	unsigned int m_id;
};

class hkQuaternionf
{
public:
	float m_floats[4];
};

class hknpActivationBehavior
{
public:
	enum Enum
	{
		ACTIVATE = 0,
		DONT_ACTIVATE = 1
	};
};

template <class T, class U>
class hkFlags
{
public:
	U m_storage;
};

class hknpWorld
{
public:
	enum PivotLocation
	{
		PIVOT_CENTER = 0,
		PIVOT_CORNER = 1
	};

	enum AdditionMode
	{
		ADD_MODE_NORMAL = 0,
		ADD_MODE_LAST = 1
	};

	enum AdditionFlagsEnum
	{
		ADD_FLAG_NONE = 0
	};

	void setBodyOrientation(hknpBodyId bodyId, const hkQuaternionf& orientation, PivotLocation pivot, hknpActivationBehavior::Enum activation);
	void addBodies(const hknpBodyId* bodies, int numBodies, AdditionMode mode, hkFlags<AdditionFlagsEnum, unsigned char> flags);
};

class hknpAddBodyCommand
{
public:
	void executeCommand(hknpWorld* world) const;

private:
	unsigned __int64 m_commandHeader;
	hknpBodyId m_bodyId;
	hknpWorld::AdditionMode m_additionMode;
	hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> m_additionFlags;
	bool m_isLastInBatch;
};

// src: PC_PDB_2019 0x1417706c0
void hknpAddBodyCommand::executeCommand(hknpWorld* world) const
{
	world->addBodies(&m_bodyId, 1, m_additionMode, m_additionFlags);
}
}   // namespace f4m_1417706c0

// @f4 0x141770740
// hknpAttachBodyCommand::executeCommand   hknpcommands.inl:38
namespace f4m_141770750 {
// hknpAttachBodyCommand: body id at +0x0c, update flag at +0x10, and an
// address-taken payload word at +0x08.
struct hknpAttachBodyCommand {
    unsigned long long pad00;   // +0x00
    unsigned int field08;       // +0x08
    int m_compoundBodyId;       // +0x0c
    int m_updateInertia;        // +0x10
};

struct World {
    unsigned long long opaque;
};

extern void hknpWorld_attachBodies(World* world, int bodyId, unsigned long long* payload,
                          int one, int updateInertia);

// src: PC_PDB_2019 0x141770750
void hknpAttachBodyCommand_executeCommand(const hknpAttachBodyCommand* self, World* world)
{
    hknpWorld_attachBodies(world, self->m_compoundBodyId,
                  (unsigned long long*)&self->field08, 1, self->m_updateInertia);
}
}   // namespace f4m_141770750

// @f4 0x1417709f0
// hknpSetBodyOrientationCommand::executeCommand   hknpcommands.inl:58
namespace f4m_141770a00 {
struct hknpBodyId
{
	unsigned int m_id;
};

class hkQuaternionf
{
public:
	float m_floats[4];
};

class hknpActivationBehavior
{
public:
	enum Enum
	{
		ACTIVATE = 0,
		DONT_ACTIVATE = 1
	};
};

template <class T, class U>
class hkFlags
{
public:
	U m_storage;
};

class hknpWorld
{
public:
	enum PivotLocation
	{
		PIVOT_CENTER = 0,
		PIVOT_CORNER = 1
	};

	enum AdditionMode
	{
		ADD_MODE_NORMAL = 0,
		ADD_MODE_LAST = 1
	};

	enum AdditionFlagsEnum
	{
		ADD_FLAG_NONE = 0
	};

	void setBodyOrientation(hknpBodyId bodyId, const hkQuaternionf& orientation, PivotLocation pivot, hknpActivationBehavior::Enum activation);
	void addBodies(const hknpBodyId* bodies, int numBodies, AdditionMode mode, hkFlags<AdditionFlagsEnum, unsigned char> flags);
};

class hknpSetBodyOrientationCommand
{
public:
	void executeCommand(hknpWorld* world) const;

private:
	unsigned __int64 m_commandHeader;
	hknpBodyId m_bodyId;
	hknpWorld::PivotLocation m_pivot;
	hknpActivationBehavior::Enum m_activationBehavior;
	unsigned int m_reserved[3];
	hkQuaternionf m_orientation;
};

// src: PC_PDB_2019 0x141770a00
void hknpSetBodyOrientationCommand::executeCommand(hknpWorld* world) const
{
	world->setBodyOrientation(m_bodyId, m_orientation, m_pivot, m_activationBehavior);
}
}   // namespace f4m_141770a00

// @f4 0x141770cb0
// hknpActivateBodyCommand::printCommand   hknpcommands.inl:372
namespace f4m_141770cc0 {
extern const char DAT_142dc4d98[];
extern const char DAT_142dc4db0[];

void* hkOstream_op_shift_left_10(void* logger, const char* message);
void hkOstream_op_shift_left(void* stream, int id);

struct ActivationData_141770cc0 {
    uint64_t unk00;
    int id;                           
    uint8_t activate;                 
};

void hknpActivateBodyCommand_printCommand(const ActivationData_141770cc0* data, void* unusedArg, void* logger)
{
    int id = data->id;
    void* stream;

    if (data->activate)
        stream = hkOstream_op_shift_left_10(logger, DAT_142dc4d98);
    else
        stream = hkOstream_op_shift_left_10(logger, DAT_142dc4db0);

    hkOstream_op_shift_left(stream, id);
}
}   // namespace f4m_141770cc0

// @f4 0x141770cf0
// hknpAddBodyCommand::printCommand   hknpcommands.inl:262
namespace f4m_141770d00 {
// hknpAddBodyCommand::printCommand
// src: PC_PDB_2019 0x141770d00 (Havok/Physics/Physics/Dynamics/World/Commands/hknpCommands.cpp)

// src: Havok (hkBool, a one-byte bool)
class hkBool
{
public:
    char m_bool;
};

// src: Havok (hkOstream, reduced to the operators used here)
class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned int u);
    hkOstream& operator<<(int i);
    hkOstream& operator<<(char c);
    hkOstream& operator<<(hkBool b);
};

// src: Havok (hkFlags<ENUM, STORAGE>)
template <typename ENUM, typename STORAGE>
class hkFlags
{
public:
    STORAGE get() const { return m_storage; }

    STORAGE m_storage;
};

class hknpWorld
{
public:
    enum AdditionMode { };          // values not needed here
    enum AdditionFlagsEnum { };
};

// src: Havok (hknpBodyId, a 32-bit handle)
struct hknpBodyId
{
    unsigned int m_serialAndIndex;

    unsigned int value() const { return m_serialAndIndex; }
};

// src: Havok (hkCommand header: size, type, filter bits)
struct hkCommand
{
    unsigned short m_sizePaddedTo16;   // 00
    unsigned short m_type;             // 02
    unsigned char m_filterBits;        // 04
};

struct hknpApiCommand : public hkCommand
{
    hknpBodyId m_bodyId;   // 08
};

struct hknpAddBodyCommand : public hknpApiCommand
{
    void printCommand(hknpWorld* world, hkOstream& out) const;

    hknpWorld::AdditionMode m_additionMode;                                  // 0c
    hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> m_additionFlags;    // 10
    hkBool m_isLastInBatch;                                                  // 11
};

void hknpAddBodyCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    out << "addBody Id=" << m_bodyId.value() << " additionMode=" << m_additionMode << " additionFlags=" << (char)m_additionFlags.get()
        << " isLastInBatch=" << m_isLastInBatch;
}
}   // namespace f4m_141770d00

// @f4 0x141770d90
// hknpApplyAngularImpulseCommand::printCommand   hknpcommands.inl:322
namespace f4m_141770da0 {
struct hkOstream;

hkOstream* hkOstream_op_shift_left_10(hkOstream* out, const char* text);       // hkOstream::operator<< (a string)
hkOstream* hkOstream_op_shift_left(hkOstream* out, int value);              // hkOstream::operator<< (a number)
hkOstream* hkOstream_op_shift_left_7(hkOstream* out, const __m128* vector);   // hkOstream::operator<< (an hkVector4f)

struct Command_141770da0 {
    char unk00[8];
    int m_bodyId;       // 08
    char unk0c[4];
    __m128 m_impulse;   // 10
};

// src: PC_PDB_2019 0x141770da0 (hknpApplyAngularImpulseCommand::printCommand); the text is the strings in the function.
// Prints the command: its name, the body id and the vector.
void hknpApplyAngularImpulseCommand_printCommand(const Command_141770da0* command, void* world, hkOstream* out)
{
    int id = command->m_bodyId;
    const __m128* vector = &command->m_impulse;
    hkOstream_op_shift_left_7(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(out, "applyAngularImpulse Id="), id), " impulse="), vector);
}
}   // namespace f4m_141770da0

// @f4 0x141770de0
// hknpApplyLinearImpulseCommand::printCommand   hknpcommands.inl:317
namespace f4m_141770df0 {
class hkVector4f { public: float v[4]; };
class hknpWorld;

class hkOstream
{
public:
    hkOstream& operator<<(const char* s);
    hkOstream& operator<<(unsigned int i);
    hkOstream& operator<<(const hkVector4f& v);
};

struct hknpApiCommand
{
    uint8_t m_header[8];
    uint32_t m_bodyId;
    uint32_t m_pad;
};

struct hknpApplyLinearImpulseCommand : hknpApiCommand
{
    void printCommand(hknpWorld* world, hkOstream& out) const;
    hkVector4f m_impulse;
};

// src: PC_PDB_2019 0x141770df0
void hknpApplyLinearImpulseCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    unsigned int id = m_bodyId;
    const hkVector4f& impulse = m_impulse;
    out << "applyLinearImpulse Id=" << id << " impulse=" << impulse;
}
}   // namespace f4m_141770df0

// @f4 0x141770e30
// hknpApplyPointImpulseCommand::printCommand   hknpcommands.inl:327
namespace f4m_141770e40 {
class hknpWorld;

__declspec(align(16)) class hkVector4f
{
public:
    float m_quad[4];
};

class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned int val);
    hkOstream& operator<<(const hkVector4f& vec);
};

struct hknpApiCommand
{
    uint32_t m_pad[2];
};

struct hknpApplyPointImpulseCommand : public hknpApiCommand
{
    uint32_t m_bodyId;
    hkVector4f m_impulse;
    hkVector4f m_position;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x141770e40
void hknpApplyPointImpulseCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    const uint32_t id = m_bodyId;
    const hkVector4f& pos = m_position;
    const hkVector4f& imp = m_impulse;
    out << "applyPointImpulse Id=" << id << " impulse=" << imp << " position=" << pos;
}
}   // namespace f4m_141770e40

// @f4 0x141770eb0
// hknpAttachBodyCommand::printCommand   hknpcommands.inl:277
namespace f4m_141770ec0 {
extern uint8_t DAT_142dc4ac8[];
extern uint64_t hkOstream_op_shift_left_10(uint64_t, uint64_t);
extern void hkOstream_op_shift_left_2(uint64_t, uint64_t);
extern uint64_t hkOstream_op_shift_left(uint64_t, uint64_t);

void hknpAttachBodyCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint32_t value2;
  uint64_t value3;

  value1 = *(uint32_t *)(argument1 + 0xc);
  value2 = *(uint32_t *)(argument1 + 8);
  value3 = hkOstream_op_shift_left_10((uint64_t)(argument3), (uint64_t)("atachBody Id="));
  value3 = hkOstream_op_shift_left((uint64_t)(value3), (uint64_t)(value2));
  value3 = hkOstream_op_shift_left_10((uint64_t)(value3), (uint64_t)(DAT_142dc4ac8));
  value3 = hkOstream_op_shift_left((uint64_t)(value3), (uint64_t)(value1));
  value3 = hkOstream_op_shift_left_10((uint64_t)(value3), (uint64_t)(" updateInertia="));
  hkOstream_op_shift_left_2((uint64_t)(value3), (uint64_t)(*(uint32_t *)(argument1 + 0x10)));
  return;
}
}   // namespace f4m_141770ec0

// @f4 0x141770f30
// hknpCreateBodyCommand::printCommand   hknpcommands.inl:252
namespace f4m_141770f40 {
void* hkOstream_op_shift_left_10(void* stream, const char* text);
void* hkOstream_op_shift_left(void* stream, uint32_t value);

struct BodyInfo_141770f40
{
    uint32_t unk00;    
    uint32_t unk04;    
    uint32_t motionId; 
    uint32_t bodyId;   
};

void hknpCreateBodyCommand_printCommand(BodyInfo_141770f40* info, void* unused, void* stream)
{
    uint32_t bodyId = info->bodyId;
    uint32_t motionId = info->motionId;
    void* result = hkOstream_op_shift_left_10(stream, "createBody Id=");
    result = hkOstream_op_shift_left(result, motionId);
    result = hkOstream_op_shift_left_10(result, " motionId=");
    hkOstream_op_shift_left(result, bodyId);
}
}   // namespace f4m_141770f40

// @f4 0x141770f80
// hknpDestroyBodyCommand::printCommand   hknpcommands.inl:257
namespace f4m_141770f90 {
extern uint64_t hkOstream_op_shift_left_10(uint64_t, uint64_t);
extern void hkOstream_op_shift_left(uint64_t, uint64_t);

void hknpDestroyBodyCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_op_shift_left_10((uint64_t)(argument3), (uint64_t)("destroyBody Id="));
  hkOstream_op_shift_left((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141770f90

// @f4 0x141770fb0
// hknpDetachBodyCommand::printCommand   hknpcommands.inl:272
namespace f4m_141770fc0 {
struct DetachParams_141770fc0
{
    uint64_t unk00;
    uint32_t bodyId;
    uint32_t updateInertia;
};

void* hkOstream_op_shift_left_10(void* stream, const char* text);
void* hkOstream_op_shift_left(void* stream, uint32_t value);
void hkOstream_op_shift_left_2(void* stream, uint32_t value);

void hknpDetachBodyCommand_printCommand(DetachParams_141770fc0* params, void* unused, void* stream)
{
    uint32_t bodyId = params->bodyId;
    void* result = hkOstream_op_shift_left_10(stream, "detachBody Id=");
    result = hkOstream_op_shift_left(result, bodyId);
    result = hkOstream_op_shift_left_10(result, " updateInertia=");
    hkOstream_op_shift_left_2(result, params->updateInertia);
}
}   // namespace f4m_141770fc0

// @f4 0x141771010
// hknpEnableBodyDeactivationCommand::printCommand   hknpcommands.inl:405
namespace f4m_141771020 {
extern void hkOstream_op_shift_left_3(uint64_t, uint64_t);
extern uint64_t hkOstream_op_shift_left_10(uint64_t, uint64_t);
extern uint64_t hkOstream_op_shift_left(uint64_t, uint64_t);

void hknpEnableBodyDeactivationCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_op_shift_left_10((uint64_t)(argument3), (uint64_t)("enableBodyDeactivationCommand Id="));
  value2 = hkOstream_op_shift_left((uint64_t)(value2), (uint64_t)(value1));
  value2 = hkOstream_op_shift_left_10((uint64_t)(value2), (uint64_t)("value="));
  hkOstream_op_shift_left_3((uint64_t)(value2), (uint64_t)(*(uint8_t *)(argument1 + 0xc)));
  return;
}
}   // namespace f4m_141771020

// @f4 0x141771060
// hknpRebuildBodyCollisionCachesCommand::printCommand   hknpcommands.inl:395
namespace f4m_141771070 {
extern uint64_t hkOstream_op_shift_left_10(uint64_t, uint64_t);
extern void hkOstream_op_shift_left(uint64_t, uint64_t);

void hknpRebuildBodyCollisionCachesCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_op_shift_left_10((uint64_t)(argument3), (uint64_t)("rebuildBodyCollisionCaches Id="));
  hkOstream_op_shift_left((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141771070

// @f4 0x141771090
// hknpReintegrateBodyCommand::printCommand   hknpcommands.inl:312
namespace f4m_1417710a0 {
extern char DAT_142dc4c04[];

void* hkOstream_op_shift_left_10(void* self, const char* text);
void* hkOstream_op_shift_left(void* self, uint32_t value);
void* hkOstream_op_shift_left_6(void* self, float value);

struct BodyInfo_1417710a0
{
    void* unk00;
    uint32_t id;        
    float bodyValue;    
};

void* hknpReintegrateBodyCommand_printCommand(BodyInfo_1417710a0* info, void* unused, void* logger)
{
    uint32_t id = info->id;
    void* result = hkOstream_op_shift_left_10(logger, "reintegrateBody Id=");
    result = hkOstream_op_shift_left(result, id);
    result = hkOstream_op_shift_left_10(result, DAT_142dc4c04);
    return hkOstream_op_shift_left_6(result, info->bodyValue);
}
}   // namespace f4m_1417710a0

// @f4 0x1417710e0
// hknpRemoveBodyCommand::printCommand   hknpcommands.inl:267
namespace f4m_1417710f0 {
extern void hkOstream_op_shift_left_3(uint64_t, uint64_t);
extern uint64_t hkOstream_op_shift_left_10(uint64_t, uint64_t);
extern uint64_t hkOstream_op_shift_left(uint64_t, uint64_t);

void hknpRemoveBodyCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_op_shift_left_10((uint64_t)(argument3), (uint64_t)("removeBody Id="));
  value2 = hkOstream_op_shift_left((uint64_t)(value2), (uint64_t)(value1));
  value2 = hkOstream_op_shift_left_10((uint64_t)(value2), (uint64_t)(" isLastInBatch="));
  hkOstream_op_shift_left_3((uint64_t)(value2), (uint64_t)(*(uint8_t *)(argument1 + 0xc)));
  return;
}
}   // namespace f4m_1417710f0

// @f4 0x141771130
// hknpReserved1VelocityCommand::printCommand   hknpcommands.inl:430
namespace f4m_141771140 {
extern uint64_t hkOstream_op_shift_left_10(uint64_t, uint64_t);
extern void hkOstream_op_shift_left(uint64_t, uint64_t);

void hknpReserved1VelocityCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_op_shift_left_10((uint64_t)(argument3), (uint64_t)("Reserved "));
  hkOstream_op_shift_left((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141771140

// @f4 0x141771160
// hknpReserved2VelocityCommand::printCommand   hknpcommands.inl:435
namespace f4m_141771170 {
extern uint64_t hkOstream_op_shift_left_10(uint64_t, uint64_t);
extern void hkOstream_op_shift_left(uint64_t, uint64_t);

void hknpReserved2VelocityCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_op_shift_left_10((uint64_t)(argument3), (uint64_t)("Reserved "));
  hkOstream_op_shift_left((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141771170

// @f4 0x141771190
// hknpReserved3VelocityCommand::printCommand   hknpcommands.inl:440
namespace f4m_1417711a0 {
extern uint64_t hkOstream_op_shift_left_10(uint64_t, uint64_t);
extern void hkOstream_op_shift_left(uint64_t, uint64_t);

void hknpReserved3VelocityCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_op_shift_left_10((uint64_t)(argument3), (uint64_t)("Reserved "));
  hkOstream_op_shift_left((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_1417711a0

// @f4 0x1417711c0
// hknpReserved4VelocityCommand::printCommand   hknpcommands.inl:445
namespace f4m_1417711d0 {
extern uint64_t hkOstream_op_shift_left_10(uint64_t, uint64_t);
extern void hkOstream_op_shift_left(uint64_t, uint64_t);

void hknpReserved4VelocityCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_op_shift_left_10((uint64_t)(argument3), (uint64_t)("Reserved "));
  hkOstream_op_shift_left((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_1417711d0

// @f4 0x1417711f0
// hknpReserved5VelocityCommand::printCommand   hknpcommands.inl:450
namespace f4m_141771200 {
extern uint64_t hkOstream_op_shift_left_10(uint64_t, uint64_t);
extern void hkOstream_op_shift_left(uint64_t, uint64_t);

void hknpReserved5VelocityCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_op_shift_left_10((uint64_t)(argument3), (uint64_t)("Reserved "));
  hkOstream_op_shift_left((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141771200

// @f4 0x141771220
// hknpReserved6VelocityCommand::printCommand   hknpcommands.inl:455
namespace f4m_141771230 {
extern uint64_t hkOstream_op_shift_left_10(uint64_t, uint64_t);
extern void hkOstream_op_shift_left(uint64_t, uint64_t);

void hknpReserved6VelocityCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_op_shift_left_10((uint64_t)(argument3), (uint64_t)("Reserved "));
  hkOstream_op_shift_left((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141771230

// @f4 0x141771250
// hknpReserved7VelocityCommand::printCommand   hknpcommands.inl:460
namespace f4m_141771260 {
extern uint64_t hkOstream_op_shift_left_10(uint64_t, uint64_t);
extern void hkOstream_op_shift_left(uint64_t, uint64_t);

void hknpReserved7VelocityCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_op_shift_left_10((uint64_t)(argument3), (uint64_t)("Reserved "));
  hkOstream_op_shift_left((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141771260

// @f4 0x141771280
// hknpReserved8VelocityCommand::printCommand   hknpcommands.inl:465
namespace f4m_141771290 {
extern uint64_t hkOstream_op_shift_left_10(uint64_t, uint64_t);
extern void hkOstream_op_shift_left(uint64_t, uint64_t);

void hknpReserved8VelocityCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_op_shift_left_10((uint64_t)(argument3), (uint64_t)("Reserved "));
  hkOstream_op_shift_left((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141771290

// @f4 0x1417712b0
// hknpReserved9VelocityCommand::printCommand   hknpcommands.inl:470
namespace f4m_1417712c0 {
extern uint64_t hkOstream_op_shift_left_10(uint64_t, uint64_t);
extern void hkOstream_op_shift_left(uint64_t, uint64_t);

void hknpReserved9VelocityCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_op_shift_left_10((uint64_t)(argument3), (uint64_t)("Reserved "));
  hkOstream_op_shift_left((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_1417712c0

// @f4 0x1417712e0
// hknpSetBodyAngularVelocityCommand::printCommand   hknpcommands.inl:307
namespace f4m_1417712f0 {
struct hkOstream;

hkOstream* hkOstream_op_shift_left_10(hkOstream* out, const char* text);       // hkOstream::operator<< (a string)
hkOstream* hkOstream_op_shift_left(hkOstream* out, int value);              // hkOstream::operator<< (a number)
hkOstream* hkOstream_op_shift_left_7(hkOstream* out, const __m128* vector);   // hkOstream::operator<< (an hkVector4f)

struct Command_1417712f0 {
    char unk00[8];
    int m_bodyId;       // 08
    char unk0c[4];
    __m128 m_angularVelocity;   // 10
};

// src: PC_PDB_2019 0x1417712f0 (hknpSetBodyAngularVelocityCommand::printCommand); the text is the strings in the function.
// Prints the command: its name, the body id and the vector.
void hknpSetBodyAngularVelocityCommand_printCommand(const Command_1417712f0* command, void* world, hkOstream* out)
{
    int id = command->m_bodyId;
    const __m128* vector = &command->m_angularVelocity;
    hkOstream_op_shift_left_7(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(out, "setBodyAngularVelocity Id="), id), " angularVelocity="), vector);
}
}   // namespace f4m_1417712f0

// @f4 0x141771330
// hknpSetBodyCenterOfMassCommand::printCommand   hknpcommands.inl:347
namespace f4m_141771340 {
struct hkOstream;

hkOstream* hkOstream_op_shift_left_10(hkOstream* out, const char* text);       // hkOstream::operator<< (a string)
hkOstream* hkOstream_op_shift_left(hkOstream* out, int value);              // hkOstream::operator<< (a number)
hkOstream* hkOstream_op_shift_left_7(hkOstream* out, const __m128* vector);   // hkOstream::operator<< (an hkVector4f)

struct Command_141771340 {
    char unk00[8];
    int m_bodyId;       // 08
    char unk0c[4];
    __m128 m_com;   // 10
};

// src: PC_PDB_2019 0x141771340 (hknpSetBodyCenterOfMassCommand::printCommand); the text is the strings in the function.
// Prints the command: its name, the body id and the vector.
void hknpSetBodyCenterOfMassCommand_printCommand(const Command_141771340* command, void* world, hkOstream* out)
{
    int id = command->m_bodyId;
    const __m128* vector = &command->m_com;
    hkOstream_op_shift_left_7(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(out, "setBodyCenterOfMass Id="), id), " com="), vector);
}
}   // namespace f4m_141771340

// @f4 0x141771380
// hknpSetBodyCollisionFilterInfoCommand::printCommand   hknpcommands.inl:384
namespace f4m_141771390 {
extern uint64_t hkOstream_op_shift_left_10(uint64_t, uint64_t);
extern uint64_t hkOstream_op_shift_left(uint64_t, uint64_t);

void hknpSetBodyCollisionFilterInfoCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_op_shift_left_10((uint64_t)(argument3), (uint64_t)("setBodyCollisionFilterInfo Id="));
  value2 = hkOstream_op_shift_left((uint64_t)(value2), (uint64_t)(value1));
  value2 = hkOstream_op_shift_left_10((uint64_t)(value2), (uint64_t)(" filterInfo="));
  hkOstream_op_shift_left((uint64_t)(value2), (uint64_t)(*(uint32_t *)(argument1 + 0xc)));
  return;
}
}   // namespace f4m_141771390

// @f4 0x1417713d0
// hknpSetBodyCollisionLookAheadDistanceCommand::printCommand   hknpcommands.inl:425
namespace f4m_1417713e0 {
class hknpWorld;

__declspec(align(16)) class hkVector4f
{
public:
    float m_quad[4];
};

class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned int val);
    hkOstream& operator<<(float val);
    hkOstream& operator<<(const hkVector4f& vec);
};

struct hknpApiCommand
{
    uint32_t m_pad[2];
};

struct hknpSetBodyCollisionLookAheadDistanceCommand : public hknpApiCommand
{
    uint32_t m_bodyId;
    float m_distance;
    hkVector4f m_tempExpansionVelocity;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x1417713e0
void hknpSetBodyCollisionLookAheadDistanceCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    const uint32_t id = m_bodyId;
    out << "setBodyCollisionLookAheadDistance Id=" << id << " distance=" << m_distance << " tempExpansionVelocity=" << m_tempExpansionVelocity;
}
}   // namespace f4m_1417713e0

// @f4 0x141771450
// hknpSetBodyLinearVelocityCommand::printCommand   hknpcommands.inl:302
namespace f4m_141771460 {
struct hkOstream;

hkOstream* hkOstream_op_shift_left_10(hkOstream* out, const char* text);       // hkOstream::operator<< (a string)
hkOstream* hkOstream_op_shift_left(hkOstream* out, int value);              // hkOstream::operator<< (a number)
hkOstream* hkOstream_op_shift_left_7(hkOstream* out, const __m128* vector);   // hkOstream::operator<< (an hkVector4f)

struct Command_141771460 {
    char unk00[8];
    int m_bodyId;       // 08
    char unk0c[4];
    __m128 m_linearVelocity;   // 10
};

// src: PC_PDB_2019 0x141771460 (hknpSetBodyLinearVelocityCommand::printCommand); the text is the strings in the function.
// Prints the command: its name, the body id and the vector.
void hknpSetBodyLinearVelocityCommand_printCommand(const Command_141771460* command, void* world, hkOstream* out)
{
    int id = command->m_bodyId;
    const __m128* vector = &command->m_linearVelocity;
    hkOstream_op_shift_left_7(hkOstream_op_shift_left_10(hkOstream_op_shift_left(hkOstream_op_shift_left_10(out, "setBodyLinearVelocity Id="), id), " linearVelocity="), vector);
}
}   // namespace f4m_141771460

// @f4 0x1417714a0
// hknpSetBodyMassCommand::printCommand   hknpcommands.inl:337
namespace f4m_1417714b0 {
class hknpWorld;

class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned int val);
    hkOstream& operator<<(float val);
};

struct hknpApiCommand
{
    uint32_t m_pad[2];
};

struct hknpSetBodyMassCommand : public hknpApiCommand
{
    uint32_t m_bodyId;
    float m_massOrNegativeDensity;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x1417714b0
void hknpSetBodyMassCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    const uint32_t id = m_bodyId;
    out << "setBodyMass Id=" << id << " massOrNegativeDensity=" << m_massOrNegativeDensity;
}
}   // namespace f4m_1417714b0

// @f4 0x1417714f0
// hknpSetBodyMaterialCommand::printCommand   hknpcommands.inl:362
namespace f4m_141771500 {
class hknpWorld;

class hkOstream
{
public:
    uint8_t data[24];
};

hkOstream& hkOstream_op_shift_left_4(hkOstream& out, uint8_t value);
hkOstream& hkOstream_op_shift_left_10(hkOstream& out, const char* text);
hkOstream& hkOstream_op_shift_left_5(hkOstream& out, uint16_t value);
hkOstream& hkOstream_op_shift_left(hkOstream& out, uint32_t value);

class hknpSetBodyMaterialCommand
{
public:
    uint8_t data[8];
    uint32_t m_material;
    uint16_t field0c;
    uint8_t m_collisionCacheBehavior;

    // src: PC_PDB_2019 0x141771500
    void printCommand(hknpWorld* world, hkOstream& out) const;
};

void hknpSetBodyMaterialCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    uint16_t materialId = field0c;
    uint32_t id = m_material;
    uint8_t cacheBehavior = m_collisionCacheBehavior;

    hkOstream& stream = hkOstream_op_shift_left_10(out, "setBodyMaterial Id=");
    hkOstream& stream2 = hkOstream_op_shift_left(stream, id);
    hkOstream& stream3 = hkOstream_op_shift_left_10(stream2, " materialId=");
    hkOstream& stream4 = hkOstream_op_shift_left_5(stream3, materialId);
    hkOstream& stream5 = hkOstream_op_shift_left_10(stream4, " cacheBehavior=");
    hkOstream_op_shift_left_4(stream5, cacheBehavior);
}
}   // namespace f4m_141771500

// @f4 0x141771570
// hknpSetBodyMotionCommand::printCommand   hknpcommands.inl:342
namespace f4m_141771580 {
extern uint64_t hkOstream_op_shift_left_10(uint64_t, uint64_t);
extern uint64_t hkOstream_op_shift_left(uint64_t, uint64_t);

void hknpSetBodyMotionCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint32_t value2;
  uint64_t value3;

  value1 = *(uint32_t *)(argument1 + 0xc);
  value2 = *(uint32_t *)(argument1 + 8);
  value3 = hkOstream_op_shift_left_10((uint64_t)(argument3), (uint64_t)("setBodyMotion Id="));
  value3 = hkOstream_op_shift_left((uint64_t)(value3), (uint64_t)(value2));
  value3 = hkOstream_op_shift_left_10((uint64_t)(value3), (uint64_t)(" motionId="));
  hkOstream_op_shift_left((uint64_t)(value3), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141771580

// @f4 0x1417715c0
// hknpSetBodyMotionPropertiesCommand::printCommand   hknpcommands.inl:357
namespace f4m_1417715d0 {
struct Record_1417715d0
{
    uint64_t unk00;
    uint32_t bodyId;     
    uint16_t propertiesId; 
};

void* hkOstream_op_shift_left_10(void* stream, const char* text);
void* hkOstream_op_shift_left(void* stream, uint32_t value);
void hkOstream_op_shift_left_5(void* stream, uint16_t value);

void hknpSetBodyMotionPropertiesCommand_printCommand(Record_1417715d0* record, void* unused, void* stream)
{
    uint16_t propertiesId = record->propertiesId;
    uint32_t bodyId = record->bodyId;

    void* result = hkOstream_op_shift_left_10(stream, "setBodyMotionProperties Id=");
    result = hkOstream_op_shift_left(result, bodyId);
    result = hkOstream_op_shift_left_10(result, " propertiesId=");
    hkOstream_op_shift_left_5(result, propertiesId);
}
}   // namespace f4m_1417715d0

// @f4 0x141771610
// hknpSetBodyOrientationCommand::printCommand   hknpcommands.inl:292
namespace f4m_141771620 {
class hknpWorld;

__declspec(align(16)) class hkQuaternionf
{
public:
    float m_vec[4];
};

class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned int val);
    hkOstream& operator<<(int val);
    hkOstream& operator<<(const hkQuaternionf& q);
};

struct hknpApiCommand
{
    uint32_t m_pad[2];
};

struct hknpSetBodyOrientationCommand : public hknpApiCommand
{
    uint32_t m_bodyId;
    int m_pivot;
    int m_activationBehavior;
    hkQuaternionf m_orientation;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x141771620
void hknpSetBodyOrientationCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    const uint32_t id = m_bodyId;
    out << "setBodyOrientation Id=" << id << " orientation=" << m_orientation << " pivot=" << m_pivot << " activationBehavior=" << m_activationBehavior;
}
}   // namespace f4m_141771620

// @f4 0x1417716a0
// hknpSetBodyPositionCommand::printCommand   hknpcommands.inl:287
namespace f4m_1417716b0 {
class hknpWorld;

__declspec(align(16)) class hkVector4f
{
public:
    float m_quad[4];
};

class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned int val);
    hkOstream& operator<<(int val);
    hkOstream& operator<<(const hkVector4f& vec);
};

struct hknpApiCommand
{
    uint32_t m_pad[2];
};

struct hknpSetBodyPositionCommand : public hknpApiCommand
{
    uint32_t m_bodyId;
    int m_activationBehavior;
    hkVector4f m_position;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x1417716b0
void hknpSetBodyPositionCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    const uint32_t id = m_bodyId;
    out << "setBodyPosition Id=" << id << " position=" << m_position << " activationBehavior=" << m_activationBehavior;
}
}   // namespace f4m_1417716b0

// @f4 0x141771720
// hknpSetBodyQualityCommand::printCommand   hknpcommands.inl:367
namespace f4m_141771730 {
struct hknpWorld;

struct hkOstream
{
    hkOstream& operator<<(const char* text);
    hkOstream& operator<<(unsigned int value);
    hkOstream& operator<<(char value);
};

struct hknpSetBodyQualityCommand
{
    uint8_t pad0[8];
    uint32_t m_qualityId;
    unsigned char m_qualityIdByte;
    unsigned char m_collisionCacheBehavior;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

extern char DAT_142dc4d70[];
extern char DAT_142dc4d88[];
extern char DAT_142dc4d60[];

hkOstream& hkOstream_op_shift_left_4(hkOstream& stream, char value);
hkOstream& hkOstream_op_shift_left_10(hkOstream& stream, const char* text);
hkOstream& hkOstream_op_shift_left(hkOstream& stream, unsigned int value);

// src: PC_PDB_2019 0x141771730
void hknpSetBodyQualityCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    unsigned char qualityId = m_qualityIdByte;
    unsigned int id = m_qualityId;
    const hknpSetBodyQualityCommand* self = this;
    hkOstream& stream = hkOstream_op_shift_left_10(out, DAT_142dc4d70);
    hkOstream& stream2 = hkOstream_op_shift_left(stream, id);
    hkOstream& stream3 = hkOstream_op_shift_left_10(stream2, DAT_142dc4d88);
    hkOstream& stream4 = hkOstream_op_shift_left_4(stream3, (char)qualityId);
    unsigned char cacheBehavior = self->m_collisionCacheBehavior;
    hkOstream& stream5 = hkOstream_op_shift_left_10(stream4, DAT_142dc4d60);
    hkOstream_op_shift_left_4(stream5, (char)cacheBehavior);
}
}   // namespace f4m_141771730

// @f4 0x1417717a0
// hknpSetBodyShapeCommand::printCommand   hknpcommands.inl:352
namespace f4m_1417717b0 {
extern uint64_t hkOstream_op_shift_left_10(uint64_t, uint64_t);
extern void hkOstream_op_shift_left_2(uint64_t, uint64_t);
extern uint64_t hkOstream_op_shift_left(uint64_t, uint64_t);

void hknpSetBodyShapeCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_op_shift_left_10((uint64_t)(argument3), (uint64_t)("setBodyShape Id="));
  value2 = hkOstream_op_shift_left((uint64_t)(value2), (uint64_t)(value1));
  value2 = hkOstream_op_shift_left_10((uint64_t)(value2), (uint64_t)(" shape="));
  hkOstream_op_shift_left_2((uint64_t)(value2), (uint64_t)(*(uint32_t *)(argument1 + 0x10)));
  return;
}
}   // namespace f4m_1417717b0

// @f4 0x1417717f0
// hknpSetBodyTransformCommand::printCommand   hknpcommands.inl:282
namespace f4m_141771800 {
// src: PC_PDB_2019 0x141771800 (hknpSetBodyTransformCommand::printCommand, hknpCommands.cpp)

class hknpWorld;

class hkTransformf
{
public:
	float m_rotation[3][4];
	float m_translation[4];
};

class hkOstream
{
public:
	hkOstream& operator<<(const char* str);
	hkOstream& operator<<(unsigned int value);
	hkOstream& operator<<(int value);
	hkOstream& operator<<(const hkTransformf& transform);
};

struct hknpActivationBehavior
{
	enum Enum { ACTIVATE, DO_NOT_ACTIVATE };
};

struct hknpBodyId
{
	unsigned int m_serialAndIndex;
	unsigned int value() const { return m_serialAndIndex; }
};

struct hkCommand
{
	unsigned short m_secondaryType;
	unsigned short m_sizePaddedTo16;
	unsigned char m_filterBits;
	unsigned char m_primaryType;
};

struct hknpApiCommand : public hkCommand
{
};

struct hknpSetBodyTransformCommand : public hknpApiCommand
{
	hknpBodyId m_bodyId;
	hknpActivationBehavior::Enum m_activationBehavior;
	hkTransformf m_transform;

	void printCommand(hknpWorld* world, hkOstream& out) const;
};

void hknpSetBodyTransformCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
	out << "setBodyTransform Id=" << m_bodyId.value()
		<< " transform=" << m_transform
		<< " activationBehavior=" << m_activationBehavior;
}
}   // namespace f4m_141771800

// @f4 0x141771870
// hknpSetBodyVelocityCommand::printCommand   hknpcommands.inl:297
namespace f4m_141771880 {
class hknpWorld;

__declspec(align(16)) class hkVector4f
{
public:
    float m_quad[4];
};

class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned int val);
    hkOstream& operator<<(const hkVector4f& vec);
};

struct hknpApiCommand
{
    uint32_t m_pad[2];
};

struct hknpSetBodyVelocityCommand : public hknpApiCommand
{
    uint32_t m_bodyId;
    hkVector4f m_linVelocity;
    hkVector4f m_angVelocity;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x141771880
void hknpSetBodyVelocityCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    const uint32_t id = m_bodyId;
    const hkVector4f& ang = m_angVelocity;
    const hkVector4f& lin = m_linVelocity;
    out << "setBodyVelocity Id=" << id << " linearVelocity=" << lin << " angularVelocity=" << ang;
}
}   // namespace f4m_141771880

// @f4 0x1417718f0
// hknpSetMaterialFrictionCommand::printCommand   hknpcommands.inl:415
namespace f4m_141771900 {
struct hknpWorld;

struct hkOstream_771900
{
    uint8_t pad00[0x18];
};

struct hknpSetMaterialFrictionCommand
{
    uint8_t pad00[0xc];
    uint16_t m_materialId;
    int16_t m_dynamicFriction;

    void printCommand(hknpWorld* world, hkOstream_771900& out) const;
};

extern const char DAT_142dc4ea0[];
extern const char DAT_142dc4eb8[];

extern "C" {
    hkOstream_771900& hkOstream_op_shift_left_10(hkOstream_771900& out, const char* text);
    hkOstream_771900& hkOstream_op_shift_left_5(hkOstream_771900& out, uint16_t value);
    hkOstream_771900& hkOstream_op_shift_left_6(hkOstream_771900& out, float value);
}

// src: PC_PDB_2019 0x141771900
void hknpSetMaterialFrictionCommand::printCommand(hknpWorld* world, hkOstream_771900& out) const
{
    union {
        uint32_t bits;
        float value;
    } friction;

    friction.bits = static_cast<uint32_t>(static_cast<int>(m_dynamicFriction) << 16);
    uint16_t materialId = m_materialId;

    hkOstream_771900* stream = &hkOstream_op_shift_left_10(out, DAT_142dc4ea0);
    stream = &hkOstream_op_shift_left_5(*stream, materialId);
    stream = &hkOstream_op_shift_left_10(*stream, DAT_142dc4eb8);
    hkOstream_op_shift_left_6(*stream, friction.value);
}
}   // namespace f4m_141771900

// @f4 0x141771950
// hknpSetMaterialRestitutionCommand::printCommand   hknpcommands.inl:420
namespace f4m_141771960 {
class hknpWorld;

class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned short val);
    hkOstream& operator<<(float val);
};

struct hkHalf
{
    float getFloat() const
    {
        union
        {
            int32_t i;
            float f;
        } u;
        u.i = static_cast<int32_t>(m_value) << 16;
        return u.f;
    }

    int16_t m_value;
};

struct hknpMaterialId
{
    uint16_t m_value;
};

struct hknpApiCommand
{
    uint32_t m_pad[3];
};

struct hknpSetMaterialRestitutionCommand : public hknpApiCommand
{
    hknpMaterialId m_materialId;
    hkHalf m_restitution;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x141771960
void hknpSetMaterialRestitutionCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    const uint16_t id = m_materialId.m_value;
    out << "setMaterialRestitution Id=" << id << " restitution=" << m_restitution.getFloat();
}
}   // namespace f4m_141771960

// @f4 0x1417719b0
// hknpSetPointVelocityCommand::printCommand   hknpcommands.inl:332
namespace f4m_1417719c0 {
class hkVector4f {
public:
    __m128 m_quad;
};

class hkOstream {
public:
    uint8_t pad[24];
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned int val);
    hkOstream& operator<<(const hkVector4f& vec);
};

class hknpWorld;

struct hknpApiCommand {
    uint64_t unk0;
    unsigned int m_bodyId;
};

struct hknpSetPointVelocityCommand : public hknpApiCommand {
    hkVector4f m_velocity;
    hkVector4f m_position;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x1417719c0
void hknpSetPointVelocityCommand::printCommand(hknpWorld* world, hkOstream& out) const {
    unsigned int id = m_bodyId;
    const hkVector4f& velocity = m_velocity;
    const hkVector4f& position = m_position;
    out << "setPointVelocity Id=" << id << " velocity=" << velocity << " position=" << position;
}
}   // namespace f4m_1417719c0

// @f4 0x141771a30
// hknpSetWorldGravityCommand::printCommand   hknpcommands.inl:410
namespace f4m_141771a40 {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hknpWorld;

class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(const hkVector4f& v);
};

struct hkCommand
{
    uint16_t m_sizePaddedTo16;
    uint8_t  m_filterBits;
    uint8_t  m_primaryType;
    uint16_t m_secondaryType;
};

struct hknpApiCommand : public hkCommand
{
};

struct hknpSetWorldGravityCommand : public hknpApiCommand
{
    void printCommand(hknpWorld* world, hkOstream& out) const;

    hkVector4f m_gravity;
};

// src: PC_PDB_2019 0x141771a40
void hknpSetWorldGravityCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    out << "setGravity " << m_gravity;
}
}   // namespace f4m_141771a40

// @f4 0x141771a60
// hknpUpdateBodyCollisionCachesCommand::printCommand   hknpcommands.inl:400
namespace f4m_141771a70 {
extern uint64_t hkOstream_op_shift_left_10(uint64_t, uint64_t);
extern void hkOstream_op_shift_left(uint64_t, uint64_t);

void hknpUpdateBodyCollisionCachesCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_op_shift_left_10((uint64_t)(argument3), (uint64_t)("updateBodyCollisionCaches Id="));
  hkOstream_op_shift_left((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141771a70

// @f4 0x141771a90
// hknpUpdateBodyFlagsCommand::printCommand   hknpcommands.inl:389
namespace f4m_141771aa0 {
class hknpWorld;

class hkOstream
{
public:
    hkOstream& operator<<(const char* s);
    hkOstream& operator<<(unsigned int i);
};

struct hknpApiCommand
{
    uint8_t m_header[8];
    uint32_t m_bodyId;
};

struct hknpUpdateBodyFlagsCommand : hknpApiCommand
{
    void printCommand(hknpWorld* world, hkOstream& out) const;
    bool m_enable;
    uint32_t m_flags;
};

// src: PC_PDB_2019 0x141771aa0
void hknpUpdateBodyFlagsCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    unsigned int id = m_bodyId;
    const char* state = m_enable ? "enable" : "disable";
    out << "updateBodyFlagsCommand Id=" << id << state << " flags=" << m_flags;
}
}   // namespace f4m_141771aa0
