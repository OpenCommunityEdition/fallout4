// The inline functions and templates of headers that the original's compiler wrote out for hknpInternalCommands.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpTriggerEvent;
struct __declspec(dllexport) hknpEmptyInternalCommand;
struct __declspec(dllexport) hknpContactSolverEvent;

#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/event/hknpcollideevents.h"
#include "havok/physics/physics/dynamics/solver/event/hknpsolverevents.h"
#include "havok/physics/physics/dynamics/world/commands/hknpinternalcommands.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/event/hknpcollideevents.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/source/physics/physics/dynamics/solver/event/hknpsolverevents.h"

template hkEnum<hknpTriggerEvent::Source, unsigned char>::hkEnum(hknpTriggerEvent::Source);
template hkEnum<hknpTriggerEvent::Status, unsigned char>::hkEnum(hknpTriggerEvent::Status);
template void hkFlags<hknpManifoldSolverInfo::FlagsEnum, unsigned char>::orWith(unsigned char);
