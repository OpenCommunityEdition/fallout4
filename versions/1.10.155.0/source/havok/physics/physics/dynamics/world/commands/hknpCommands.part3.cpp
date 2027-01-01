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
