// The inline functions and templates of headers that the original's compiler wrote out for InternalhknpCompoundShapeInternalsReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hkcdDynamicTree { struct __declspec(dllexport) AnisotropicMetric; }
namespace hkcdDynamicTree { class __declspec(dllexport) DefaultTree32Storage; }
namespace hkcdStaticTree { class __declspec(dllexport) DefaultTreeStorage6; }
namespace hkcdDynamicTree { struct __declspec(dllexport) DynamicStorage16; }
namespace hkcdStaticTree { class __declspec(dllexport) DynamicStorage6; }
struct __declspec(dllexport) hknpCompoundShapeInternalsKeyMask;
struct __declspec(dllexport) hknpCompoundShapeKeyMask;
struct __declspec(dllexport) hknpDynamicCompoundShapeData;
struct __declspec(dllexport) hknpDynamicCompoundShapeTree;
struct __declspec(dllexport) hknpShapeKeyMask;
struct __declspec(dllexport) hknpStaticCompoundShapeData;
struct __declspec(dllexport) hknpStaticCompoundShapeTree;
class __declspec(dllexport) hkBaseObject;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreemetrics.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h"
#include "havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h"
#include "havok/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h"
#include "havok/physics/physics/collide/shape/composite/compound/hknpcompoundshape.h"
#include "havok/physics/physics/collide/shape/hknpshapekeymask.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpcompoundshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapekeymask.h"
#include "havok/common/base/object/hkbaseobject.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::Codec32>::DefaultDynamicStorage(hkFinishLoadedObjectFlag);
template hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::Codec32>::DynamicStorage(hkFinishLoadedObjectFlag);
template hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6>::DynamicStorage(hkFinishLoadedObjectFlag);
template hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::Tree(hkFinishLoadedObjectFlag);
template hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Tree(hkFinishLoadedObjectFlag);
template hkArray<unsigned int, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hknpShapeKeyMask *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkcdDynamicTree::Codec32, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkcdStaticTree::Codec3Axis6, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<unsigned int>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hknpShapeKeyMask *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkcdDynamicTree::Codec32>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkcdStaticTree::Codec3Axis6>::hkArrayBase(hkFinishLoadedObjectFlag);
