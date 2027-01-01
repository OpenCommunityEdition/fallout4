// The inline functions and templates of headers that the original's compiler wrote out for TESLevSpell.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bssimplelist.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/magic/spellitem.h"
#include "shared/tesforms/objects/teslevspell.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template BSSimpleList<SpellItem *>::BSSimpleList(SpellItem *const &);
template BSSimpleList<SpellItem *>::BSSimpleList();
template ConcreteFormFactory<TESLevSpell, 85>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESLevSpell, 85, 27, 2>::ConcreteObjectFormFactory(char const *);
template BSSimpleList<SpellItem *>::~BSSimpleList();
template ConcreteFormFactory<TESLevSpell, 85>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<TESLevSpell, 85, 27, 2>::~ConcreteObjectFormFactory();
template void BSSimpleList<SpellItem *>::AddHead(SpellItem *const &, BSSimpleList<SpellItem *> * (*)(SpellItem *, void *), void *);
template ENUM_FORM_ID ConcreteFormFactory<TESLevSpell, 85>::GetFormID() const;
template char const * ConcreteFormFactory<TESLevSpell, 85>::GetFormName() const;
template SpellItem *const & BSSimpleList<SpellItem *>::GetItem() const;
template BSSimpleList<SpellItem *> * BSSimpleList<SpellItem *>::GetNext() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESLevSpell, 85, 27, 2>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESLevSpell, 85, 27, 2>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESLevSpell, 85, 27, 2>::GetObjectType() const;
template bool BSSimpleList<SpellItem *>::IsInList(SpellItem *const &) const;

#ifdef BETAVERSION
template TESForm * ConcreteFormFactory<TESLevSpell, 85>::Create();
#endif
