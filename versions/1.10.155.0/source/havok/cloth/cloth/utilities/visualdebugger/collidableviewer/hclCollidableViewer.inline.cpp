// The inline functions and templates of headers that the original's compiler wrote out for hclCollidableViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hclCollidableViewer;
class __declspec(dllexport) hclClothContextWorldListener;
class __declspec(dllexport) hclConvexHeightFieldShape;
class __declspec(dllexport) hclCollidable;
#endif

#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/cloth/cloth/collide/shape/convexheightfield/hclconvexheightfieldshape.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/collide/hclcollidable.h"
#include "havok/source/cloth/cloth/utilities/visualdebugger/collidableviewer/hclcollidableviewer.h"
#include "havok/source/cloth/cloth/utilities/visualdebugger/hclclothcontext.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
#endif
