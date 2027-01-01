// The inline functions and templates of headers that the original's compiler wrote out for bhkTransformShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) bhkTransformShape;
class __declspec(dllexport) hkTransformShapeCinfo;
class __declspec(dllexport) hkpTransformShape;
class __declspec(dllexport) bhkMatrix3;
class __declspec(dllexport) bhkTransform;
#endif

#ifdef BETAVERSION
#include "bshavokmigration/bhkmigrationconvert.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#endif

#ifdef BETAVERSION
template void NiBinaryStreamSave<bhkTransform>(NiBinaryStream &, bhkTransform const *, unsigned int);
template void NiStreamSaveBinary<bhkTransform>(NiStream &, bhkTransform const &);
#endif
