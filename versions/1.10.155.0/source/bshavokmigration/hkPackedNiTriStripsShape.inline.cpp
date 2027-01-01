// The inline functions and templates of headers that the original's compiler wrote out for hkPackedNiTriStripsShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template void NiBinaryStreamLoad<bool>(NiBinaryStream &, bool *, unsigned int);
template void NiStreamLoadBinary<bool>(NiStream &, bool &);
template void NiStreamSaveBinary<bool>(NiStream &, bool const &);
template struct Emit<const NiGeometryData::TPtrAllocation<NiPoint3> & (NiGeometryData::*)(), &NiGeometryData::GetNormals>;
#endif
