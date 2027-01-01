// The inline functions and templates of headers that the original's compiler wrote out for hknpCompoundShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpScaledConvexShapeBase;
class __declspec(dllexport) hknpCompoundShape;
class __declspec(dllexport) hkMatrix4f;
class __declspec(dllexport) hkSimdFloat32;
struct __declspec(dllexport) hknpShapeInstance;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/array/hkfixedinplacearray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/geometryutilities/inertia/hkinertiatensorcomputer.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpcompoundshape.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h"
#include "havok/source/physics/physics/collide/shape/decorator/scaled/hknpscaledconvexshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapesignals.h"

template void hkArrayUtil::construct<hkFreeListArrayElement<hknpShapeInstance>>(hkFreeListArrayElement<hknpShapeInstance> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkFreeListArrayElement<hknpShapeInstance>>(hkFreeListArrayElement<hknpShapeInstance> *, int, hkTrait::TraitBool<1>);
template hkMassElement * hkAllocateStack<hkMassElement>(int, char const *);
template void hkDeallocateStack<hkMassElement>(hkMassElement *, int);
template hkArray<hkFreeListArrayElement<hknpShapeInstance>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkFreeListArrayElement<hknpShapeInstance>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkFreeListArrayElement<hknpShapeInstance>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkFreeListArrayElement<hknpShapeInstance>>::hkArrayBase();
template hkFlags<hknpShapeSignals::MutationFlagsEnum, unsigned char>::hkFlags(unsigned char);
template hkFreeListArray<hknpShapeInstance, hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, 8, hknpShapeInstance>::hkFreeListArray(hkFinishLoadedObjectFlag);
template hkFreeListArray<hknpShapeInstance, hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, 8, hknpShapeInstance>::hkFreeListArray();
template hkLocalArray<hkMassElement>::hkLocalArray(int);
template hkRefPtr<hknpShape const>::hkRefPtr(hkRefPtr<hknpShape const> const &);
template hkArray<hkFreeListArrayElement<hknpShapeInstance>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkFreeListArrayElement<hknpShapeInstance>>::~hkArrayBase();
template hkLocalArray<hkMassElement>::~hkLocalArray();
template bool hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>::operator!=(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>) const;
template hkFreeListArrayElement<hknpShapeInstance> & hkArrayBase<hkFreeListArrayElement<hknpShapeInstance>>::operator[](int);
template void hkArrayBase<hkFreeListArrayElement<hknpShapeInstance>>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkFreeListArrayElement<hknpShapeInstance>>::_reserveExactly(hkMemoryAllocator &, int);
template void hkArrayBase<hkFreeListArrayElement<hknpShapeInstance>>::clear();
template void hkArray<hkFreeListArrayElement<hknpShapeInstance>, hkContainerHeapAllocator>::clearAndDeallocate();
template hkFreeListArrayElement<hknpShapeInstance> * hkArrayBase<hkFreeListArrayElement<hknpShapeInstance>>::expandByUnchecked(int);
template hknpShapeTagPathEntry & hkFixedInplaceArray<hknpShapeTagPathEntry, 8>::expandOne();
template unsigned char hkFlags<hknpShapeSignals::MutationFlagsEnum, unsigned char>::get() const;
template int hkArrayBase<hkFreeListArrayElement<hknpShapeInstance>>::getCapacity() const;
template void hkFlags<hknpShapeSignals::MutationFlagsEnum, unsigned char>::orWith(unsigned char);
template hkResult hkArray<hkFreeListArrayElement<hknpShapeInstance>, hkContainerHeapAllocator>::reserveExactly(int);
template short hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>::valueUnchecked() const;
template hkBool hkLocalArray<hkMassElement>::wasReallocated() const;
