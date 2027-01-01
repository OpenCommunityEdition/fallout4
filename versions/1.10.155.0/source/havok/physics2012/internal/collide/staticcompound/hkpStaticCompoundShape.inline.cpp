// The inline functions and templates of headers that the original's compiler wrote out for hkpStaticCompoundShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
namespace hkcdStaticTree { class __declspec(dllexport) DefaultTreeStorage6; }
class __declspec(dllexport) hkVector4f;
class __declspec(dllexport) hkQsTransformf;
#endif

#ifdef BETAVERSION
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#endif

#ifdef BETAVERSION
template void hkArray<unsigned int, hkContainerHeapAllocator>::append<unsigned int>(hkArrayBase<unsigned int> const &);
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::copyTo<hkcdDynamicTree::DefaultTree48Storage>(hkcdDynamicTree::DefaultTree48Storage &) const;
template unsigned int hkPointerMapCast<unsigned int, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<unsigned int, unsigned __int64>::StoreCast(unsigned int);
#endif
