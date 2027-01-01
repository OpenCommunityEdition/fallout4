// The inline functions and templates of headers that the original's compiler wrote out for NiBSplineData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiBSplineData;

#include "gamebryo/corelibs/nianimation/nibsplinedata.h"
#include "gamebryo/corelibs/nimain/nistream.h"

template void NiStreamLoadBinary<short>(NiStream &, short *, unsigned int);
template void NiStreamSaveBinary<short>(NiStream &, short const *, unsigned int);
