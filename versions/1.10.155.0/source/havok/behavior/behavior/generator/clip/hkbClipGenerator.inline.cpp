// The inline functions and templates of headers that the original's compiler wrote out for hkbClipGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaAnimationBinding;
class __declspec(dllexport) hkbClipTrigger;
class __declspec(dllexport) hkbClipTriggerArray;
class __declspec(dllexport) hkbEventInfo;
class __declspec(dllexport) hkbEventProperty;
class __declspec(dllexport) hkaDefaultAnimationControlMapperData;
class __declspec(dllexport) hkaReferencePoseAnimation;
class __declspec(dllexport) hkbClipGenerator;
class __declspec(dllexport) IAnimationClipLoaderSingleton;
class __declspec(dllexport) ISynchronizedAnimationSingleton;
class __declspec(dllexport) hkaDefaultAnimationControl;
class __declspec(dllexport) hkbWorld;
class __declspec(dllexport) hkaAnimation;

#include <xmmintrin.h>
#include "havok/animation/animation/animation/referencepose/hkareferenceposeanimation.h"
#include "havok/behavior/behavior/generator/clip/ianimationcliploadersingleton.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/animation/animation/motion/hkaanimatedreferenceframe.h"
#include "havok/source/animation/animation/playback/control/default/hkadefaultanimationcontrol.h"
#include "havok/source/animation/animation/playback/multithreaded/sampleandcombine/hkaanimationsampleandcombinejobs.h"
#include "havok/source/behavior/behavior/character/hkbanimationbindingset.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/event/hkbeventinfo.h"
#include "havok/source/behavior/behavior/generator/clip/hkbclipgenerator.h"
#include "havok/source/behavior/behavior/generator/clip/hkbunloadedanimationlistener.h"
#include "havok/source/behavior/behavior/generator/clip/ianimationcliploadersingleton.h"
#include "havok/source/behavior/behavior/generator/clip/isynchronizedanimationsingleton.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
__m128 (*phkMath_quadFloor)(const __m128 &) = &hkMath::quadFloor;
float (*phkMath_floor)(const float) = &hkMath::floor;
int (*phkMath_abs_int)(int) = &hkMath::abs<int>;
template void hkArrayUtil::construct<hkbClipGenerator::Echo>(hkbClipGenerator::Echo *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkbClipTrigger>(hkbClipTrigger *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkaAnimationSampleOnlyJob::AnimationData>(hkaAnimationSampleOnlyJob::AnimationData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbClipGenerator::Echo>(hkbClipGenerator::Echo *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbClipTrigger>(hkbClipTrigger *, int, hkTrait::TraitBool<0>);
template hkbClipTrigger const * hkAddByteOffsetConst<hkbClipTrigger>(hkbClipTrigger const *, __int64);
template void hkMemUtil::memCpy<16>(void *, void const *, int);
template hkArray<hkaAnimationSampleOnlyJob::AnimationData, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbClipGenerator::Echo, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbClipTrigger, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkaAnimationSampleOnlyJob::AnimationData>::hkArrayBase();
template hkArrayBase<hkbClipGenerator::Echo>::hkArrayBase();
template hkArrayBase<hkbClipTrigger>::hkArrayBase();
template hkEnum<hkaAnimationBinding::BlendHint, signed char>::hkEnum(hkaAnimationBinding::BlendHint);
template hkEnum<hkbClipGenerator::PlaybackMode, signed char>::hkEnum(hkbClipGenerator::PlaybackMode);
template hkEnum<hkbClipGenerator::PlaybackMode, signed char>::hkEnum();
template hkFlags<hkbEventInfo::Flags, unsigned int>::hkFlags(unsigned int);
template hkRefPtr<hkaAnimation>::hkRefPtr();
template hkRefPtr<hkaAnimationBinding>::hkRefPtr(hkRefPtr<hkaAnimationBinding> const &);
template hkRefPtr<hkaDefaultAnimationControl>::hkRefPtr(hkaDefaultAnimationControl *);
template hkRefPtr<hkaDefaultAnimationControl>::hkRefPtr();
template hkRefPtr<hkbClipTriggerArray>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbClipTriggerArray>::hkRefPtr();
template hkArray<hkbClipTrigger, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkaAnimationSampleOnlyJob::AnimationData>::~hkArrayBase();
template hkArrayBase<hkbClipGenerator::Echo>::~hkArrayBase();
template hkArrayBase<hkbClipTrigger>::~hkArrayBase();
template hkRefPtr<hkaDefaultAnimationControl>::~hkRefPtr();
template hkRefPtr<hkbClipTriggerArray>::~hkRefPtr();
template void hkRefPtr<hkaDefaultAnimationControl>::operator=(hkaDefaultAnimationControl *);
template void hkRefPtr<hkbClipTriggerArray>::operator=(hkRefPtr<hkbClipTriggerArray> const &);
template void hkRefPtr<hkbClipTriggerArray>::operator=(hkbClipTriggerArray *);
template hkBool hkEnum<hkaAnimationBinding::BlendHint, signed char>::operator==(hkaAnimationBinding::BlendHint) const;
template hkbAnimationBindingWithTriggers *const & hkArrayBase<hkbAnimationBindingWithTriggers *>::operator[](int) const;
template hkbAnimationBindingWithTriggers::Trigger & hkArrayBase<hkbAnimationBindingWithTriggers::Trigger>::operator[](int);
template hkbEventInfo & hkArrayBase<hkbEventInfo>::operator[](int);
template struct EmitConversion<hkEnum<hkaAnimationBinding::BlendHint, signed char>, hkaAnimationBinding::BlendHint>;
template struct EmitConversion<hkRefPtr<hkaAnimatedReferenceFrame const>, hkaAnimatedReferenceFrame const *>;
template struct EmitConversion<hkRefPtr<hkbUnloadedAnimationListener>, hkbUnloadedAnimationListener *>;
template hkaAnimationBinding const * hkRefPtr<hkaAnimationBinding const>::operator->() const;
template void hkArrayBase<hkbClipTrigger>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkbClipTrigger>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkbClipTrigger>::_setSize(hkMemoryAllocator &, int);
template short * hkArrayBase<short>::begin();
template void hkArrayBase<hkaAnimationSampleOnlyJob::AnimationData>::clear();
template void hkArrayBase<hkbClipGenerator::Echo>::clear();
template void hkArrayBase<hkbClipTrigger>::clear();
template void hkArray<hkbClipTrigger, hkContainerHeapAllocator>::clearAndDeallocate();
template unsigned int hkFlags<hkbEventInfo::Flags, unsigned int>::get() const;
template int hkArrayBase<hkaAnimationSampleOnlyJob::AnimationData>::getCapacity() const;
template int hkArrayBase<hkbClipGenerator::Echo>::getCapacity() const;
template int hkArrayBase<hkbClipTrigger>::getCapacity() const;
template int hkArrayBase<hkbClipGenerator::Echo>::getSize() const;
template int hkArrayBase<hkbAnimationBindingWithTriggers::Trigger>::getSize() const;
template int hkArrayBase<hkbEventInfo>::getSize() const;
template void hkRefPtr<hkaAnimation>::setAndDontIncrementRefCount(hkaAnimation *);
template void hkRefPtr<hkaAnimationBinding>::setAndDontIncrementRefCount(hkaAnimationBinding *);
template void hkRefPtr<hkaDefaultAnimationControl>::setAndDontIncrementRefCount(hkaDefaultAnimationControl *);
template void hkRefPtr<hkbClipTriggerArray>::setAndDontIncrementRefCount(hkbClipTriggerArray *);
template void hkArray<hkbClipTrigger, hkContainerHeapAllocator>::setSize(int);
template hkaAnimatedReferenceFrame const * hkRefPtr<hkaAnimatedReferenceFrame const>::val() const;
template hkbUnloadedAnimationListener * hkRefPtr<hkbUnloadedAnimationListener>::val() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(hkaAnimationSampleOnlyJob::AnimationData *p) { p->hkaAnimationSampleOnlyJob::AnimationData::~AnimationData(); }
#pragma inline_depth()
