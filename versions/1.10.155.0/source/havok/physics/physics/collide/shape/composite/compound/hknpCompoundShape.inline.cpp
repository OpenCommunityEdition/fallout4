// The inline functions and templates of headers that the original's compiler wrote out for hknpCompoundShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkSignal0;
class __declspec(dllexport) hknpScaledConvexShapeBase;
class __declspec(dllexport) hknpCompoundShape;
struct __declspec(dllexport) hknpShapeInstance;
class __declspec(dllexport) hkMatrix4f;
class __declspec(dllexport) hkSimdFloat32;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/array/hkfixedinplacearray.h"
#include "havok/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hksignalslots.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/collide/shape/composite/compound/hknpcompoundshape.h"
#include "havok/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h"
#include "havok/physics/physics/collide/shape/decorator/scaled/hknpscaledconvexshape.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"
#include "havok/physics/physics/collide/shape/hknpshapesignals.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/common/geometryutilities/inertia/hkinertiatensorcomputer.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpcompoundshape.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h"
#include "havok/source/physics/physics/collide/shape/decorator/scaled/hknpscaledconvexshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapesignals.h"

int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
unsigned char (*phkMath_max2_unsigned_char_unsigned_char)(unsigned char, unsigned char) = &hkMath::max2<unsigned char, unsigned char>;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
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
template hkSignal1<unsigned char>::hkSignal1(char const *);
template hkArray<hkFreeListArrayElement<hknpShapeInstance>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkFreeListArrayElement<hknpShapeInstance>>::~hkArrayBase();
template hkFreeListArray<hknpShapeInstance, hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, 8, hknpShapeInstance>::~hkFreeListArray();
template hkLocalArray<hkMassElement>::~hkLocalArray();
template hkSignal1<unsigned char>::~hkSignal1();
template bool hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>::operator!=(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>) const;
template hkFreeListArrayElement<hknpShapeInstance> & hkArrayBase<hkFreeListArrayElement<hknpShapeInstance>>::operator[](int);
template void hkFreeListArray<hknpShapeInstance, hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, 8, hknpShapeInstance>::_clear(hkTrait::TraitBool<1>);
template void hkArrayBase<hkFreeListArrayElement<hknpShapeInstance>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkSignal1<unsigned char>::_fire(unsigned char);
template hkResult hkArrayBase<hkFreeListArrayElement<hknpShapeInstance>>::_reserveExactly(hkMemoryAllocator &, int);
template hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> hkFreeListArray<hknpShapeInstance, hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, 8, hknpShapeInstance>::allocate(hknpShapeInstance const &);
template void hkArrayBase<hkFreeListArrayElement<hknpShapeInstance>>::clear();
template void hkFreeListArray<hknpShapeInstance, hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, 8, hknpShapeInstance>::clear();
template void hkArray<hkFreeListArrayElement<hknpShapeInstance>, hkContainerHeapAllocator>::clearAndDeallocate();
template hkFreeListArrayElement<hknpShapeInstance> * hkArrayBase<hkFreeListArrayElement<hknpShapeInstance>>::expandByUnchecked(int);
template hknpShapeTagPathEntry & hkFixedInplaceArray<hknpShapeTagPathEntry, 8>::expandOne();
template void hkSignal1<unsigned char>::fire(unsigned char);
template unsigned char hkFlags<hknpShapeSignals::MutationFlagsEnum, unsigned char>::get() const;
template int hkArrayBase<hkFreeListArrayElement<hknpShapeInstance>>::getCapacity() const;
template void hkFlags<hknpShapeSignals::MutationFlagsEnum, unsigned char>::orWith(unsigned char);
template hkResult hkArray<hkFreeListArrayElement<hknpShapeInstance>, hkContainerHeapAllocator>::reserveExactly(int);
template short hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>::valueUnchecked() const;
template hkBool hkLocalArray<hkMassElement>::wasReallocated() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hknpShape::ConvexRadiusDisplayMode a0) { ::new (p) hknpShape::BuildSurfaceGeometryConfig(a0); }
void EmitCall2(void *p) { ::new (p) hknpShapeSignals::ShapeDestroyedSignal(); }
void EmitCall3(void *p) { ::new (p) hknpShapeSignals::ShapeMutatedSignal(); }
#pragma inline_depth()
