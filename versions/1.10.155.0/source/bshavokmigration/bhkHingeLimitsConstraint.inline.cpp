// The inline functions and templates of headers that the original's compiler wrote out for bhkHingeLimitsConstraint.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) bhkHingeLimitsConstraint;
#endif

#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/common/base/math/matrix/hkrotationf.h"
#endif

#ifdef BETAVERSION
template void NiBinaryStreamLoad<hkRotationf>(NiBinaryStream &, hkRotationf *, unsigned int);
template void NiBinaryStreamSave<hkRotationf>(NiBinaryStream &, hkRotationf const *, unsigned int);
template void NiStreamLoadBinary<hkRotationf>(NiStream &, hkRotationf &);
template void NiStreamSaveBinary<hkRotationf>(NiStream &, hkRotationf const &);
#endif
