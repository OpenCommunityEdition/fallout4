// The inline functions and templates of headers that the original's compiler wrote out for BGSAttackDataForm.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/formcomponents/bgsattackdataform.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template NiPointer<BGSAttackDataMap>::NiPointer(NiPointer<BGSAttackDataMap> const &);
template NiPointer<BGSAttackDataMap>::NiPointer(BGSAttackDataMap *);
template NiPointer<BGSAttackDataMap>::NiPointer();
template NiPointer<BGSAttackDataMap>::~NiPointer();
template NiPointer<BGSAttackDataMap> & NiPointer<BGSAttackDataMap>::operator=(NiPointer<BGSAttackDataMap> const &);
template NiPointer<BGSAttackDataMap> & NiPointer<BGSAttackDataMap>::operator=(BGSAttackDataMap *);
template struct EmitConversion<NiPointer<BGSAttackDataMap>, BGSAttackDataMap *>;
template BGSAttackDataMap * NiPointer<BGSAttackDataMap>::operator->() const;
template BGSAttackDataMap * NiPointer<BGSAttackDataMap>::Acquire(BGSAttackDataMap *);
template struct Emit<const NiPointer<BGSAttackDataMap> & (BGSAttackDataForm::*)() const, &BGSAttackDataForm::QAttackDataMap>;
template void NiPointer<BGSAttackDataMap>::Release(BGSAttackDataMap *);
