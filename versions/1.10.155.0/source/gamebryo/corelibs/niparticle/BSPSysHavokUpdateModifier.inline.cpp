// The inline functions and templates of headers that the original's compiler wrote out for BSPSysHavokUpdateModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiMeshPSysData;
class __declspec(dllexport) NiPSysMeshUpdateModifier;
class __declspec(dllexport) BSPSysHavokUpdateModifier;
class __declspec(dllexport) NiParticlesData;
class __declspec(dllexport) NiPSysData;
class __declspec(dllexport) NiParticleInfo;

#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/niparticle/bspsyshavokupdatemodifier.h"
#include "gamebryo/corelibs/niparticle/nimeshpsysdata.h"
#include "gamebryo/corelibs/niparticle/niparticleinfo.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"
#include "gamebryo/corelibs/niparticle/nipsysmeshupdatemodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysrotationmodifier.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template NiPointer<NiPSysRotationModifier>::NiPointer();
template NiPointer<NiPSysRotationModifier>::~NiPointer();
template NiPointer<NiPSysRotationModifier> & NiPointer<NiPSysRotationModifier>::operator=(NiPointer<NiPSysRotationModifier> const &);
template NiPointer<NiPSysRotationModifier> & NiPointer<NiPSysRotationModifier>::operator=(NiPSysRotationModifier *);
template struct EmitConversion<NiPointer<NiPSysRotationModifier>, NiPSysRotationModifier *>;
template NiPSysRotationModifier * NiPointer<NiPSysRotationModifier>::operator->() const;
template NiPSysRotationModifier * NiPointer<NiPSysRotationModifier>::Acquire(NiPSysRotationModifier *);
template void NiPointer<NiPSysRotationModifier>::Release(NiPSysRotationModifier *);
