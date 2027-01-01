// The inline functions and templates of headers that the original's compiler wrote out for NiPSysEmitterCtlr.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiPSysEmitterCtlr;
class __declspec(dllexport) NiPSysEmitterCtlrData;
class __declspec(dllexport) NiParticleSystem;
class __declspec(dllexport) NiPSysEmitter;
class __declspec(dllexport) NiPSysModifierCtlr;
class __declspec(dllexport) NiTimeController;
class __declspec(dllexport) NiBlendInterpolator;
class __declspec(dllexport) NiBoolInterpolator;
class __declspec(dllexport) NiFloatInterpolator;

#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niboolinterpolator.h"
#include "gamebryo/corelibs/nianimation/nifloatinterpolator.h"
#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/corelibs/niparticle/nipsysemitter.h"
#include "gamebryo/corelibs/niparticle/nipsysemitterctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysemitterctlrdata.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template NiPointer<NiPSysEmitterCtlrData>::NiPointer(NiPSysEmitterCtlrData *);
template NiPointer<NiPSysEmitterCtlrData>::~NiPointer();
template struct EmitConversion<NiPointer<NiPSysEmitterCtlrData>, NiPSysEmitterCtlrData *>;
template NiPSysEmitterCtlrData * NiPointer<NiPSysEmitterCtlrData>::operator->() const;
template NiPSysEmitterCtlrData * NiPointer<NiPSysEmitterCtlrData>::Acquire(NiPSysEmitterCtlrData *);
template struct Emit<float (*)(float), &NiFloor>;
template void NiPointer<NiPSysEmitterCtlrData>::Release(NiPSysEmitterCtlrData *);
