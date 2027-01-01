// The inline functions and templates of headers that the original's compiler wrote out for hknpContactImpulseEventCreator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpContactImpulseEvent;

#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/solver/event/hknpsolverevents.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/source/physics/physics/dynamics/solver/event/hknpsolverevents.h"

template hkEnum<hknpContactImpulseEvent::Status, unsigned char>::hkEnum();
template void hkEnum<hknpContactImpulseEvent::Status, unsigned char>::operator=(hknpContactImpulseEvent::Status);
template void hkFlags<hknpManifoldSolverInfo::FlagsEnum, unsigned char>::clear(unsigned char);
template unsigned char hkFlags<hknpManifoldSolverInfo::FlagsEnum, unsigned char>::get(unsigned char) const;
