// The inline functions and templates of headers that the original's compiler wrote out for hkbJigglerGroup.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbBoneIndexArray;

#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/behavior/behavior/character/hkbboneindexarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkRefPtr<hkbBoneIndexArray>::hkRefPtr();
template void hkRefPtr<hkbBoneIndexArray>::operator=(hkRefPtr<hkbBoneIndexArray> const &);
template void hkRefPtr<hkbBoneIndexArray>::setAndDontIncrementRefCount(hkbBoneIndexArray *);
template hkbBoneIndexArray * hkRefPtr<hkbBoneIndexArray>::val() const;
