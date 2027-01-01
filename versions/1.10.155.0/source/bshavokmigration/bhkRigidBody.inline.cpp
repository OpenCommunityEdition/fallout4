// The inline functions and templates of headers that the original's compiler wrote out for bhkRigidBody.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) NiStream;
#endif

#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/common/base/types/hkbasetypes.h"
#endif

#ifdef BETAVERSION
template void NiBinaryStreamSave<hkBool>(NiBinaryStream &, hkBool const *, unsigned int);
template void NiStreamLoadBinary<char>(NiStream &, char &);
template void NiStreamLoadBinary<unsigned char>(NiStream &, unsigned char &);
template void NiStreamLoadBinary<unsigned short>(NiStream &, unsigned short &);
template void NiStreamLoadBinary<unsigned int>(NiStream &, unsigned int &);
template void NiStreamLoadBinary<float>(NiStream &, float &);
template void NiStreamLoadBinary<hkBool>(NiStream &, hkBool &);
template void NiStreamSaveBinary<signed char>(NiStream &, signed char const &);
template void NiStreamSaveBinary<char>(NiStream &, char const &);
template void NiStreamSaveBinary<unsigned short>(NiStream &, unsigned short const &);
template void NiStreamSaveBinary<float>(NiStream &, float const &);
template void NiStreamSaveBinary<hkBool>(NiStream &, hkBool const &);
#endif
