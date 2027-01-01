// The inline functions and templates of headers that the original's compiler wrote out for Atmosphere.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSGraphics { struct __declspec(dllexport) FogStateType; }
class __declspec(dllexport) BSFogProperty;
class __declspec(dllexport) Sky;
class __declspec(dllexport) NiFogProperty;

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

template NiPointer<BSFogProperty>::NiPointer();
template NiPointer<BSFogProperty>::~NiPointer();
template NiPointer<BSFogProperty> & NiPointer<BSFogProperty>::operator=(BSFogProperty *);
template BSFogProperty * NiPointer<BSFogProperty>::operator->() const;
template BSFogProperty * NiPointer<BSFogProperty>::Acquire(BSFogProperty *);
template void NiPointer<BSFogProperty>::Release(BSFogProperty *);
template void NiTFlags<unsigned short, NiFogProperty>::SetBit(bool, unsigned short);
