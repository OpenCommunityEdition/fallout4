// The inline functions and templates of headers that the original's compiler wrote out for hknpCollision2DFastProcessUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"

template unsigned int hkVector4f::allLess<4>(hkVector4f const &) const;
template void hkVector4f::broadcast<0>();
template hkVector4fComparison const * hkAddByteOffsetConst<hkVector4fComparison>(hkVector4fComparison const *, __int64);

#ifdef BETAVERSION
template int hkVector4f::getIndexOfMinComponent<4>() const;
#endif
