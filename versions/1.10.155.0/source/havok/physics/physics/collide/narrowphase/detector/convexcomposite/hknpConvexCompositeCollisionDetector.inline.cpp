// The inline functions and templates of headers that the original's compiler wrote out for hknpConvexCompositeCollisionDetector.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpAngularTimType;

#include "havok/common/base/container/array/hkfixedinplacearray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyquality.h"
#include "havok/source/physics/physics/hknptypes.h"

template unsigned int const * hkAddByteOffsetConst<unsigned int>(unsigned int const *, __int64);
template hknpCollisionCache const * hkAddByteOffsetConst<hknpCollisionCache>(hknpCollisionCache const *, __int64);
template hkFlags<hknpBodyQuality::FlagsEnum, unsigned int>::hkFlags(unsigned int);
template hkFlags<hknpBodyQuality::FlagsEnum, unsigned int>::hkFlags();
template hknpShapeTagPathEntry const * hkFixedInplaceArray<hknpShapeTagPathEntry, 8>::begin() const;
template unsigned int hkFlags<hknpBodyQuality::FlagsEnum, unsigned int>::get() const;
template void hkFlags<hknpBodyQuality::FlagsEnum, unsigned short>::setAll(unsigned short);
