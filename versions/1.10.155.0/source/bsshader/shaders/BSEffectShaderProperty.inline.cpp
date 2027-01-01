// The inline functions and templates of headers that the original's compiler wrote out for BSEffectShaderProperty.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template void NiBinaryStreamLoad<NiColorA>(NiBinaryStream &, NiColorA *, unsigned int);
template void NiBinaryStreamSave<NiColorA>(NiBinaryStream &, NiColorA const *, unsigned int);
template void NiStreamLoadBinary<NiColorA>(NiStream &, NiColorA &);
template void NiStreamSaveBinary<NiColorA>(NiStream &, NiColorA const &);
