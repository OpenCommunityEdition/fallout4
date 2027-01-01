// The inline functions and templates of headers that the original's compiler wrote out for BSPositionData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPositionData;

#include "gamebryo/corelibs/nimain/bspositiondata.h"
#include "gamebryo/corelibs/nimain/nistream.h"

template void NiStreamLoadBinary<unsigned short>(NiStream &, unsigned short *, unsigned int);
template void NiStreamSaveBinary<unsigned short>(NiStream &, unsigned short const *, unsigned int);
