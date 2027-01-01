// The inline functions and templates of headers that the original's compiler wrote out for hknpCollideEvents.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkcdManifold4;
struct __declspec(dllexport) hknpManifoldCollisionCache;
struct __declspec(dllexport) hknpManifoldProcessedEvent;

#include "havok/common/base/types/hkbasetypes.h"
#include "havok/geometry/internal/types/hkcdmanifold4.h"
#include "havok/physics/physics/collide/event/hknpcollideevents.h"
#include "havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseblock.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/geometry/internal/types/hkcdmanifold4.h"
#include "havok/source/physics/physics/collide/event/hknpcollideevents.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkBlockStreamBase::Block * hkAddByteOffset<hkBlockStreamBase::Block>(hkBlockStreamBase::Block *, __int64);
template struct EmitConversion<hkEnum<hknpManifoldStatusEvent::Status, unsigned char>, hknpManifoldStatusEvent::Status>;
