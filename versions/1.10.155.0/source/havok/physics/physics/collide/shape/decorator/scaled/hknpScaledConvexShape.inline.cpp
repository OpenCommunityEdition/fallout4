// The inline functions and templates of headers that the original's compiler wrote out for hknpScaledConvexShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpScaledConvexShape;
class __declspec(dllexport) hknpScaledConvexShapeBase;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/geometry/internal/types/hkcdvertex.h"
#include "havok/source/physics/physics/collide/shape/decorator/scaled/hknpscaledconvexshape.h"

template unsigned int hkVector4f::allComponentsEqual<3>() const;
template unsigned int hkVector4f::allExactlyEqual<3>(hkVector4f const &) const;
template hkFixedArray<hkcdVertex>::hkFixedArray();
template hkInplaceArray<hkVector4f, 64, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkLocalBuffer<hkcdVertex>::hkLocalBuffer(int, char const *);
template hkPadSpu<hkcdVertex *>::hkPadSpu();
template hkInplaceArray<hkVector4f, 64, hkContainerHeapAllocator>::~hkInplaceArray();
template hkLocalBuffer<hkcdVertex>::~hkLocalBuffer();
template void hkPadSpu<hkcdVertex *>::operator=(hkcdVertex *);
template hkcdVertex & hkFixedArray<hkcdVertex>::operator[](int);
template hkPadSpu<hkcdVertex *>::operator hkcdVertex *() const;
template hkcdVertex * hkFixedArray<hkcdVertex>::begin();
template hkcdVertex * hkPadSpu<hkcdVertex *>::val() const;
