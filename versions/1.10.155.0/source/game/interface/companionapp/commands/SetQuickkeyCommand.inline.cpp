// The inline functions and templates of headers that the original's compiler wrote out for SetQuickkeyCommand.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/interface/menus/favoritesmenu.h"

template FavoritesManager & BSTSingletonSDM<FavoritesManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template FavoritesManager & BSTSingletonSDMBase<BSTSDMTraits<FavoritesManager, BSTSingletonSDMOpStaticBuffer<FavoritesManager>>>::QInstance();
template FavoritesManager *& BSTSingletonSDMBase<BSTSDMTraits<FavoritesManager, BSTSingletonSDMOpStaticBuffer<FavoritesManager>>>::QInstancePtr();
