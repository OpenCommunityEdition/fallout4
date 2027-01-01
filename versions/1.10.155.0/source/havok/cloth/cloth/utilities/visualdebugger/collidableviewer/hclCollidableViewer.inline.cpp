// The inline functions and templates of headers that the original's compiler wrote out for hclCollidableViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclClothContextWorldListener;
class __declspec(dllexport) hclCollidableViewer;
class __declspec(dllexport) hclTaperedCapsuleShape;
class __declspec(dllexport) hclCapsuleShape;
class __declspec(dllexport) hclConvexHeightFieldShape;
class __declspec(dllexport) hclClothContext;
class __declspec(dllexport) hclPlaneShape;
class __declspec(dllexport) hclCollidable;
class __declspec(dllexport) hclSphereShape;

#include <xmmintrin.h>
#include "havok/cloth/cloth/collide/shape/capsule/hclcapsuleshape.h"
#include "havok/cloth/cloth/collide/shape/convexheightfield/hclconvexheightfieldshape.h"
#include "havok/cloth/cloth/collide/shape/hclshape.h"
#include "havok/cloth/cloth/collide/shape/plane/hclplaneshape.h"
#include "havok/cloth/cloth/collide/shape/sphere/hclsphereshape.h"
#include "havok/cloth/cloth/collide/shape/taperedcapsule/hcltaperedcapsuleshape.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/collide/hclcollidable.h"
#include "havok/source/cloth/cloth/utilities/visualdebugger/collidableviewer/hclcollidableviewer.h"
#include "havok/source/cloth/cloth/utilities/visualdebugger/hclclothcontext.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template struct EmitConversion<hkEnum<hclShapeType, int>, hclShapeType>;
