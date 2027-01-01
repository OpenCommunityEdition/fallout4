// The inline functions and templates of headers that the original's compiler wrote out for hknpDynamicCompoundShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpDynamicCompoundShape;

#include "havok/source/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/dynamic/hknpdynamiccompoundshape.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"

template void hkRefPtr<hknpShape const>::operator=(hkRefPtr<hknpShape const> const &);
template hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>::invalid();
template unsigned int hkFreeListArray<hknpShapeInstance, hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, 8, hknpShapeInstance>::isFull() const;
