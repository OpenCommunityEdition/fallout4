// The inline functions and templates of headers that the original's compiler wrote out for BGSAttackDataForm.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/formcomponents/bgsattackdataform.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template NiPointer<BGSAttackDataMap>::NiPointer(NiPointer<BGSAttackDataMap> const &);
template NiPointer<BGSAttackDataMap>::NiPointer(BGSAttackDataMap *);
template NiPointer<BGSAttackDataMap>::NiPointer();
template NiPointer<BGSAttackDataMap>::~NiPointer();
template NiPointer<BGSAttackDataMap> & NiPointer<BGSAttackDataMap>::operator=(NiPointer<BGSAttackDataMap> const &);
template NiPointer<BGSAttackDataMap> & NiPointer<BGSAttackDataMap>::operator=(BGSAttackDataMap *);
template BGSAttackDataMap * NiPointer<BGSAttackDataMap>::operator->() const;
template BGSAttackDataMap * NiPointer<BGSAttackDataMap>::Acquire(BGSAttackDataMap *);
template struct Emit<const NiPointer<BGSAttackDataMap> & (BGSAttackDataForm::*)() const, &BGSAttackDataForm::QAttackDataMap>;
template void NiPointer<BGSAttackDataMap>::Release(BGSAttackDataMap *);
