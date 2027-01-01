// The inline functions and templates of headers that the original's compiler wrote out for hknpCommands.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpEmptyCommand;
struct __declspec(dllexport) hknpActivateBodyCommand;
struct __declspec(dllexport) hknpAddBodyCommand;
struct __declspec(dllexport) hknpApplyAngularImpulseCommand;
struct __declspec(dllexport) hknpApplyLinearImpulseCommand;
struct __declspec(dllexport) hknpApplyPointImpulseCommand;
struct __declspec(dllexport) hknpAttachBodyCommand;
struct __declspec(dllexport) hknpCreateBodyCommand;
struct __declspec(dllexport) hknpDestroyBodyCommand;
struct __declspec(dllexport) hknpDetachBodyCommand;
struct __declspec(dllexport) hknpEnableBodyDeactivationCommand;
struct __declspec(dllexport) hknpRebuildBodyCollisionCachesCommand;
struct __declspec(dllexport) hknpReintegrateBodyCommand;
struct __declspec(dllexport) hknpRemoveBodyCommand;
struct __declspec(dllexport) hknpReserved1VelocityCommand;
struct __declspec(dllexport) hknpReserved2VelocityCommand;
struct __declspec(dllexport) hknpReserved3VelocityCommand;
struct __declspec(dllexport) hknpReserved4VelocityCommand;
struct __declspec(dllexport) hknpReserved5VelocityCommand;
struct __declspec(dllexport) hknpReserved6VelocityCommand;
struct __declspec(dllexport) hknpReserved7VelocityCommand;
struct __declspec(dllexport) hknpReserved8VelocityCommand;
struct __declspec(dllexport) hknpReserved9VelocityCommand;
struct __declspec(dllexport) hknpSetBodyAngularVelocityCommand;
struct __declspec(dllexport) hknpSetBodyCenterOfMassCommand;
struct __declspec(dllexport) hknpSetBodyCollisionFilterInfoCommand;
struct __declspec(dllexport) hknpSetBodyCollisionLookAheadDistanceCommand;
struct __declspec(dllexport) hknpSetBodyLinearVelocityCommand;
struct __declspec(dllexport) hknpSetBodyMassCommand;
struct __declspec(dllexport) hknpSetBodyMaterialCommand;
struct __declspec(dllexport) hknpSetBodyMotionCommand;
struct __declspec(dllexport) hknpSetBodyMotionPropertiesCommand;
struct __declspec(dllexport) hknpSetBodyOrientationCommand;
struct __declspec(dllexport) hknpSetBodyPositionCommand;
struct __declspec(dllexport) hknpSetBodyQualityCommand;
struct __declspec(dllexport) hknpSetBodyShapeCommand;
struct __declspec(dllexport) hknpSetBodyTransformCommand;
struct __declspec(dllexport) hknpSetBodyVelocityCommand;
struct __declspec(dllexport) hknpSetPointVelocityCommand;
struct __declspec(dllexport) hknpSetWorldGravityCommand;
struct __declspec(dllexport) hknpUpdateBodyCollisionCachesCommand;
struct __declspec(dllexport) hknpSetMaterialFrictionCommand;
struct __declspec(dllexport) hknpSetMaterialRestitutionCommand;
struct __declspec(dllexport) hknpUpdateBodyFlagsCommand;

#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/world/commands/hknpcommands.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

template unsigned char hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char>::get() const;
