#pragma once
// The base types of Havok for the older parts (NAME.partN.cpp): those of the headers in source/havok, and the short names of the basic types.
#include <stddef.h>
#include <intrin.h>
#undef small  // of windows.h
#undef interface

typedef signed char hkInt8; typedef signed char hkChar; typedef unsigned char hkUint8; typedef unsigned char hkUchar;
typedef short hkInt16; typedef unsigned short hkUint16; typedef int hkInt32; typedef unsigned int hkUint32;
typedef __int64 hkInt64; typedef unsigned __int64 hkUint64; typedef __int64 hkLong; typedef unsigned __int64 hkUlong; typedef unsigned __int64 hk_size_t;
typedef float hkFloat32; typedef double hkDouble64; typedef float hkReal; typedef float hkTime;
typedef unsigned int hkBool32; typedef unsigned __int64 hkBoolLL; typedef unsigned short hkObjectIndex;
typedef __m128 hkQuadFloat32; typedef __m128 hkQuadReal; typedef __m128 hkSingleFloat32; typedef __m128 hkVector4fMask; typedef __m128i hkQuadUint; typedef __m128i hkSingleInt128; typedef __m128d hkSingleDouble64;

// The older parts read the value of a handle directly.
#define protected public
#include "havok/source/common/base/types/hkhandle.h"
#undef protected
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/array/hksmallarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/container/string/hkstringbuf.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/header/hkmathheaderforwarddeclarations.h"
#include "havok/common/base/math/header/hkmathheaderunions.h"
#include "havok/common/base/math/largeint/hkint128vector4.h"
#include "havok/common/base/math/largeint/hkint64vector4.h"
#include "havok/common/base/math/largeint/hksimdint.h"
#include "havok/common/base/math/matrix/hkmatrix3d.h"
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hkmatrix4d.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/matrix/hkmatrix6d.h"
#include "havok/common/base/math/matrix/hkmatrix6f.h"
#include "havok/common/base/math/matrix/hkmatrixdecomposition.h"
#include "havok/common/base/math/matrix/hkmatrixdnm.h"
#include "havok/common/base/math/matrix/hkmatrixfnm.h"
#include "havok/common/base/math/matrix/hkrotationd.h"
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/matrix/hktransformd.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/qstransform/hkqstransformd.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/qtransform/hkqtransform.h"
#include "havok/common/base/math/qtransform/hkqtransformd.h"
#include "havok/common/base/math/qtransform/hkqtransformf.h"
#include "havok/common/base/math/quaternion/hkquaterniond.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/quaternion/hkquaternionutil.h"
#include "havok/common/base/math/types/mx/hkmxmathtypes.h"
#include "havok/common/base/math/types/sse/hkssemathtypes.h"
#include "havok/common/base/math/vector/hk4xvector2d.h"
#include "havok/common/base/math/vector/hk4xvector2f.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkpackedvector3.h"
#include "havok/common/base/math/vector/hksimddouble64.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector2d.h"
#include "havok/common/base/math/vector/hkvector2f.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/math/vector/hkvector4dcomparison.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/math/vector/hkvector4util.h"
#include "havok/common/base/math/vector/hkvectornd.h"
#include "havok/common/base/math/vector/hkvectornf.h"
#include "havok/common/base/math/vector/mx/hkmxhalf8.h"
#include "havok/common/base/math/vector/mx/hkmxmaskd.h"
#include "havok/common/base/math/vector/mx/hkmxmaskf.h"
#include "havok/common/base/math/vector/mx/hkmxquaternionf.h"
#include "havok/common/base/math/vector/mx/hkmxreald.h"
#include "havok/common/base/math/vector/mx/hkmxrealf.h"
#include "havok/common/base/math/vector/mx/hkmxsinglef.h"
#include "havok/common/base/math/vector/mx/hkmxvectord.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/allocator/lifo/hklifoallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerarraylayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerstringptrlayouthandler.h"
#include "havok/common/base/object/hkbaseobject.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/object/hksingleton.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkcustomattributes.h"
#include "havok/common/base/system/error/hkerror.h"
#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/common/base/system/io/writer/array/hkarraystreamwriter.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefvariant.h"
#include "havok/common/base/types/hkufloat8.h"
#include "havok/geometry/collide/datastructures/planar/predicates/hkcdplanargeometrypredicates.h"
#include "havok/geometry/collide/datastructures/planar/utils/hkcdmatherrorboundscalculator.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/math/symmetricmatrix/hksymmetricmatrix3.h"
#include "havok/source/common/base/math/vector/hkpackedvector3.h"
#include "havok/source/common/base/memory/system/util/hkmemorysnapshot.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/reflection/registry/hkvtableclassregistry.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/source/common/base/thread/thread/hkthreadlocaldata.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/hkbasedefs.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"

typedef const hkVector4f &hkVector4fParameter; typedef const hkVector4f &hkVector4Parameter;
typedef const hkVector4fComparison &hkVector4fComparisonParameter; typedef const hkVector4fComparison &hkVector4ComparisonParameter;
typedef const hkSimdFloat32 &hkSimdFloat32Parameter; typedef const hkSimdFloat32 &hkSimdRealParameter;
typedef const hkQuaternionf &hkQuaternionfParameter; typedef const hkQuaternionf &hkQuaternionParameter; typedef const hkIntVector &hkIntVectorParameter;
typedef hkQsTransformf hkQsTransform; typedef hkVector4f hkVector4; typedef hkSimdFloat32 hkSimdReal; typedef hkVector4fComparison hkVector4Comparison;
typedef const hkVector4d &hkVector4dParameter; typedef const hkSimdDouble64 &hkSimdDouble64Parameter; typedef const hkQuaterniond &hkQuaterniondParameter;
typedef hkMatrix3f hkMatrix3; typedef hkMatrix4f hkMatrix4; typedef hkRotationf hkRotation; typedef hkTransformf hkTransform; typedef hkQuaternionf hkQuaternion;

#ifndef HK_NEXT_MULTIPLE_OF
#define HK_NEXT_MULTIPLE_OF(size, value) (((value) + (size) - 1) & ~((size) - 1))
#endif
#ifndef HK_MASKTOCMP_F
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison
#endif
