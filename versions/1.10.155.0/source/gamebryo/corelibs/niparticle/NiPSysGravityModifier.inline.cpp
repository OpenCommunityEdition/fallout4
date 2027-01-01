// The inline functions and templates of headers that the original's compiler wrote out for NiPSysGravityModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiPSysGravityModifier;
class __declspec(dllexport) NiParticleInfo;

#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/niparticleinfo.h"
#include "gamebryo/corelibs/niparticle/nipsysgravitymodifier.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void NiBinaryStreamLoadEnum<NiPSysGravityModifier::ForceType>(NiBinaryStream &, NiPSysGravityModifier::ForceType *);
template void NiBinaryStreamSaveEnum<NiPSysGravityModifier::ForceType>(NiBinaryStream &, NiPSysGravityModifier::ForceType const &);
template void NiStreamLoadEnum<NiPSysGravityModifier::ForceType>(NiStream &, NiPSysGravityModifier::ForceType &);
template void NiStreamSaveEnum<NiPSysGravityModifier::ForceType>(NiStream &, NiPSysGravityModifier::ForceType const &);
template struct Emit<float (*)(float), &NiExp>;
