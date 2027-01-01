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
#include "game/interface/menus/pipboysubmenu.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboydatamanager.h"
#include "game/interface/pipboyobject.h"
#include "game/interface/pipboyprimitivevalue.h"
#include "game/interface/pipboyvalue.h"
#include "scaleform/gfx/gfx_player.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template PipboyPrimitiveValue<char> * BSBetaDyncast<PipboyPrimitiveValue<char> *, PipboyValue *>(PipboyValue *);
template PipboyArray const * PipboyArray::GetElement<PipboyArray>(unsigned int) const;
template PipboyPrimitiveValue<char> const * PipboyObject::GetPrimitiveMember<char>(BSFixedString const &) const;
template void PipboySubMenu::UpdateSimpleDataEntry<unsigned long, char>(PipboyObject const *, BSFixedString const &, BSFixedStringCS const &, Scaleform::GFx::Value &);
template void PipboySubMenu::UpdateSimpleDataEntry<unsigned long, int>(PipboyObject const *, BSFixedString const &, BSFixedStringCS const &, Scaleform::GFx::Value &);
template void PipboySubMenu::UpdateSimpleDataEntry<double, float>(PipboyObject const *, BSFixedString const &, BSFixedStringCS const &, Scaleform::GFx::Value &);
template struct EmitConversion<PipboyPrimitiveValue<char>, char>;
