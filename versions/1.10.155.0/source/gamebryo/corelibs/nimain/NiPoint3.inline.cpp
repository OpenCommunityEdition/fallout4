// The inline functions and templates of headers that the original's compiler wrote out for NiPoint3.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiStream;

#include "bscore/bscoremath.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template void NiBinaryStreamSave<float>(NiBinaryStream &, float const *, unsigned int);
template void NiStreamLoadBinary<float>(NiStream &, float &);
template void NiStreamSaveBinary<float>(NiStream &, float const &);
