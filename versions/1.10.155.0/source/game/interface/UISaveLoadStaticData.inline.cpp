// The inline functions and templates of headers that the original's compiler wrote out for UISaveLoadStaticData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/tesforms/character/bgsbasealias.h"
#ifdef BETAVERSION
#include "bscore/bstsingleton.h"
#include "game/interface/helpmessagemanager.h"
#include "game/interface/menus/holotapemenu.h"
#endif

#ifdef BETAVERSION
template bool BSTSingletonSDMBase<BSTSDMTraits<HelpMessageManager, BSTSingletonSDMOpStaticBuffer<HelpMessageManager>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>>>::QInitialized();
#endif
