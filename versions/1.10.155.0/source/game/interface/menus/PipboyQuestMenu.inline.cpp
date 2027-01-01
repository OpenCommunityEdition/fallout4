// The inline functions and templates of headers that the original's compiler wrote out for PipboyQuestMenu.cpp, because its code used them.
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
#include "game/interface/pipboydatamanager.h"
#include "game/interface/pipboyobject.h"
#include "game/interface/pipboyprimitivevalue.h"
#include "game/interface/pipboyquestdata.h"
#include "game/interface/pipboyvalue.h"
#include "shared/tesforms/character/bgsbasealias.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template PipboyPrimitiveValue<BSFixedString> * BSBetaDyncast<PipboyPrimitiveValue<BSFixedString> *, PipboyValue *>(PipboyValue *);
template PipboyPrimitiveValue<int> * PipboyObject::GetPrimitiveMember<int>(BSFixedString const &);
template PipboyPrimitiveValue<BSFixedString> * PipboyObject::GetPrimitiveMember<BSFixedString>(BSFixedString const &);
template struct EmitConversion<PipboyPrimitiveValue<BSFixedString>, BSFixedString>;
