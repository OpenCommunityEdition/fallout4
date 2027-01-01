// The inline functions and templates of headers that the original's compiler wrote out for bhkRigidBody.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) NiStream;
class __declspec(dllexport) hkVector4f;
class __declspec(dllexport) hkSweptTransformf;
#endif

#ifdef BETAVERSION
#include <xmmintrin.h>
#include "bscore/bstarrayalg.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/math/swepttransform/hkswepttransformf.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
template void NiBinaryStreamSave<hkBool>(NiBinaryStream &, hkBool const *, unsigned int);
template void NiBinaryStreamSave<hkQuaternionf>(NiBinaryStream &, hkQuaternionf const *, unsigned int);
template void NiBinaryStreamSave<hkVector4f>(NiBinaryStream &, hkVector4f const *, unsigned int);
template void NiStreamLoadBinary<signed char>(NiStream &, signed char &);
template void NiStreamLoadBinary<char>(NiStream &, char &);
template void NiStreamLoadBinary<unsigned char>(NiStream &, unsigned char &);
template void NiStreamLoadBinary<unsigned short>(NiStream &, unsigned short &);
template void NiStreamLoadBinary<unsigned int>(NiStream &, unsigned int &);
template void NiStreamLoadBinary<float>(NiStream &, float &);
template void NiStreamLoadBinary<hkBool>(NiStream &, hkBool &);
template void NiStreamLoadBinary<hkMatrix3f>(NiStream &, hkMatrix3f &);
template void NiStreamLoadBinary<hkQuaternionf>(NiStream &, hkQuaternionf &);
template void NiStreamLoadBinary<hkVector4f>(NiStream &, hkVector4f &);
template void NiStreamSaveBinary<signed char>(NiStream &, signed char const &);
template void NiStreamSaveBinary<char>(NiStream &, char const &);
template void NiStreamSaveBinary<unsigned short>(NiStream &, unsigned short const &);
template void NiStreamSaveBinary<float>(NiStream &, float const &);
template void NiStreamSaveBinary<hkBool>(NiStream &, hkBool const &);
template void NiStreamSaveBinary<hkQuaternionf>(NiStream &, hkQuaternionf const &);
template void NiStreamSaveBinary<hkVector4f>(NiStream &, hkVector4f const &);
#endif
