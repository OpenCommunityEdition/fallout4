// The inline functions and templates of headers that the original's compiler wrote out for PipboyLogMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PipboyDataManager;
class __declspec(dllexport) PipboyLogData;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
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
#include "game/interface/pipboydatagroup.h"
#include "game/interface/pipboydatamanager.h"
#include "game/interface/pipboylogdata.h"
#include "game/interface/pipboyobject.h"
#include "game/interface/pipboyprimitivevalue.h"
#include "game/interface/pipboyvalue.h"

template PipboyPrimitiveValue<int> * BSBetaDyncast<PipboyPrimitiveValue<int> *, PipboyValue *>(PipboyValue *);
template PipboyPrimitiveValue<BSFixedStringCS> * BSBetaDyncast<PipboyPrimitiveValue<BSFixedStringCS> *, PipboyValue *>(PipboyValue *);
template PipboyArray * BSBetaDyncast<PipboyArray *, PipboyValue *>(PipboyValue *);
template PipboyObject * BSBetaDyncast<PipboyObject *, PipboyValue *>(PipboyValue *);
template PipboyObject const * PipboyArray::GetElement<PipboyObject>(unsigned int) const;
template PipboyArray const * PipboyObject::GetMember<PipboyArray>(BSFixedString const &) const;
template PipboyPrimitiveValue<int> const * PipboyObject::GetPrimitiveMember<int>(BSFixedString const &) const;
template PipboyPrimitiveValue<BSFixedStringCS> const * PipboyObject::GetPrimitiveMember<BSFixedStringCS>(BSFixedString const &) const;
template BSTEventSink<PipboyValueChangedEvent>::~BSTEventSink();
template PipboyValue *const & BSTArray<PipboyValue *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
