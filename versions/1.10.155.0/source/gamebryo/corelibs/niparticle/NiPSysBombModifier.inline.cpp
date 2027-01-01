// The inline functions and templates of headers that the original's compiler wrote out for NiPSysBombModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiPSysBombModifier;

#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysbombmodifier.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template void NiBinaryStreamLoadEnum<NiPSysBombModifier::DecayType>(NiBinaryStream &, NiPSysBombModifier::DecayType *);
template void NiBinaryStreamLoadEnum<NiPSysBombModifier::SymmType>(NiBinaryStream &, NiPSysBombModifier::SymmType *);
template void NiBinaryStreamSaveEnum<NiPSysBombModifier::DecayType>(NiBinaryStream &, NiPSysBombModifier::DecayType const &);
template void NiBinaryStreamSaveEnum<NiPSysBombModifier::SymmType>(NiBinaryStream &, NiPSysBombModifier::SymmType const &);
template void NiStreamLoadEnum<NiPSysBombModifier::DecayType>(NiStream &, NiPSysBombModifier::DecayType &);
template void NiStreamLoadEnum<NiPSysBombModifier::SymmType>(NiStream &, NiPSysBombModifier::SymmType &);
template void NiStreamSaveEnum<NiPSysBombModifier::DecayType>(NiStream &, NiPSysBombModifier::DecayType const &);
template void NiStreamSaveEnum<NiPSysBombModifier::SymmType>(NiStream &, NiPSysBombModifier::SymmType const &);
