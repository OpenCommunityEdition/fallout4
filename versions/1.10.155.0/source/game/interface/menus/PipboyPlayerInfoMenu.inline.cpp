// The inline functions and templates of headers that the original's compiler wrote out for PipboyPlayerInfoMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PipboyDataManager;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboydatamanager.h"
#include "game/interface/pipboyobject.h"
#include "game/interface/pipboyprimitivevalue.h"
#include "game/interface/pipboyvalue.h"

template PipboyPrimitiveValue<char> * BSBetaDyncast<PipboyPrimitiveValue<char> *, PipboyValue *>(PipboyValue *);
template PipboyArray const * PipboyArray::GetElement<PipboyArray>(unsigned int) const;
template PipboyPrimitiveValue<char> const * PipboyObject::GetPrimitiveMember<char>(BSFixedString const &) const;
template PipboyPrimitiveValue<char>::operator char() const;
