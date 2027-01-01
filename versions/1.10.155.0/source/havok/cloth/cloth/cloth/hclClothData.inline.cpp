// The inline functions and templates of headers that the original's compiler wrote out for hclClothData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclClothInstance;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/cloth/cloth/buffer/hclbufferdefinition.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothdata.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothpose.h"
#include "havok/source/cloth/cloth/state/hclclothstate.h"
#include "havok/source/cloth/cloth/transformset/hcltransformsetdefinition.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hclBufferDefinition const *, hkContainerHeapAllocator>::hkArray();
template hkArray<hclClothState const *, hkContainerHeapAllocator>::hkArray();
template hkArray<hclOperator const *, hkContainerHeapAllocator>::hkArray();
template hkArray<hclSimClothData const *, hkContainerHeapAllocator>::hkArray();
template hkArray<hclTransformSetDefinition const *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclBufferDefinition const *>::hkArrayBase();
template hkArrayBase<hclClothState const *>::hkArrayBase();
template hkArrayBase<hclOperator const *>::hkArrayBase();
template hkArrayBase<hclSimClothData const *>::hkArrayBase();
template hkArrayBase<hclTransformSetDefinition const *>::hkArrayBase();
template hclBufferDefinition const *& hkArrayBase<hclBufferDefinition const *>::operator[](int);
template hclClothState const *& hkArrayBase<hclClothState const *>::operator[](int);
template hclOperator const *& hkArrayBase<hclOperator const *>::operator[](int);
template hclSimClothPose const *const & hkArrayBase<hclSimClothPose const *>::operator[](int) const;
template hclTransformSetDefinition const *& hkArrayBase<hclTransformSetDefinition const *>::operator[](int);
template int hkArrayBase<hclOperator const *>::getSize() const;
