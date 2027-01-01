// The inline functions and templates of headers that the original's compiler wrote out for BGSAttackDataForm.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsattackdata.h"

template NiPointer<BGSAttackDataMap>::NiPointer(NiPointer<BGSAttackDataMap> const &);
template NiPointer<BGSAttackDataMap>::NiPointer(BGSAttackDataMap *);
template NiPointer<BGSAttackDataMap>::NiPointer<BGSAttackDataMap>();
template NiPointer<BGSAttackDataMap>::~NiPointer<BGSAttackDataMap>();
template NiPointer<BGSAttackDataMap> & NiPointer<BGSAttackDataMap>::operator=(NiPointer<BGSAttackDataMap> const &);
template NiPointer<BGSAttackDataMap> & NiPointer<BGSAttackDataMap>::operator=(BGSAttackDataMap *);
template BGSAttackDataMap * NiPointer<BGSAttackDataMap>::operator->() const;
template BGSAttackDataMap * NiPointer<BGSAttackDataMap>::Acquire(BGSAttackDataMap *);
template void NiPointer<BGSAttackDataMap>::Release(BGSAttackDataMap *);
