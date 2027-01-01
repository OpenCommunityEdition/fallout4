// The inline functions and templates of headers that the original's compiler wrote out for hknpRagdollKeyFrameHierarchyUtility.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpragdollkeyframehierarchyutility.local.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hknpRagdollKeyFrameHierarchyUtility::MatrixCache * hkAllocateStack<hknpRagdollKeyFrameHierarchyUtility::MatrixCache>(int, char const *);
template void hkDeallocateStack<hknpRagdollKeyFrameHierarchyUtility::MatrixCache>(hknpRagdollKeyFrameHierarchyUtility::MatrixCache *, int);
template hkFixedArray<hknpRagdollKeyFrameHierarchyUtility::MatrixCache>::hkFixedArray();
template hkLocalBuffer<hknpRagdollKeyFrameHierarchyUtility::MatrixCache>::hkLocalBuffer(int, char const *);
template hkPadSpu<hknpRagdollKeyFrameHierarchyUtility::MatrixCache *>::hkPadSpu();
template hkLocalBuffer<hknpRagdollKeyFrameHierarchyUtility::MatrixCache>::~hkLocalBuffer();
template void hkPadSpu<hknpRagdollKeyFrameHierarchyUtility::MatrixCache *>::operator=(hknpRagdollKeyFrameHierarchyUtility::MatrixCache *);
template hknpRagdollKeyFrameHierarchyUtility::MatrixCache & hkFixedArray<hknpRagdollKeyFrameHierarchyUtility::MatrixCache>::operator[](int);
template struct EmitConversion<hkPadSpu<hknpRagdollKeyFrameHierarchyUtility::MatrixCache *>, hknpRagdollKeyFrameHierarchyUtility::MatrixCache *>;
template hknpRagdollKeyFrameHierarchyUtility::MatrixCache * hkPadSpu<hknpRagdollKeyFrameHierarchyUtility::MatrixCache *>::val() const;
