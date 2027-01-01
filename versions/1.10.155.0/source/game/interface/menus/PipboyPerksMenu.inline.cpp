// The inline functions and templates of headers that the original's compiler wrote out for PipboyPerksMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PipboyDataManager;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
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
#include "game/interface/pipboyperksdata.h"
#include "game/interface/pipboyprimitivevalue.h"
#include "game/interface/pipboyvalue.h"

template PipboyObject * PipboyArray::GetElement<PipboyObject>(unsigned int);
template PipboyArray * PipboyObject::GetMember<PipboyArray>(BSFixedString const &);
template PipboyPrimitiveValue<BSFixedStringCS> * PipboyObject::GetPrimitiveMember<BSFixedStringCS>(BSFixedString const &);
template PipboyPrimitiveValue<bool> * PipboyObject::GetPrimitiveMember<bool>(BSFixedString const &);
template PipboyValue *& BSTArray<PipboyValue *, BSTArrayHeapAllocator>::operator[](unsigned int);
