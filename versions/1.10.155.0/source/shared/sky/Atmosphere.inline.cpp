// The inline functions and templates of headers that the original's compiler wrote out for Atmosphere.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSGraphics { struct __declspec(dllexport) FogStateType; }
class __declspec(dllexport) BSFogProperty;
class __declspec(dllexport) Sky;
class __declspec(dllexport) NiFogProperty;
namespace BSGraphics { class __declspec(dllexport) State; }

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsfogproperty.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/magic/referenceeffect.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nifogproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/sky/sky.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nicolor.h"
#endif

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

template NiPointer<BSFogProperty>::NiPointer();
template NiPointer<BSFogProperty>::~NiPointer();
template NiPointer<BSFogProperty> & NiPointer<BSFogProperty>::operator=(BSFogProperty *);
template struct EmitConversion<NiPointer<BSFogProperty>, BSFogProperty *>;
template BSFogProperty * NiPointer<BSFogProperty>::operator->() const;
template BSFogProperty * NiPointer<BSFogProperty>::Acquire(BSFogProperty *);
template void NiPointer<BSFogProperty>::Release(BSFogProperty *);
template void NiTFlags<unsigned short, NiFogProperty>::SetBit(bool, unsigned short);

#ifdef BETAVERSION
template struct Emit<const float (Sky::*)() const, &Sky::GetFogClamp>;
template struct Emit<const NiColor & (Sky::*)() const, &Sky::GetFogColorFar>;
template struct Emit<const NiColor & (Sky::*)() const, &Sky::GetFogColorHighFar>;
template struct Emit<const NiColor & (Sky::*)() const, &Sky::GetFogColorHighNear>;
template struct Emit<const NiColor & (Sky::*)() const, &Sky::GetFogColorNear>;
template struct Emit<const float * (Sky::*)() const, &Sky::GetFogDistances>;
template struct Emit<const float (Sky::*)() const, &Sky::GetFogHeight>;
template struct Emit<const float (Sky::*)() const, &Sky::GetFogHighDensityScale>;
template struct Emit<const float (Sky::*)() const, &Sky::GetFogPower>;
template struct Emit<const NiColor & (Sky::*)() const, &Sky::GetHorizonColor>;
template struct Emit<const NiColor & (Sky::*)() const, &Sky::GetLowerSkyColor>;
template struct Emit<const NiColor & (Sky::*)() const, &Sky::GetUpperSkyColor>;
template struct Emit<const NiColor & (Sky::*)() const, &Sky::GetWaterFogColor>;
#endif
