// The inline functions and templates of headers that the original's compiler wrote out for hkLocalFrame.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkSimpleLocalFrame;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/localframe/hklocalframe.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template void hkArrayUtil::constructWithCopy<hkLocalFrame const *>(hkLocalFrame const **, int, hkLocalFrame const *const &, hkTrait::TraitBool<1>);
template hkLocalFrame *& hkArrayBase<hkLocalFrame *>::operator[](int);
template hkLocalFrame *const & hkArrayBase<hkLocalFrame *>::operator[](int) const;
template void hkArrayBase<hkLocalFrame const *>::_pushBack(hkMemoryAllocator &, hkLocalFrame const *const &);
template int hkArrayBase<hkLocalFrame const *>::getCapacity() const;

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
#endif
