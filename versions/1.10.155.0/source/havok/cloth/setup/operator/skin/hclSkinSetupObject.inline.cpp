// The inline functions and templates of headers that the original's compiler wrote out for hclSkinSetupObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hclBoneSpaceSkinPNOperator;
class __declspec(dllexport) hclBoneSpaceSkinPNTBOperator;
class __declspec(dllexport) hclBoneSpaceSkinPNTOperator;
class __declspec(dllexport) hclBoneSpaceSkinPOperator;
class __declspec(dllexport) hclObjectSpaceSkinPNOperator;
class __declspec(dllexport) hclObjectSpaceSkinPNTBOperator;
class __declspec(dllexport) hclObjectSpaceSkinPNTOperator;
class __declspec(dllexport) hclObjectSpaceSkinPOperator;
class __declspec(dllexport) hclSkinOperator;
#endif

#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/cloth/cloth/operator/bonespaceskin/hclbonespaceskinpnoperator.h"
#include "havok/cloth/cloth/operator/bonespaceskin/hclbonespaceskinpntboperator.h"
#include "havok/cloth/cloth/operator/bonespaceskin/hclbonespaceskinpntoperator.h"
#include "havok/cloth/cloth/operator/bonespaceskin/hclbonespaceskinpoperator.h"
#include "havok/cloth/cloth/operator/objectspaceskin/hclobjectspaceskinpnoperator.h"
#include "havok/cloth/cloth/operator/objectspaceskin/hclobjectspaceskinpntboperator.h"
#include "havok/cloth/cloth/operator/objectspaceskin/hclobjectspaceskinpntoperator.h"
#include "havok/cloth/cloth/operator/objectspaceskin/hclobjectspaceskinpoperator.h"
#include "havok/cloth/cloth/operator/skin/hclskinoperator.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
float (*phkMath_sqrt)(const float) = &hkMath::sqrt;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
template void hkArrayUtil::construct<char const *>(char const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<signed char>(signed char *, int, signed char const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hclSkinOperator::BoneInfluence>(hclSkinOperator::BoneInfluence *, int, hclSkinOperator::BoneInfluence const &, hkTrait::TraitBool<0>);
template hclSkinOperator::BoneInfluence const * hkAddByteOffsetConst<hclSkinOperator::BoneInfluence>(hclSkinOperator::BoneInfluence const *, __int64);
template hkLocalArray<bool>::hkLocalArray(int);
template hkLocalArray<bool>::~hkLocalArray();
template hkArray<hkMatrix4f, hkContainerHeapAllocator> & hkArray<hkMatrix4f, hkContainerHeapAllocator>::operator=(hkArray<hkMatrix4f, hkContainerHeapAllocator> const &);
template hclSkinOperator::BoneInfluence & hkArrayBase<hclSkinOperator::BoneInfluence>::operator[](int);
template void hkArrayBase<hclSkinOperator::BoneInfluence>::_pushBack(hkMemoryAllocator &, hclSkinOperator::BoneInfluence const &);
template void hkArrayBase<signed char>::_setSize(hkMemoryAllocator &, int, signed char const &);
template void hkArray<hclSkinOperator::BoneInfluence, hkContainerHeapAllocator>::pushBack(hclSkinOperator::BoneInfluence const &);
template void hkArray<signed char, hkContainerHeapAllocator>::setSize(int, signed char const &);
template void hkArrayBase<unsigned short>::setSizeUnchecked(int);
template void hkArrayBase<char const *>::setSizeUnchecked(int);
template hkBool hkLocalArray<bool>::wasReallocated() const;
#endif
