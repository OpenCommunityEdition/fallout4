// The inline functions and templates of headers that the original's compiler wrote out for NiBoundingVolume.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template void NiBinaryStreamLoadEnum<int>(NiBinaryStream &, int *);
template void NiStreamLoadEnum<int>(NiStream &, int &);
