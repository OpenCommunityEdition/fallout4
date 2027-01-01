// The inline functions and templates of headers that the original's compiler wrote out for hkbAnimatedSkeletonGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/animation/animation/playback/hkaanimatedskeleton.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkRefPtr<hkaAnimatedSkeleton>::hkRefPtr(hkRefPtr<hkaAnimatedSkeleton> const &);
template hkRefPtr<hkaAnimatedSkeleton>::hkRefPtr<hkaAnimatedSkeleton>();
template hkRefPtr<hkaAnimatedSkeleton>::~hkRefPtr<hkaAnimatedSkeleton>();
template void hkRefPtr<hkaAnimatedSkeleton>::operator=(hkaAnimatedSkeleton *);
template hkaAnimatedSkeleton * hkRefPtr<hkaAnimatedSkeleton>::operator->() const;
