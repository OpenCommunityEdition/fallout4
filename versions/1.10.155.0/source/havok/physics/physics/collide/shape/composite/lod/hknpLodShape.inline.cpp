// The inline functions and templates of headers that the original's compiler wrote out for hknpLodShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpLodShape;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkfixedinplacearray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/collide/shape/composite/lod/hknplodshape.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/collide/shape/composite/lod/hknplodshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"

int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template void hkReferencedObject::removeReferences<hknpShape>(hknpShape const *const *, int, int);
template hkFixedInplaceArray<unsigned int, 10>::hkFixedInplaceArray();
template hknpShape *const & hkArrayBase<hknpShape *>::operator[](int) const;
template hknpLodShape::LevelOfDetailInfo const & hkArrayBase<hknpLodShape::LevelOfDetailInfo>::operator[](int) const;
template unsigned int * hkFixedInplaceArray<unsigned int, 10>::begin();
template unsigned int & hkFixedInplaceArray<unsigned int, 10>::expandOne();
template int hkArrayBase<hknpShape *>::getSize() const;
template void hkFixedInplaceArray<unsigned int, 10>::pushBack(unsigned int const &);
template void hkFixedInplaceArray<unsigned int, 10>::pushBackUnchecked(unsigned int const &);
