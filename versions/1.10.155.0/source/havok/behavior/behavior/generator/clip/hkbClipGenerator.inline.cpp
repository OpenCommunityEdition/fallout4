// The inline functions and templates of headers that the original's compiler wrote out for hkbClipGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaAnimationBinding;
class __declspec(dllexport) hkbEventInfo;
class __declspec(dllexport) hkbEventProperty;
class __declspec(dllexport) IAnimationClipLoaderSingleton;
class __declspec(dllexport) ISynchronizedAnimationSingleton;

#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/animation/animation/motion/hkaanimatedreferenceframe.h"
#include "havok/source/behavior/behavior/character/hkbanimationbindingset.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/event/hkbeventinfo.h"
#include "havok/source/behavior/behavior/generator/clip/hkbunloadedanimationlistener.h"
#include "havok/source/behavior/behavior/generator/clip/ianimationcliploadersingleton.h"
#include "havok/source/behavior/behavior/generator/clip/isynchronizedanimationsingleton.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkMemUtil::memCpy<16>(void *, void const *, int);
template hkEnum<hkaAnimationBinding::BlendHint, signed char>::hkEnum(hkaAnimationBinding::BlendHint);
template hkFlags<hkbEventInfo::Flags, unsigned int>::hkFlags(unsigned int);
template hkRefPtr<hkaAnimation>::hkRefPtr<hkaAnimation>();
template hkRefPtr<hkaAnimationBinding>::hkRefPtr(hkRefPtr<hkaAnimationBinding> const &);
template hkBool hkEnum<hkaAnimationBinding::BlendHint, signed char>::operator==(hkaAnimationBinding::BlendHint) const;
template hkbAnimationBindingWithTriggers *const & hkArrayBase<hkbAnimationBindingWithTriggers *>::operator[](int) const;
template hkbEventInfo & hkArrayBase<hkbEventInfo>::operator[](int);
template hkRefPtr<hkaAnimatedReferenceFrame const>::operator hkaAnimatedReferenceFrame const *() const;
template hkaAnimationBinding const * hkRefPtr<hkaAnimationBinding const>::operator->() const;
template short * hkArrayBase<short>::begin();
template unsigned int hkFlags<hkbEventInfo::Flags, unsigned int>::get() const;
template int hkArrayBase<hkbAnimationBindingWithTriggers::Trigger>::getSize() const;
template int hkArrayBase<hkbEventInfo>::getSize() const;
template void hkRefPtr<hkaAnimation>::setAndDontIncrementRefCount(hkaAnimation *);
template void hkRefPtr<hkaAnimationBinding>::setAndDontIncrementRefCount(hkaAnimationBinding *);
template hkaAnimatedReferenceFrame const * hkRefPtr<hkaAnimatedReferenceFrame const>::val() const;
template hkbUnloadedAnimationListener * hkRefPtr<hkbUnloadedAnimationListener>::val() const;
