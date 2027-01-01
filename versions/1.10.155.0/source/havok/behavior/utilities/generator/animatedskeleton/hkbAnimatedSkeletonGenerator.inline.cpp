// The inline functions and templates of headers that the original's compiler wrote out for hkbAnimatedSkeletonGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbAnimatedSkeletonGenerator;
class __declspec(dllexport) hkaAnimatedSkeleton;

#include "havok/animation/animation/playback/hkaanimatedskeleton.h"
#include "havok/behavior/utilities/generator/animatedskeleton/hkbanimatedskeletongenerator.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkRefPtr<hkaAnimatedSkeleton>::hkRefPtr(hkRefPtr<hkaAnimatedSkeleton> const &);
template hkRefPtr<hkaAnimatedSkeleton>::hkRefPtr();
template hkRefPtr<hkaAnimatedSkeleton>::~hkRefPtr();
template void hkRefPtr<hkaAnimatedSkeleton>::operator=(hkaAnimatedSkeleton *);
template hkaAnimatedSkeleton * hkRefPtr<hkaAnimatedSkeleton>::operator->() const;
