// The inline functions and templates of headers that the original's compiler wrote out for hkSkinnedRefMeshShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkSkinnedRefMeshShape;

#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/geometryutilities/mesh/skin/hkskinnedmeshshape.h"
#include "havok/common/geometryutilities/mesh/skin/hkskinnedrefmeshshape.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkRefPtr<hkSkinnedMeshShape>::hkRefPtr(hkSkinnedMeshShape *);
template hkRefPtr<hkSkinnedMeshShape>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkSkinnedMeshShape>::~hkRefPtr();
template void hkRefPtr<hkSkinnedMeshShape>::operator=(hkSkinnedMeshShape *);
template hkSkinnedMeshShape * hkRefPtr<hkSkinnedMeshShape>::val() const;
