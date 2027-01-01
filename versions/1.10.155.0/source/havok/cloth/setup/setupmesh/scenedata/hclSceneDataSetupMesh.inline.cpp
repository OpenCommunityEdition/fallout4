// The inline functions and templates of headers that the original's compiler wrote out for hclSceneDataSetupMesh.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/scenedata/mesh/hkxmesh.h"
#endif

#ifdef BETAVERSION
template hkRefPtr<hkxMesh::UserChannelInfo> const & hkArrayBase<hkRefPtr<hkxMesh::UserChannelInfo>>::operator[](int) const;
template hkxMesh::UserChannelInfo * hkRefPtr<hkxMesh::UserChannelInfo>::val() const;
#endif
