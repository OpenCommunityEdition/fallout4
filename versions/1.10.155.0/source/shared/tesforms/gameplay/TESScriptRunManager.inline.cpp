// The inline functions and templates of headers that the original's compiler wrote out for TESScriptRunManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ScriptRunner;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/gameplay/tesscriptrunmanager.h"
#ifdef BETAVERSION
#include "shared/tesforms/gameplay/tesscript.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template struct Emit<void (Script::*)(float), &Script::AddProfilerTime>;
#endif
