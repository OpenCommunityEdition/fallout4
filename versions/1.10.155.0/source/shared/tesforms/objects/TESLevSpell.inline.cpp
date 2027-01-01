// The inline functions and templates of headers that the original's compiler wrote out for TESLevSpell.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bssimplelist.h"
#include "shared/magic/spellitem.h"

template BSSimpleList<SpellItem *>::BSSimpleList(SpellItem *const &);
template BSSimpleList<SpellItem *>::BSSimpleList<SpellItem *>();
template BSSimpleList<SpellItem *>::~BSSimpleList<SpellItem *>();
template void BSSimpleList<SpellItem *>::AddHead(SpellItem *const &, BSSimpleList<SpellItem *> * (*)(SpellItem *, void *), void *);
template SpellItem *const & BSSimpleList<SpellItem *>::GetItem() const;
template BSSimpleList<SpellItem *> * BSSimpleList<SpellItem *>::GetNext() const;
template bool BSSimpleList<SpellItem *>::IsInList(SpellItem *const &) const;
