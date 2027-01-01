// The inline functions and templates of headers that the original's compiler wrote out for BGSSaveLoadHeader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSSaveLoadManager;
class __declspec(dllexport) BGSSaveLoadFileEntry;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/savegame/bgssaveloadfile.h"
#include "game/savegame/bgssaveloadmanager.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/tesrace.h"

template TESRace * BSBetaDyncast<TESRace *, TESForm *>(TESForm *);
template BSTPoint2Base<unsigned int>::BSTPoint2Base(BSTPoint2Base<unsigned int> const &);
template bool BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>>::operator==(BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>> const &) const;
template bool BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>>::operator!=(BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>> const &) const;
