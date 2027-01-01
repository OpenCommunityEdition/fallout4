// The inline functions and templates of headers that the original's compiler wrote out for hclClothSetupExecutionShadowing.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hclInputConvertOperator;
class __declspec(dllexport) hclOutputConvertOperator;
class __declspec(dllexport) hclShadowBufferDefinition;
class __declspec(dllexport) hclStaticShadowBufferDefinition;
#endif

#ifdef BETAVERSION
#include "havok/cloth/cloth/buffer/shadow/hclshadowbufferdefinition.h"
#include "havok/cloth/cloth/buffer/staticshadow/hclstaticshadowbufferdefinition.h"
#include "havok/cloth/cloth/operator/convert/hclinputconvertoperator.h"
#include "havok/cloth/cloth/operator/convert/hcloutputconvertoperator.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/cloth/cloth/operator/convert/hclruntimeconversioninfo.h"
#include "havok/source/cloth/cloth/state/hclclothstate.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#endif

#ifdef BETAVERSION
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template void hkArrayUtil::constructWithCopy<hclClothState::BufferAccess>(hclClothState::BufferAccess *, int, hclClothState::BufferAccess const &, hkTrait::TraitBool<0>);
template hclClothState::BufferAccess const * hkAddByteOffsetConst<hclClothState::BufferAccess>(hclClothState::BufferAccess const *, __int64);
template hkBool hkEnum<hclRuntimeConversionInfo::VectorConversion, unsigned char>::operator==(hclRuntimeConversionInfo::VectorConversion) const;
template void hkArrayBase<unsigned int>::_insertAt(hkMemoryAllocator &, int, unsigned int const &);
template void hkArrayBase<hclClothState::BufferAccess>::_pushBack(hkMemoryAllocator &, hclClothState::BufferAccess const &);
template unsigned int hkMapOperations<int>::equal(int, int);
template void hkMapOperations<int>::invalidate(int &);
template unsigned int hkMapOperations<int>::isValid(int);
template void hkArray<hclClothState::BufferAccess, hkContainerHeapAllocator>::pushBack(hclClothState::BufferAccess const &);
#endif
