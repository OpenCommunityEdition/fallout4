// The inline functions and templates of headers that the original's compiler wrote out for hclPlaneShapeReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclPlaneShape;
class __declspec(dllexport) hkVector4f;
#ifdef BETAVERSION
class __declspec(dllexport) hclShape;
#endif

#include "havok/cloth/cloth/collide/shape/plane/hclplaneshape.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#ifdef BETAVERSION
#include "havok/cloth/cloth/collide/shape/hclshape.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/collide/shape/hclshape.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#endif

#ifdef BETAVERSION
template hkEnum<hclShapeType, int>::hkEnum();
template void hkEnum<hclShapeType, int>::operator=(hclShapeType);
#endif
