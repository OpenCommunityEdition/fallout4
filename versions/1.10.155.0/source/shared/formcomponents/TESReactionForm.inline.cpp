// The inline functions and templates of headers that the original's compiler wrote out for TESReactionForm.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bssimplelist.h"
#include "shared/formcomponents/tesreactionform.h"

template BSSimpleList<GROUP_REACTION *>::BSSimpleList(GROUP_REACTION *const &);
template BSSimpleList<GROUP_REACTION *>::BSSimpleList<GROUP_REACTION *>();
template BSSimpleList<GROUP_REACTION *>::~BSSimpleList<GROUP_REACTION *>();
template void BSSimpleList<GROUP_REACTION *>::AddHead(GROUP_REACTION *const &, BSSimpleList<GROUP_REACTION *> * (*)(GROUP_REACTION *, void *), void *);
template void BSSimpleList<GROUP_REACTION *>::AddTail(GROUP_REACTION *const &, BSSimpleList<GROUP_REACTION *> * (*)(GROUP_REACTION *, void *), void *);
template GROUP_REACTION *const & BSSimpleList<GROUP_REACTION *>::GetItem() const;
template BSSimpleList<GROUP_REACTION *> * BSSimpleList<GROUP_REACTION *>::GetNext() const;
template bool BSSimpleList<GROUP_REACTION *>::IsEmpty() const;
