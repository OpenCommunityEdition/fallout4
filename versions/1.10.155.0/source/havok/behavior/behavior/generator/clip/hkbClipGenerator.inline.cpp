// The inline functions and templates of headers that the original's compiler wrote out for hkbClipGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbEventInfo;
class __declspec(dllexport) hkbEventProperty;

#include "havok/source/animation/animation/motion/hkaanimatedreferenceframe.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/event/hkbeventinfo.h"
#include "havok/source/behavior/behavior/generator/clip/hkbunloadedanimationlistener.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkMemUtil::memCpy<16>(void *, void const *, int);
template hkFlags<hkbEventInfo::Flags, unsigned int>::hkFlags(unsigned int);
template hkbEventInfo & hkArrayBase<hkbEventInfo>::operator[](int);
template short * hkArrayBase<short>::begin();
template unsigned int hkFlags<hkbEventInfo::Flags, unsigned int>::get() const;
template int hkArrayBase<hkbEventInfo>::getSize() const;
template hkaAnimatedReferenceFrame const * hkRefPtr<hkaAnimatedReferenceFrame const>::val() const;
template hkbUnloadedAnimationListener * hkRefPtr<hkbUnloadedAnimationListener>::val() const;
