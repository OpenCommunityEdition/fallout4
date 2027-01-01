// The inline functions and templates of headers that the original's compiler wrote out for Stars.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiColor;
class __declspec(dllexport) Sky;
class __declspec(dllexport) NiAVObject;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/magic/referenceeffect.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "shared/sky/sky.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template struct Emit<const NiColor & (Sky::*)() const, &Sky::GetStarsColor>;
#endif
