// The inline functions and templates of headers that the original's compiler wrote out for hkPackedNiTriStripsShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#endif

#ifdef BETAVERSION
template void NiBinaryStreamLoad<bool>(NiBinaryStream &, bool *, unsigned int);
template void NiStreamLoadBinary<bool>(NiStream &, bool &);
template void NiStreamSaveBinary<bool>(NiStream &, bool const &);
#endif
