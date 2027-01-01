// The inline functions and templates of headers that the original's compiler wrote out for NiColor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "gamebryo/corelibs/nimain/nistream.h"

template void NiStreamLoadBinary<float>(NiStream &, float *, unsigned int);
template void NiStreamSaveBinary<float>(NiStream &, float const *, unsigned int);
