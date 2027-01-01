// The inline functions and templates of headers that the original's compiler wrote out for PipboyInventoryMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PipboyManager;
class __declspec(dllexport) PipboyInventoryData;
class __declspec(dllexport) FavoritesManager;
class __declspec(dllexport) PipboyDataManager;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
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
#include "bssystem/bsfixedstring.h"
#include "game/ai/aiprocess.h"
#include "game/interface/menus/favoritesmenu.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboydatamanager.h"
#include "game/interface/pipboyinventorydata.h"
#include "game/interface/pipboymanager.h"
#include "game/interface/pipboyobject.h"
#include "game/interface/pipboyprimitivevalue.h"
#include "shared/misc/lipsynchanimdb.h"

template void PipboyArray::CopyPrimitivesTo<unsigned int>(BSTArray<unsigned int, BSTArrayHeapAllocator> &) const;
template PipboyPrimitiveValue<bool> const * PipboyArray::GetElement<PipboyPrimitiveValue<bool>>(unsigned int) const;
template PipboyPrimitiveValue<unsigned int> const * PipboyObject::GetMember<PipboyPrimitiveValue<unsigned int>>(BSFixedString const &) const;
template PipboyPrimitiveValue<bool> const * PipboyObject::GetMember<PipboyPrimitiveValue<bool>>(BSFixedString const &) const;
