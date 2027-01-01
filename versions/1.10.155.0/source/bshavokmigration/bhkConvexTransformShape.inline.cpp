// The inline functions and templates of headers that the original's compiler wrote out for bhkConvexTransformShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) bhkConvexTransformShape;
class __declspec(dllexport) hkConvexTransformShapeCinfo;
class __declspec(dllexport) hkpConvexTransformShape;
class __declspec(dllexport) bhkConvexShape;
class __declspec(dllexport) bhkShape;
#endif

#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#endif

#ifdef BETAVERSION
template void NiBinaryStreamSave<hkTransformf>(NiBinaryStream &, hkTransformf const *, unsigned int);
template void NiStreamSaveBinary<hkTransformf>(NiStream &, hkTransformf const &);
#endif
