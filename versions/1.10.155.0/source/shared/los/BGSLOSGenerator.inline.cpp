// The inline functions and templates of headers that the original's compiler wrote out for BGSLOSGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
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
#include "bscore/bstsingleton.h"
#include "shared/los/bgslosgenerator.h"
#endif

#ifdef BETAVERSION
template BSTSingletonSDM<BGSLOSGenerator, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSLOSGenerator, BSTSingletonSDMOpStaticBuffer<BGSLOSGenerator>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BGSLOSGenerator>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<BGSLOSGenerator, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSLOSGenerator, BSTSingletonSDMOpStaticBuffer<BGSLOSGenerator>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BGSLOSGenerator>::~BSTSingletonSDMOpStaticBuffer();
template void BSTSingletonSDMOpStaticBuffer<BGSLOSGenerator>::Destroy(BGSLOSGenerator *);
template void BSTSingletonSDM<BGSLOSGenerator, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSLOSGenerator, BSTSingletonSDMOpStaticBuffer<BGSLOSGenerator>>>::KillSDM();
#endif
