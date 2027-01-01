// The inline functions and templates of headers that the original's compiler wrote out for NiPSysBoundUpdateModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSStripPSysData;
class __declspec(dllexport) NiPSysBoundUpdateModifier;
class __declspec(dllexport) NiParticlesData;
class __declspec(dllexport) NiParticleSystem;

#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/niparticle/bsstrippsysdata.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/corelibs/niparticle/nipsysboundupdatemodifier.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<int (BSStripPSysData::StripData::*)(int), &BSStripPSysData::StripData::NextIndex>;
template struct Emit<int (*)(int, int), &NiMin>;
template struct Emit<int (BSStripPSysData::StripData::*)(int), &BSStripPSysData::StripData::NormalizeIndex>;
