// The inline functions and templates of headers that the original's compiler wrote out for BGSLOSGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BGSLOSGenQuadGrid;
class __declspec(dllexport) BGSLOSGenFile;
#endif

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#ifdef BETAVERSION
#include <windows.h>
#include "bscore/bstsingleton.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "shared/los/bgslosgenerator.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template BSTSingletonSDM<BGSLOSGenerator, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSLOSGenerator, BSTSingletonSDMOpStaticBuffer<BGSLOSGenerator>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BGSLOSGenerator>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<BGSLOSGenerator, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSLOSGenerator, BSTSingletonSDMOpStaticBuffer<BGSLOSGenerator>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BGSLOSGenerator>::~BSTSingletonSDMOpStaticBuffer();
template struct Emit<int (*)(const char *, _SECURITY_ATTRIBUTES *), &BSCreateDirectory>;
template void BSTSingletonSDMOpStaticBuffer<BGSLOSGenerator>::Destroy(BGSLOSGenerator *);
template void BSTSingletonSDM<BGSLOSGenerator, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSLOSGenerator, BSTSingletonSDMOpStaticBuffer<BGSLOSGenerator>>>::KillSDM();
#endif
