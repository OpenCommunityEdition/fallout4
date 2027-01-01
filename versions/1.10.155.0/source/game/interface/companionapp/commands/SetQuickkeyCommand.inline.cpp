// The inline functions and templates of headers that the original's compiler wrote out for SetQuickkeyCommand.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/interface/menus/favoritesmenu.h"

template FavoritesManager & BSTSingletonSDM<FavoritesManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template FavoritesManager & BSTSingletonSDMBase<BSTSDMTraits<FavoritesManager, BSTSingletonSDMOpStaticBuffer<FavoritesManager>>>::QInstance();
template FavoritesManager *& BSTSingletonSDMBase<BSTSDMTraits<FavoritesManager, BSTSingletonSDMOpStaticBuffer<FavoritesManager>>>::QInstancePtr();
