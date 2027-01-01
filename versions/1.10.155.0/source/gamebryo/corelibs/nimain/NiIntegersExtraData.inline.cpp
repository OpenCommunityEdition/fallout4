// The inline functions and templates of headers that the original's compiler wrote out for NiIntegersExtraData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiIntegersExtraData;

#include "gamebryo/corelibs/nimain/niintegersextradata.h"
#include "gamebryo/corelibs/nimain/nistream.h"

template void NiStreamLoadBinary<int>(NiStream &, int *, unsigned int);
template void NiStreamSaveBinary<int>(NiStream &, int const *, unsigned int);
