// The inline functions and templates of headers that the original's compiler wrote out for hclCharacterUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMatrix4f;

#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/source/cloth/cloth/collide/hclcollidable.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

template unsigned __int64 hkPointerMap<hclCollidable const *, hclCollidable const *, hkContainerHeapAllocator>::StoreCast<hclCollidable const *>(hclCollidable const *);
template hclSimClothInstance::ConstraintInstanceData const & hkArrayBase<hclSimClothInstance::ConstraintInstanceData>::operator[](int) const;
template unsigned __int64 hkPointerMapCast<hclCollidable const *, unsigned __int64>::StoreCast(hclCollidable const *);
template unsigned int hkPointerMap<hclCollidable const *, hclCollidable const *, hkContainerHeapAllocator>::insert(hclCollidable const *, hclCollidable const *);
