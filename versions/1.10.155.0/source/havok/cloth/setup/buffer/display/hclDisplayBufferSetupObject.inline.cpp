// The inline functions and templates of headers that the original's compiler wrote out for hclDisplayBufferSetupObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/cloth/cloth/buffer/hclbufferdefinition.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
template void hkArrayUtil::constructWithCopy<hclBufferDefinition *>(hclBufferDefinition **, int, hclBufferDefinition *const &, hkTrait::TraitBool<1>);
template void hkArray<hclBufferDefinition *, hkContainerHeapAllocator>::pushBack(hclBufferDefinition *const &);
#endif
