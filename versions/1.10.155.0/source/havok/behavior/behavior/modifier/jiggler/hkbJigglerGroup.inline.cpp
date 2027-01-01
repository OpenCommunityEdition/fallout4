// The inline functions and templates of headers that the original's compiler wrote out for hkbJigglerGroup.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbBoneIndexArray;

#include "havok/source/behavior/behavior/character/hkbboneindexarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkRefPtr<hkbBoneIndexArray>::hkRefPtr<hkbBoneIndexArray>();
template void hkRefPtr<hkbBoneIndexArray>::operator=(hkRefPtr<hkbBoneIndexArray> const &);
template void hkRefPtr<hkbBoneIndexArray>::setAndDontIncrementRefCount(hkbBoneIndexArray *);
template hkbBoneIndexArray * hkRefPtr<hkbBoneIndexArray>::val() const;
