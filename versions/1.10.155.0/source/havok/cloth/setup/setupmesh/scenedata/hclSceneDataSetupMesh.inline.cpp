// The inline functions and templates of headers that the original's compiler wrote out for hclSceneDataSetupMesh.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/scenedata/mesh/hkxmesh.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkRefPtr<hkxMesh::UserChannelInfo> const & hkArrayBase<hkRefPtr<hkxMesh::UserChannelInfo>>::operator[](int) const;
template hkxMesh::UserChannelInfo * hkRefPtr<hkxMesh::UserChannelInfo>::val() const;
#endif
